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



