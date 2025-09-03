#include <stdlib.h>
#include <time.h>
#include <stdio.h>

#include "utility.h"

int main(int argc, char* argv[]) 
{
    // randomize the seed
    srand(time(NULL));

    // this code checks for arguments passed into main that would
    // either turn colour on or off

    // if there are greater than 2 arguments (game2048 and t/T/f/F)
    // there are too many arguments and we throw an error
    if (argc > 2) {printf("ERROR: TOO MANY ARGUMENTS\n"); return 1;}

    // if there are exactly two arguments (game2048 and t/T/f/F) then
    // the user has specified whether or not there should be colour
    if (argc == 2)
    {
        // if the second argument is t/T turn colour on
        if (argv[1][0] == 't' || argv[1][0] == 'T') {setColourEnabled(1);}

        // if the second argument is f/F turn colour off
        else if (argv[1][0] == 'f' || argv[1][0] == 'F') {setColourEnabled(0);}

        // else the argument is invalid an we throw an error
        else 
        {
            printf("ERROR: INVALID ARGUMENT\n");
            printf("Enter either 't'/'T' to turn colour on or 'f'/'F' to turn colour off\n"); 
            return 2;
        }
    }
    // if none of the above are true there was no value specified
    // and the colour will stay its default value (set in utility)

    // add the two starting tiles
    addTile();
    addTile();
    
    printBoard();

    // while there is a move that can be played
    while (existsValidMove()) 
    {
        char input = getch_unix();

        // if a) the input is one of w a s and d
        // and b) the board can slide in that direction
        if (isValidMove(input))
        {
            slideBoard(input);

            addTile();
            printBoard();
        }
        else if (input == 'q')
        {
            // quit the game
            return 0;
        }
    }
    printGameOver();
    return 0;
}