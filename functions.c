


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



int * read_move(char board[3][3]) // demande un coup au joueur, verifie , et place le symbole dans la grille 
{
    int cases[2];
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


    // si coup valide , retenir les coordonnees des cases et return them later
    cases[0] = li;
    cases[1] = co;


    return cases;
}




void check_win() // dit si un symbole a gagné
{

}




void is_full() // di si la grille est pleine (match null)
{

}




void computer_move() // choist le coup de l ordi
{

}




void play_game() // la boucle d une partie
{

}


