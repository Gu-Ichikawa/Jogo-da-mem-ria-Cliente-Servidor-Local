#include <winsock2.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>

#define PORT 44444
#define tam_buffer 1024
#define tam_tabuleiro 4

char tabuleiro[tam_tabuleiro][tam_tabuleiro];
int reveladas[tam_tabuleiro][tam_tabuleiro];
int pontos[2] = {0, 0};

void inicializa_tabuleiro() {
    char cartas[tam_tabuleiro * tam_tabuleiro / 2] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    int count[tam_tabuleiro * tam_tabuleiro / 2] = {0};

    srand(time(NULL));
    for (int i = 0; i < tam_tabuleiro; i++) {
        for (int j = 0; j < tam_tabuleiro; j++) {
            int index;
            do {
                index = rand() % (tam_tabuleiro * tam_tabuleiro / 2);
            } while (count[index] >= 2);
            tabuleiro[i][j] = cartas[index];
            count[index]++;
        }
    }

    for (int i = 0; i < tam_tabuleiro; i++) {
        for (int j = 0; j < tam_tabuleiro; j++) {
            reveladas[i][j] = 0;
        }
    }
}

int print_tabuleiro(SOCKET clientSocket) {
    char buffer[tam_buffer];
    snprintf(buffer, tam_buffer, "CLEAR_SCREEN\n");
    send(clientSocket, buffer, strlen(buffer), 0);

    snprintf(buffer, tam_buffer, "Tabuleiro:\n");
    send(clientSocket, buffer, strlen(buffer), 0);

    for (int i = 0; i < tam_tabuleiro; i++) {
        snprintf(buffer, tam_buffer, "%d: ", i);
        send(clientSocket, buffer, strlen(buffer), 0);
        for (int j = 0; j < tam_tabuleiro; j++) {
            if (reveladas[i][j]) {
                snprintf(buffer, tam_buffer, "%c ", tabuleiro[i][j]);
            } else {
                snprintf(buffer, tam_buffer, "* ");
            }
            send(clientSocket, buffer, strlen(buffer), 0);
        }
        snprintf(buffer, tam_buffer, "\n");
        send(clientSocket, buffer, strlen(buffer), 0);
	}
	return 0;
}
int mostra_tabuleiro(SOCKET clientSockets[2]) {
    for (int i = 0; i < 2; i++) {
        print_tabuleiro(clientSockets[i]);
    }
    return 0;
}

void mostra_pontos(SOCKET clientSockets[2]) {
    char buffer[tam_buffer];
    snprintf(buffer, tam_buffer, "Pontuacao:\nJogador 1: %d\nJogador 2: %d\n\n", pontos[0], pontos[1]);
    for (int i = 0; i < 2; i++) {
        send(clientSockets[i], buffer, strlen(buffer), 0);
    }
}

int troca_turno(SOCKET clientSocket, SOCKET clientSockets[2], int jogador) {
    char buffer[tam_buffer];
    int lin1, col1, lin2, col2;
    int entrada_correta;

    // Solicitar primeira carta
    while (1) {
        do {
            entrada_correta = 1; // Assume entrada válida até prova em contrário
            snprintf(buffer, tam_buffer, "Jogador %d, sua vez. Escolha uma carta (linha e coluna): ", jogador);
            send(clientSocket, buffer, strlen(buffer), 0);
            recv(clientSocket, buffer, tam_buffer, 0);

            // Verifica se a entrada tem o formato esperado
            if (sscanf(buffer, "%d %d", &lin1, &col1) != 2) {
                snprintf(buffer, tam_buffer, "Entrada invalida. Por favor, insira dois numeros separados por espaco.\n");
                send(clientSocket, buffer, strlen(buffer), 0);
                entrada_correta = 0;
            } else if (lin1 < 0 || lin1 >= tam_tabuleiro || col1 < 0 || col1 >= tam_tabuleiro) {
                snprintf(buffer, tam_buffer, "Coordenadas fora dos limites. Insira valores entre 0 e %d.\n", tam_tabuleiro - 1);
                send(clientSocket, buffer, strlen(buffer), 0);
                entrada_correta = 0;
            } else if (reveladas[lin1][col1]) {
                snprintf(buffer, tam_buffer, "Carta ja revelada. Escolha outra carta.\n");
                send(clientSocket, buffer, strlen(buffer), 0);
                entrada_correta = 0;
            }
        } while (!entrada_correta);
        reveladas[lin1][col1] = 1;
        // Enviar comando para limpar a tela
        snprintf(buffer, tam_buffer, "CLEAR_SCREEN");
        send(clientSocket, buffer, strlen(buffer), 0);
        mostra_tabuleiro(clientSockets);
        break;
    }

    // Solicitar segunda carta
    while (1) {
        do {
            entrada_correta = 1; // Assume entrada válida até prova em contrário
            snprintf(buffer, tam_buffer, "Escolha outra carta (linha e coluna): ");
            send(clientSocket, buffer, strlen(buffer), 0);
            recv(clientSocket, buffer, tam_buffer, 0);

            // Verifica se a entrada tem o formato esperado
            if (sscanf(buffer, "%d %d", &lin2, &col2) != 2) {
                snprintf(buffer, tam_buffer, "Entrada invalida. Por favor, insira dois numeros separados por espaco.\n");
                send(clientSocket, buffer, strlen(buffer), 0);
                entrada_correta = 0;
            } else if (lin2 < 0 || lin2 >= tam_tabuleiro || col2 < 0 || col2 >= tam_tabuleiro) {
                snprintf(buffer, tam_buffer, "Coordenadas fora dos limites. Insira valores entre 0 e %d.\n", tam_tabuleiro - 1);
                send(clientSocket, buffer, strlen(buffer), 0);
                entrada_correta = 0;
            } else if (reveladas[lin2][col2]) {
                snprintf(buffer, tam_buffer, "Carta ja revelada. Escolha outra carta.\n");
                send(clientSocket, buffer, strlen(buffer), 0);
                entrada_correta = 0;
            }
        } while (!entrada_correta);
        reveladas[lin2][col2] = 1;
        // Enviar comando para limpar a tela
        snprintf(buffer, tam_buffer, "CLEAR_SCREEN");
        send(clientSocket, buffer, strlen(buffer), 0);
        mostra_tabuleiro(clientSockets);
        break;
    }

    // Verificar se formou um par
    if (tabuleiro[lin1][col1] == tabuleiro[lin2][col2]) {
        snprintf(buffer, tam_buffer, "\nVoce encontrou um par!\n");
        send(clientSocket, buffer, strlen(buffer), 0);
        pontos[jogador - 1]++; // Adiciona um ponto ao jogador
        mostra_pontos(clientSockets);
        return 1; // Jogador continua jogando
    } else {
        snprintf(buffer, tam_buffer, "Nao e um par. Tente novamente.\n");
        send(clientSocket, buffer, strlen(buffer), 0);
        reveladas[lin1][col1] = 0;
        reveladas[lin2][col2] = 0;
 	return 0;
       }
}

