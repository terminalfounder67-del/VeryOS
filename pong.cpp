#include "pong.h"
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstdio>
#include <ctime>
#include <thread>
#include <chrono>
#include <termios.h>
#include <unistd.h>
#include <fcntl.h>
using namespace std;
//change these instead of looking to another stuff, these are cangeable. Dont forget in the future
static constexpr int FIELD_WIDTH = 70;
static constexpr int FIELD_HEIGHT = 20;
static constexpr int PADDLE_HEIGHT = 5;
static constexpr float PADDLE_MARGIN = 2.0f;
static constexpr float PADDLE_SPEED = 34.0f;
static constexpr float BALL_START_SPEED = 24.0f;
static constexpr float BALL_SPEED_GROWTH = 1.014f; // ball gets a LITTLE faster every hit, ik you will be changing this multiple times, boi. Me from the past knows what me from the future will do. Wait how could I know the future? ...
static constexpr float BALL_MAX_SPEED = 48.0f;
static constexpr float MAX_BOUNCE_ANGLE = 1.09956f; // ~63 degrees, so it never leaves a paddle dead straight up/down, a great idea isnt it? so, dont change this S;NGJLASDBGFKLJASDHFSJSLAHFDLJHAJDKLZ dont do drugs, kids
static constexpr int WINNING_SCORE = 10;
static constexpr double FRAME_TIME = 1.0 / 60.0;
static constexpr float MAX_DT = 0.05f;
static constexpr float INPUT_WINDOW_MIN = 0.06f;
static constexpr float INPUT_WINDOW_MAX = 0.35f;
static constexpr float INPUT_WINDOW_MULT = 2.0f;
static constexpr float INPUT_REPEAT_CUTOFF = 0.15f;
static constexpr float INPUT_EASE_TIME = 0.05f;
static constexpr float SHAKE_DURATION = 0.18f;
static constexpr float GOAL_PAUSE_TIME = 1.3f;
static constexpr float FLASH_TIME = 0.22f;
static constexpr float FLASH_INTERVAL = 0.055f;
static constexpr float COUNTDOWN_STEP_TIME = 0.8f;
static constexpr float PARTICLE_LIFETIME = 0.3f;
static constexpr float PARTICLE_SPEED_THRESHOLD = 32.0f;
static constexpr int GLYPH_SIZE = 5;
static constexpr int COUNTDOWN_SCALE = 3;
static constexpr int GOAL_SCALE = 2;
static constexpr int TITLE_SCALE = 2;
static constexpr float LEFT_PADDLE_X = PADDLE_MARGIN;
static constexpr float RIGHT_PADDLE_X = FIELD_WIDTH - 1 - PADDLE_MARGIN;
static constexpr int BOARD_LEFT = 3;
static constexpr int BOARD_TOP = 10;
static constexpr int HEADER_LABEL_ROW = BOARD_TOP - 7;
static constexpr int HEADER_SCORE_ROW = BOARD_TOP - 6;
static constexpr int BORDER_BOTTOM_ROW = BOARD_TOP + FIELD_HEIGHT + 1;
static constexpr int HINT_ROW = BORDER_BOTTOM_ROW + 2;
static constexpr int MENU_TITLE_ROW = 3;
static constexpr int MENU_OPTIONS_ROW = 16;
static constexpr int MENU_HINT_ROW = 26;
static constexpr int END_BANNER_ROW = 6;
static constexpr int END_SCORE_ROW = 14;
static constexpr int END_HINT_ROW = 17;
enum class Difficulty { EASY, NORMAL, HARD, IMPOSSIBLE };
static constexpr const char* DIFFICULTY_NAMES[4] = { "EASY", "NORMAL", "HARD", "IMPOSSIBLE" };
enum class Screen { MENU, COUNTDOWN, PLAYING, PAUSED, GOAL, WIN, GAME_OVER };
struct Paddle
{
    float y = 0.0f;
    int score = 0;
};
struct Ball
{
    float x = 0.0f;
    float y = 0.0f;
    float vx = 0.0f;
    float vy = 0.0f;
    float speed = 0.0f;
};
struct Particle
{
    float x = 0.0f;
    float y = 0.0f;
    float life = 0.0f;
};
struct InputHold
{
    float up = 0.0f;
    float down = 0.0f;
    float upWindow = 0.12f;
    float downWindow = 0.12f;
    float sinceUpPress = 999.0f;
    float sinceDownPress = 999.0f;
};
struct Game
{
    Screen screen = Screen::MENU;
    Difficulty difficulty = Difficulty::NORMAL;
    int menuIndex = 1;
    int lastMenuIndex = -1;
    Paddle player;
    Paddle ai;
    Ball ball;
    vector<Particle> particles;
    InputHold hold;
    float stateTime = 0.0f;
    int countdownStep = 3;
    float shakeTime = 0.0f;
    int lastScorer = 0;
    float aiWobble = 0.0f;
    float aiWobbleTarget = 0.0f;
    float aiWobbleTimer = 0.0f;
    float aiReactionTimer = 0.0f;
    float aiTargetY = 0.0f;
    float aiLastBallDirX = 0.0f;
    vector<string> prevFrame;
    bool forceRedraw = true;
    int lastDrawnLeftScore = -1;
    int lastDrawnRightScore = -1;
    bool quit = false;
};
struct Glyph
{
    char ch;
    const char* rows[GLYPH_SIZE];
};
// tiny 5x5 pixel font, as tiny as my di-
static constexpr Glyph FONT[] =
{
    {'0', {".###.", "#...#", "#...#", "#...#", ".###."}},
    {'1', {"..#..", ".##..", "..#..", "..#..", ".###."}},
    {'2', {".###.", "#...#", "..##.", ".#...", "#####"}},
    {'3', {".###.", "#...#", "..##.", "#...#", ".###."}},
    {'4', {"#..#.", "#..#.", "#####", "...#.", "...#."}},
    {'5', {"#####", "#....", "####.", "....#", "####."}},
    {'6', {".###.", "#....", "####.", "#...#", ".###."}},
    {'7', {"#####", "...#.", "..#..", ".#...", ".#..."}},
    {'8', {".###.", "#...#", ".###.", "#...#", ".###."}},
    {'9', {".###.", "#...#", ".####", "....#", ".###."}},
    {'A', {".###.", "#...#", "#####", "#...#", "#...#"}},
    {'D', {"####.", "#...#", "#...#", "#...#", "####."}},
    {'E', {"#####", "#....", "###..", "#....", "#####"}},
    {'G', {".####", "#....", "#.###", "#...#", ".###."}},
    {'I', {"#####", "..#..", "..#..", "..#..", "#####"}},
    {'L', {"#....", "#....", "#....", "#....", "#####"}},
    {'M', {"#...#", "##.##", "#.#.#", "#...#", "#...#"}},
    {'N', {"#...#", "##..#", "#.#.#", "#..##", "#...#"}},
    {'O', {".###.", "#...#", "#...#", "#...#", ".###."}},
    {'P', {"####.", "#...#", "####.", "#....", "#...."}},
    {'R', {"####.", "#...#", "####.", "#.#..", "#..#."}},
    {'S', {".####", "#....", ".###.", "....#", "####."}},
    {'U', {"#...#", "#...#", "#...#", "#...#", ".###."}},
    {'V', {"#...#", "#...#", "#...#", ".#.#.", "..#.."}},
    {'W', {"#...#", "#...#", "#.#.#", "#.#.#", ".#.#."}},
    {'Y', {"#...#", ".#.#.", "..#..", "..#..", "..#.."}},
    {'!', {"..#..", "..#..", "..#..", ".....", "..#.."}},
    {' ', {".....", ".....", ".....", ".....", "....."}}
};
static const char* const* findGlyph(char c)
{
    for (const Glyph& glyph : FONT)
        if (glyph.ch == c)
            return glyph.rows;
    return FONT[sizeof(FONT) / sizeof(Glyph) - 1].rows;
}
static int centeredX(const string& text, int scale)
{
    int width = (int)text.size() * (GLYPH_SIZE + 1) * scale - scale;
    return (FIELD_WIDTH - width) / 2;
}
static int centeredY(int scale)
{
    return FIELD_HEIGHT / 2 - (GLYPH_SIZE * scale) / 2;
}
static int plainCenteredX(const string& text)
{
    return max(0, (FIELD_WIDTH - (int)text.size()) / 2);
}
static void drawGlyphIntoGrid(vector<string>& grid, char c, int originX, int originY, int scale)
{
    const char* const* rows = findGlyph(c);
    for (int gy = 0; gy < GLYPH_SIZE; gy++)
        for (int gx = 0; gx < GLYPH_SIZE; gx++)
        {
            if (rows[gy][gx] != '#') continue;
            for (int sy = 0; sy < scale; sy++)
                for (int sx = 0; sx < scale; sx++)
                {
                    int px = originX + gx * scale + sx;
                    int py = originY + gy * scale + sy;
                    if (px >= 0 && px < FIELD_WIDTH && py >= 0 && py < FIELD_HEIGHT)
                        grid[py][px] = '#';
                }
        }
}
static void drawTextIntoGrid(vector<string>& grid, const string& text, int originX, int originY, int scale)
{
    int cursorX = originX;
    for (char c : text)
    {
        drawGlyphIntoGrid(grid, c, cursorX, originY, scale);
        cursorX += (GLYPH_SIZE + 1) * scale;
    }
}
static void drawGlyphToTerminal(ostringstream& out, char c, int originX, int originY, int scale)
{
    const char* const* rows = findGlyph(c);
    for (int gy = 0; gy < GLYPH_SIZE; gy++)
    {
        string line;
        for (int gx = 0; gx < GLYPH_SIZE; gx++)
        {
            bool on = rows[gy][gx] == '#';
            for (int sx = 0; sx < scale; sx++)
                line += on ? '#' : ' ';
        }
        for (int sy = 0; sy < scale; sy++)
            out << "\033[" << (originY + gy * scale + sy) << ";" << originX << "H" << line;
    }
}
static void drawTextToTerminal(ostringstream& out, const string& text, int originX, int originY, int scale)
{
    int cursorX = originX;
    for (char c : text)
    {
        drawGlyphToTerminal(out, c, cursorX, originY, scale);
        cursorX += (GLYPH_SIZE + 1) * scale;
    }
}
static int clampCol(int x)
{
    if (x < 0) return 0;
    if (x >= FIELD_WIDTH) return FIELD_WIDTH - 1;
    return x;
}
static void clampPaddle(Paddle& p)
{
    if (p.y < 0.0f) p.y = 0.0f;
    if (p.y > FIELD_HEIGHT - PADDLE_HEIGHT) p.y = (float)(FIELD_HEIGHT - PADDLE_HEIGHT);
}
static float reflectIntoRange(float value, float rangeMax)
{
    float span = rangeMax * 2.0f;
    float m = fmod(value, span);
    if (m < 0.0f) m += span;
    if (m > rangeMax) m = span - m;
    return m;
}
static float predictBallY(const Ball& ball, float targetX)
{
    if (ball.vx == 0.0f) return ball.y;
    float t = (targetX - ball.x) / ball.vx;
    if (t < 0.0f) t = 0.0f;
    float rawY = ball.y + ball.vy * t;
    return reflectIntoRange(rawY, (float)(FIELD_HEIGHT - 1));
}
static void enableRawMode(termios& oldSettings)
{
    tcgetattr(STDIN_FILENO, &oldSettings);
    termios raw = oldSettings;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &raw);
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags | O_NONBLOCK);
}
static void disableRawMode(termios& oldSettings)
{
    tcsetattr(STDIN_FILENO, TCSANOW, &oldSettings);
    int flags = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, flags & ~O_NONBLOCK);
}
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
static vector<string> makeBlankGrid()
{
    return vector<string>(FIELD_HEIGHT, string(FIELD_WIDTH, ' '));
}
static void drawBoard(vector<string>& grid)
{
    int midX = FIELD_WIDTH / 2;
    for (int y = 0; y < FIELD_HEIGHT; y++)
        if (y % 2 == 0)
            grid[y][midX] = ':';
}
static void drawPaddles(vector<string>& grid, const Game& g, int shakeOffset)
{
    int leftX = clampCol((int)LEFT_PADDLE_X + shakeOffset);
    int rightX = clampCol((int)RIGHT_PADDLE_X + shakeOffset);
    int leftTop = (int)round(g.player.y);
    int rightTop = (int)round(g.ai.y);
    for (int i = 0; i < PADDLE_HEIGHT; i++)
    {
        if (leftTop + i >= 0 && leftTop + i < FIELD_HEIGHT)
            grid[leftTop + i][leftX] = '#';
        if (rightTop + i >= 0 && rightTop + i < FIELD_HEIGHT)
            grid[rightTop + i][rightX] = '#';
    }
}
static char ballChar(float speed)
{
    if (speed < 30.0f) return '.';
    if (speed < 42.0f) return 'o';
    if (speed < 54.0f) return 'O';
    return '@';
}
static constexpr const char* BALL_SHAPE[3] = { ".#.", "###", ".#." };
static void drawBall(vector<string>& grid, const Game& g, int shakeOffset)
{
    int bx = (int)round(g.ball.x) + shakeOffset;
    int by = (int)round(g.ball.y);
    char c = ballChar(g.ball.speed);
    for (int dy = -1; dy <= 1; dy++)
        for (int dx = -1; dx <= 1; dx++)
        {
            if (BALL_SHAPE[dy + 1][dx + 1] != '#') continue;
            int px = bx + dx;
            int py = by + dy;
            if (px >= 0 && px < FIELD_WIDTH && py >= 0 && py < FIELD_HEIGHT)
                grid[py][px] = c;
        }
}
static void drawParticles(vector<string>& grid, const Game& g)
{
    for (const Particle& p : g.particles)
    {
        int px = (int)round(p.x);
        int py = (int)round(p.y);
        if (px < 0 || px >= FIELD_WIDTH || py < 0 || py >= FIELD_HEIGHT) continue;
        if (grid[py][px] != ' ' && grid[py][px] != ':') continue;
        float t = p.life / PARTICLE_LIFETIME;
        grid[py][px] = (t > 0.66f) ? '*' : (t > 0.33f) ? ':' : '.';
    }
}
static void serveBall(Game& g, float direction)
{
    g.ball.x = FIELD_WIDTH / 2.0f;
    g.ball.y = FIELD_HEIGHT / 2.0f;
    g.ball.speed = BALL_START_SPEED;
    float serveAngle = (((rand() % 100) / 100.0f) - 0.5f) * (MAX_BOUNCE_ANGLE * 0.5f);
    g.ball.vx = cos(serveAngle) * g.ball.speed * direction;
    g.ball.vy = sin(serveAngle) * g.ball.speed;
    g.particles.clear();
}
static void startCountdown(Game& g)
{
    g.screen = Screen::COUNTDOWN;
    g.stateTime = 0.0f;
    g.countdownStep = 3;
    g.player.y = (FIELD_HEIGHT - PADDLE_HEIGHT) / 2.0f;
    g.ai.y = (FIELD_HEIGHT - PADDLE_HEIGHT) / 2.0f;
    g.aiLastBallDirX = 0.0f;
    serveBall(g, (rand() % 2 == 0) ? 1.0f : -1.0f);
    g.forceRedraw = true;
}
static void spawnTrailParticle(Game& g)
{
    Particle p;
    p.x = g.ball.x;
    p.y = g.ball.y;
    p.life = PARTICLE_LIFETIME;
    g.particles.push_back(p);
}
static void bounceOffPaddle(Game& g, const Paddle& paddle, float paddleX, float dirSign)
{
    float paddleCenter = paddle.y + PADDLE_HEIGHT / 2.0f;
    float hitOffset = (g.ball.y - paddleCenter) / (PADDLE_HEIGHT / 2.0f);
    if (hitOffset < -1.0f) hitOffset = -1.0f;
    if (hitOffset > 1.0f) hitOffset = 1.0f;
    float angle = hitOffset * MAX_BOUNCE_ANGLE;
    g.ball.speed = min(g.ball.speed * BALL_SPEED_GROWTH, BALL_MAX_SPEED);
    g.ball.vx = cos(angle) * g.ball.speed * dirSign;
    g.ball.vy = sin(angle) * g.ball.speed;
    g.ball.x = paddleX;
}
static void startGoalState(Game& g)
{
    g.screen = Screen::GOAL;
    g.stateTime = 0.0f;
    g.shakeTime = SHAKE_DURATION;
    g.forceRedraw = true;
}
static void updateBall(Game& g, float dt)
{
    float prevX = g.ball.x;
    g.ball.x += g.ball.vx * dt;
    g.ball.y += g.ball.vy * dt;
    if (g.ball.y <= 0.0f)
    {
        g.ball.y = 0.0f;
        g.ball.vy = -g.ball.vy;
    }
    else if (g.ball.y >= FIELD_HEIGHT - 1)
    {
        g.ball.y = (float)(FIELD_HEIGHT - 1);
        g.ball.vy = -g.ball.vy;
    }
    if (g.ball.speed > PARTICLE_SPEED_THRESHOLD)
        spawnTrailParticle(g);
    bool crossedLeft = g.ball.vx < 0.0f && prevX > LEFT_PADDLE_X + 1.0f && g.ball.x <= LEFT_PADDLE_X + 1.0f;
    bool crossedRight = g.ball.vx > 0.0f && prevX < RIGHT_PADDLE_X - 1.0f && g.ball.x >= RIGHT_PADDLE_X - 1.0f;
    if (crossedLeft && g.ball.y >= g.player.y - 0.5f && g.ball.y <= g.player.y + PADDLE_HEIGHT - 0.5f)
        bounceOffPaddle(g, g.player, LEFT_PADDLE_X + 1.0f, 1.0f);
    else if (crossedRight && g.ball.y >= g.ai.y - 0.5f && g.ball.y <= g.ai.y + PADDLE_HEIGHT - 0.5f)
        bounceOffPaddle(g, g.ai, RIGHT_PADDLE_X - 1.0f, -1.0f);
    else if (g.ball.x < 0.0f)
    {
        g.ai.score++;
        g.lastScorer = 1;
        startGoalState(g);
    }
    else if (g.ball.x > FIELD_WIDTH - 1)
    {
        g.player.score++;
        g.lastScorer = 0;
        startGoalState(g);
    }
}
static void updateAI(Game& g, float dt)
{
    bool incoming = g.ball.vx > 0.0f;
    bool justTurned = incoming && g.aiLastBallDirX <= 0.0f;
    if (justTurned) g.aiReactionTimer = 0.0f;
    float speedMult, reactionDelay, wobbleRange, wobbleChangeTime;
    bool predicts;
    if (g.difficulty == Difficulty::EASY)
    {
        speedMult = 0.38f; reactionDelay = 0.32f; wobbleRange = PADDLE_HEIGHT * 1.6f; wobbleChangeTime = 0.3f; predicts = false;
    }
    else if (g.difficulty == Difficulty::NORMAL)
    {
        speedMult = 0.52f; reactionDelay = 0.18f; wobbleRange = PADDLE_HEIGHT * 1.0f; wobbleChangeTime = 0.45f; predicts = false;
    }
    else if (g.difficulty == Difficulty::HARD)
    {
        speedMult = 0.85f; reactionDelay = 0.06f; wobbleRange = PADDLE_HEIGHT * 0.3f; wobbleChangeTime = 0.6f; predicts = true;
    }
    else
    {
        speedMult = 500.0f; reactionDelay = 0.0f; wobbleRange = 0.0f; wobbleChangeTime = 0.5f; predicts = true;
    }

    if (incoming) g.aiReactionTimer += dt;
    g.aiWobbleTimer -= dt;
    if (g.aiWobbleTimer <= 0.0f)
    {
        g.aiWobbleTarget = (((rand() % 200) / 100.0f) - 1.0f) * wobbleRange;
        g.aiWobbleTimer = wobbleChangeTime;
    }
    g.aiWobble += (g.aiWobbleTarget - g.aiWobble) * min(1.0f, dt * 6.0f);

    if (predicts && justTurned)
        g.aiTargetY = predictBallY(g.ball, RIGHT_PADDLE_X - 1.0f); // NOTE: I am gae
    float baseTarget = (predicts && incoming) ? g.aiTargetY : g.ball.y;
    float targetY = baseTarget + g.aiWobble;

    bool reacted = !incoming || g.aiReactionTimer >= reactionDelay;
    float paddleCenter = g.ai.y + PADDLE_HEIGHT / 2.0f;
    float diff = targetY - paddleCenter;
    float maxStep = reacted ? PADDLE_SPEED * speedMult * dt : 0.0f;
    if (diff > maxStep) g.ai.y += maxStep;
    else if (diff < -maxStep) g.ai.y -= maxStep;
    else g.ai.y += diff;
    clampPaddle(g.ai);
    g.aiLastBallDirX = g.ball.vx;
}
static void updatePlayerPaddle(Game& g, float dt)
{
    float upMult = clamp(g.hold.up / INPUT_EASE_TIME, 0.0f, 1.0f);
    float downMult = clamp(g.hold.down / INPUT_EASE_TIME, 0.0f, 1.0f);
    if (g.hold.up > 0.0f) g.player.y -= PADDLE_SPEED * upMult * dt;
    if (g.hold.down > 0.0f) g.player.y += PADDLE_SPEED * downMult * dt;
    clampPaddle(g.player);
}
static void updateParticles(Game& g, float dt)
{
    for (Particle& p : g.particles)
        p.life -= dt;
    for (size_t i = 0; i < g.particles.size(); )
    {
        if (g.particles[i].life <= 0.0f)
            g.particles.erase(g.particles.begin() + i);
        else
            i++;
    }
}
static void updateCountdown(Game& g, float dt)
{
    g.stateTime += dt;
    if (g.stateTime >= COUNTDOWN_STEP_TIME)
    {
        g.stateTime = 0.0f;
        g.countdownStep--;
        g.forceRedraw = true;
        if (g.countdownStep < 0)
            g.screen = Screen::PLAYING;
    }
}
static void updateGoalState(Game& g, float dt)
{
    g.stateTime += dt;
    if (g.stateTime < GOAL_PAUSE_TIME) return;
    if (g.player.score >= WINNING_SCORE)
    {
        g.screen = Screen::WIN;
        g.forceRedraw = true;
        return;
    }
    if (g.ai.score >= WINNING_SCORE)
    {
        g.screen = Screen::GAME_OVER;
        g.forceRedraw = true;
        return;
    }
    serveBall(g, g.lastScorer == 0 ? 1.0f : -1.0f);
    g.screen = Screen::PLAYING;
    g.forceRedraw = true;
}
static void resetMatch(Game& g, Difficulty diff)
{
    g.difficulty = diff;
    g.player.score = 0;
    g.ai.score = 0;
    g.particles.clear();
    g.aiWobble = 0.0f;
    g.aiWobbleTarget = 0.0f;
    g.aiWobbleTimer = 0.0f;
    g.aiReactionTimer = 0.0f;
    g.aiTargetY = FIELD_HEIGHT / 2.0f;
    g.prevFrame.clear();
    g.lastDrawnLeftScore = -1;
    g.lastDrawnRightScore = -1;
    startCountdown(g);
}
static void handleMenuKey(Game& g, int c)
{
    if (c == 'w' || c == 'W') g.menuIndex = (g.menuIndex + 3) % 4;
    else if (c == 's' || c == 'S') g.menuIndex = (g.menuIndex + 1) % 4;
    else if (c == ' ' || c == '\n' || c == '\r') resetMatch(g, (Difficulty)g.menuIndex);
    else if (c == 'q' || c == 'Q') g.quit = true;
}
static void handlePlayingKey(Game& g, int c)
{
    if (c == 'w' || c == 'W')
    {
        if (g.hold.sinceUpPress < INPUT_REPEAT_CUTOFF)
            g.hold.upWindow = clamp(g.hold.sinceUpPress * INPUT_WINDOW_MULT, INPUT_WINDOW_MIN, INPUT_WINDOW_MAX);
        else
            g.hold.upWindow = INPUT_WINDOW_MIN * 2.0f;
        g.hold.up = g.hold.upWindow;
        g.hold.sinceUpPress = 0.0f;
    }
    else if (c == 's' || c == 'S')
    {
        if (g.hold.sinceDownPress < INPUT_REPEAT_CUTOFF)
            g.hold.downWindow = clamp(g.hold.sinceDownPress * INPUT_WINDOW_MULT, INPUT_WINDOW_MIN, INPUT_WINDOW_MAX);
        else
            g.hold.downWindow = INPUT_WINDOW_MIN * 2.0f;
        g.hold.down = g.hold.downWindow;
        g.hold.sinceDownPress = 0.0f;
    }
    else if (c == 'p' || c == 'P')
    {
        g.screen = Screen::PAUSED;
        g.forceRedraw = true;
    }
    else if (c == 'r' || c == 'R') resetMatch(g, g.difficulty);
    else if (c == 'q' || c == 'Q') g.quit = true;
}
static void handlePausedKey(Game& g, int c)
{
    if (c == 'p' || c == 'P')
    {
        g.screen = Screen::PLAYING;
        g.forceRedraw = true;
    }
    else if (c == 'r' || c == 'R') resetMatch(g, g.difficulty);
    else if (c == 'q' || c == 'Q') g.quit = true;
}
static void handleEndKey(Game& g, int c)
{
    if (c == 'r' || c == 'R')
    {
        g.screen = Screen::MENU;
        g.forceRedraw = true;
    }
    else if (c == 'q' || c == 'Q') g.quit = true;
}
static void dispatchKey(Game& g, int c)
{
    if (g.screen == Screen::MENU) handleMenuKey(g, c);
    else if (g.screen == Screen::PLAYING) handlePlayingKey(g, c);
    else if (g.screen == Screen::PAUSED) handlePausedKey(g, c);
    else if (g.screen == Screen::WIN || g.screen == Screen::GAME_OVER) handleEndKey(g, c);
    else if (c == 'q' || c == 'Q') g.quit = true;
}
static void handleInput(Game& g)
{
    int c;
    while ((c = readKey()) != -1)
    {
        if (c == 27)
        {
            int c2 = readKey();
            int c3 = readKey();
            if (c2 == '[' && c3 == 'A') dispatchKey(g, 'w');
            else if (c2 == '[' && c3 == 'B') dispatchKey(g, 's');
            continue;
        }
        dispatchKey(g, c);
    }
}
static void drawOuterFrame()
{
    ostringstream out;
    out << "\033[" << BOARD_TOP << ";" << BOARD_LEFT << "H";
    out << "+" << string(FIELD_WIDTH, '-') << "+";
    for (int y = 0; y < FIELD_HEIGHT; y++)
    {
        out << "\033[" << (BOARD_TOP + 1 + y) << ";" << BOARD_LEFT << "H|";
        out << "\033[" << (BOARD_TOP + 1 + y) << ";" << (BOARD_LEFT + FIELD_WIDTH + 1) << "H|";
    }
    out << "\033[" << BORDER_BOTTOM_ROW << ";" << BOARD_LEFT << "H";
    out << "+" << string(FIELD_WIDTH, '-') << "+";
    string hint = "W/S move   P pause   R restart   Q quit";
    out << "\033[" << HINT_ROW << ";" << (BOARD_LEFT + plainCenteredX(hint)) << "H" << hint;
    cout << out.str() << flush;
}
static void drawScoreboard(const Game& g)
{
    ostringstream out;
    out << "\033[" << HEADER_LABEL_ROW << ";" << BOARD_LEFT << "H\033[K" << "YOU";
    out << "\033[" << HEADER_LABEL_ROW << ";" << (BOARD_LEFT + FIELD_WIDTH - 2) << "H" << "AI";
    string diffLabel = string("- ") + DIFFICULTY_NAMES[(int)g.difficulty] + " -";
    out << "\033[" << HEADER_LABEL_ROW << ";" << (BOARD_LEFT + plainCenteredX(diffLabel)) << "H" << diffLabel;
    drawTextToTerminal(out, to_string(g.player.score), BOARD_LEFT + FIELD_WIDTH / 2 - 12, HEADER_SCORE_ROW, 1);
    drawTextToTerminal(out, to_string(g.ai.score), BOARD_LEFT + FIELD_WIDTH / 2 + 7, HEADER_SCORE_ROW, 1);
    cout << out.str() << flush;
}
static void drawCountdownOverlay(vector<string>& grid, const Game& g)
{
    string text = g.countdownStep >= 1 ? to_string(g.countdownStep) : string("GO!");
    drawTextIntoGrid(grid, text, centeredX(text, COUNTDOWN_SCALE), centeredY(COUNTDOWN_SCALE), COUNTDOWN_SCALE);
}
static void presentFrame(Game& g, const vector<string>& grid, bool forceFull, bool inverse)
{
    ostringstream out;
    if (inverse) out << "\033[7m";
    bool firstPass = g.prevFrame.empty();
    for (int y = 0; y < FIELD_HEIGHT; y++)
    {
        if (!firstPass && !forceFull && grid[y] == g.prevFrame[y]) continue;
        out << "\033[" << (BOARD_TOP + 1 + y) << ";" << (BOARD_LEFT + 1) << "H";
        for (int x = 0; x < FIELD_WIDTH; x++)
            out << grid[y][x];
    }
    if (inverse) out << "\033[27m";
    cout << out.str() << flush;
    g.prevFrame = grid;
}
static void renderPlayfieldScreen(Game& g)
{
    bool freshState = g.forceRedraw;
    if (freshState)
    {
        cout << "\033[2J";
        drawOuterFrame();
        g.prevFrame.clear();
    }
    if (freshState || g.player.score != g.lastDrawnLeftScore || g.ai.score != g.lastDrawnRightScore)
    {
        drawScoreboard(g);
        g.lastDrawnLeftScore = g.player.score;
        g.lastDrawnRightScore = g.ai.score;
    }
    vector<string> grid = makeBlankGrid();
    drawBoard(grid);
    int shakeOffset = (g.shakeTime > 0.0f) ? (rand() % 3) - 1 : 0;
    drawPaddles(grid, g, shakeOffset);
    drawBall(grid, g, shakeOffset);
    drawParticles(grid, g);
    if (g.screen == Screen::COUNTDOWN) drawCountdownOverlay(grid, g);
    else if (g.screen == Screen::PAUSED) drawTextIntoGrid(grid, "PAUSED", centeredX("PAUSED", 1), centeredY(1), 1);
    else if (g.screen == Screen::GOAL) drawTextIntoGrid(grid, "GOAL!", centeredX("GOAL!", GOAL_SCALE), centeredY(GOAL_SCALE), GOAL_SCALE);
    bool flashing = g.screen == Screen::GOAL && g.stateTime < FLASH_TIME;
    bool flashOn = flashing && (((int)(g.stateTime / FLASH_INTERVAL)) % 2 == 0);
    presentFrame(g, grid, freshState || flashing, flashOn);
    g.forceRedraw = false;
}
static void renderMenu(Game& g)
{
    ostringstream out;
    if (g.forceRedraw)
    {
        out << "\033[2J";
        drawTextToTerminal(out, "PONG", BOARD_LEFT + centeredX("PONG", TITLE_SCALE), MENU_TITLE_ROW, TITLE_SCALE);
        g.lastMenuIndex = -1;
    }
    if (g.forceRedraw || g.menuIndex != g.lastMenuIndex)
    {
        for (int i = 0; i < 4; i++)
        {
            out << "\033[" << (MENU_OPTIONS_ROW + i * 2) << ";" << (BOARD_LEFT + 20) << "H\033[K";
            out << (i == g.menuIndex ? "> " : "  ") << DIFFICULTY_NAMES[i];
        }
        g.lastMenuIndex = g.menuIndex;
    }
    if (g.forceRedraw)
    {
        string hint = "W/S select   SPACE start   Q quit";
        out << "\033[" << MENU_HINT_ROW << ";" << (BOARD_LEFT + plainCenteredX(hint)) << "H" << hint;
    }
    cout << out.str() << flush;
    g.forceRedraw = false;
}
static void renderEndScreen(Game& g)
{
    if (!g.forceRedraw) return;
    cout << "\033[2J";
    ostringstream out;
    string banner = g.screen == Screen::WIN ? "YOU WIN!" : "GAME OVER";
    drawTextToTerminal(out, banner, BOARD_LEFT + centeredX(banner, 1), END_BANNER_ROW, 1);
    string scoreLine = "Final score:  YOU " + to_string(g.player.score) + "  -  " + to_string(g.ai.score) + "  AI";
    out << "\033[" << END_SCORE_ROW << ";" << (BOARD_LEFT + plainCenteredX(scoreLine)) << "H" << scoreLine;
    string hint = "R = back to menu     Q = quit";
    out << "\033[" << END_HINT_ROW << ";" << (BOARD_LEFT + plainCenteredX(hint)) << "H" << hint;
    cout << out.str() << flush;
    g.forceRedraw = false;
}
static void render(Game& g)
{
    if (g.screen == Screen::MENU) renderMenu(g);
    else if (g.screen == Screen::WIN || g.screen == Screen::GAME_OVER) renderEndScreen(g);
    else renderPlayfieldScreen(g);
}
static void update(Game& g, float dt)
{
    if (g.hold.up > 0.0f) g.hold.up -= dt;
    if (g.hold.down > 0.0f) g.hold.down -= dt;
    g.hold.sinceUpPress += dt;
    g.hold.sinceDownPress += dt;
    if (g.screen == Screen::COUNTDOWN)
    {
        updateCountdown(g, dt);
    }
    else if (g.screen == Screen::PLAYING)
    {
        updatePlayerPaddle(g, dt);
        updateAI(g, dt);
        updateBall(g, dt);
        updateParticles(g, dt);
    }
    else if (g.screen == Screen::GOAL)
    {
        if (g.shakeTime > 0.0f)
        {
            g.shakeTime -= dt;
            if (g.shakeTime < 0.0f) g.shakeTime = 0.0f;
        }
        updateParticles(g, dt);
        updateGoalState(g, dt);
    }
}
static void menu(Game& g)
{
    g.screen = Screen::MENU;
    g.menuIndex = 1;
    g.lastMenuIndex = -1;
    g.forceRedraw = true;
}
static void gameLoop(Game& g)
{
    auto lastTime = chrono::steady_clock::now();
    while (!g.quit)
    {
        handleInput(g);
        if (g.quit) break;
        auto frameStart = chrono::steady_clock::now();
        float dt = chrono::duration<float>(frameStart - lastTime).count();
        lastTime = frameStart;
        if (dt > MAX_DT) dt = MAX_DT;
        update(g, dt);
        render(g);
        auto targetFrame = chrono::duration_cast<chrono::steady_clock::duration>(chrono::duration<double>(FRAME_TIME));
        auto elapsed = chrono::steady_clock::now() - frameStart;
        if (elapsed < targetFrame)
            this_thread::sleep_for(targetFrame - elapsed);
    }
}
void pongGame()
{
    srand((unsigned)time(NULL));
    termios oldSettings;
    enableRawMode(oldSettings);
    cout << "\033[?1049h\033[?25l" << flush;
    Game g;
    menu(g);
    gameLoop(g);
    cout << "\033[?25h\033[?1049l" << flush;
    disableRawMode(oldSettings);
}
