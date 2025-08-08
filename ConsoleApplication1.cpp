#include <iostream>
#include <vector>
#include <windows.h>
#include <conio.h>
#include <time.h>
using namespace std;

bool gameover;
const int width = 20;
const int height = 20;
int x, y, fruitx, fruity, score;
int tailx[100], taily[100];
int ntail;
enum edirection { STOP = 0, LEFT, RIGHT, UP, DOWN };
edirection dir;

void setup()
{
    gameover = false;
    dir = edirection::STOP;
    x = width / 2;
    y = height / 2;
    fruitx = rand() % width;
    fruity = rand() % height;
    score = 0;
    srand(time(NULL)); // Initialize random seed
}

void draw()
{
    system("cls");

    // Draw top border
    for (size_t i = 0; i < width + 2; i++)
        cout << "#";
    cout << "\n";

    // Draw game area
    for (size_t i = 0; i < height; i++)
    {
        for (size_t j = 0; j < width; j++) // Fixed: j < width instead of j < height
        {
            if (j == 0)
                cout << "#"; // Left border

            if (i == y && j == x)
                cout << "O"; // Snake head
            else if (i == fruity && j == fruitx)
                cout << "F"; // Fruit
            else
            {
                bool print = false;

                for (size_t k = 0; k < ntail; k++)
                {
                    if (tailx[k] == j && taily[k] == i)
                    {
                        cout << "o"; // Snake tail
                        print = true;
                    }
                }
                if (!print)
                    cout << " "; // Empty space
            }

            if (j == width - 1) // Right border
                cout << "#";
        }
        cout << "\n";
    }

    // Draw bottom border
    for (size_t i = 0; i < width + 2; i++)
        cout << "#";
    cout << "\n";

    cout << "score : " << score;
}

void input()
{
    if (_kbhit()) // Fixed: Added parentheses
    {
        switch (_getch()) // Fixed: Single quotes for characters
        {
        case 'a':
            dir = LEFT;
            break;
        case 'd':
            dir = RIGHT;
            break;
        case 'w':
            dir = UP;
            break;
        case 's':
            dir = DOWN;
            break;
        case 'x':
            gameover = true;
            break;
        }
    }
}

void logic()
{
    int prevx = tailx[0];
    int prevy = taily[0];
    int prev2x, prev2y;
    tailx[0] = x;
    taily[0] = y;

    for (size_t i = 1; i < ntail; i++) // Fixed: Start from 1 instead of 0
    {
        prev2x = tailx[i];
        prev2y = taily[i];
        tailx[i] = prevx;
        taily[i] = prevy;
        prevx = prev2x;
        prevy = prev2y;
    }

    switch (dir)
    {
    case LEFT:
        x--;
        break;
    case RIGHT:
        x++;
        break;
    case UP:
        y--;
        break;
    case DOWN:
        y++;
        break;
    default:
        break;
    }

    // Wrap around boundaries
    if (x >= width) x = 0;
    else if (x < 0) x = width - 1;
    if (y >= height) y = 0;
    else if (y < 0) y = height - 1;

    // Check collision with tail
    for (size_t i = 0; i < ntail; i++)
        if (tailx[i] == x && taily[i] == y)
            gameover = true;

    // Check if fruit is eaten
    if (x == fruitx && y == fruity)
    {
        score += 10;
        fruitx = rand() % width;
        fruity = rand() % height;
        ntail++;
    }
}

int main() {
    setup();
    while (!gameover)
    {
        draw();
        input();
        logic();
        Sleep(100); // Increased sleep time for better gameplay
    }
    return 0;
}

