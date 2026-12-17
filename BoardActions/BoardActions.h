#ifndef BOARD_ACTIONS_H
#define BOARD_ACTIONS_H

#include "BoardData.h"

void clearBoard(int board[8][8]);
void setUpPices(int board[8][8], int color, int pawnsRow, int figuresRow);
void setUpBoard(int board[8][8]);
void applyMove(int board[8][8], struct Move* move, int moveType);

#endif