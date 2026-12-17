#ifndef PIECE_VALIDATORS_H
#define PIECE_VALIDATORS_H

#include "BoardData.h"

int ValidatePawnPromotion(struct Move* nextMove, int player);
int ValidatePawnMove(struct Game* currentGame, struct Move* nextMove, int player, int enemy);
int ValidatePawn(struct Game* currentGame, struct Move* nextMove, int player, int enemy);
int ValidateRook(struct Game* currentGame, struct Move* nextMove);
int ValidateKnight(struct Move* nextMove);
int ValidateBishop(struct Game* currentGame, struct Move* nextMove);
int ValidateQueen(struct Game* currentGame, struct Move* nextMove);
int ValidateKingMove(struct Move* nextMove);
int ValidateCastling(struct Game* currentGame, struct Move* nextMove, int player, int enemy);

#endif
