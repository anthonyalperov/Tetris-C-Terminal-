#include "board.h"

int main()
{
    srand(time(NULL));

    initBoard();
    spawnRandomPiece();
    placePiece(currentPiece);

    drawBoard();

    clock_t lastFallTime = clock();
    const double fallInterval = 0.6;   

    while (1)
    {
        if ((clock() - lastFallTime) / (double)CLOCKS_PER_SEC >= fallInterval)
        {
            if (!tryMoveDown())
            {
                clearFullRows();

                spawnRandomPiece();
                if (!canPlacePiece(currentPiece))
                {
                    printf("\n=== GAME OVER ===\n");
                    break;
                }
                placePiece(currentPiece);
            }
            drawBoard();
            lastFallTime = clock();
        }

        if (_kbhit())
        {
            char ch = _getch();

            if (ch == 'q' || ch == 'Q') 
            {
                break;
            }
            else if (ch == 'a' || ch == 'A')
            {
                tryMoveLeft();
            }
            else if (ch == 'd' || ch == 'D') 
            {
                tryMoveRight();
            }
            else if (ch == 'r' || ch == 'R')
            {
                tryRotate();
            }
            else if (ch == 's' || ch == 'S' || ch == '\n') 
            {
                hardDrop();
                clearFullRows();                    // clear lines after hard drop
                spawnRandomPiece();
                if (!canPlacePiece(currentPiece))
                {
                    printf("\n=== GAME OVER ===\n");
                    break;
                }
                placePiece(currentPiece);
            }

            drawBoard();
        }
    }

    printf("Thanks for playing!\n");
    return 0;
}