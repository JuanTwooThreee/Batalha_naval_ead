#include <stdio.h>

#define TAMANHO_TABULEIRO 10
#define TAMANHO_NAVIO 3
#define TAMANHO_HABILIDADE 5
#define AGUA 0
#define NAVIO 3
#define HABILIDADE 5

// Função para inicializar o tabuleiro com água 
void inicializarTabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    for (int i = 0; i < TAMANHO_TABULEIRO; i++) {
        for (int j = 0; j < TAMANHO_TABULEIRO; j++) {
            tabuleiro[i][j] = AGUA;
        }
    }
}

// criar matriz de habilidade em formato de CONE
void criarHabilidadeCone(int habilidade[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE]) {
    int centro = TAMANHO_HABILIDADE / 2;
    for (int i = 0; i < TAMANHO_HABILIDADE; i++) {
        for (int j = 0; j < TAMANHO_HABILIDADE; j++) {
            
            if (i >= j && i + j >= TAMANHO_HABILIDADE - 1) {
                habilidade[i][j] = 1;
            } else {
                habilidade[i][j] = 0;
            }
        }
    }
}

// criar matriz de habilidade em formato de CRUZ
void criarHabilidadeCruz(int habilidade[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE]) {
    int centro = TAMANHO_HABILIDADE / 2;
    for (int i = 0; i < TAMANHO_HABILIDADE; i++) {
        for (int j = 0; j < TAMANHO_HABILIDADE; j++) {
            
            if (i == centro || j == centro) {
                habilidade[i][j] = 1;
            } else {
                habilidade[i][j] = 0;
            }
        }
    }
}

// criar matriz de habilidade em formato de OCTAEDRO 
void criarHabilidadeOctaedro(int habilidade[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE]) {
    int centro = TAMANHO_HABILIDADE / 2;
    for (int i = 0; i < TAMANHO_HABILIDADE; i++) {
        for (int j = 0; j < TAMANHO_HABILIDADE; j++) {
           
            int dist_i = abs(i - centro);
            int dist_j = abs(j - centro);
            if (dist_i + dist_j <= centro) {
                habilidade[i][j] = 1;
            } else {
                habilidade[i][j] = 0;
            }
        }
    }
}

// Função para aplicar habilidade ao tabuleiro
void aplicarHabilidade(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO], 
                      int habilidade[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE], 
                      int linha_origem, int coluna_origem) {
    
    int offset = TAMANHO_HABILIDADE / 2;
    
    for (int i = 0; i < TAMANHO_HABILIDADE; i++) {
        for (int j = 0; j < TAMANHO_HABILIDADE; j++) {
            int linha_tab = linha_origem - offset + i;
            int coluna_tab = coluna_origem - offset + j;
            
            
            if (linha_tab >= 0 && linha_tab < TAMANHO_TABULEIRO && 
                coluna_tab >= 0 && coluna_tab < TAMANHO_TABULEIRO) {
                
                
                if (habilidade[i][j] == 1) {
                    tabuleiro[linha_tab][coluna_tab] = HABILIDADE;
                }
            }
        }
    }
}

// Função para exibir o tabuleiro
void exibirTabuleiro(int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO]) {
    printf("\nTabuleiro de Batalha Naval com Habilidades Especiais:\n\n");
    
    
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

// Função para exibir uma matriz de habilidade
void exibirHabilidade(int habilidade[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE], char* nome) {
    printf("\nMatriz de Habilidade %s (%dx%d):\n", nome, TAMANHO_HABILIDADE, TAMANHO_HABILIDADE);
    for (int i = 0; i < TAMANHO_HABILIDADE; i++) {
        for (int j = 0; j < TAMANHO_HABILIDADE; j++) {
            printf("%d ", habilidade[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int tabuleiro[TAMANHO_TABULEIRO][TAMANHO_TABULEIRO];
    
    
    inicializarTabuleiro(tabuleiro);
    
    printf(" LOCAL DOS NAVIOS NO TABULEIRO \n");
    
    // Posicionar alguns navios para demonstração
    tabuleiro[2][3] = NAVIO;
    tabuleiro[2][4] = NAVIO;
    tabuleiro[2][5] = NAVIO;
    
    tabuleiro[5][7] = NAVIO;
    tabuleiro[6][7] = NAVIO;
    tabuleiro[7][7] = NAVIO;
    
    tabuleiro[0][0] = NAVIO;
    tabuleiro[1][1] = NAVIO;
    tabuleiro[2][2] = NAVIO;
    
    tabuleiro[1][8] = NAVIO;
    tabuleiro[2][7] = NAVIO;
    tabuleiro[3][6] = NAVIO;
    
    
    int cone[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];
    int cruz[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];
    int octaedro[TAMANHO_HABILIDADE][TAMANHO_HABILIDADE];
    
    criarHabilidadeCone(cone);
    criarHabilidadeCruz(cruz);
    criarHabilidadeOctaedro(octaedro);
    
    
    exibirHabilidade(cone, "CONE");
    exibirHabilidade(cruz, "CRUZ");
    exibirHabilidade(octaedro, "OCTAEDRO");
    
    // Aplicar habilidades ao tabuleiro
    printf("\nAplicando habilidades ao tabuleiro...\n");
    
    
    aplicarHabilidade(tabuleiro, cone, 1, 2);
    printf("Cone aplicado em (1,2)\n");
    
    
    aplicarHabilidade(tabuleiro, cruz, 4, 5);
    printf("Cruz aplicada em (4,5)\n");
    
    
    aplicarHabilidade(tabuleiro, octaedro, 7, 8);
    printf("Octaedro aplicado em (7,8)\n");
    
    // Exibir o tabuleiro final
    exibirTabuleiro(tabuleiro);
    
    printf("\nLegenda:\n");
    printf("%d - Água\n", AGUA);
    printf("%d - Navio\n", NAVIO);
    printf("%d - Área afetada por habilidade\n", HABILIDADE);
    
    printf("\nPosições dos navios:\n");
    printf("- Horizontal: (2,3) a (2,5)\n");
    printf("- Vertical: (5,7) a (7,7)\n");
    printf("- Diagonal principal: (0,0) a (2,2)\n");
    printf("- Diagonal secundária: (1,8) a (3,6)\n");
    
    return 0;
}