#include <stdio.h>
#include <stdlib.h>

static void liberarMatriz(int **matriz, int linhas) {
    if (matriz == NULL) {
        return;
    }
    for (int i = 0; i < linhas; i++) {
        free(matriz[i]);
    }
    free(matriz);
}

static int **alocarMatriz(int linhas, int colunas) {
    int **matriz = (int **)calloc((size_t)linhas, sizeof(int *));
    if (matriz == NULL) {
        return NULL;
    }

    for (int i = 0; i < linhas; i++) {
        matriz[i] = (int *)calloc((size_t)colunas, sizeof(int));
        if (matriz[i] == NULL) {
            liberarMatriz(matriz, i);
            return NULL;
        }
    }

    return matriz;
}

static int lerMatrizDoArquivo(FILE *arquivo, int **matriz, int linhas, int colunas) {
    for (int i = 0; i < linhas; i++) {
        for (int j = 0; j < colunas; j++) {
            if (fscanf(arquivo, "%d", &matriz[i][j]) != 1) {
                return 0;
            }
        }
    }
    return 1;
}

int main(int argc, char *argv[]) {
    const char *caminhoArquivo = (argc > 1) ? argv[1] : "data/matrizes_exemplo.txt";
    int nLinhas = 0;
    int nColunas = 0;

    FILE *ptrArq = fopen(caminhoArquivo, "r");
    if (ptrArq == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo '%s'.\n", caminhoArquivo);
        return 1;
    }

    if (fscanf(ptrArq, "%d %d", &nLinhas, &nColunas) != 2 || nLinhas <= 0 || nColunas <= 0) {
        fprintf(stderr, "Erro: dimensões inválidas no arquivo.\n");
        fclose(ptrArq);
        return 1;
    }

    int **matriz1 = alocarMatriz(nLinhas, nColunas);
    int **matriz2 = alocarMatriz(nLinhas, nColunas);
    int **matrizSoma = alocarMatriz(nLinhas, nColunas);

    if (matriz1 == NULL || matriz2 == NULL || matrizSoma == NULL) {
        fprintf(stderr, "Erro ao alocar memória para as matrizes.\n");
        liberarMatriz(matriz1, nLinhas);
        liberarMatriz(matriz2, nLinhas);
        liberarMatriz(matrizSoma, nLinhas);
        fclose(ptrArq);
        return 1;
    }

    if (!lerMatrizDoArquivo(ptrArq, matriz1, nLinhas, nColunas) ||
        !lerMatrizDoArquivo(ptrArq, matriz2, nLinhas, nColunas)) {
        fprintf(stderr, "Erro ao ler os elementos das matrizes no arquivo.\n");
        liberarMatriz(matriz1, nLinhas);
        liberarMatriz(matriz2, nLinhas);
        liberarMatriz(matrizSoma, nLinhas);
        fclose(ptrArq);
        return 1;
    }

    fclose(ptrArq);

    printf("Matrizes lidas de '%s' (%dx%d):\n", caminhoArquivo, nLinhas, nColunas);
    for (int i = 0; i < nLinhas; i++) {
        for (int j = 0; j < nColunas; j++) {
            printf("%3d ", matriz1[i][j]);
        }
        printf("    ");
        for (int j = 0; j < nColunas; j++) {
            printf("%3d ", matriz2[i][j]);
        }
        printf("\n");
    }

    for (int i = 0; i < nLinhas; i++) {
        for (int j = 0; j < nColunas; j++) {
            matrizSoma[i][j] = matriz1[i][j] + matriz2[i][j];
        }
    }

    printf("\nMatriz soma:\n");
    for (int i = 0; i < nLinhas; i++) {
        for (int j = 0; j < nColunas; j++) {
            printf("%3d ", matrizSoma[i][j]);
        }
        printf("\n");
    }

    liberarMatriz(matriz1, nLinhas);
    liberarMatriz(matriz2, nLinhas);
    liberarMatriz(matrizSoma, nLinhas);

    return 0;
}
