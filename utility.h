#ifndef UTILITY_H
#define UTILITY_H

char getch_unix();

// setter function
void setColourEnabled(unsigned short);

// print functions
void printBoard();
void printGameOver();

// functions relating to the game logic
void slideBoard(char);
void addTile();
short existsValidMove();
short isValidMove(char);

#endif
