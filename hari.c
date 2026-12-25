#include "morpion.h"


// Demande et valide le coup d'un joueur humain
// Stocke les coordonnées (ligne, colonne) dans le tableau cases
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

        int choix = rand() % nb_vides; // choisir randmly parmi les cases vides isset

        int ligne = cases_vides[choix][0]; // indice ligne de nb ligne de case vide
        int colonne = cases_vides[choix][1]; // indice colonne de nb colonne de case vide

        board[ligne][colonne] = symbol;
        printf("L'ordinateur joue en %i %i\n", ligne+1, colonne+1);
    }
}


















// Itelligence de l'ordinateur (V2)
// il y a un ordre de priorité 
// 1. Gagner si possible
// 2. Bloquer le joueur s'il peut gagner
// 3. Jouer au centre
// 4. Jouer dans un coin
// 5. Sinon jouer au hasard
void computer_move_smart(char board[3][3], char symbol)
{

    char opponent ;

    int li, co;

    // determiner le symbole de l adversaire 
    if (symbol == 'O')
    {
        opponent = 'X';
    } else {
        opponent = 'O';
    }

    // cas 1 : est ce que l ordi peut gagner immediatement ?
    for (li = 0; li < 3; li++)
    {
        for ( co = 0; co < 3; co++)
        {
            
            // si case vide 
            if (board[li][co] == ' ')
            {
                
                // on teste le coup par l ordi symbol
                board[li][co] = symbol;

                //on verifie si win ou non
                if (check_win(board, symbol) == 1)
                {
                    
                    printf("L'ordinateur joue en Li:%i - Co:%i (gagne) \n", li+1, co+1);
                    return ; // on garde ce coup gagnant

                }

                //sinon , on annule le coup
                board[li][co] = ' ';

            }
            

        }
        
    }


    // cas 2 : on bloque le joueur s il peut gagner au prochain tour
    for (li = 0; li < 3; li++)
    {
        for ( co = 0; co < 3; co++)
        {
            
            // si case vide 
            if (board[li][co] == ' ')
            {
                
                // on teste le coup par l ordi symbol
                board[li][co] = opponent;

                //on verifie si win ou non
                if (check_win(board, opponent) == 1)
                {

                    board[li][co] = symbol; // on place le symbole de l ordi pour bloquer
                    printf("L'ordinateur joue en Li:%i - Co:%i (bloque) \n", li+1, co+1);
                    return ; // on garde ce coup gagnant

                }

                //sinon , on annule le coup
                board[li][co] = ' ';

            }
            

        }
        
    }




    // cas 3 : l ordi joue au centre s il est libre 
    if (board[1][1] == ' ')
    {
        
        board[1][1] =  symbol;
        printf("L'ordinateur joue en Li : %i - Co : %i \n", 2, 2);
        return;

    }





    // cas 4 : jouer dans un coin s il y en a un de libre 
    int coins[4][2] = { { 0 , 0 } , { 0 , 2 } , { 2 , 0 } , { 2 , 2 } };

    for (int coin = 0; coin < 4; coin++)
    {
        
        li = coins[coin][0];
        co = coins[coin][1];

        if (board[li][co] == ' ')
        {
            
            board[li][co] = symbol;
            printf("L ordi joue en Li : %i - Co : %i (coin)\n", li + 1 , co + 1);

            return ;
        }

    }



    // cas 5 : jouer au hasard (reutiliser la fonction equivalente pour V1)
    computer_move(board, symbol);
    
}



















// Lance une partie complète
// mode = 1 → solo   |  mode = 2 → deux joueurs
// ordi_level = 1 → aléatoire (V1)  |  ordi_level = 2 → stratégique (V2)
void play_game(int mode, int ordi_level)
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
        printf("Ton nom (X) :\n");
        scanf("%s", name1);
        strcpy(name2, "Ordi"); // I still need to know if strcpy is better than a name2 = "Ordi"
    }
    
    
    
    // initialiser la grille
    init_board(board);


    // tirage au sort sur qui commence
    tour = rand() % 2;

    if (tour == 0)
    {
        current_symbol = 'X';
        printf("\n%s commence ! (X)\n\n", name1);
    }else if (tour == 1)
    {
        current_symbol = 'O';
        printf("\n%s commence ! (O)\n\n", name2);
    }


    // loop the turn
    while (1)
    {
        
        display_board(board);

        printf("\n");

        // affiche qui joue 
        if (tour == 0)
        {
            printf("Tour de %s (symbole : %c) \n", name1, current_symbol);
            printf("\n");
        }else{
            printf("Tour de %s (symbole : %c) \n", name2, current_symbol);
            printf("\n");
        }


        // coup du joueur ou de l ordi
        if (mode == 1 && tour == 1) // si mode solo et tour de l ordi
        {
            if (ordi_level == 1)
            {
                computer_move(board, current_symbol); // ordi choisi sa case randomly
            }else if (ordi_level == 2)
            {
                computer_move_smart(board, current_symbol); // methode strategique de ordi
            }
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
