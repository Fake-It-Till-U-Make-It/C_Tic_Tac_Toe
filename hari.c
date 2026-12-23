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



















void computer_move(char board[3][3], char symbol) // choist le coup de l ordi
{

    int cases_vides[9][2]; // pour stocker les cases vides 
    // [9] : la case vide dans le tableau
    // [2] : coordonnees de la case vide

    int nb_vides = 0 ; // compteur de nb cases vides

    // chercher toutes les cases vides
    for (int li = 0; li < 3; li++)
    {
        for (int co = 0; co < 3; co++)
        {
            if (board[li][co] == ' ')
            {
                cases_vides[nb_vides][0] = li ; // nb ligne de case vide
                cases_vides[nb_vides][1] = co ; // nb colonne de case vide

                nb_vides ++; // nb vide = nb vide + 1
            }
            
        }
        
    }


    // choisir une case vide au hasard
    if (nb_vides > 0) // s il exite une case vide dans board
    {
        //srand(time(NULL)); // a ne pas oublier pour le rand

        rand();

        int choix = rand() % nb_vides; // choisir randmly parmi les cases vides isset

        int ligne = cases_vides[choix][0]; // indice ligne de nb ligne de case vide
        int colonne = cases_vides[choix][1]; // indice colonne de nb colonne de case vide

        board[ligne][colonne] = symbol;
        printf("L ordinateur joue en %i %i\n", ligne+1, colonne+1);
    }
}



















void computer_move_smart(char board[3][3], char symbol)
{
    
}




















void play_game(int mode)
{

    // initialisation des choses dont on aura besoin 

    char board[3][3] ; // le ableau ou on va jouer
    char name1[50] ;  // nom de j1
    char name2[50] ;  // nom de j2
    int cases[2]; // cases[0] = ligne ; cases[1] = colonne
    char current_symbol ; 
    int tour; // tour = 0 -> joueur 1 ; tour = 1 -> joueur 2 ou ordi


    // demander les noms des joueurs 
    if (mode == 2)
    {
        // un scanf d un tab de char n a pas besoin de & (need to know why)
        printf("Nom du joueur 1 (symbole = X): \n");
        scanf("%s", name1); 


        printf("Nom du joueur 2 (symbole = O): \n");
        scanf("%s", name2);
    }else
    {
        printf("Your name ~ (X) :\n");
        scanf("%s", name1);
        strcpy(name2, "Ordi"); // I still need to know if strcpy is better than a name2 = "Ordi"
    }
    
    
    
    // initialiser la grille
    init_board(board);

    rand();

    // tirage au sort sur qui commence
    tour = rand() % 2;

    if (tour == 0)
    {
        current_symbol = 'X';
        printf("\n%s 's turn now ! (symbole X)\n", name1);
    }else if (tour == 1)
    {
        current_symbol = 'O';
        printf("\n%s 's turn now ! (symbole O)\n", name2);
    }


    // loop the turn
    while (1)
    {
        
        display_board(board);

        // affiche qui joue 
        if (tour == 0)
        {
            printf("Tour de %s (symbole : %c) \n", name1, current_symbol);
        }else{
            printf("Tour de %s (symbole : %c) \n", name2, current_symbol);
        }


        // coup du joueur ou de l ordi
        if (mode == 1 && tour == 1) // si mode solo et tour de l ordi
        {
            computer_move(board, current_symbol); // ordi choisi sa case randomly
        } else 
        {
            read_move(board, cases); // le joueur input les coordonnees de sa case

            // place le symbole courant dans le board
            int ligne_input = cases[0];
            int colonne_input = cases[1];
            board[ligne_input][colonne_input] = current_symbol;

        }




        // verifie la victoire
        if (check_win(board, current_symbol) == 1)
        {
            display_board(board);

            if (tour == 0)
            {
                printf("%s : a gagne ! \n", name1);
            }else{
                printf("%s : a gagne ! \n", name2);
            }

            break;
            
        }
        
        
        // verifie le match null
        if (is_full(board) == 1)
        {
            display_board(board);
            printf("Match null !\n");
            break;
        }

        // changer de joueur 
        current_symbol = symbol_change(current_symbol);
        tour = 1 - tour ; // passe de 0 a 1 ou de 1 a 0
        

    } 
    
}
