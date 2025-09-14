#include <stdio.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <string.h>
#include <windows.h>
#include <conio.h>

#pragma comment(lib, "ws2_32.lib")

void errorMes(char *error){
    int errorcode = WSAGetLastError();
    printf("%s : %d\n", error, errorcode);
    exit(1);
}

int main(int argc, char *argv[]){
    WSADATA wsadata;
    SOCKET servSock;
    struct sockaddr_in servAddr;
    char recvMes[100];
    short echoServPort = 5000;
    struct sockaddr_in clientAddr;
    unsigned int msgLen;
    char sendMes[100] = "";
    fd_set readfds;
    struct timeval tv;


    if(WSAStartup(MAKEWORD(2, 2), &wsadata) != 0){
        errorMes("WSAStartup() error: ");
    }

    servSock = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(servSock == INVALID_SOCKET){
        errorMes("Socket() error: ");
    }

    memset(&servAddr, 0, sizeof(servAddr));
    servAddr.sin_family = AF_INET;
    servAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    servAddr.sin_port =  htons(echoServPort);

    if(bind(servSock, (struct sockaddr *) &servAddr, sizeof(servAddr)) == SOCKET_ERROR){
        errorMes("bind() error: ");
    }

    if(listen(servSock, 5) == SOCKET_ERROR){
        errorMes("listen() error: ");
    }

    while(1){


        SOCKET chatClientSock;
        int clntLen = sizeof(clientAddr);

        chatClientSock = accept(servSock, (struct sockaddr *) &clientAddr, &clntLen);
        if(chatClientSock == INVALID_SOCKET){
            errorMes("accept() error: ");
        }

        char clientIP[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &(clientAddr.sin_addr), clientIP, INET_ADDRSTRLEN);

        printf("Client %s connected\n", clientIP);  


        char quit[] = "forcequit";
        while(1){

            FD_ZERO(&readfds);
            FD_SET(chatClientSock, &readfds);

            tv.tv_sec = 0;
            tv.tv_usec = 10000;

            int selectResult = select(0, &readfds, NULL, NULL, &tv);
            if(_kbhit()){

                fgets(sendMes, sizeof(sendMes), stdin);
                sendMes[strcspn(sendMes, "\n")] = '\0';

                if(strstr(sendMes, quit) != NULL){
                    closesocket(servSock);
                    WSACleanup();
                    exit(0);
                }

                msgLen = strlen(sendMes);

                if(send(chatClientSock, sendMes, msgLen, 0) == SOCKET_ERROR){
                    errorMes("send() error");
                }

                
            }



            if(selectResult > 0){
                FD_ISSET(chatClientSock, &readfds);

                int bytesRecv = recv(chatClientSock, recvMes, sizeof(recvMes)-1, 0);

                if(bytesRecv == SOCKET_ERROR){
                    errorMes("recv() error");    
                }

                if(bytesRecv == 0){
                    continue;
                }
            
                recvMes[bytesRecv] = '\0';
                printf("[Client %s]: %s\n", clientIP, recvMes);
            }

        }

    }
}