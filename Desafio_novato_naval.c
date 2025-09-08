#include <stdio.h>

#define TAMANHO_TABULEIRO 10
#define TAMANHO_NAVIO 3

// Função para inicializar o tabuleiro com água 
void inicializarTabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro[i][j] = 0;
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
            if (tabuleiro[linha][coluna + i] == 3) {
                return 1;
            }
        }
    } else { 
        for (int i = 0; i < TAMANHO_NAVIO; i++) {
            if (tabuleiro[linha + i][coluna] == 3) {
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
        tabuleiro[linha][coluna + i] = 3;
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
        tabuleiro[linha + i][coluna] = 3;
    }
    
    return 1;
}

// Função para exibir o tabuleiro
void exibirTabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    printf("\nBatalha Naval:\n\n");
    
    
    printf("   ");
    for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
        printf("%2d ", j);
    }
    printf("\n");
    
    
    printf("   ");
    for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
        printf("---");
    }
    printf("\n");
    
    
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        printf("%2d|", i);
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            printf("%2d ", tabuleiro[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];
    
    
    inicializarTabuleiro(tabuleiro);
    
    printf("LOCAL DOS NAVIOS NO TABULEIRO \n");
    
    
    int linha_horizontal = 2, coluna_horizontal = 3;
    int linha_vertical = 5, coluna_vertical = 7;
    
    printf("Posicionando navio horizontal em (%d,%d)...\n", linha_horizontal, coluna_horizontal);
    if (!posicionarNavioHorizontal(tabuleiro, linha_horizontal, coluna_horizontal)) {
        printf("Falha ao posicionar navio horizontal.\n");
        return 1;
    }
    
    printf("Posicionando navio vertical em (%d,%d)...\n", linha_vertical, coluna_vertical);
    if (!posicionarNavioVertical(tabuleiro, linha_vertical, coluna_vertical)) {
        printf("Falha ao posicionar navio vertical.\n");
        return 1;
    }
    
    // Exibir o tabuleiro com os navios posicionados
    exibirTabuleiro(tabuleiro);
    
    printf("\nLegenda:\n");
    printf("0 - Água\n");
    printf("3 - Navio\n");
    
    return 0;
}