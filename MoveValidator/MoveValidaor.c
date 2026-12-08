#include "BoardData.h"

int validate(struct Game* currentGame, struct Move* nextMove, int player){
    int (*currentBoard)[8]= (currentGame->board); 
    int playerCheck = (nextMove->piece) - player;
    if (playerCheck > 10 || playerCheck < 0)
    {
        return 1;
    }
    int kingI,kingJ;
    if (GetPlayerKing(currentBoard, player, kingI,kingJ) == 1)
    {
        return 2;
    }
    


    
}

int GetPlayerKing(int board[8][8], int player, int i, int j){
    int king = player + 6;
    for (i = 0; i < 8; i++)
    {
        for (j = 0; j < 8; j++)
        {
            if (board[i][j] = king)
                return 0;
        }   
    }
    return 1;
}

int ValidatePawn(struct Game* currentGame, struct Move* nextMove, int player){
    int moveLength = nextMove->toNumber - nextMove->fromNumber > 0;
    if(moveLength < 0 || moveLength > 2)
    {
        return 1;
    }
    if(moveLength == 2 && ((nextMove->fromNumber != 1 || nextMove->fromNumber != 6)|| nextMove->fromLetter != nextMove->toLetter)){
        return 1;
    }
    int letterMove = nextMove->toLetter - nextMove->fromLetter;
    if(letterMove >1 || letterMove < -1)
    {
        return 1;
    }
    if (letterMove == 0)
    {
        for (int i = nextMove->fromNumber+1; i <= nextMove->toNumber; i++)
        {
            if (currentGame->board[i][nextMove->fromLetter] != 0)
            {
                return 1;
            }
        }
        
    }
}