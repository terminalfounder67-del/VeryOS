#include "matrix.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <sys/ioctl.h>
using namespace std;
// lil hacker
bool keyHit() 
{
    struct termios oldt, newt;
    int ch, oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(ch != EOF) return true;
    return false;
}
void startMatrix(string restoreColor) 
{
    struct winsize w;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &w);
    int width = w.ws_col; 
    cout << "\033[2J\033[H\033[?25l"; 
    vector<int> drops(width, 0);
    while (!keyHit()) 
    {
        for (int i = 0; i < width; i++) 
        {
            if (drops[i] == 0) 
            {
                if (rand() % 100 < 5) drops[i] = (rand() % 30) + 10;
                cout << " ";
            } 
            else 
            {
                if (rand() % 10 < 2) cout << "\033[97m";
                else cout << "\033[32m";
                
                cout << (char)(rand() % 94 + 33);
                drops[i]--;
            }
        }
        cout << "\n";
        usleep(40000); 
    }
    cout << "\033[?25h" << restoreColor; 
    cout << "\n[VeryOS] System restored. Welcome back to the real world, Captain!\n\n";
}
