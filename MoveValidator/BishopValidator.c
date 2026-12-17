#include "BoardData.h"
#include "MoveValidator.h"
#include "PieceValidators.h"

int ValidateBishop(struct Game* currentGame, struct Move* nextMove){
    int letterMove = nextMove->toLetter - nextMove->fromLetter;
    int numberMove = nextMove->toNumber - nextMove->fromNumber;
    int lmove = letterMove;
    int nmove = numberMove;
    int ldir = 1;
    int ndir = 1;
    if (letterMove < 0)
    {
        lmove = -1* letterMove;
        ldir = -1;
    }
    if (numberMove < 0){
        nmove = -1 * numberMove;
        ndir = -1;
    }
    if (nmove != lmove){
        return -1;
    }
    for (int i = 1; i < nmove; i++)
    {
        if (currentGame->board[nextMove->fromNumber + (i*ndir)][nextMove->fromLetter + (i*ldir)] != 0){
            return -1;
        }
    }
    return 0;

}
