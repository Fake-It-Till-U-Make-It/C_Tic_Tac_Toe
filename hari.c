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



