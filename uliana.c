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









// Affiche la grille de jeu avec les numéros de colonnes et de lignes
void display_board(char board[3][3])
{
    // En-tête : numéros des colonnes (X) que le joueur va taper
    printf("\n     1   2   3\n");

    // On parcourt les 3 lignes de la grille (i = indice de ligne, de 0 à 2)
    for (int i = 0; i < 3; i++)
    {
        // %i : numéro de la ligne affiché de 1 à 3 (i + 1, car C compte à partir de 0)
        // %c : contenu de chaque case de la ligne (' ', 'X' ou 'O')
        printf("%i    %c | %c | %c\n", i + 1, board[i][0], board[i][1], board[i][2]);

        // La ligne de séparation ne s'affiche qu'entre les lignes,
        // donc pas après la dernière (i = 2)
        if (i < 2)
        {
            printf("    ---+---+---\n");
        }
    }

    // Ligne vide pour aérer l'affichage
    printf("\n");
}










char symbol_change(char current_symbol) 
{
    char new_symbol;

    if (current_symbol == 'X')
    {
        new_symbol = 'O';
    }else if(current_symbol == 'O')
    {
        new_symbol = 'X';
    }
    
    return new_symbol;
}










int is_full(char board[3][3]) // di si la grille est pleine (match null)
{

    // verif si tt les cases sont occupées 

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == ' ') // s il reste une case vide
            {
                return 0;
            }
            
        }
        
    }
    return 1;

}










void menu()
{
    int choix ;

    do
    {
        
        printf("\n=====================\n");

        printf("     MORPION\n");

        printf("=====================\n");

        printf("Menu - Faites votre choix :\n");

        printf("\n=====================\n");

        printf("1. Joueur contre joueur\n");
        printf("2. Joueur contre ordi (aleatoire V1)\n");
        printf("4. Joueur contre ordi (algo V2)\n");
        printf("3. Quitter\n");

        printf("\n=====================\n");

        printf("Votre choix ;) ~\n");

        scanf("%i", &choix);

        if (choix == 1)
        {
            play_game(2); // mode 2 joueurs (les nb ont swappé , mais un peu la flemme de chercher a quelle ligne j ai mis if mode == 1 et ou 2 dans la fonction play_game donc ... TT)
        }else if (choix == 2)
        {
            //printf("Mode solo pas encore pret , \non l'ajoutera juste apres ^^\n");
            
            play_game(1); // mode solo
        }else if (choix == 3)
        {
            printf("Bye byyye ~~~!\n");
            break;
        }else if (choix == 4)
        {
            printf("Vous allez jouer contr un ordi 'intelligent' \n");
            printf("Working on it.\n");
            break;
        }else 
        {
            printf("Choix invalide , reessaie 030\n");
        }
    } while (choix != 3);

}
