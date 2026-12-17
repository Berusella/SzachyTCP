#ifndef MOVE_VALIDATOR_H
#define MOVE_VALIDATOR_H

#include "BoardData.h"

int GetPlayerKing(int board[8][8], int player, int *i, int *j);
int IsEnemyPlayer(int attackedPiece, int enemy);
int ValidateNoMove(struct Move* nextMove);
int ValidateTarget(struct Game* currentGame, struct Move* nextMove, int player);
int ValidateBoundires(struct Move* nextMove);
int ValidatePieceMove(struct Game* game, struct Move* move, int player, int enemy);
int IsSquareAttacked(struct Game* game, int number, int letter, int attacker, int defender);
int ValidateKingSafety(struct Game* stagedGame, int player, int enemy);
int Validate(struct Game* currentGame, struct Move* nextMove, int player, int enemy);

#endif
