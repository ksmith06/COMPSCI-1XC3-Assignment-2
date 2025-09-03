// CODE: Inlcude necessary librar(y/ies)
#include <termios.h> // used in getch_unix()
#include <unistd.h>  // used in getch_unix()
#include <stdio.h> 
#include <stdlib.h>
#include <math.h>

#include "utility.h"

#define BOARD_SIZE 4

const unsigned short PAD = 6;

// CODE: the implementation of functions and related variables 

unsigned short board[BOARD_SIZE][BOARD_SIZE] = {{0}};

unsigned short colourEnabled = 0;

unsigned short tileColours[12][3] = {{238, 228, 219},   // 2
                                     {239, 223, 203},   // 4
                                     {243, 178, 121},   // 8
                                     {246, 151, 99},    // 16
                                     {246, 124, 95},    // 32
                                     {247, 96, 59},     // 64
                                     {236, 208, 114},   // 128
                                     {238, 204, 98},    // 256
                                     {238, 201, 80},    // 512
                                     {238, 196, 63},    // 1024
                                     {237, 193, 46},    // 2048
                                     {60, 58, 50}};     // 4096+

unsigned short borderColour[3] = {188, 172, 159};

unsigned short bgColour[3] = {205, 192, 180};

/*Receiving an input from keyboard
IMPORTANT: DO NOT CHANGE ANYTHING IN getch_unix() FUNCTION.
To test this function and see if it works on your OS you can use testMyInput.c. 
It should work on any UNIX based OS.
This function receives all possible charaters from a keyboard.
The returned character `ch` will be used in "your game logic" as:
if ch='w' // Move Up
if ch='s' // Move Down
if ch='a' // Move Left
if ch='d' // Move Right
if ch='q' // break the game loop and quit
otherwise  do nothing
*/
char getch_unix() 
{
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt); // Gets the current terminal settings
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void setColourEnabled(unsigned short b) {colourEnabled = b;}

// print functions

void printNSpaces(short n)
{
    for (unsigned short i = 0; i < n; i++)
    {
        printf(" ");
    }
}

void printNum(short n)
{
    if (colourEnabled)
    {
        if (n == 0)
        {
            // sets white background
            printf("\x1b[48;2;%hu;%hu;%hum", bgColour[0], bgColour[1], bgColour[2]);
            printNSpaces(PAD);
        }
        else
        {
            // declare a pointer to reference the tile's colours easier
            unsigned short *colours;
            // if the tile is 2048 or less it has a unique colour, set
            // colours to that colour
            if (n <= 2048) {colours = tileColours[(int) log2(n) - 1];}
            // if the tile is higher than 2048 then its colour is black,
            // set colours to that colour
            else {colours = tileColours[11];}

            // this is the total amount of space that should be on both
            // sides of the number in the tile
            unsigned short totalSpacing = PAD - ((int) log10(n)) - 1;

            // escape character and an open square bracket to prime
            // the terminal to receive the specified formatting
            printf("\x1b[");

            // if n is 2 or 4 then set the text to brown
            if (n <= 4) {printf("38;2;119;110;101;");}
            // otherwise set the text to white
            else {printf("38;2;255;255;255;");}
            
            // set the background colour to the colour specified in colours
            printf("48;2;%hu;%hu;%hu;", colours[0], colours[1], colours[2]);
            // sets the text to bold, ends escape sequence
            printf("1m");

            // half the total spaces, rounded down
            printNSpaces(totalSpacing / 2);
            printf("%hu", n);
            // half the total spaces, rounded up
            printNSpaces(totalSpacing - totalSpacing / 2);
        }
        // resets text formatting
        printf("\x1b[0m");
    }
    else
    {
        // bold the text
        printf("\x1b[1m");

        // if n is 0 print spaces
        if (n == 0)
        {
            printNSpaces(PAD);
        }
        else
        {
            unsigned short totalSpacing = PAD - ((int) log10(n)) - 1;
            
            // prints half the spaces rounded down
            printNSpaces(totalSpacing / 2);
            printf("%hu", n);
            // prints half the spaces rounded up
            printNSpaces(totalSpacing - totalSpacing / 2);
        }
        printf("\x1b[0m");
    }
}

