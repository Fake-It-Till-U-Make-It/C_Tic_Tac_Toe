#include "morpion.h"


void init_board(char board[3][3]) // remplit la grille de cases vides
{

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            board[i][j] = ' ';
        }
    }

}