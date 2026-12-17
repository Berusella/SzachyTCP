#include "BoardData.h"
#include "MoveValidator.h"
#include "PieceValidators.h"

int ValidateQueen(struct Game* currentGame, struct Move* nextMove){
    return (ValidateBishop(currentGame, nextMove) == 0 || ValidateRook(currentGame,nextMove) == 0) ? 0 : -1;
    
}
