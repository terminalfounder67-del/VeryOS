#include "AsciiInvaders.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <cstdio>
#include <ctime>
#include <thread>
#include <chrono>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
using namespace std;
const int WIDTH = 40;
const int HEIGHT = 20;
const int TICK_MS =103; // frame time, basically lower = faster game.  I <3 skibidi toilet
// enemy types
const int NORMAL = 0;
const int TANK   = 1;
const int FAST   = 2;
const int BOSS   = 3;
struct Player
{
    int x;
    int y;
};
struct Bullet
{
    int x;
    int y;
};
struct Enemy
{
    float x;
    float y;
    float speed;
    int hp;
    int type;
    int drift;      // -1 left, 0 straight, 1 right
    int driftTimer;
};
struct Explosion
{
    int x;
    int y;
    int life;
};
static Player player;
static vector<Enemy> enemies;
static vector<Bullet> bullets;
static vector<Explosion> explosions;
static int score = 0;
static int kills = 0;
static int bulletsFired = 0;
static int spawnTimer = 0;
static int shootCooldown = 0;
static int combo = 0;
static int comboTimer = 0;
static bool running = true;
static bool quitGame = false;
static termios oldTermios;
static void enableRawMode()
{
    tcgetattr(STDIN_FILENO, &oldTermios);
    termios raw = oldTermios;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
}
static void disableRawMode()
{
    tcsetattr(STDIN_FILENO, TCSANOW, &oldTermios);
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags & ~O_NONBLOCK);
}
// returns the key that was pressed, or -1 if nothing was pressed
static int readKey()
{
    int c = getchar();
    if (c == EOF)
    {
        clearerr(stdin);
        return -1;
    }
    return c;
}
static char enemyChar(int type)
{
    if (type == NORMAL) return 'X';
    if (type == TANK)   return '#';
    if (type == FAST)   return 'v';
    if (type == BOSS)   return '@';
    return '?';
}
static char explosionChar(int life)
{
    if (life >= 5) return '*';
    if (life >= 3) return 'x';
    return '.';
}
static int scoreForType(int type)
{
    if (type == NORMAL) return 10;
    if (type == TANK)   return 25;
    if (type == FAST)   return 15;
    if (type == BOSS)   return 100;
    return 10;
}
static int pickEnemyType()
{
    int roll = rand() % 100;
    if (kills >= 200)
    {
        if (roll < 10) return BOSS;
        if (roll < 30) return TANK;
        if (roll < 55) return FAST;
        return NORMAL;
    }
    if (kills >= 100)
    {
        if (roll < 6)  return BOSS;
        if (roll < 26) return TANK;
        if (roll < 50) return FAST;
        return NORMAL;
    }
    if (kills >= 50)
    {
        if (roll < 25) return TANK;
        if (roll < 50) return FAST;
        return NORMAL;
    }
    if (kills >= 20)
    {
        if (roll < 30) return TANK;
        return NORMAL;
    }
    return NORMAL;
}
static void spawnEnemy()
{
    Enemy e;
    e.type = pickEnemyType();
    if (e.type == BOSS)
    {
        int bossCount =0;
        for (auto &en : enemies)
            if (en.type == BOSS) bossCount++;
        if (bossCount >= 2)
            e.type = FAST;
    }
    e.x = rand() % WIDTH;
    e.y = 0;
    e.drift = 0;
    e.driftTimer = 10 + rand() % 20;
    // everything scales up with kills so the game never really caps out, I am a genius aren't I?
    float speedMul = 1.0f + kills * 0.004f;
    switch (e.type)
    {
        case NORMAL:
            e.hp = 1;
            e.speed = 0.20f * speedMul;
            break;
        case TANK:
            e.hp = 2;
            e.speed = 0.12f * speedMul;
            break;
        case FAST:
            e.hp = 1;
            e.speed = 0.40f * speedMul;
            break;
        case BOSS:
            e.hp = 5 + kills / 150; // bosses slowly get tankier too, hehe :>
            e.speed = 0.08f * speedMul;
            break;
    }
    enemies.push_back(e);
}
static void spawnExplosion(int x, int y)
{
    Explosion ex;
    ex.x = x;
    ex.y = y;
    ex.life = 6;
    explosions.push_back(ex);
}
static void movePlayer(int dir)
{
    player.x += dir;
    if (player.x < 0) player.x = 0;
    if (player.x > WIDTH - 1) player.x = WIDTH - 1;
}
static void shoot()
{
    if (shootCooldown > 0)
        return;
    Bullet b;
    b.x = player.x;
    b.y = player.y - 1;
    bullets.push_back(b);
    bulletsFired++;
    shootCooldown = 4;
}
static void handleInput()
{
    int c;
    while ((c = readKey()) != -1)
    {
        if (c == 'q' || c == 'Q')
        {
            running = false;
            quitGame = true;
        }
        else if (c == ' ')
        {
            shoot();
        }
        else if (c == 'a' || c == 'A')
        {
            movePlayer(-1);
        }
        else if (c == 'd' || c == 'D')
        {
            movePlayer(1);
        }
        else if (c == 27)
        {
            int c2 = readKey();
            int c3 = readKey();
            if (c2 == '[')
            {
                if (c3 == 'D')
                    movePlayer(-1);
                else if (c3== 'C')
                    movePlayer(1);
            }
        }
    }
}
static void updateBullets()
{
    for (auto &b : bullets)
        b.y--;
    for (size_t i = 0; i < bullets.size(); )
    {
        if (bullets[i].y < 0)
            bullets.erase(bullets.begin() + i);
        else
            i++;
    }
}
static void updateEnemies()
{
    for (auto &e : enemies)
    {
        e.y += e.speed;
        e.driftTimer--;
        if (e.driftTimer <= 0)
        {
            e.drift = (rand() % 3) - 1;
            e.driftTimer = 15 + rand() % 20;
        }
        e.x += e.drift * 0.15f;
        if (e.x < 0) e.x = 0;
        if (e.x > WIDTH - 1) e.x = WIDTH - 1;
    }
}
static void updateExplosions()
{
    for (auto &e : explosions)
        e.life--;

    for (size_t i = 0; i < explosions.size(); )
    {
        if (explosions[i].life <= 0)
            explosions.erase(explosions.begin() + i);
        else
            i++;
    }
}
static void trySpawnEnemy()
{
    spawnTimer--;
    if (spawnTimer <= 0)
    {
        spawnEnemy();
        spawnTimer = max(8, 40 - kills / 5); //spawns get faster with kills
    }
}
static void checkGameOver()
{
    for (auto &e : enemies)
    {
        if (e.y >= HEIGHT - 1)
        {
            running = false;
            return;
        }
    }
}
static void update()
{
    if (shootCooldown > 0)
        shootCooldown--;
    if (comboTimer > 0)
    {
        comboTimer--;
        if (comboTimer <= 0)
        {
            comboTimer = 0;
            combo = 0;
        }
    }
    if (combo < 0)
        combo = 0;
    updateBullets();
    updateEnemies();
    updateExplosions();
    trySpawnEnemy();
    checkGameOver();
}
static void checkCollisions()
{
    for (size_t bi = 0; bi < bullets.size(); )
    {
        bool bulletHit = false;
        for (size_t ei = 0; ei < enemies.size(); ++ei)
        {
            int ex = (int)(enemies[ei].x + 0.5f);
            int ey = (int)(enemies[ei].y + 0.5f);
            if (bullets[bi].x == ex && bullets[bi].y == ey)
            {
                bulletHit = true;
                enemies[ei].hp--;
                if (enemies[ei].hp <= 0)
                {
                    spawnExplosion(ex, ey);
                    kills++;
                    combo++;
                    comboTimer = 52;
                    int pts = scoreForType(enemies[ei].type);
                    if (combo > 1)
                        pts += combo * 5;
                    score += pts;
                    enemies.erase(enemies.begin() + ei);
                }
                break;
            }
        }
        if (bulletHit)
        {
            bullets.erase(bullets.begin() + bi);
            continue;
        }
        ++bi;
    }
}
static void render()
{
    ostringstream buf;
    buf << "\033[H";
    buf << "Score: " << score
    << "   Level: " << (kills / 20 + 1)
    << "   Kills: " << kills;
    if(combo < 0)
        combo = 0;
    buf << "   Combo: ";
    if(combo > 0)
        buf << "x" << combo;
    else
        buf << "-";
    buf << "\033[K\n\n";
    vector<string> grid(HEIGHT, string(WIDTH, ' '));
    for (auto &e : enemies)
    {
        int ex = (int)(e.x + 0.5f);
        int ey = (int)(e.y + 0.5f);
        if (ex >= 0 && ex < WIDTH && ey >= 0 && ey < HEIGHT)
            grid[ey][ex] = enemyChar(e.type);
    }
    for (auto &ex : explosions)
    {
        if (ex.x >= 0 && ex.x < WIDTH && ex.y >= 0 && ex.y < HEIGHT)
            grid[ex.y][ex.x] = explosionChar(ex.life);
    }
    for (auto &b : bullets)
    {
        if (b.x >= 0 && b.x < WIDTH && b.y >= 0 && b.y < HEIGHT)
            grid[b.y][b.x] = '|';
    }
    if (player.y >= 0 && player.y < HEIGHT)
        grid[player.y][player.x] = '^';
    buf << "+" << string(WIDTH, '-') << "+\n";
    for (int y = 0; y < HEIGHT; y++)
        buf << "|" << grid[y] << "|\n";
    buf << "+" << string(WIDTH, '-') << "+\n";
    buf << "\nArrows or A/D = move   SPACE = shoot   Q = quit\n";
    cout << buf.str() << flush;
}
static void resetGame()
{
    enemies.clear();
    bullets.clear();
    explosions.clear();
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    score = 0;
    kills = 0;
    bulletsFired = 0;
    combo = 0;
    comboTimer = 0;
    spawnTimer = 30;
    shootCooldown = 0;
    running = true;
    cout << "\033[2J\033[H";
}
static void playDeathAnimation()
{
    int cx = player.x;
    int cy = player.y;
    for (int frame = 0; frame < 6; frame++)
    {
        ostringstream buf;
        buf << "\033[H";
        buf << "Score: " << score << "   you got hit...\033[K\n\n";
        vector<string> grid(HEIGHT, string(WIDTH, ' '));
        char c = (frame < 2) ? '*' : (frame < 4 ? 'x' : '.');
        int radius = frame / 2;
        for (int dy = -radius; dy <= radius; dy++)
        {
            for (int dx = -radius; dx <= radius; dx++)
            {
                int gx = cx + dx;
                int gy = cy + dy;
                if (gx >= 0 && gx < WIDTH && gy >= 0 && gy < HEIGHT)
                    grid[gy][gx] = c;
            }
        }
        buf << "+" << string(WIDTH, '-') << "+\n";
        for (int y = 0; y < HEIGHT; y++)
            buf << "|" << grid[y] << "|\n";
        buf << "+" << string(WIDTH, '-') << "+\n";
        cout << buf.str() << flush;
        this_thread::sleep_for(chrono::milliseconds(120));
    }
}
static void showGameOverScreen()
{
    cout << "\033[2J\033[H";
    cout << "\n\n";
    cout << "        GAME OVER\n";
    cout << "        Score: " << score << "\n\n";
    cout << "        Press R to restart\n";
    cout << "        Press Q to quit\n";
    cout << flush;
    while (true)
    {
        int c = readKey();
        if (c == 'r' || c == 'R')
            return;
        if (c == 'q' || c == 'Q')
        {
            quitGame = true;
            return;
        }
        this_thread::sleep_for(chrono::milliseconds(50));
    }
}
void AsciiInvadersGame()
{
    srand(time(NULL));
    enableRawMode();
    cout << "\033[?25l";
    quitGame = false;
    while (!quitGame)
    {
        resetGame();
        while (running)
        {
            handleInput();
            update();
            checkCollisions();
            render();
            this_thread::sleep_for(chrono::milliseconds(TICK_MS));
        }
        if (!quitGame)
        {
            playDeathAnimation();
            showGameOverScreen();
        }
    }
    cout << "\033[?25h";
    disableRawMode();
    cout << "\n";
}
