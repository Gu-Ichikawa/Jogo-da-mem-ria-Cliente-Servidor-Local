#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <winsock2.h>
#include <locale.h>

#define PORT 44444
#define tam_buffer 1024

int main() {
    setlocale(LC_ALL, "Portuguese");
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    SOCKET clientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");
    serverAddr.sin_port = htons(PORT);

    if (connect(clientSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        printf("Erro ao conectar ao servidor.\n");
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }
    printf("Conectado ao servidor.\n");

    char buffer[tam_buffer];
    int bytesRecebidos;



    while (1) {
        bytesRecebidos = recv(clientSocket, buffer, tam_buffer - 1, 0);
        if (bytesRecebidos > 0) {
            buffer[bytesRecebidos] = '\0';
        // Verificar comando CLEAR_SCREEN
            if (strcmp(buffer, "CLEAR_SCREEN") == 0) {
                system("cls");
                continue; // Volta para o início do loop para a próxima mensagem
            }



            printf("%s", buffer);

            if (strstr(buffer, "Escolha uma carta") || strstr(buffer, "Escolha outra carta")) {
                fgets(buffer, tam_buffer, stdin);
                send(clientSocket, buffer, strlen(buffer), 0);
            }

            if (strstr(buffer, "Deseja jogar novamente? (S/N)") != NULL) {
                // Pergunta de jogar novamente recebida
                char resposta[tam_buffer];
                printf("Sua resposta: ");
                fgets(resposta, tam_buffer, stdin); // Captura a resposta do usuário
                send(clientSocket, resposta, strlen(resposta), 0); // Envia a resposta para o servidor
            }
        }
    }

    closesocket(clientSocket);
    WSACleanup();
    return 0;
}