void printBoard()
{
    // print game title
    printf("\n");
    // print enough spaces to centre the title
    // note that is colour is on, the sides should be one
    // thicker so we add colourEnabled to account for that
    printNSpaces(PAD * BOARD_SIZE / 2 - 1 + colourEnabled);
    printf("2048\n");

    // prints top line over board
    
    // if colour is enabled we want a line of coloured tiles 
    if (colourEnabled)
    {
        printf("\x1b[48;2;%hu;%hu;%hum", borderColour[0], borderColour[1], borderColour[2]);
        printNSpaces(PAD * BOARD_SIZE + 4);
        printf("\x1b[0m\n");
    }
    // else make a border out of unicode characters
    else
    {
        // put full line over board
        printf("╔");
        for (unsigned short i = 0; i < PAD * BOARD_SIZE; i++)
        {
            printf("═");
        }
        printf("╗\n");
    }
    

    // for each row
    for(unsigned short i = 0; i < BOARD_SIZE; i++)
    {
        // if colour is on put a coloured border
        if (colourEnabled)
        {
            printf("\x1b[48;2;188;172;159m  \x1b[0m");
        }
        // else make a unicode border
        else {printf("║");}

        // for each column
        for(unsigned short j = 0; j < BOARD_SIZE; j++)
        {
            // print the tile
            printNum(board[i][j]);
        }

        if (colourEnabled)
        {
            printf("\x1b[48;2;188;172;159m  \x1b[0m\n");
        }
        else {printf("║\n");}
    }


    // prints bottom line under board

    // if colour is on we put a coloured line over the board
    if (colourEnabled)
    {
        printf("\x1b[48;2;188;172;159m");
        printNSpaces(PAD * BOARD_SIZE + 4);
        printf("\x1b[0m\n");
    }
    // else make a line of unicode characters
    else
    {
        printf("╚");
        for (unsigned short i = 0; i < PAD * BOARD_SIZE; i++)
        {
            printf("═");
        }
        printf("╝\n");
    }
}

void printGameOver()
{
    // print enough spaces to put GMAE OVER! in the middle of the board
    // note that is colour is enabled the board will be two wider, so
    // add colourEnabled to account for that
    printNSpaces(BOARD_SIZE * PAD / 2 - 4 + colourEnabled);
    printf("GAME OVER!\n");
}

// functions that relate to the game logic

// attempts to slide curSpace into tarSpace and returns whether
// or not this tile should stop being slid in that direction
short slideTile(unsigned short *tarSpace, unsigned short *curSpace)
{
    // if curSpace is a zero it cannot be slid 
    // and we should stop trying to slide it
    if (*curSpace == 0) {return 1;}

    // if the tarSpace is a zero we can slide into it and 
    // can potentially slide into the next space, 
    // so we should continue sliding the tile
    if (*tarSpace == 0)
    {
        *tarSpace = *curSpace;
        *curSpace = 0;
        return 0;
    }

    // if the tiles match, we should slide curSpace into tarSpace 
    // but we should not continue sliding the tile
    if (*tarSpace == *curSpace)
    {
        *tarSpace *= 2;
        *curSpace = 0;
        return 1;
    }

    // if none of the above conditions are met, curSpace and 
    // tarSpace are different, so we cannot slide curSpace 
    // and should stop checking
    return 1;
}

// slides the board in the specified direction
void slideBoard(char dir)
{
    switch (dir)
    {
        case 'a':
            // for each row
            for (short i = 0; i < BOARD_SIZE; i++)
            {
                // for each column except the first 
                // (those tiles cannot slide)
                for (short j = 1; j < BOARD_SIZE; j++)
                {
                    // attempt to slide the selected tile right 
                    // until you reach the edge of the board or 
                    // the tile reaches a stopping point
                    for (short k = j; k > 0; k--)
                    {
                        if (slideTile(&board[i][k - 1], &board[i][k])) {break;}
                    }
                }
            }
        break;

        // similar logic to 'a'
        case 'd':
            for (unsigned short i = 0; i < BOARD_SIZE; i++)
            {
                for (short j = BOARD_SIZE - 2; j >= 0; j--)
                {
                    for (short k = j; k < BOARD_SIZE - 1; k++)
                    {
                        if (slideTile(&board[i][k + 1], &board[i][k])) {break;}
                    }
                }
            }
        break;

        // similar logic to 'a'
        case 'w':
            for (unsigned short j = 0; j < BOARD_SIZE; j++)
            {
                for (unsigned short i = 1; i < BOARD_SIZE; i++)
                {
                    for (short k = i; k > 0; k--)
                    {
                        if (slideTile(&board[k - 1][j], &board[k][j])) {break;}
                    }
                }
            }
        break;

        // similar logic to 'a'
        case 's':
            for (unsigned short j = 0; j < BOARD_SIZE; j++)
            {
                for (short i = BOARD_SIZE - 2; i >= 0; i--)
                {
                    for (short k = i; k < BOARD_SIZE - 1; k++)
                    {
                        if (slideTile(&board[k + 1][j], &board[k][j])) {break;}
                    }
                }
            }
        break;
    }
}

