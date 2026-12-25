// juste pour declarer toutes les fonctions

// pourquoi ?
// pour dire au compilateur que cette fonction existe , voici ses paramètres (input) et ce qu elle retourne (return)


// pouruqoi utiliser un prototype
// c est plus propre TT
// permet de travailler a deux sans ecraser les fonctions de l autre

#ifndef MORPION_H
// certains fichiers .h re-includent des trucs , donc y a redondance , et ce ifndef permet d inclure ces fichiers une seule fois



#define MORPION_H



#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>




// prototype des fonctions d Uliana
void init_board(char board[3][3]);
void display_board(char board[3][3]);
char symbol_change(char current_symbol);
int is_full(char board[3][3]);
void menu();




// prototypes des fonctions d Hari 
void read_move(char board[3][3], int cases[2]);
int check_win(char board[3][3], char symbol);
void computer_move(char board[3][3], char symbol);
void computer_move_smart(char board[3][3], char symbol);
void play_game(int mode, int ordi_level);




#endif