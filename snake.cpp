#include "snake.h"
#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <thread>
#include <chrono>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
using namespace std;
const int WIDTH=30;
const int HEIGHT=20;
struct Point
{
    int x;
    int y;
};
vector<Point> snake;
Point food;
char direction='d';
bool alive=true;
int score=0;
int kbhit()
{
    termios oldt,newt;
    int ch;
    int oldf;
    tcgetattr(STDIN_FILENO,&oldt);
    newt=oldt;
    newt.c_lflag &= ~(ICANON|ECHO);
    tcsetattr(STDIN_FILENO,TCSANOW,&newt);
    oldf=fcntl(STDIN_FILENO,F_GETFL,0);
    fcntl(STDIN_FILENO,F_SETFL,oldf|O_NONBLOCK);
    ch=getchar();
    tcsetattr(STDIN_FILENO,TCSANOW,&oldt);
    fcntl(STDIN_FILENO,F_SETFL,oldf);
    if(ch!=EOF)
    {
        ungetc(ch,stdin);
        return 1;
    }
    return 0;
}
char getch()
{
    char c;
    termios oldt,newt;
    tcgetattr(STDIN_FILENO,&oldt);
    newt=oldt;
    newt.c_lflag &= ~(ICANON|ECHO);
    tcsetattr(STDIN_FILENO,TCSANOW,&newt);
    read(STDIN_FILENO,&c,1);
    tcsetattr(STDIN_FILENO,TCSANOW,&oldt);
    return c;
}
void spawnFood()
{
    while(true)
    {
        food.x=rand()%WIDTH;
        food.y=rand()%HEIGHT;
        bool inside=false;
        for(auto &p:snake)
        {
            if(p.x==food.x && p.y==food.y)
            {
                inside=true;
                break;
            }
        }
        if(!inside)
            return;
    }
}
void draw()
{
    system("clear");
    cout<<"Score: "<<score<<"\n\n";
    for(int y=-1;y<=HEIGHT;y++)
    {
        for(int x=-1;x<=WIDTH;x++)
        {
            if(y==-1 || y==HEIGHT || x==-1 || x==WIDTH)
            {
                cout<<"#";
                continue;
            }
            if(food.x==x && food.y==y)
            {
                cout<<"@";
                continue;
            }
            bool printed=false;
            for(size_t i=0;i<snake.size();i++)
            {
                if(snake[i].x==x && snake[i].y==y)
                {
                    if(i==0)
                        cout<<"O";
                    else
                        cout<<"o";
                    printed=true;
                    break;
                }
            }
            if(!printed)
                cout<<" ";
        }
        cout<<"\n";
    }
    cout<<"\n";
    cout<<"Controls: WASD or Arrow Keys\n";
    cout<<"Q = Quit\n";
}
void input()
{
    if(!kbhit())
        return;
    char c=getch();
    if(c=='w' || c=='W')
    {
        if(direction!='s')
            direction='w';
    }
    else if(c=='a' || c=='A')
    {
        if(direction!='d')
            direction='a';
    }
    else if(c=='s' || c=='S')
    {
        if(direction!='w')
            direction='s';
    }
    else if(c=='d' || c=='D')
    {
        if(direction!='a')
            direction='d';
    }
    else if(c=='q' || c=='Q')
    {
        alive=false;
    }
    else if(c==27)
    {
        if(getch()=='[')
        {
            switch(getch())
            {
                case 'A':

                    if(direction!='s')
                        direction='w';
                    break;
                case 'B':
                    if(direction!='w')
                        direction='s';
                    break;
                case 'C':
                    if(direction!='a')
                        direction='d';
                    break;
                case 'D':
                    if(direction!='d')
                        direction='a';
                    break;
            }
        }
    }
}
void update()
{
    Point head = snake[0];
    switch(direction)
    {
        case 'w':
            head.y--;
            break;

        case 's':
            head.y++;
            break;

        case 'a':
            head.x--;
            break;

        case 'd':
            head.x++;
            break;
    }
    if(head.x < 0 || head.x >= WIDTH ||
       head.y < 0 || head.y >= HEIGHT)
    {
        alive = false;
        return;
    }

    for(size_t i = 1; i < snake.size(); i++)
    {
        if(head.x == snake[i].x &&
           head.y == snake[i].y)
        {
            alive = false;
            return;
        }
    }
    snake.insert(snake.begin(), head);
    if(head.x == food.x &&
       head.y == food.y)
    {
        score++;

        spawnFood();
    }
    else
    {
        snake.pop_back();
    }
}
void snakeGame()
{
    srand(time(NULL));
    snake.clear();
    score = 0;
    alive = true;
    direction = 'd';
    snake.push_back({WIDTH / 2, HEIGHT / 2});
    snake.push_back({WIDTH / 2 - 1, HEIGHT / 2});
    snake.push_back({WIDTH / 2 - 2, HEIGHT / 2});
    spawnFood();
    while(alive)
    {
        draw();
        input();
        update();
        std::this_thread::sleep_for(
            std::chrono::milliseconds(100)
        );
    }
    system("clear");
    std::cout << "=============================\n";
    std::cout << "        GAME OVER\n";
    std::cout << "         NOOOOOB\n";
    std::cout << "=============================\n\n";
    std::cout << "Final score: "
              << score
              << "\n\n";
    std::cout << "Press ENTER to continue...";
    std::cin.ignore();
    std::cin.get();
}
