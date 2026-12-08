//10 - white, 20-black
//1 - pawn, 2 - rook, 3- knight, 4 - bishop, 5 - queen, 6 - king
//16 - white king

#include "BoardActions.h"

void clearBoard(int board[8][8]){
    for (int i = 0; i < 8; i++)
    {
        for (int j = 0; j < 8; j++)
        {
            board[i][j] = 0;
        }   
    }
    
}
void setUpPices(int board[8][8], int color, int pawnsRow, int figuresRow){
    int pawn = color+1;
    for (int i = 0; i < 8; i++)
    {
        board[pawnsRow][i] = pawn;
    }
    //rooks
    board[figuresRow][0] = color+2;
    board[figuresRow][7] = color+2;
    //knights
    board[figuresRow][1] = color+3;
    board[figuresRow][6] = color+3;
    //bishops
    board[figuresRow][2] = color+4;
    board[figuresRow][5] = color+4;
    //queen
    board[figuresRow][3] = color+5;
    //king
    board[figuresRow][4] = color+6;
}

void setUpBoard(int board[8][8]){
    clearBoard(board);
    setUpPices(board, 10, 1, 0);
    setUpPices(board, 20, 6, 7);
}