int verifica_fim_jogo() {
    for (int i = 0; i < tam_tabuleiro; i++) {
        for (int j = 0; j < tam_tabuleiro; j++) {
            if (!reveladas[i][j]) {
                return 0; // Ainda há cartas a serem reveladas
            }
        }
    }
    return 1; // Todas as cartas foram reveladas
}

void anuncia_vencedor(SOCKET clientSockets[2]) {
    char buffer[tam_buffer];
    if (pontos[0] > pontos[1]) {
        snprintf(buffer, tam_buffer, "Jogador 1 e o vencedor com %d pontos!\n", pontos[0]);
    } else if (pontos[1] > pontos[0]) {
        snprintf(buffer, tam_buffer, "Jogador 2 e o vencedor com %d pontos!\n", pontos[1]);
    } else {
        snprintf(buffer, tam_buffer, "Empate! Ambos os jogadores tem %d pontos!\n", pontos[0]);
    }

    for (int i = 0; i < 2; i++) {
        send(clientSockets[i], buffer, strlen(buffer), 0);
    }
}

int main() {
    setlocale(LC_ALL, "Portuguese");
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        printf("WSAStartup falhou.\n");
        return 1;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (serverSocket == INVALID_SOCKET) {
        printf("Erro ao criar o socket do servidor.\n");
        WSACleanup();
        return 1;
    }

    struct sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(PORT);

    if (bind(serverSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        printf("Erro ao associar o socket.\n");
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    if (listen(serverSocket, SOMAXCONN) == SOCKET_ERROR) {
        printf("Erro ao colocar o socket em estado de escuta.\n");
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }
    printf("Servidor escutando na porta %d\n", PORT);

    SOCKET clientSockets[2];
    struct sockaddr_in clientAddr;
    int clientAddrSize = sizeof(clientAddr);

    // Aceitar duas conexões de cliente
    for (int i = 0; i < 2; i++) {
        clientSockets[i] = accept(serverSocket, (struct sockaddr*)&clientAddr, &clientAddrSize);
        if (clientSockets[i] == INVALID_SOCKET) {
            printf("Erro ao aceitar a conexao do jogador %d\n", i + 1);
            closesocket(serverSocket);
            WSACleanup();
            return 1;
        }
        printf("Jogador %d conectado.\n", i + 1);
    }

    inicializa_tabuleiro();
    int jogadorAtual = 0;
    printf("Jogo da memoria iniciado.\n");

    // Loop principal do jogo
    while (1) {
        mostra_tabuleiro(clientSockets);
        int parEncontrado = troca_turno(clientSockets[jogadorAtual], clientSockets, jogadorAtual + 1);
        if (!parEncontrado) {
            jogadorAtual = 1 - jogadorAtual; // Alterna entre 0 e 1
        }
        if (verifica_fim_jogo()) {
            anuncia_vencedor(clientSockets);

            char buffer[tam_buffer];
            snprintf(buffer, tam_buffer, "Fim do jogo! Deseja jogar novamente? (S/N): ");

            for (int i = 0; i < 2; i++) {
                send(clientSockets[i], buffer, strlen(buffer), 0);
            }

            // Receber resposta dos jogadores
            int jogaNovamente = 0;
            for (int i = 0; i < 2; i++) {
                memset(buffer, 0, tam_buffer); // Limpa o buffer antes de receber a resposta
                recv(clientSockets[i], buffer, tam_buffer, 0);
                if (buffer[0] == 'S' || buffer[0] == 's') {
                    jogaNovamente = 1;
                }
            }

            if (jogaNovamente) {
                pontos[0] = 0;
                pontos[1] = 0;
                inicializa_tabuleiro();
            } else {
                snprintf(buffer, tam_buffer, "Sessao encerrada. Ate a proxima!\n");
                for (int i = 0; i < 2; i++) {
                    send(clientSockets[i], buffer, strlen(buffer), 0);
                    closesocket(clientSockets[i]);
                }
                break; // Encerra o loop principal
            }
        }
    }

    // Fechar o socket do servidor aqui, depois que o jogo termina
    closesocket(serverSocket);
    WSACleanup();
    return 0;
}
