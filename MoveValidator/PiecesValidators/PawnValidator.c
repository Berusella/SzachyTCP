#include <stdio.h>

#include "BoardData.h"
#include "MoveValidator.h"
#include "PieceValidators.h"

// 0 - valid, -1 - invalid promotion
int ValidatePawnPromotion(struct Move* nextMove, int player){
    int promotionRank = (player == 10) ? 7 : 0;
    if (nextMove->toNumber != promotionRank)
    {
        return (nextMove->piece == nextMove->toPiece) ? 0 : -1;
    }
    if (nextMove->toPiece < player + 2 || nextMove->toPiece > player + 5)
    {
        return -1;
    }

    return 0;

}

// 0 - valid, 1 - en passant, -1 - invalid
int ValidatePawnMove(struct Game* currentGame, struct Move* nextMove, int player, int enemy){
    int direction = (player == 10) ? 1 : -1;
    int startRow  = (player == 10) ? 1 : 6;
    int moveLength = (nextMove->toNumber - nextMove->fromNumber) * direction;
    int letterMove = nextMove->toLetter - nextMove->fromLetter;
    int target = currentGame->board[nextMove->toNumber][nextMove->toLetter];
    if (letterMove == 0)
    {
        if (moveLength == 1 && target == 0)
        {
            return 0;
        }
        if (moveLength == 2 && nextMove->fromNumber == startRow
            && currentGame->board[nextMove->fromNumber + direction][nextMove->fromLetter] == 0
            && target == 0)
        {
            return 0;
        }
        return -1;
    }

    if ((letterMove == 1 || letterMove == -1) && moveLength == 1)
    {
        if (IsEnemyPlayer(target, enemy))
        {
            return 0;
        }

        struct Move* last = currentGame->lastMove;
        if (target == 0 && last != NULL
            && last->piece == enemy + 1
            && (last->toNumber - last->fromNumber == 2 || last->toNumber - last->fromNumber == -2)
            && last->toLetter == nextMove->toLetter
            && last->toNumber == nextMove->fromNumber)
        {
            return 1;
        }
    }
    return -1;
}

int ValidatePawn(struct Game* currentGame, struct Move* nextMove, int player, int enemy){
    return (ValidatePawnPromotion(nextMove, player) == -1) ? -1 : ValidatePawnMove(currentGame, nextMove, player, enemy);
}
