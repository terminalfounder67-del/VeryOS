#include "Tetris.h"
#include <iostream>
#include <vector>
#include <string>
#include <termios.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <cstdio>
#include <cstdlib>
#include <ctime>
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
enum {ARROW_UP = 1000, ARROW_DOWN, ARROW_LEFT, ARROW_RIGHT};
static int readKeyGame()
{
    char c;
    int n = read(STDIN_FILENO, &c, 1);
    if (n != 1) return -1;
    if (c == '\x1b') {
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
const int BOARD_W = 10;
const int BOARD_H = 20;
static int SHAPES[7][4][16] = {
    {
     //I
        {0,0,0,0, 1,1,1,1, 0,0,0,0, 0,0,0,0},
        {0,0,1,0, 0,0,1,0, 0,0,1,0, 0,0,1,0},
        {0,0,0,0, 0,0,0,0, 1,1,1,1, 0,0,0,0},
        {0,1,0,0, 0,1,0,0, 0,1,0,0, 0,1,0,0},
    },
    {
     //O
        {0,0,0,0, 0,1,1,0, 0,1,1,0, 0,0,0,0},
        {0,0,0,0, 0,1,1,0, 0,1,1,0, 0,0,0,0},
        {0,0,0,0, 0,1,1,0, 0,1,1,0, 0,0,0,0},
        {0,0,0,0, 0,1,1,0, 0,1,1,0, 0,0,0,0},
    },
    {
    //T  
        {0,0,0,0, 0,1,0,0, 1,1,1,0, 0,0,0,0},
        {0,1,0,0, 0,1,1,0, 0,1,0,0, 0,0,0,0},
        {0,0,0,0, 0,1,1,1, 0,0,1,0, 0,0,0,0},
        {0,0,0,0, 0,0,1,0, 0,1,1,0, 0,0,1,0},
    },
    //S
    {
        {0,0,0,0, 0,1,1,0, 1,1,0,0, 0,0,0,0},
        {0,1,0,0, 0,1,1,0, 0,0,1,0, 0,0,0,0},
        {0,0,0,0, 0,0,1,1, 0,1,1,0, 0,0,0,0},
        {0,0,0,0, 0,1,0,0, 0,1,1,0, 0,0,1,0},
    },
    {
    //Z
        {0,0,0,0, 1,1,0,0, 0,1,1,0, 0,0,0,0},
        {0,0,1,0, 0,1,1,0, 0,1,0,0, 0,0,0,0},
        {0,0,0,0, 0,1,1,0, 0,0,1,1, 0,0,0,0},
        {0,0,0,0, 0,0,1,0, 0,1,1,0, 0,1,0,0},
    },
    {
    //J
        {0,0,0,0, 1,0,0,0, 1,1,1,0, 0,0,0,0},
        {0,1,1,0, 0,1,0,0, 0,1,0,0, 0,0,0,0},
        {0,0,0,0, 0,1,1,1, 0,0,0,1, 0,0,0,0},
        {0,0,0,0, 0,0,1,0, 0,0,1,0, 0,1,1,0},
    },
    {
    //L
        {0,0,0,0, 0,0,1,0, 1,1,1,0, 0,0,0,0},
        {0,1,0,0, 0,1,0,0, 0,1,1,0, 0,0,0,0},
        {0,0,0,0, 0,1,1,1, 0,1,0,0, 0,0,0,0},
        {0,0,0,0, 0,1,1,0, 0,0,1,0, 0,0,1,0},
    },
};
static const char PIECE_LETTERS[7]={'I','O','T','S','Z','J','L'};
struct Piece
{
    int type;
    int rot;
    int x, y;
};
static bool cellFilled(const Piece &p, int localRow, int localCol) 
{
    return SHAPES[p.type][p.rot][localRow * 4 + localCol] == 1;
}
static bool fits(const vector<vector<char>> &board, const Piece &p, int newX, int newY, int newRot)
{
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (SHAPES[p.type][newRot][r * 4 + c] != 1) continue;
            int boardX = newX + c;
            int boardY = newY + r;
            if (boardX < 0 || boardX >= BOARD_W) return false;
            if (boardY >= BOARD_H) return false;
            if (boardY >= 0 && board[boardY][boardX] != ' ') return false;
        }
    }
    return true;
}
static Piece spawnPiece()
{
    Piece p;
    p.type = rand() % 7;
    p.rot = 0;
    p.x = BOARD_W / 2 - 2;
    p.y = 0;
    return p;
}
static void lockPiece(vector<vector<char>> &board, const Piece &p)
{
    for (int r = 0; r < 4; r++)
    {
        for (int c = 0; c < 4; c++)
        {
            if (SHAPES[p.type][p.rot][r * 4 + c] != 1) continue;
            int by = p.y + r;
            int bx = p.x + c;
            if (by >= 0 && by < BOARD_H && bx >= 0 && bx < BOARD_W)
            {
                board[by][bx] = PIECE_LETTERS[p.type];
            }
        }
    }
}
static vector<int> findFullRows(const vector<vector<char>> &board)
{
    vector<int> rows;
    for (int y = 0; y < BOARD_H; y++)
    {
        bool full = true;
        for (int x = 0; x < BOARD_W; x++)
        {
            if (board[y][x] == ' ') {full = false; break;}
        }
        if (full) rows.push_back(y);
    }
    return rows;
}
static void removeRows(vector<vector<char>> &board, const vector<int> &rowsToRemove)
{
    vector<vector<char>> fresh(BOARD_H, vector<char>(BOARD_W, ' '));
    int writeRow = BOARD_H - 1;
    for (int y = BOARD_H - 1; y >= 0; y--)
    {
        bool removed = false;
        for (int r : rowsToRemove) {
            if (r == y) {removed = true; break;}
        }
        if (!removed)
        {
            fresh[writeRow] = board[y];
            writeRow--;
        }
    }
    board = fresh;
}
void handleTetrisCommand()
{
    srand((unsigned)time(nullptr));
    vector<vector<char>> board(BOARD_H, vector<char>(BOARD_W, ' '));
    Piece cur = spawnPiece();
    Piece nextPiece = spawnPiece();
    long score = 0;
    int level = 1;
    int totalLines = 0;
    int tickCounter = 0;
    bool gameOver = false;
    bool quit = false;
    bool paused = false;
    auto ticksForLevel = [](int lvl)
    {
        int t = 9 - lvl;
        if (t < 2) t = 2;
        return t;
    };
    auto draw = [&]()
    {
        string buf = "\x1b[H";
        vector<string> side(BOARD_H + 2, "");
        side[0] = "  TETRIS";
        side[1] = paused ? "  *** PAUSED ***" : "  (veryos edition)";
        side[3] = "  score: " + to_string(score);
        side[4] = "  level: " + to_string(level);
        side[5] = "  lines: " + to_string(totalLines);
        side[7] = "  next:";
        for (int r = 0; r < 4; r++)
        {
            string line = "  ";
            for (int c = 0; c < 4; c++)
            {
                bool on = SHAPES[nextPiece.type][0][r * 4 + c] == 1;
                if (on) {line += PIECE_LETTERS[nextPiece.type]; line += PIECE_LETTERS[nextPiece.type];}
                else line += "  ";
            }
            side[8 + r] = line;
        }
        side[13] = "  controls:";
        side[14] = "  arrows - move/spin";
        side[15] = "  down - soft drop";
        side[16] = "  space - hard drop";
        side[17] = "  q - quit";
        side[18] = "  p - pause";
        buf += "+";
        for (int i = 0; i < BOARD_W * 2; i++) buf += "-";
        buf += "+";
        buf += side[0];
        buf += "\x1b[K\r\n";
        for (int y = 0; y < BOARD_H; y++)
        {
            buf += "|";
            for (int x = 0; x < BOARD_W; x++)
            {
                int localR = y - cur.y;
                int localC = x - cur.x;
                bool pieceHere = (localR >= 0 && localR < 4 && localC >= 0 && localC < 4)
                                  && cellFilled(cur, localR, localC);
                char ch = pieceHere ? PIECE_LETTERS[cur.type] : board[y][x];
                if (ch == ' ') buf += "  ";
                else {buf += ch; buf += ch;}
            }
            buf += "|";
            buf += side[y + 1];
            buf += "\x1b[K\r\n";
        }
        buf += "+";
        for (int i = 0; i < BOARD_W * 2; i++) buf += "-";
        buf += "+";
        buf += side[BOARD_H + 1];
        buf += "\x1b[K\r\n";
        write(STDOUT_FILENO, buf.c_str(), buf.size());
    };
    enableRawMode();
    write(STDOUT_FILENO, "\x1b[2J", 4);
    while (!gameOver && !quit) {
        draw();
        int key = readKeyGame();
        if (key == 'q' || key == 'Q' || key == 3)
        {
            quit = true;
        }
        else if (key == 'p' || key == 'P')
        {
            paused = !paused;
        }
        if (quit) break;
        if (paused) continue;
        tickCounter++;
        if (key == ARROW_LEFT)
        {
            if (fits(board, cur, cur.x - 1, cur.y, cur.rot)) cur.x--;
        }
        else if (key == ARROW_RIGHT)
        {
            if (fits(board, cur, cur.x + 1, cur.y, cur.rot)) cur.x++;
        }
        else if (key == ARROW_UP)
        {
            int newRot = (cur.rot + 1) % 4;
            if (fits(board, cur, cur.x, cur.y, newRot)) cur.rot = newRot;
        }
        else if (key == ARROW_DOWN)
        {
            if (fits(board, cur, cur.x, cur.y + 1, cur.rot))
            {
                cur.y++;
                tickCounter = 0;
            }
        }
        else if (key == ' ') {
            while (fits(board, cur, cur.x, cur.y + 1, cur.rot)) cur.y++;
            tickCounter = 999;
        }
        if (tickCounter >= ticksForLevel(level))
        {
            tickCounter = 0;
            if (fits(board, cur, cur.x, cur.y + 1, cur.rot))
            {
                cur.y++;
            }
            else
            {
                lockPiece(board, cur);
                vector<int> full = findFullRows(board);
                if (!full.empty())
                {
// I love kids! WAIT NO, NOT IN THAT WAY-
                    for (int f = 0; f < 2; f++)
                    {
                        for (int y : full) for (int x = 0; x < BOARD_W; x++) board[y][x] = '=';
                        draw();
                        usleep(110000);
                        for (int y : full) for (int x = 0; x < BOARD_W; x++) board[y][x] = '#';
                        draw();
                        usleep(90000);
                    }
                    removeRows(board, full);
                    totalLines += (int)full.size();
                    level = 1 + totalLines / 10;
                    int cleared = (int)full.size();
                    if (cleared == 1) score += 100L * level;
                    else if (cleared == 2) score += 300L * level;
                    else if (cleared == 3) score += 500L * level;
                    else if (cleared >= 4) score += 800L * level;
                }
                cur = nextPiece;
                nextPiece = spawnPiece();
                if (!fits(board, cur, cur.x, cur.y, cur.rot))
                {
                    gameOver = true;
                }
            }
        }
    }
    draw();
    disableRawMode();
    write(STDOUT_FILENO, "\x1b[?25h", 6);
    if (gameOver)
    {
        cout<<"\ntopped out. final score: "<<score<<" (made it to level "<<level<< ")\n";
    }
    else
    {
        cout<<"\nquit tetris. final score: "<<score<<"\n";
    }
}
