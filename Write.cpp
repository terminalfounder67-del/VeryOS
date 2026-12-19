#include "Write.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <cstdio>
using namespace std;
static termios origTermios;
static void disableRawMode()
{
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &origTermios);
}
static void enableRawMode()
{
    tcgetattr(STDIN_FILENO, &origTermios);
    termios raw = origTermios;
    raw.c_iflag &= ~(IXON | ICRNL | BRKINT | INPCK | ISTRIP);
    raw.c_oflag &= ~(OPOST);
    raw.c_cflag |= (CS8);
    raw.c_lflag &= ~(ECHO | ICANON | ISIG | IEXTEN);
    raw.c_cc[VMIN] = 0;
    raw.c_cc[VTIME] = 1;
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}
static void getScreenSize(int &rows, int &cols)
{
    winsize ws;
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws) == -1 || ws.ws_col == 0)
    {
        rows = 24;
        cols = 80;
    }
    else
{
        rows = ws.ws_row;
        cols = ws.ws_col;
    }
}
enum { ARROW_UP = 1000, ARROW_DOWN, ARROW_LEFT, ARROW_RIGHT };
static int readKey() {
    char c;
    while (read(STDIN_FILENO, &c, 1) != 1) {
    }
    if (c == '\x1b')
    {
        char seq[2];
        if (read(STDIN_FILENO, &seq[0], 1) != 1) return '\x1b';
        if (read(STDIN_FILENO, &seq[1], 1) != 1) return '\x1b';
        if (seq[0] == '[') 
        {
            if (seq[1] == 'A') return ARROW_UP;
            if (seq[1] == 'B') return ARROW_DOWN;
            if (seq[1] == 'C') return ARROW_RIGHT;
            if (seq[1] == 'D') return ARROW_LEFT;
        }
        return '\x1b';
    }
    return (unsigned char)c;
}
void handleWriteCommand(string filename)
{
    while (!filename.empty() && filename[0] == ' ')
    {
        filename.erase(0, 1);
    }
    if (filename.empty())
    {
        cout << "usage: write <filename>\n";
        return;
    }
    vector<string> lines;
    ifstream in(filename);
    if (in)
    {
        string line;
        while (getline(in, line)) lines.push_back(line);
        in.close();
    }
    if (lines.empty()) lines.push_back("");
    int screenRows, screenCols;
    getScreenSize(screenRows, screenCols);
    screenRows -= 1;
    int cx = 0, cy = 0;
    int rowoff = 0;
    bool modified = false;
    int quitWarning = 0;
    auto saveFile = [&]() {
        ofstream out(filename);
        for (auto &l : lines) out << l << "\n";
        out.close();
        modified = false;
    };
    auto draw = [&]() {
        if (cy < rowoff) rowoff = cy;
        if (cy >= rowoff + screenRows) rowoff = cy - screenRows + 1;
        string buf = "\x1b[?25l\x1b[H";
        for (int y = 0; y < screenRows; y++)
        {
            int fileRow = y + rowoff;
            if (fileRow < (int)lines.size())
            {
                string row = lines[fileRow];
                if ((int)row.size() > screenCols) row = row.substr(0, screenCols);
                buf += row;
            }
            buf += "\x1b[K\r\n";
        }
        string status;
        if (quitWarning)
        {
            status = "unsaved changes! press ctrl+Q again to quit without saving";
        }
        else
        {
            status = filename;
            if (modified) status += " [modified]";
            status += "   ^S save   ^Q quit";
        }
        if ((int)status.size() > screenCols) status = status.substr(0, screenCols);
        buf += status + "\x1b[K";
        char posBuf[32];
        snprintf(posBuf, sizeof(posBuf), "\x1b[%d;%dH", (cy - rowoff) + 1, cx + 1);
        buf += posBuf;
        buf += "\x1b[?25h";
        write(STDOUT_FILENO, buf.c_str(), buf.size());
    };
    enableRawMode();
    write(STDOUT_FILENO, "\x1b[2J", 4);
    while (true)
    {
        draw();
        int key = readKey();
        if (key != 17) quitWarning = 0;
        if (key == 19)
        {
            saveFile();
        }
        else if (key == 17)
        {
            if (modified && quitWarning == 0)
            {
                quitWarning = 1;
            }
            else
            {
                break;
            }
        }
        else if (key == ARROW_UP)
        {
            if (cy > 0) cy--;
            if (cx > (int)lines[cy].size()) cx = lines[cy].size();
        }
        else if (key == ARROW_DOWN)
        {
            if (cy < (int)lines.size() - 1) cy++;
            if (cx > (int)lines[cy].size()) cx = lines[cy].size();
        }
        else if (key == ARROW_LEFT)
        {
            if (cx > 0) cx--;
            else if (cy > 0) {cy--; cx = lines[cy].size();}
        }
        else if (key == ARROW_RIGHT)
        {
            if (cx < (int)lines[cy].size()) cx++;
            else if (cy < (int)lines.size() - 1) {cy++; cx = 0;}
        }
        else if (key == 13 || key == 10)
        {
            string rest = lines[cy].substr(cx);
            lines[cy] = lines[cy].substr(0, cx);
            lines.insert(lines.begin() + cy + 1, rest);
            cy++;
            cx = 0;
            modified = true;
        }
        else if (key == 127 || key == 8)
        {
            if (cx > 0)
            {
                lines[cy].erase(cx - 1, 1);
                cx--;
                modified = true;
            }
            else if (cy > 0)
            {
                cx = lines[cy - 1].size();
                lines[cy - 1] += lines[cy];
                lines.erase(lines.begin() + cy);
                cy--;
                modified = true;
            }
        }
        else if (key >= 32 && key < 127)
        {
            lines[cy].insert(lines[cy].begin() + cx, (char)key);
            cx++;
            modified = true;
        }
        // MY ASS IS HEAVY!
    }
    disableRawMode();
    write(STDOUT_FILENO, "\x1b[2J\x1b[H", 7);
    cout << (modified ? "closed " + filename + " without saving.\n"
                       : "closed " + filename + ".\n");
}
