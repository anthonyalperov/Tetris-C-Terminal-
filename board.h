#ifndef BOARD_H
#define BOARD_H
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>
#include <conio.h>


#define ROWS 20
#define COLS 10

extern char board[ROWS][COLS];

typedef struct {
    char shape[4][4];
    int row;
    int col;
    int size;
    char type;
} Piece;

extern Piece currentPiece;

void initBoard();
void drawBoard();
void spawnRandomPiece();

bool canPlacePiece(Piece p);
void placePiece(Piece p);
void removePiece(Piece p);

void rotatePieceClockwise();
void tryRotate();

bool tryMoveLeft();
bool tryMoveRight();
bool tryMoveDown();
void hardDrop();

void clearFullRows();     

void printControls();

#endif