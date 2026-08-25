#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define LINHAS 4
#define COLUNAS 4
#define MOVIMENTOS_EMBARALHAMENTO 1000

void limparTela(void);
void pausar(void);
void descartarLinha(void);
void trocar(int *a, int *b);
void inicializarTabuleiro(int tabuleiro[LINHAS][COLUNAS]);
void encontrarVazio(const int tabuleiro[LINHAS][COLUNAS],
                    int *linhaVazia, int *colunaVazia);
int tentarMover(int tabuleiro[LINHAS][COLUNAS],
                int *linhaVazia, int *colunaVazia,
                int dLinha, int dColuna);
void embaralharTabuleiro(int tabuleiro[LINHAS][COLUNAS]);
int verificarVitoria(const int tabuleiro[LINHAS][COLUNAS]);
void imprimirTabuleiro(const int tabuleiro[LINHAS][COLUNAS]);
void mostrarMenu(void);
void mostrarInstrucoes(void);
void iniciarJogo(void);

int main(void) {
    int escolha = 0;

    srand((unsigned int)time(NULL));

    do {
        mostrarMenu();
        printf("Sua escolha: ");

        if (scanf("%d", &escolha) != 1) {
            escolha = 0;
        }
        descartarLinha();

        switch (escolha) {
            case 1:
                iniciarJogo();
                break;
            case 2:
                mostrarInstrucoes();
                break;
            case 3:
                printf("\nObrigado por jogar!\n");
                break;
            default:
                printf("\nOpção inválida.\n");
                pausar();
        }
    } while (escolha != 3);

    return 0;
}

void limparTela(void) {
    /* Sequência ANSI aceita por terminais modernos (Linux, macOS e Windows). */
    printf("\033[2J\033[H");
    fflush(stdout);
}

void descartarLinha(void) {
    int caractere;
    while ((caractere = getchar()) != '\n' && caractere != EOF) {
        /* Descarta o restante da linha. */
    }
}

void pausar(void) {
    printf("Pressione Enter para continuar...");
    fflush(stdout);
    descartarLinha();
}

void iniciarJogo(void) {
    int tabuleiro[LINHAS][COLUNAS];
    int linhaVazia;
    int colunaVazia;
    char comando;

    inicializarTabuleiro(tabuleiro);
    embaralharTabuleiro(tabuleiro);
    encontrarVazio(tabuleiro, &linhaVazia, &colunaVazia);

    for (;;) {
        limparTela();
        printf("Resolva o Quebra-Cabeça!\n\n");
        imprimirTabuleiro(tabuleiro);

        if (verificarVitoria(tabuleiro)) {
            printf("\nParabéns! Você venceu!\n");
            pausar();
            return;
        }

        printf("\nW = cima | S = baixo | A = esquerda | D = direita | Q = sair\n");
        printf("Comando: ");

        if (scanf(" %c", &comando) != 1) {
            descartarLinha();
            continue;
        }
        descartarLinha();

        switch (comando) {
            case 'w': case 'W':
                tentarMover(tabuleiro, &linhaVazia, &colunaVazia, 1, 0);
                break;
            case 's': case 'S':
                tentarMover(tabuleiro, &linhaVazia, &colunaVazia, -1, 0);
                break;
            case 'a': case 'A':
                tentarMover(tabuleiro, &linhaVazia, &colunaVazia, 0, 1);
                break;
            case 'd': case 'D':
                tentarMover(tabuleiro, &linhaVazia, &colunaVazia, 0, -1);
                break;
            case 'q': case 'Q':
                return;
            default:
                break;
        }
    }
}

