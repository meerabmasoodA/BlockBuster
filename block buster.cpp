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

// Menu

void updateMenu(RenderWindow& win)
{
    if (key == UPK)
    {
        choice--;

        if (choice < 0)
            choice = 2;

        noSave = false;
        levelErr = false;
    }

    else if (key == DOWNK)
    {
        choice++;

        if (choice > 2)
            choice = 0;

        noSave = false;
        levelErr = false;
    }

    else if (key == ENTERK)
    {
        if (choice == 0)
            newGame();

        else if (choice == 1)
        {
            if (loadGame())
            {
                px = 250;
                won = false;
                noSave = false;
                levelErr = false;

                resetBall();
                state = PLAY;
            }
            else
                noSave = true;
        }

        else
            win.close();
    }
}


// Playing

void updatePlay()
{
    if (key == ESCK)
    {
        saveGame();
        state = MENU;
        return;
    }

    movePad();

    if (launched == false)
        resetBall();

    launch();

    if (launched)
    {
        moveBall();
        hitBrick();
    }

    if (noBricks())
    {
        won = true;
        clearSave();
        state = OVER;
    }

    else if (lives <= 0)
    {
        won = false;
        clearSave();
        state = OVER;
    }
}


// Game over

void updateOver()
{
    if (key == ENTERK)
        state = MENU;
}


// Update

void updateGame(RenderWindow& win)
{
    if (state == MENU)
        updateMenu(win);

    else if (state == PLAY)
        updatePlay();

    else if (state == OVER)
        updateOver();
}


// Text

void drawText(RenderWindow& win, string s,
    float x, float y, unsigned int size, Color col)
{
    Text t(font, s, size);

    t.setFillColor(col);
    t.setPosition(Vector2f(x, y));

    win.draw(t);
}


// Draw bricks

void drawBricks(RenderWindow& win)
{
    Color col[4] = {
        Color(25,25,45),
        GREEN,
        YELLOW,
        RED
    };

    RectangleShape br(Vector2f(static_cast<float>(BW - 2), static_cast<float>(BH - 2)));

    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            if (b[i][j] == 0)
                continue;

            br.setFillColor(col[b[i][j]]);

            br.setPosition(Vector2f(
                static_cast<float>(j * BW + 1),
                static_cast<float>(BY + i * BH + 1)
            ));

            win.draw(br);
        }
    }
}


// HUD

void drawHUD(RenderWindow& win)
{
    RectangleShape hud(Vector2f(static_cast<float>(W), 50.f));

    hud.setFillColor(Color(30, 30, 60));
    win.draw(hud);

    drawText(win, "Score " + to_string(score),
        15.f, 10.f, 24, WHITE);

    CircleShape life(8.f);

    for (int i = 0; i < lives; i++)
    {
        life.setPosition(Vector2f(static_cast<float>(480 + i * 28), 17.f));
        win.draw(life);
    }
}


// Draw game

void drawGame(RenderWindow& win)
{
    win.clear(Color(15, 15, 35));

    if (state == MENU)
    {
        drawText(win, "BLOCK BUSTER",
            150.f, 120.f, 48, CYAN);

        string items[3] = {
            "New Game",
            "Continue",
            "Exit"
        };

        for (int i = 0; i < 3; i++)
        {
            string s = items[i];

            Color col = WHITE;

            if (i == choice)
            {
                s = "> " + s;
                col = YELLOW;
            }
            else
                s = "  " + s;

            drawText(win, s,
                220.f, static_cast<float>(300 + i * 60), 32, col);
        }

        if (noSave)
            drawText(win, "No saved game",
                220.f, 520.f, 24, RED);

        if (levelErr)
            drawText(win, "Level file error",
                200.f, 560.f, 24, RED);
    }

    else if (state == PLAY)
    {
        drawHUD(win);
        drawBricks(win);

        RectangleShape pad(Vector2f(static_cast<float>(PW), static_cast<float>(PH)));

        pad.setFillColor(CYAN);
        pad.setPosition(Vector2f(static_cast<float>(px), static_cast<float>(PY)));

        win.draw(pad);

        CircleShape ball(static_cast<float>(BS) / 2.f);

        ball.setPosition(Vector2f(static_cast<float>(bx), static_cast<float>(by)));

        win.draw(ball);
    }

    else if (state == OVER)
    {
        if (won)
            drawText(win, "YOU WIN",
                170.f, 240.f, 56, GREEN);
        else
            drawText(win, "GAME OVER",
                170.f, 240.f, 56, RED);

        drawText(win, "Score " + to_string(score),
            190.f, 340.f, 30, WHITE);

        drawText(win, "Press Enter",
            230.f, 400.f, 24, YELLOW);
    }

    win.display();
}


// Main

int main()
{
    srand((unsigned)time(0));

    RenderWindow win(
        VideoMode(Vector2u(static_cast<unsigned int>(W), static_cast<unsigned int>(H))),
        "Block Buster"
    );

    win.setFramerateLimit(60);

    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        cout << "Font error" << endl;
        return 1;
    }

    while (win.isOpen())
    {
        handleInput(win);
        updateGame(win);
        drawGame(win);
    }

    return 0;
}

