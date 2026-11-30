#include <SFML/Graphics.hpp>
#include <fstream>
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <optional>

using namespace std;
using namespace sf;

const int R = 8, C = 10;
const int W = 600, H = 700;
const int BW = 60, BH = 25, BY = 100;
const int PW = 100, PH = 14, PY = 650;
const int BS = 12;
const int PS = 8, SL = 3;

const int MENU = 0, PLAY = 1, OVER = 2;

const int NONE = 0, UPK = 1, DOWNK = 2;
const int ENTERK = 3, SPACEK = 4, ESCK = 5;

int b[R][C];

int state = MENU;
int key = NONE;

int px = 250;
int bx = 0, by = 638;
int dx = 0, dy = 0;

int score = 0, lives = SL;
int choice = 0;

bool launched = false;
bool won = false;
bool levelErr = false;
bool noSave = false;

Font font;

const Color CYAN(0, 255, 255);
const Color GREEN(0, 255, 0);
const Color YELLOW(255, 255, 0);
const Color RED(255, 0, 0);
const Color WHITE(255, 255, 255);


// Load level

bool loadLvl()
{
    ifstream fin("level.txt");

    if (!fin)
        return false;

    int r, c;
    fin >> r >> c;

    if (r != R || c != C)
        return false;

    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            fin >> b[i][j];

            if (!fin || b[i][j] < 0 || b[i][j] > 3)
                return false;
        }
    }

    fin.close();
    return true;
}


// Reset ball

void resetBall()
{
    bx = px + 44;
    by = 638;
    launched = false;
}


// New game

void newGame()
{
    score = 0;
    lives = SL;
    px = 250;
    won = false;
    noSave = false;

    if (loadLvl() == false)
    {
        levelErr = true;
        return;
    }

    levelErr = false;
    resetBall();
    state = PLAY;
}

// Paddle

void movePad()
{
    if (Keyboard::isKeyPressed(Keyboard::Key::Left) || Keyboard::isKeyPressed(Keyboard::Key::A))
        px -= PS;

    if (Keyboard::isKeyPressed(Keyboard::Key::Right) || Keyboard::isKeyPressed(Keyboard::Key::D))
        px += PS;

    if (px < 0)
        px = 0;

    if (px > W - PW)
        px = W - PW;
}


// Launch ball

void launch()
{
    if (key == SPACEK && launched == false)
    {
        dy = -5;

        if (rand() % 2 == 0)
            dx = 3;
        else
            dx = -3;

        launched = true;
    }
}


// Ball movement

void moveBall()
{
    bx += dx;

    if (bx < 0)
    {
        bx = 0;
        dx = -dx;
    }

    if (bx + BS > W)
    {
        bx = W - BS;
        dx = -dx;
    }

    by += dy;

    if (by < 50)
    {
        by = 50;
        dy = -dy;
    }

    // Paddle hit

    if (dy > 0)
    {
        if (by + BS >= PY &&
            by < PY + PH &&
            bx + BS > px &&
            bx < px + PW)
        {
            by = PY - BS;
            dy = -dy;

            int bm = bx + BS / 2;
            int pm = px + PW / 2;

            if (bm < pm)
                dx = -3;
            else
                dx = 3;
        }
    }

    // Lost ball

    if (by > H)
    {
        lives--;
        resetBall();
    }
}


// Check brick

bool brickAt(int x, int y)
{
    if (x < 0 || x >= W || y < BY)
        return false;

    int c = x / BW;
    int r = (y - BY) / BH;

    if (r >= R || c >= C)
        return false;

    if (b[r][c] == 0)
        return false;

    return true;
}


// Brick collision

void hitBrick()
{
    int cx[4] = { bx, bx + BS - 1, bx, bx + BS - 1 };
    int cy[4] = { by, by, by + BS - 1, by + BS - 1 };

    for (int i = 0; i < 4; i++)
    {
        if (brickAt(cx[i], cy[i]))
        {
            int c = cx[i] / BW;
            int r = (cy[i] - BY) / BH;

            b[r][c]--;

            score += 10;

            dx = -dx;
            dy = -dy;

            return;
        }
    }
}


// Check remaining bricks

bool noBricks()
{
    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            if (b[i][j] != 0)
                return false;
        }
    }

    return true;
}


// Save game

void saveGame()
{
    ofstream fout("savegame.txt");

    if (!fout)
        return;

    fout << score << " " << lives << endl;

    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
            fout << b[i][j] << " ";

        fout << endl;
    }

    fout.close();
}


// Load saved game

bool loadGame()
{
    ifstream fin("savegame.txt");

    if (!fin)
        return false;

    int s, l;

    fin >> s >> l;

    if (!fin || l <= 0)
        return false;

    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            fin >> b[i][j];

            if (!fin || b[i][j] < 0 || b[i][j] > 3)
                return false;
        }
    }

    score = s;
    lives = l;

    fin.close();
    return true;
}


// Clear save

void clearSave()
{
    ofstream fout("savegame.txt");
    fout.close();
}


// Input

void handleInput(RenderWindow& win)
{
    key = NONE;

    while (const optional event = win.pollEvent())
    {
        if (event->is<Event::Closed>())
            win.close();

        else if (const auto* k = event->getIf<Event::KeyPressed>())
        {
            if (k->code == Keyboard::Key::Up)
                key = UPK;

            else if (k->code == Keyboard::Key::Down)
                key = DOWNK;

            else if (k->code == Keyboard::Key::Enter)
                key = ENTERK;

            else if (k->code == Keyboard::Key::Space)
                key = SPACEK;

            else if (k->code == Keyboard::Key::Escape)
                key = ESCK;
        }
    }
}




