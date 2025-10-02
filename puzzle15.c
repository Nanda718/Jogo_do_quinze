
#include <stdio.h>   // Para funções de entrada e saída padrão (printf, scanf)
#include <stdlib.h>  // Para funções gerais como alocação de memória e números aleatórios (rand, srand)
#include <time.h>    // Para inicializar o gerador de números aleatórios com o tempo atual (time)
#include <windows.h> // Para funções específicas do console do Windows (acentuação, limpeza de tela)
#include <conio.h>   // Para a função _getch(), que captura uma tecla sem precisar de "Enter"

// --- CONSTANTES GLOBAIS ---
// Define as dimensões do tabuleiro para facilitar a manutenção
#define LINHAS 4
#define COLUNAS 4

// Define os códigos das teclas de seta para deixar o código mais legível
#define TECLA_ESTENDIDA 224 // Primeiro código retornado por _getch() para teclas especiais
#define SETA_CIMA 72
#define SETA_BAIXO 80
#define SETA_ESQUERDA 75
#define SETA_DIREITA 77

// --- PROTÓTIPOS DAS FUNÇÕES ---
// Declara todas as funções que serão usadas no programa.
// O uso de 'const' indica que a função não modificará o tabuleiro.

void limparTela();
void tentarMover(int tabuleiro[LINHAS][COLUNAS], int* linhaVazia, int* colunaVazia, int dLinha, int dColuna);
void imprimirTabuleiro(const int tabuleiro[LINHAS][COLUNAS]);
int verificarVitoria(const int tabuleiro[LINHAS][COLUNAS]);
void encontrarVazio(const int tabuleiro[LINHAS][COLUNAS], int *linhaVazia, int *colunaVazia);
void mostrarMenu();
void mostrarInstrucoes();
void iniciarJogo();
void inicializarTabuleiro(int tabuleiro[LINHAS][COLUNAS]);
void embaralharTabuleiro(int tabuleiro[LINHAS][COLUNAS]);
void trocar(int *a, int *b);

// Variável global para armazenar o "handle" do console, para não precisar pegá-lo repetidamente.
HANDLE hConsole;

// --- FUNÇÃO PRINCIPAL ---
int main() {
    // Configura o console do Windows para exibir corretamente caracteres em UTF-8 (acentos, ç).
    SetConsoleOutputCP(65001);
    
    // Pega o "handle" (identificador) do console para podermos manipulá-lo depois.
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    
    // Inicializa o gerador de números aleatórios usando o tempo atual como semente.
    // Isso garante que o embaralhamento seja diferente a cada execução.
    srand(time(NULL));

    int escolha; // Variável para armazenar a opção do menu escolhida pelo usuário.

    // Loop principal do menu. Continua executando até o usuário escolher a opção 3 (Sair).
    do {
        mostrarMenu();
        printf("Sua escolha: ");
        
        // Valida a entrada para garantir que o usuário digitou um número.
        if (scanf("%d", &escolha) != 1) {
            escolha = 0; // Se a entrada for inválida (ex: uma letra), define uma escolha padrão.
            while(getchar() != '\n'); // Limpa o buffer de entrada para evitar loops infinitos.
        }

        // Executa uma ação com base na escolha do usuário.
        switch (escolha) {
            case 1: iniciarJogo(); break;
            case 2: mostrarInstrucoes(); break;
            case 3: printf("\nObrigado por jogar! Finalizando o sistema...\n"); break;
            default:
                printf("\nOpção inválida! Pressione qualquer tecla para tentar novamente.\n");
                _getch();
                break;
        }
    } while (escolha != 3);

    return 0; // Retorna 0 para indicar que o programa terminou com sucesso.
}

// --- FUNÇÕES DO JOGO ---

/**
 * @brief Limpa a tela do console de forma eficiente, sem piscar.
 * Move o cursor para a posição (0,0) e sobrescreve o conteúdo anterior.
 */
void limparTela() {
    COORD coordScreen = { 0, 0 }; // Define as coordenadas para o topo esquerdo.
    SetConsoleCursorPosition(hConsole, coordScreen); // Move o cursor do console.
}

