<stdio.h>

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