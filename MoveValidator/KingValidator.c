#include "BoardData.h"
#include "MoveValidator.h"
#include "PieceValidators.h"

int ValidateKingMove(struct Move* nextMove){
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
    if (lmove > 1 || nmove >1)
    {
        return -1;
    }
    return 0;
}

// 2 - valid and castle
int ValidateCastling(struct Game* currentGame, struct Move* nextMove, int player, int enemy){
    int rank = (player == 10) ? 0 : 7;
    int letterMove = nextMove->toLetter - nextMove->fromLetter;
    if (nextMove->fromNumber != rank || nextMove->toNumber != rank || nextMove->fromLetter != 4)
    {
        return -1;
    }
    if (letterMove != 2 && letterMove != -2)
    {
        return -1;
    }
    int direction = (letterMove > 0) ? 1 : -1;
    int rookLetter = (direction == 1) ? 7 : 0;
    int kingMoved = (player == 10) ? currentGame->wKingMoved : currentGame->bKingMoved;
    int rookMoved;
    if (player == 10)
    {
        rookMoved = (direction == 1) ? currentGame->wRookHMoved : currentGame->wRookAMoved;
    }
    else
    {
        rookMoved = (direction == 1) ? currentGame->bRookHMoved : currentGame->bRookAMoved;
    }
    if (kingMoved || rookMoved)
    {
        return -1;
    }
    if (currentGame->board[rank][4] != player + 6 || currentGame->board[rank][rookLetter] != player + 2)
    {
        return -1;
    }
    for (int letter = 4 + direction; letter != rookLetter; letter += direction)
    {
        if (currentGame->board[rank][letter] != 0)
        {
            return -1;
        }
    }
    if (IsSquareAttacked(currentGame, rank, 4, enemy, player))
    {
        return -1;
    }
    struct Game copy = *currentGame;
    copy.board[rank][4] = 0;
    copy.board[rank][4 + direction] = player + 6;
    if (IsSquareAttacked(&copy, rank, 4 + direction, enemy, player))
    {
        return -1;
    }
    return 2;
}
