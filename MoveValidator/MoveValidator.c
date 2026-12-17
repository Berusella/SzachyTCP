#include <stdio.h>

#include "BoardData.h"
#include "BoardActions.h"
#include "MoveValidator.h"
#include "PieceValidators.h"

int GetPlayerKing(int board[8][8], int player, int *i, int *j){
    int king = player + 6;
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            if (board[row][col] == king)
            {
                *i = row;
                *j = col;
                return 0;
            }
        }
    }
    return -2;
}

// 1 enemy, 0 - own piece
int IsEnemyPlayer(int attackedPiece, int enemy){
    int outcome = attackedPiece - enemy;
    if (outcome > 0 && outcome < 10)
    {
        return 1;
    }
    return 0;
}

int ValidateNoMove(struct Move* nextMove){
    return (nextMove->fromLetter == nextMove->toLetter && nextMove-> fromNumber == nextMove->toNumber) ? -1 : 0;
}


int ValidateTarget(struct Game* currentGame, struct Move* nextMove, int player){
    return (IsEnemyPlayer(currentGame->board[nextMove->toNumber][nextMove->toLetter], player)) ? -1 : 0;
}


int ValidateFromBoundries(struct Move* nextMove){
    if ((nextMove->fromNumber > 7 || nextMove ->fromNumber < 0) || (nextMove->fromLetter > 7 || nextMove -> fromLetter < 0))
    {
        return -1;
    }
    return 0;
}

int ValidateToBoundries(struct Move* nextMove){
    if ((nextMove->toNumber > 7 || nextMove ->toNumber < 0) || (nextMove->toLetter > 7 || nextMove -> toLetter < 0))
    {
        return -1;
    }
    return 0;
}

int ValidateBoundires(struct Move* nextMove){
    return (ValidateToBoundries(nextMove) == 0 && ValidateFromBoundries(nextMove) == 0) ? 0 : -1;     
}

int ValidatePieceMove(struct Game* game, struct Move* move, int player, int enemy){
    switch (move->piece - player)
    {
        case 1: return ValidatePawnMove(game, move, player, enemy);
        case 2: return ValidateRook(game, move);
        case 3: return ValidateKnight(move);
        case 4: return ValidateBishop(game, move);
        case 5: return ValidateQueen(game, move);
        case 6: return ValidateKingMove(move);
    }
    return -1;
}

int IsSquareAttacked(struct Game* game, int number, int letter, int attacker, int defender){
    for (int row = 0; row < 8; row++)
    {
        for (int col = 0; col < 8; col++)
        {
            int piece = game->board[row][col];
            if (!IsEnemyPlayer(piece, attacker))
            {
                continue;
            }
            struct Move attack = {0};
            attack.fromLetter = col;
            attack.fromNumber = row;
            attack.piece = piece;
            attack.toLetter = letter;
            attack.toNumber = number;
            attack.toPiece = piece;
            if (ValidatePieceMove(game, &attack, attacker, defender) != -1)
            {
                return 1;
            }
        }
    }
    return 0;
}

int ValidateKingSafety(struct Game* stagedGame, int player, int enemy){
    int kingI, kingJ;
    if (GetPlayerKing(stagedGame->board, player, &kingI, &kingJ) != 0)
    {
        return -2;
    }
    return IsSquareAttacked(stagedGame, kingI, kingJ, enemy, player) ? -1 : 0;
}


int Validate(struct Game* currentGame, struct Move* nextMove, int player, int enemy){
    if (ValidateBoundires(nextMove) != 0)
    {
        return -1;
    }
    int pieceType = nextMove->piece - player;
    if (pieceType < 1 || pieceType > 6)
    {
        return -1;
    }
    if (currentGame->board[nextMove->fromNumber][nextMove->fromLetter] != nextMove->piece)
    {
        return -1;
    }
    if (ValidateNoMove(nextMove) != 0 || ValidateTarget(currentGame, nextMove, player) != 0)
    {
        return -1;
    }
    if (pieceType == 1)
    {
        if (ValidatePawnPromotion(nextMove, player) != 0)
        {
            return -1;
        }
    }
    else if (nextMove->toPiece != nextMove->piece)
    {
        return -1;
    }
    int moveType = ValidatePieceMove(currentGame, nextMove, player, enemy);
    if (moveType == -1 && pieceType == 6)
    {
        moveType = ValidateCastling(currentGame, nextMove, player, enemy);
    }
    if (moveType < 0)
    {
        return -1;
    }
    struct Game stagedGame = *currentGame;
    applyMove(stagedGame.board, nextMove, moveType);
    int kingSafety = ValidateKingSafety(&stagedGame, player, enemy);
    if (kingSafety != 0)
    {
        return kingSafety;
    }
    return moveType;
}
