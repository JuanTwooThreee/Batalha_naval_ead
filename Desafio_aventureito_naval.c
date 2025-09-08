#include <stdio.h>

#define TAMANHO_TABULEIRO 10
#define TAMANHO_NAVIO 3
#define AGUA 0
#define NAVIO 3

// Função para inicializar o tabuleiro com água 
void inicializarTabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro[i][j] = AGUA;
        }
    }
}


int posicaoValida(int linha, int coluna) {
    return (linha >= 0 && linha < TAMANHO_TABULEIRO && 
            coluna >= 0 && coluna < TAMANHO_TABULEIRO);
}

// Função para verificar se há sobreposição 
int verificarSobreposicao(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
                          int linha, int coluna, char orientacao) {
    if (orientacao == 'H') { 
        for (int i = 0; i < TAMANHO_NAVIO; i++) {
            if (tabuleiro[linha][coluna + i] == NAVIO) {
                return 1;
            }
        }
    } 
    else if (orientacao == 'V') { 
        for (int i = 0; i < TAMANHO_NAVIO; i++) {
            if (tabuleiro[linha + i][coluna] == NAVIO) {
                return 1;
            }
        }
    }
    else if (orientacao == 'D') { 
        for (int i = 0; i < TAMANHO_NAVIO; i++) {
            if (tabuleiro[linha + i][coluna + i] == NAVIO) {
                return 1;
            }
        }
    }
    else if (orientacao == 'd') { 
        for (int i = 0; i < TAMANHO_NAVIO; i++) {
            if (tabuleiro[linha + i][coluna - i] == NAVIO) {
                return 1;
            }
        }
    }
    return 0;
}

// Função para posicionar navio horizontal
int posicionarNavioHorizontal(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
                              int linha, int coluna) {
    
    if (coluna + TAMANHO_NAVIO > TAMANHO_TABULEIRO) {
        printf("Erro: Navio horizontal não cabe na posição (%d,%d)\n", linha, coluna);
        return 0;
    }
    
    
    if (verificarSobreposicao(tabuleiro, linha, coluna, 'H')) {
        printf("Erro: Navio horizontal se sobrepõe a outro navio na posição (%d,%d)\n", linha, coluna);
        return 0;
    }
    
    
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        tabuleiro[linha][coluna + i] = NAVIO;
    }
    
    return 1;
}

// Função para posicionar navio vertical 
int posicionarNavioVertical(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
                            int linha, int coluna) {
    
    if (linha + TAMANHO_NAVIO > TAMANHO_TABULEIRO) {
        printf("Erro: Navio vertical não cabe na posição (%d,%d)\n", linha, coluna);
        return 0;
    }
    
    
    if (verificarSobreposicao(tabuleiro, linha, coluna, 'V')) {
        printf("Erro: Navio vertical se sobrepõe a outro navio na posição (%d,%d)\n", linha, coluna);
        return 0;
    }
    
   
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        tabuleiro[linha + i][coluna] = NAVIO;
    }
    
    return 1;
}

// Função para posicionar navio diagonal principal
int posicionarNavioDiagonalPrincipal(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
                                    int linha, int coluna) {
    
    if (linha + TAMANHO_NAVIO > TAMANHO_TABULEIRO || coluna + TAMANHO_NAVIO > TAMANHO_TABULEIRO) {
        printf("Erro: Navio diagonal não cabe na posição (%d,%d)\n", linha, coluna);
        return 0;
    }
    
    
    if (verificarSobreposicao(tabuleiro, linha, coluna, 'D')) {
        printf("Erro: Navio diagonal se sobrepõe a outro navio na posição (%d,%d)\n", linha, coluna);
        return 0;
    }
    
    
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        tabuleiro[linha + i][coluna + i] = NAVIO;
    }
    
    return 1;
}

// Função para posicionar navio diagonal secundária 
int posicionarNavioDiagonalSecundaria(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
                                     int linha, int coluna) {
    
    if (linha + TAMANHO_NAVIO > TAMANHO_TABULEIRO || coluna - TAMANHO_NAVIO + 1 < 0) {
        printf("Erro: Navio diagonal não cabe na posição (%d,%d)\n", linha, coluna);
        return 0;
    }
    
    
    if (verificarSobreposicao(tabuleiro, linha, coluna, 'd')) {
        printf("Erro: Navio diagonal se sobrepõe a outro navio na posição (%d,%d)\n", linha, coluna);
        return 0;
    }
    
    
    for (int i = 0; i < TAMANHO_NAVIO; i++) {
        tabuleiro[linha + i][coluna - i] = NAVIO;
    }
    
    return 1;
}

// Função para exibir o tabuleiro
void exibirTabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    printf("\nTabuleiro de Batalha Naval (10x10):\n\n");
    
    
    printf("    ");
    for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
        printf("%2d ", j);
    }
    printf("\n");
    
    
    printf("    ");
    for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
        printf("---");
    }
    printf("\n");
    
    
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        printf("%2d |", i);
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            printf("%2d ", tabuleiro[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];
    
    
    inicializarTabuleiro(tabuleiro);
    
    printf(" LOCAL DOS NAVIOS NO TABULEIRO \n");
    
    
    
    printf("Posicionando navio horizontal em (2,3)...\n");
    if (!posicionarNavioHorizontal(tabuleiro, 2, 3)) {
        printf("Falha ao posicionar navio horizontal.\n");
        return 1;
    }
    
    printf("Posicionando navio vertical em (5,7)...\n");
    if (!posicionarNavioVertical(tabuleiro, 5, 7)) {
        printf("Falha ao posicionar navio vertical.\n");
        return 1;
    }
    
    printf("Posicionando navio diagonal principal (\\) em (0,0)...\n");
    if (!posicionarNavioDiagonalPrincipal(tabuleiro, 0, 0)) {
        printf("Falha ao posicionar navio diagonal principal.\n");
        return 1;
    }
    
    printf("Posicionando navio diagonal secundária (/) em (1,8)...\n");
    if (!posicionarNavioDiagonalSecundaria(tabuleiro, 1, 8)) {
        printf("Falha ao posicionar navio diagonal secundária.\n");
        return 1;
    }
    
    // Exibir o tabuleiro com os navios posicionados
    exibirTabuleiro(tabuleiro);
    
    printf("\nLegenda:\n");
    printf("%d - Água\n", AGUA);
    printf("%d - Navio\n", NAVIO);
    printf("\nTipos de navios:\n");
    printf("- Horizontal: (2,3) a (2,5)\n");
    printf("- Vertical: (5,7) a (7,7)\n");
    printf("- Diagonal principal : (0,0) a (2,2)\n");
    printf("- Diagonal secundária : (1,8) a (3,6)\n");
    
    return 0;
}