#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int capacidade;
    float *dados;
    int topo;
} Pilha;

static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static int criarPilha(Pilha *p, int capacidade) {
    if (capacidade <= 0) {
        return 0;
    }

    p->dados = (float *)malloc((size_t)capacidade * sizeof(float));
    if (p->dados == NULL) {
        return 0;
    }

    p->capacidade = capacidade;
    p->topo = -1;
    return 1;
}

static void liberarPilha(Pilha *p) {
    free(p->dados);
    p->dados = NULL;
    p->capacidade = 0;
    p->topo = -1;
}

static int estaVazia(const Pilha *p) {
    return p->topo == -1;
}

static int estaCheia(const Pilha *p) {
    return p->topo == p->capacidade - 1;
}

static void empilhar(Pilha *p, float valor) {
    if (estaCheia(p)) {
        printf("\nPilha cheia!\n");
        return;
    }
    p->dados[++(p->topo)] = valor;
}

static float desempilhar(Pilha *p) {
    return p->dados[(p->topo)--];
}

static void mostrarPilha(const Pilha *p) {
    if (estaVazia(p)) {
        printf("\nPilha vazia!\n");
        return;
    }

    printf("\nConteúdo da pilha (topo para base):\n");
    for (int i = p->topo; i >= 0; i--) {
        printf("  %.2f\n", p->dados[i]);
    }
}

int main(void) {
    int opcao;
    int capacidade;
    float valor;
    Pilha umaPilha;

    printf("Capacidade da pilha: ");
    if (scanf("%d", &capacidade) != 1 || capacidade <= 0) {
        fprintf(stderr, "Erro: informe uma capacidade inteira maior que zero.\n");
        return 1;
    }

    if (!criarPilha(&umaPilha, capacidade)) {
        fprintf(stderr, "Erro ao alocar memória para a pilha.\n");
        return 1;
    }

    while (1) {
        printf("\n1 - Empilhar elemento\n");
        printf("2 - Desempilhar elemento\n");
        printf("3 - Mostrar pilha\n");
        printf("0 - Sair\n");
        printf("Opção: ");

        if (scanf("%d", &opcao) != 1) {
            printf("\nEntrada inválida! Digite um número.\n");
            limparBuffer();
            continue;
        }

        switch (opcao) {
            case 0:
                liberarPilha(&umaPilha);
                printf("Encerrando programa.\n");
                return 0;

            case 1:
                if (estaCheia(&umaPilha)) {
                    printf("\nPilha cheia!\n");
                } else {
                    printf("Valor do elemento a ser empilhado: ");
                    if (scanf("%f", &valor) != 1) {
                        printf("Valor inválido!\n");
                        limparBuffer();
                    } else {
                        empilhar(&umaPilha, valor);
                    }
                }
                break;

            case 2:
                if (estaVazia(&umaPilha)) {
                    printf("\nPilha vazia!\n");
                } else {
                    valor = desempilhar(&umaPilha);
                    printf("\n%.2f removido com sucesso.\n", valor);
                }
                break;

            case 3:
                mostrarPilha(&umaPilha);
                break;

            default:
                printf("\nOpção inválida!\n");
                break;
        }
    }
}
