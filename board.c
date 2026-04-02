#include "board.h"


char board[ROWS][COLS];
Piece currentPiece;

void initBoard()
{
    for (int r = 0; r < ROWS; r++)
    {
        for (int c = 0; c < COLS; c++)
        {
            if (r == 0 || r == ROWS - 1 || c == 0 || c == COLS - 1)
                board[r][c] = '#';
            else
                board[r][c] = ' ';
        }
    }
}

void drawBoard()
{
    system("cls");

    for (int r = 0; r < ROWS; r++) 
    {
        for (int c = 0; c < COLS; c++) 
        {
            printf("%c ", board[r][c]);
        }
        printf("\n");
    }

    printf("\n");
    printControls();
}

bool isRowFull(int r)
{
    for (int c = 1; c < COLS - 1; c++) 
    {     
        if (board[r][c] == ' ')
            return false;
    }
    return true;
}

void clearFullRows()
{
    for (int r = ROWS - 2; r >= 1; r--) 
    {    
        if (isRowFull(r)) {
            for (int row = r; row >= 1; row--) 
            {
                for (int c = 1; c < COLS - 1; c++) 
                {
                    board[row][c] = board[row - 1][c];
                }
            }

            for (int c = 1; c < COLS - 1; c++) {
                board[1][c] = ' ';
            }
            r++; 
        }
    }
}

void printControls()
{
    printf("=== Tetris Controls ===\n");
    printf("  a = Move Left\n");
    printf("  d = Move Right\n");
    printf("  r = Rotate clockwise\n");
    printf("  s = Hard Drop\n");
    printf("  q = Quit\n");
    printf("=======================\n");
}


bool canPlacePiece(Piece p)
{
    for (int r = 0; r < p.size; r++) 
    {
        for (int c = 0; c < p.size; c++)
        {
            if (p.shape[r][c] != ' ') 
            {
                int br = p.row + r;
                int bc = p.col + c;
                if (br < 0 || br >= ROWS || bc < 0 || bc >= COLS)
                {
                    return false;
                }
                if (board[br][bc] != ' ')
                {
                    return false;
                }
            }
        }
    }
    return true;
}

void placePiece(Piece p)
{
    for (int r = 0; r < p.size; r++)
    {
        for (int c = 0; c < p.size; c++)
        {
            if (p.shape[r][c] != ' ')
                board[p.row + r][p.col + c] = p.shape[r][c];
        }
    }
}

void removePiece(Piece p)
{
    for (int r = 0; r < p.size; r++)
    {
        for (int c = 0; c < p.size; c++)
        {
            if (p.shape[r][c] != ' ')
            {
                board[p.row + r][p.col + c] = ' ';
            }
        }
    }
}

void rotatePieceClockwise()
{
    char temp[4][4];
    memset(temp, ' ', sizeof(temp));

    for (int r = 0; r < currentPiece.size; r++)
    {
        for (int c = 0; c < currentPiece.size; c++)
        {
            temp[c][currentPiece.size - 1 - r] = currentPiece.shape[r][c];
        }
    }

    memcpy(currentPiece.shape, temp, sizeof(temp));
}

void tryRotate()
{
    removePiece(currentPiece);
    Piece backup = currentPiece;
    rotatePieceClockwise();
    if (!canPlacePiece(currentPiece)) 
    {
        currentPiece = backup;
    }
    placePiece(currentPiece);
}

bool tryMoveLeft()
{
    removePiece(currentPiece);
    currentPiece.col--;
    if (!canPlacePiece(currentPiece)) 
    {
        currentPiece.col++;
        placePiece(currentPiece);
        return false;
    }
    placePiece(currentPiece);
    return true;
}

bool tryMoveRight()
{
    removePiece(currentPiece);
    currentPiece.col++;
    if (!canPlacePiece(currentPiece))
    {
        currentPiece.col--;
        placePiece(currentPiece);
        return false;
    }
    placePiece(currentPiece);
    return true;
}

bool tryMoveDown()
{
    removePiece(currentPiece);
    currentPiece.row++;
    if (!canPlacePiece(currentPiece)) 
    {
        currentPiece.row--;
        placePiece(currentPiece);
        return false;
    }
    placePiece(currentPiece);
    return true;
}

void hardDrop()
{
    removePiece(currentPiece);
    while (canPlacePiece(currentPiece)) 
    {
        currentPiece.row++;
    }
    currentPiece.row--;
    placePiece(currentPiece);
}

void spawnRandomPiece()
{
    int type = rand() % 7;
    memset(currentPiece.shape, ' ', sizeof(currentPiece.shape));

    currentPiece.row = 1;
    currentPiece.col = 4;
    currentPiece.type = "OITSZJL"[type];

    switch (type)
    {
    case 0: // O
        currentPiece.size = 2;
        currentPiece.shape[0][0] = currentPiece.shape[0][1] =
            currentPiece.shape[1][0] = currentPiece.shape[1][1] = 'O';
        break;

    case 1: // I
        currentPiece.size = 4;
        currentPiece.shape[0][1] = currentPiece.shape[1][1] =
            currentPiece.shape[2][1] = currentPiece.shape[3][1] = 'I';
        break;

    case 2: // T
        currentPiece.size = 3;
        currentPiece.shape[0][0] = currentPiece.shape[0][1] = currentPiece.shape[0][2] = 'T';
        currentPiece.shape[1][1] = 'T';
        break;

    case 3: // S
        currentPiece.size = 3;
        currentPiece.shape[0][1] = currentPiece.shape[0][2] = 'S';
        currentPiece.shape[1][0] = currentPiece.shape[1][1] = 'S';
        break;

    case 4: // Z
        currentPiece.size = 3;
        currentPiece.shape[0][0] = currentPiece.shape[0][1] = 'Z';
        currentPiece.shape[1][1] = currentPiece.shape[1][2] = 'Z';
        break;

    case 5: // J
        currentPiece.size = 3;
        currentPiece.shape[0][0] = 'J';
        currentPiece.shape[1][0] = 'J';
        currentPiece.shape[2][0] = currentPiece.shape[2][1] = 'J';
        break;

    case 6: // L
        currentPiece.size = 3;
        currentPiece.shape[0][1] = 'L';
        currentPiece.shape[1][1] = 'L';
        currentPiece.shape[2][0] = currentPiece.shape[2][1] = 'L';
        break;
    }
}