/**
 * @brief Função principal que gerencia uma partida do jogo.
 */
void iniciarJogo() {
    int tabuleiro[LINHAS][COLUNAS];
    int linhaVazia, colunaVazia; // Variáveis para rastrear a posição do espaço vazio.

    inicializarTabuleiro(tabuleiro);
    embaralharTabuleiro(tabuleiro);

    // Encontra a posição inicial do espaço vazio para que possamos rastreá-la
    // durante o jogo, sem precisar procurar pelo tabuleiro a cada movimento.
    encontrarVazio(tabuleiro, &linhaVazia, &colunaVazia);

    // Loop principal do jogo, continua até o quebra-cabeça ser resolvido.
    while (1) {
        limparTela();
        printf("Resolva o Quebra-Cabeça!\n\n");
        imprimirTabuleiro(tabuleiro);

        // Verifica se o jogador venceu.
        if (verificarVitoria(tabuleiro)) {
            printf("\n\nPARABÉNS! Você venceu!\n");
            printf("Pressione qualquer tecla para voltar ao menu...");
            _getch();
            break; // Sai do loop do jogo.
        }
        
        printf("\nUse as SETAS para mover: ");
        int tecla = _getch(); // Captura a entrada do teclado.

        // Teclas de seta retornam dois códigos. O primeiro é 224.
        if (tecla == TECLA_ESTENDIDA) {
            tecla = _getch(); // Captura o segundo código, que identifica a seta.
            
            // Centraliza a lógica de movimento em uma única função.
            switch (tecla) {
                case SETA_CIMA:     tentarMover(tabuleiro, &linhaVazia, &colunaVazia, 1, 0);  break;
                case SETA_BAIXO:    tentarMover(tabuleiro, &linhaVazia, &colunaVazia, -1, 0); break;
                case SETA_ESQUERDA: tentarMover(tabuleiro, &linhaVazia, &colunaVazia, 0, 1);  break;
                case SETA_DIREITA:  tentarMover(tabuleiro, &linhaVazia, &colunaVazia, 0, -1); break;
            }
        }
    }
}

/**
 * @brief Tenta mover uma peça para o espaço vazio.
 * @param tabuleiro O tabuleiro do jogo.
 * @param linhaVazia Ponteiro para a linha atual do espaço vazio.
 * @param colunaVazia Ponteiro para a coluna atual do espaço vazio.
 * @param dLinha Deslocamento na linha (-1 para cima, 1 para baixo).
 * @param dColuna Deslocamento na coluna (-1 para esquerda, 1 para direita).
 */
void tentarMover(int tabuleiro[LINHAS][COLUNAS], int* linhaVazia, int* colunaVazia, int dLinha, int dColuna) {
    // Calcula a posição da peça que queremos mover em relação ao espaço vazio.
    int pecaLinha = *linhaVazia + dLinha;
    int pecaColuna = *colunaVazia + dColuna;

    // Verifica se a posição da peça está dentro dos limites do tabuleiro.
    if (pecaLinha >= 0 && pecaLinha < LINHAS && pecaColuna >= 0 && pecaColuna < COLUNAS) {
        // Realiza a troca da peça com o espaço vazio.
        trocar(&tabuleiro[*linhaVazia][*colunaVazia], &tabuleiro[pecaLinha][pecaColuna]);
        
        // Atualiza as coordenadas do espaço vazio para sua nova posição.
        *linhaVazia = pecaLinha;
        *colunaVazia = pecaColuna;
    }
}

/**
 * @brief Embaralha o tabuleiro de forma que ele sempre tenha solução.
 * A estratégia é começar com o tabuleiro resolvido e realizar um grande
 * número de movimentos aleatórios válidos.
 */
