#include "morpion.h"



void read_move(char board[3][3], int cases[2]) // demande un coup au joueur, verifie , et place le symbole dans la grille 
{

    int li, co;

    int valide ; // 1 si ok , 0 si pas ok

    do
    {
        
        
        valide = 1 ; // let s say it s okey at first

        printf("Inserer indice LIGNE (nb entier entre 1 et 3) \n");
        scanf("%i", &li);

        printf("Inserer indice COLONNE (nb entier entre 1 et 3) \n");
        scanf("%i", &co);

        if (li < 1 || li > 3 || co<1 || co>3)
        {
            
            printf("Les nombres doivent etre entre 1 et 3\n");
            valide = 0;

        }else if (board[li - 1][co - 1] != ' ')
        {
            printf("Case occupee\n");
            valide = 0;
        }
        
        

    } while (valide == 0);


    // si coup valide , inserer les valeurs dans variables correspondantes
    cases[0] = li - 1 ;
    cases[1] = co - 1 ;
}


















int check_win(char board[3][3], char symbol) // dit si un symbole a gagné
{


    // verifier les 3 lignes 

    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == symbol && board[i][1] == symbol && board[i][2] == symbol)
        {
            return 1;
        }
    }

    // verif les 3 colonnes 

    for (int j = 0; j < 3; j++)
    {
        if (board[0][j] == symbol && board[1][j] == symbol && board[2][j] == symbol)
        {
            return 1;
        }
    }

    // diagonale haut gauche - bas droite 

    if (board[0][0] == symbol && board[1][1] == symbol && board[2][2] == symbol)
    {
        return 1;
    }

    // diagonalle haut droite - bas gauche 
    if (board[0][2] == symbol && board[1][1] == symbol && board[2][0] == symbol)
    {
        return 1;
    }
    
    

    // retourne 1 si gagne , 0 sinon
    return 0;

}
