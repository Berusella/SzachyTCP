#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <netinet/in.h>
#include <arpa/inet.h>

//10 - white, 20-black
//1 - pawn, 2 - 

struct Game{
    struct Game previous;

    int player1;
    int player2;


    struct Game *next;
};

struct BoardState{
    char 
}

int main(int argc, char *argv[])
{
    struct sockaddr_in serverAddr;
    memset(&serverAddr, 0, sizeof(serverAddr));

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    serverAddr.sin_port = htons(6767);

    int gameSocket = socket(AF_INET, SOCK_STREAM, 0);
    int playerWhite, playerBlack;

    if (bind(gameSocket, (struct sockaddr *) &serverAddr, sizeof(serverAddr)) == -1){
        perror("Bind error");
        exit(EXIT_FAILURE);
    }

    fd_set all, awiating;
    fd_set games [10][2]; 
    FD_ZERO(&all);
    FD_ZERO(&awiating);
    FD_SET(gameSocket, &all);
    int maxfd = gameSocket;

    if (listen(gameSocket, 10) == -1) {
        perror("listen failed");
        close(gameSocket);
        exit(EXIT_FAILURE);
    }


}

int PlayerManager(fd_set all, fd_set players, int* white, int* black){
    for (;;)
    {
        select(gameso)
    }
    
}