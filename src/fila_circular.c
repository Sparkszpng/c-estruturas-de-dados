#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int capacidade;
    float *dados;
    int primeiro;
    int ultimo;
    int nItens;
} Fila;

static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int criarFila(Fila *f, int capacidade) {
    if (capacidade <= 0) {
        return 0;
    }

    f->dados = (float *)malloc((size_t)capacidade * sizeof(float));
    if (f->dados == NULL) {
        return 0;
    }

    f->capacidade = capacidade;
    f->primeiro = 0;
    f->ultimo = -1;
    f->nItens = 0;
    return 1;
}

static void liberarFila(Fila *f) {
    free(f->dados);
    f->dados = NULL;
    f->capacidade = 0;
    f->primeiro = 0;
    f->ultimo = -1;
    f->nItens = 0;
}

static int estaVazia(const Fila *f) {
    return f->nItens == 0;
}

static int estaCheia(const Fila *f) {
    return f->nItens == f->capacidade;
}

static void inserir(Fila *f, float valor) {
    if (f->ultimo == f->capacidade - 1) {
        f->ultimo = -1;
    }
    f->ultimo++;
    f->dados[f->ultimo] = valor;
    f->nItens++;
}

static float remover(Fila *f) {
    float temp = f->dados[f->primeiro++];
    if (f->primeiro == f->capacidade) {
        f->primeiro = 0;
    }
    f->nItens--;
    return temp;
}

static void mostrarFila(const Fila *f) {
    int cont;
    int i = f->primeiro;

    for (cont = 0; cont < f->nItens; cont++) {
        printf("%.2f\t", f->dados[i++]);
        if (i == f->capacidade) {
            i = 0;
        }
    }
    printf("\n\n");
}

int main(void) {
    int opcao;
    int capacidade;
    float valor;
    Fila umaFila;

    printf("Capacidade da fila: ");
    if (scanf("%d", &capacidade) != 1 || capacidade <= 0) {
        fprintf(stderr, "Erro: informe uma capacidade inteira maior que zero.\n");
        return 1;
    }

    if (!criarFila(&umaFila, capacidade)) {
        fprintf(stderr, "Erro ao alocar memória para a fila.\n");
        return 1;
    }

    while (1) {
        printf("\n1 - Inserir elemento\n");
        printf("2 - Remover elemento\n");
        printf("3 - Mostrar fila\n");
        printf("0 - Sair\n");
        printf("Opção: ");

        if (scanf("%d", &opcao) != 1) {
            printf("\nEntrada inválida! Digite um número.\n");
            limparBuffer();
            continue;
        }

        switch (opcao) {
            case 0:
                liberarFila(&umaFila);
                printf("Encerrando programa.\n");
                return 0;

            case 1:
                if (estaCheia(&umaFila)) {
                    printf("\nFila cheia!\n");
                } else {
                    printf("Valor do elemento a ser inserido: ");
                    if (scanf("%f", &valor) != 1) {
                        printf("Valor inválido!\n");
                        limparBuffer();
                    } else {
                        inserir(&umaFila, valor);
                    }
                }
                break;

            case 2:
                if (estaVazia(&umaFila)) {
                    printf("\nFila vazia!\n");
                } else {
                    valor = remover(&umaFila);
                    printf("\n%.2f removido com sucesso.\n", valor);
                }
                break;

            case 3:
                if (estaVazia(&umaFila)) {
                    printf("\nFila vazia!\n");
                } else {
                    printf("\nConteúdo da fila => ");
                    mostrarFila(&umaFila);
                }
                break;

            default:
                printf("\nOpção inválida!\n");
                break;
        }
    }
}