int tentarMover(int tabuleiro[LINHAS][COLUNAS],
                int *linhaVazia, int *colunaVazia,
                int dLinha, int dColuna) {
    int pecaLinha = *linhaVazia + dLinha;
    int pecaColuna = *colunaVazia + dColuna;

    if (pecaLinha < 0 || pecaLinha >= LINHAS ||
        pecaColuna < 0 || pecaColuna >= COLUNAS) {
        return 0;
    }

    trocar(&tabuleiro[*linhaVazia][*colunaVazia],
           &tabuleiro[pecaLinha][pecaColuna]);
    *linhaVazia = pecaLinha;
    *colunaVazia = pecaColuna;
    return 1;
}

void embaralharTabuleiro(int tabuleiro[LINHAS][COLUNAS]) {
    int linhaVazia;
    int colunaVazia;
    int i;

    encontrarVazio(tabuleiro, &linhaVazia, &colunaVazia);

    for (i = 0; i < MOVIMENTOS_EMBARALHAMENTO; ++i) {
        int direcao = rand() % 4;
        int dLinha = 0;
        int dColuna = 0;

        if (direcao == 0) dLinha = -1;
        else if (direcao == 1) dLinha = 1;
        else if (direcao == 2) dColuna = -1;
        else dColuna = 1;

        tentarMover(tabuleiro, &linhaVazia, &colunaVazia, dLinha, dColuna);
    }

    /* Evita começar por acaso com o tabuleiro já resolvido. */
    if (verificarVitoria(tabuleiro)) {
        tentarMover(tabuleiro, &linhaVazia, &colunaVazia, -1, 0);
    }
}

int verificarVitoria(const int tabuleiro[LINHAS][COLUNAS]) {
    int i;
    int j;
    int esperado = 1;

    for (i = 0; i < LINHAS; ++i) {
        for (j = 0; j < COLUNAS; ++j) {
            if (i == LINHAS - 1 && j == COLUNAS - 1) {
                return tabuleiro[i][j] == 0;
            }
            if (tabuleiro[i][j] != esperado) {
                return 0;
            }
            ++esperado;
        }
    }
    return 1;
}

void imprimirTabuleiro(const int tabuleiro[LINHAS][COLUNAS]) {
    int i;
    int j;

    printf("---------------------\n");
    for (i = 0; i < LINHAS; ++i) {
        printf("|");
        for (j = 0; j < COLUNAS; ++j) {
            if (tabuleiro[i][j] == 0) {
                printf("    |");
            } else {
                printf(" %2d |", tabuleiro[i][j]);
            }
        }
        printf("\n---------------------\n");
    }
}

void mostrarMenu(void) {
    limparTela();
    printf("=====================================\n");
    printf("=       QUEBRA-CABEÇA DE 15         =\n");
    printf("=====================================\n\n");
    printf("1. Iniciar jogo\n");
    printf("2. Instruções\n");
    printf("3. Sair\n\n");
}

void mostrarInstrucoes(void) {
    limparTela();
    printf("Organize os números de 1 a 15 em ordem crescente.\n\n");
    printf("Use W, A, S e D, seguidos de Enter, para mover as peças.\n");
    printf("Use Q para abandonar a partida e voltar ao menu.\n\n");
    pausar();
}

void inicializarTabuleiro(int tabuleiro[LINHAS][COLUNAS]) {
    int i;
    int j;
    int numero = 1;

    for (i = 0; i < LINHAS; ++i) {
        for (j = 0; j < COLUNAS; ++j) {
            tabuleiro[i][j] = numero++;
        }
    }
    tabuleiro[LINHAS - 1][COLUNAS - 1] = 0;
}

void encontrarVazio(const int tabuleiro[LINHAS][COLUNAS],
                    int *linhaVazia, int *colunaVazia) {
    int i;
    int j;

    for (i = 0; i < LINHAS; ++i) {
        for (j = 0; j < COLUNAS; ++j) {
            if (tabuleiro[i][j] == 0) {
                *linhaVazia = i;
                *colunaVazia = j;
                return;
            }
        }
    }
}

void trocar(int *a, int *b) {
    int temporario = *a;
    *a = *b;
    *b = temporario;
}
