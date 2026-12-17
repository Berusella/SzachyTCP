#include "BoardData.h"
#include "MoveValidator.h"
#include "PieceValidators.h"

int ValidateRook(struct Game* currentGame, struct Move* nextMove){
    int letterMove = nextMove->toLetter - nextMove->fromLetter;
    int numberMove = nextMove->toNumber - nextMove->fromNumber;
    if (letterMove != 0 && numberMove != 0)
    {
        return -1;
    }
    int move = (letterMove != 0) ? letterMove : numberMove;
    int ldir = (letterMove > 0) - (letterMove < 0);
    int ndir = (numberMove > 0) - (numberMove < 0);
    if (move < 0){
        move = -1*move;
    }
    for (int i = 1; i < move; i++)
    {
        if (currentGame->board[nextMove->fromNumber + (i*ndir)][nextMove->fromLetter + (i*ldir)] != 0){
            return -1;
        }
    }
    return 0;
}