void embaralharTabuleiro(int tabuleiro[LINHAS][COLUNAS]) {
    int linhaVazia, colunaVazia;
    encontrarVazio(tabuleiro, &linhaVazia, &colunaVazia);

    for (int i = 0; i < 1000; i++) {
        int dLinha = 0, dColuna = 0;
        int direcao = rand() % 4; // Escolhe uma direção aleatória (0-3).

        // Converte a direção em um deslocamento (delta).
        if (direcao == 0) dLinha = -1;      // Cima
        else if (direcao == 1) dLinha = 1;  // Baixo
        else if (direcao == 2) dColuna = -1;// Esquerda
        else dColuna = 1;                   // Direita

        // Usa a mesma função 'tentarMover' para garantir que cada passo do
        // embaralhamento seja um movimento válido.
        tentarMover(tabuleiro, &linhaVazia, &colunaVazia, dLinha, dColuna);
    }
}

/**
 * @brief Verifica se o tabuleiro está no estado de vitória.
 * @return 1 se venceu, 0 caso contrário.
 */
int verificarVitoria(const int tabuleiro[LINHAS][COLUNAS]) {
    int contador = 1;
    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            // Se for a última posição, ela deve ser o espaço vazio (0).
            if (i == LINHAS - 1 && j == COLUNAS - 1) {
                return (tabuleiro[i][j] == 0);
            }
            // Se qualquer número não estiver na sua posição correta, o jogo não acabou.
            if (tabuleiro[i][j] != contador++) {
                return 0; 
            }
        }
    }
    return 1; // Teoricamente nunca alcançado, mas garante o retorno.
}

// --- FUNÇÕES AUXILIARES E DE INTERFACE ---

/**
 * @brief Imprime o estado atual do tabuleiro no console.
 */
void imprimirTabuleiro(const int tabuleiro[LINHAS][COLUNAS]) {
    printf("---------------------\n");
    for (int i = 0; i < LINHAS; i++) {
        printf("|");
        for (int j = 0; j < COLUNAS; j++) {
            if (tabuleiro[i][j] == 0) {
                printf("    |"); // Imprime um espaço para a peça vazia.
            } else {
                printf(" %2d |", tabuleiro[i][j]); // Imprime o número formatado.
            }
        }
        printf("\n---------------------\n");
    }
}

/**
 * @brief Exibe o menu principal do jogo.
 */
void mostrarMenu() {
    system("cls"); // Usar system("cls") aqui é aceitável, pois é uma tela estática.
    printf("=====================================\n");
    printf("=      QUEBRA-CABEÇA DE 15      =\n");
    printf("=====================================\n");
    printf("\n");
    printf("1. Iniciar Jogo\n");
    printf("2. Instruções\n");
    printf("3. Sair\n");
    printf("\n");
}

/**
 * @brief Exibe a tela de instruções.
 */
void mostrarInstrucoes() {
    system("cls");
    printf("=====================================\n");
    printf("=           INSTRUÇÕES            =\n");
    printf("=====================================\n");
    printf("\n");
    printf("O objetivo do jogo é organizar os números de 1 a 15 em ordem crescente.\n");
    printf("\nUse as SETAS do teclado para mover as peças para o espaço vazio.\n");
    printf("\nO jogo termina quando o tabuleiro estiver resolvido.\n");
    printf("\n");
    printf("Pressione qualquer tecla para voltar ao menu...");
    _getch();
}

/**
 * @brief Preenche o tabuleiro com os números em ordem, no estado resolvido.
 */
void inicializarTabuleiro(int tabuleiro[LINHAS][COLUNAS]) {
    int contador = 1;
    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            tabuleiro[i][j] = contador++;
        }
    }
    // O último espaço é a peça vazia, representada por 0.
    tabuleiro[LINHAS - 1][COLUNAS - 1] = 0;
}

/**
 * @brief Encontra as coordenadas do espaço vazio (0) no tabuleiro.
 */
void encontrarVazio(const int tabuleiro[LINHAS][COLUNAS], int *linhaVazia, int *colunaVazia) {
    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            if (tabuleiro[i][j] == 0) {
                *linhaVazia = i;
                *colunaVazia = j;
                return; // Encerra a função assim que encontrar.
            }
        }
    }
}

/**
 * @brief Troca os valores de duas variáveis inteiras usando ponteiros.
 */
void trocar(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}