#include <stdio.h>

#include "BoardData.h"

int IsSquareAttacked(struct Game* game, int number, int letter, int attacker, int defender);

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

int ValidateQueen(struct Game* currentGame, struct Move* nextMove){
    return (ValidateBishop(currentGame, nextMove) == 0 || ValidateRook(currentGame,nextMove) == 0) ? 0 : -1;
    
}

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

int ValidateNoMove(struct Move* nextMove){
    return (nextMove->fromLetter == nextMove->toLetter && nextMove-> fromNumber == nextMove->toNumber) ? -1 : 0;
}


int ValidateTarget(struct Game* currentGame, struct Move* nextMove, int player){
    return (IsEnemyPlayer(currentGame->board[nextMove->toNumber][nextMove->toLetter], player)) ? -1 : 0;
}


int ValidateBoundires(struct Move* nextMove){
    if ((nextMove->toNumber > 7 || nextMove ->toNumber < 0) || (nextMove->toLetter > 7 || nextMove -> toLetter < 0))
    {
        return -1;
    }
    return 0;
    
}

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
    int (*currentBoard)[8]= (currentGame->board); 
    int playerCheck = (nextMove->piece) - player;
    if (playerCheck < 1 || playerCheck > 6)
    {
        return -1;
    }
    if (currentBoard[nextMove->fromNumber][nextMove->fromLetter] != nextMove->piece)
    {
        return -1;
    }
    int kingI,kingJ;
    if (GetPlayerKing(currentBoard, player, &kingI,&kingJ) == -2)
    {
        return -2;
    }

    return 0;
} 