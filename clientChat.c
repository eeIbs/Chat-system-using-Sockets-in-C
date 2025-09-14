#include <stdio.h>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <string.h>
#include <conio.h>

void errorMes(char *error){
    printf("Error: %s : %d\n", error, WSAGetLastError());
    exit(1);
}

int main(int argc, char *argv[]){

    WSADATA wsadata;
    SOCKET chatClientSock;
    struct sockaddr_in chatServAddr;
    char sendMes[100] = "";
    char recvMes[100] = "";
    unsigned int msgLen;
    unsigned int chatServPort;
    fd_set readfds;
    struct timeval tv;

    if(WSAStartup(MAKEWORD(2, 2), &wsadata) != 0){
        errorMes("WSAStartup error\n");
    }

    if(argc < 1){
        printf("Correct way to use: %s <localhost or IP address>\n", argv[0]);
    }

    char password[] = "chat69";
    char passwordInput[10] = "";
    printf("Enter password to connect\n");
    fgets(passwordInput, sizeof(passwordInput), stdin);
    passwordInput[strcspn(passwordInput, "\n")] = '\0';
    if(strcmp(passwordInput, password) != 0){
        printf("Wrong password\n");
        exit(1);
    }

    chatClientSock = socket(PF_INET, SOCK_STREAM, IPPROTO_TCP);
    if(chatClientSock == INVALID_SOCKET){
        errorMes("socket() error");
    }

    chatServPort = 5000;

    memset(&chatServAddr, 0, sizeof(chatServAddr));
    chatServAddr.sin_family = AF_INET;
    chatServAddr.sin_addr.s_addr = inet_addr(argv[1]);
    chatServAddr.sin_port = htons(chatServPort);

    if(connect(chatClientSock, (struct sockaddr *) &chatServAddr, sizeof(chatServAddr)) == SOCKET_ERROR){
        errorMes("connect() error");
    }
    printf("Connection estabilished");
    
    char quit[] = "forcequit";
    while(1){
        
        FD_ZERO(&readfds);
        FD_SET(chatClientSock, &readfds);

        tv.tv_sec = 0;
        tv.tv_usec = 10000;

        int selectResult = select(0, &readfds, NULL, NULL, &tv);

        if(_kbhit()){

            fgets(sendMes, sizeof(sendMes), stdin);
            if(strlen(sendMes) > 99){
                printf("Message length exceeds 100");
            }
            else{
                sendMes[strcspn(sendMes, "\n")] = '\0';
            }
                
            if(strstr(sendMes, quit) != NULL){
                closesocket(chatClientSock);
                WSACleanup();
                exit(0);
            }

            msgLen = strlen(sendMes);

            if(send(chatClientSock, sendMes, msgLen, 0) == SOCKET_ERROR){
                errorMes("send() error");
            }
                
        }

        if(selectResult > 0){
            if(FD_ISSET(chatClientSock, &readfds)){

                int bytesRecv = recv(chatClientSock, recvMes, sizeof(recvMes)-1, 0);

                if(bytesRecv == SOCKET_ERROR){
                    errorMes("recv() error");    
                }

                if(bytesRecv == 0){
                    continue;
                }
            
                recvMes[bytesRecv] = '\0';
                printf("[Server]: %s\n", recvMes);
            }

            
        }
    
    }
    closesocket(chatClientSock);
    WSACleanup();
    exit(0);
}