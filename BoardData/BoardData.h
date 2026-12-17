#ifndef BOARD_DATA_H
#define BOARD_DATA_H

struct Game{
    struct Game *previous;

    //fds
    int player1;
    int player2;
    //rows, colums
    int board[8][8];

    int currentTurnPlayer;

    int bCheck, wCheck;
    int wKingMoved, wRookAMoved, wRookHMoved;
    int bKingMoved, bRookAMoved, bRookHMoved;
    
    struct Move *firstMove, *lastMove;
    struct Game *next;
};

struct Move{
    struct Move *previous;
    int fromLetter, fromNumber, piece;
    int toLetter, toNumber, toPiece;
    struct Move *next;
};

#endif