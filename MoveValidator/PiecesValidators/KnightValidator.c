#include "BoardData.h"
#include "MoveValidator.h"
#include "PieceValidators.h"

int ValidateKnight(struct Move* nextMove){
    int letterMove = nextMove->fromLetter - nextMove->toLetter;
    int numberMove = nextMove->fromNumber - nextMove->toNumber;
    int lmove = letterMove;
    int nmove = numberMove;
    if (letterMove < 0)
    {
        lmove = -1* letterMove;
    }
    if (numberMove < 0){
        nmove = -1 * numberMove;
    }
    if ((lmove == 2 && nmove ==1) || (lmove ==1 && nmove == 2))
    {
        return 0;
    }
    return -1;
}