// checks if there is a zero on the board
short existsFreeSpace()
{
    for (unsigned short i = 0; i < BOARD_SIZE; i++)
    {
        for (unsigned short j = 0; j < BOARD_SIZE; j++)
        {
            if (board[i][j] == 0)
            {
                return 1;
            }
        }
    }

    return 0;
}

// adds a 2 or a 4 in a random space
void addTile()
{
    // if there is no zero to be filled quit the fxn
    if (!existsFreeSpace()) {return;}

    unsigned short x, y = 0;

    // randomize x and y positions until we find one with a zero
    do
    {
        x = rand() % BOARD_SIZE;
        y = rand() % BOARD_SIZE;
    } 
    while (board[x][y] != 0);

    // set the tile to 2 or 4 randomly
    board[x][y] = 2 * (rand() % 2 + 1);
}

// checks if sliding in a specific direction would do anything
// i.e is valid
short isValidMove(char dir)
{
    switch (dir)
    {
        case 'a':
            // for each row
            for (short i = 0; i < BOARD_SIZE; i++)
            {
                // for each column
                for (short j = 1; j < BOARD_SIZE; j++)
                {
                    // if the current space is a zero, 
                    // this doesn't tell us anything 
                    // since it can't slide anywhere
                    if (board[i][j] == 0) {continue;}

                    // if this tile would slide into the 
                    // previous tile, return true
                    if (board[i][j - 1] == 0 || board[i][j - 1] == board[i][j]) {return 1;}
                }
            }
        break;

        // similar logic to 'a'
        case 'd':
            for (short i = 0; i < BOARD_SIZE; i++)
            {
                for (short j = BOARD_SIZE - 2; j >= 0; j--)
                {
                    if (board[i][j] == 0) {continue;}

                    if (board[i][j + 1] == 0 || board[i][j + 1] == board[i][j])
                    {
                        return 1;
                    }
                }
            }
        break;

        // similar logic to 'a'
        case 'w':
            for (short j = 0; j < BOARD_SIZE; j++)
            {
                for (short i = 1; i < BOARD_SIZE; i++)
                {
                    if (board[i][j] == 0) {continue;}

                    if (board[i - 1][j] == 0 || board[i - 1][j] == board[i][j])
                    {
                        return 1;
                    }
                }
            }
        break;


        // similar logic to 'a'
        case 's':
            for (short j = 0; j < BOARD_SIZE; j++)
            {
                for (short i = BOARD_SIZE - 2; i >= 0; i--)
                {
                    if (board[i][j] == 0) {continue;}

                    if (board[i + 1][j] == 0 || board[i + 1][j] == board[i][j])
                    {
                        return 1;
                    }
                }
            }
        break;
    }

    return 0;
}

// checks if sliding in any direction would do anything
short existsValidMove()
{
    // if there is a free space somewhere, then a tile can slide
    // into that space so there is a valid move
    // this is technically unnecessary but in most cases there is a 
    // zero on the board and this allows us to forgo the following 
    // computations in those cases
    if (existsFreeSpace()) {return 1;}

    char dirs[4] = {'w', 'a', 's', 'd'};

    // if moving in any direction is valid return true
    for (short i = 0; i < 4; i++)
    {
        if (isValidMove(dirs[i])) {return 1;}
    }

    // else return false
    return 0;
}