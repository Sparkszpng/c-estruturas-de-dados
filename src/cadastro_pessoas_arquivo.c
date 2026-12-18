#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO_DADOS "pessoas.txt"

typedef struct {
    char nome[100];
    char sexo;
    int idade;
} Pessoa;

static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static void cadastrarPessoas(void) {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "a");
    if (arquivo == NULL) {
        fprintf(stderr, "Erro ao abrir o arquivo '%s' para escrita.\n", ARQUIVO_DADOS);
        return;
    }

    char continuar = 'S';
    do {
        Pessoa pessoa;

        printf("\nDigite o nome completo: ");
        if (fgets(pessoa.nome, sizeof(pessoa.nome), stdin) == NULL) {
            break;
        }
        pessoa.nome[strcspn(pessoa.nome, "\r\n")] = '\0';

        if (pessoa.nome[0] == '\0') {
            printf("O nome não pode ficar vazio.\n");
            continue;
        }

        while (1) {
            printf("Digite o sexo (M/F): ");
            if (scanf(" %c", &pessoa.sexo) == 1) {
                limparBuffer();
                pessoa.sexo = (char)toupper((unsigned char)pessoa.sexo);
                if (pessoa.sexo == 'M' || pessoa.sexo == 'F') {
                    break;
                }
            } else {
                limparBuffer();
            }
            printf("Sexo inválido! Informe M ou F.\n");
        }

        while (1) {
            printf("Digite a idade: ");
            if (scanf("%d", &pessoa.idade) == 1 && pessoa.idade >= 0) {
                limparBuffer();
                break;
            }
            limparBuffer();
            printf("Idade inválida! Informe um número inteiro maior ou igual a zero.\n");
        }

        fprintf(arquivo, "Nome: %s, Sexo: %c, Idade: %d\n", pessoa.nome, pessoa.sexo, pessoa.idade);
        fflush(arquivo);
        printf("Registro salvo em '%s'.\n", ARQUIVO_DADOS);

        printf("Deseja cadastrar outra pessoa? (S/N): ");
        if (scanf(" %c", &continuar) != 1) {
            continuar = 'N';
        }
        limparBuffer();
    } while (continuar == 'S' || continuar == 's');

    fclose(arquivo);
}

static void listarPessoas(void) {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "r");
    if (arquivo == NULL) {
        printf("\nNenhum registro encontrado ('%s' ainda não existe).\n", ARQUIVO_DADOS);
        return;
    }

    Pessoa pessoa;
    int total = 0;

    printf("\n=== PESSOAS CADASTRADAS ===\n");
    while (fscanf(arquivo, "Nome: %99[^,], Sexo: %c, Idade: %d\n",
                  pessoa.nome, &pessoa.sexo, &pessoa.idade) == 3) {
        total++;
        printf("%d. Nome: %s | Sexo: %c | Idade: %d\n",
               total, pessoa.nome, pessoa.sexo, pessoa.idade);
    }

    if (total == 0) {
        printf("O arquivo está vazio.\n");
    }

    fclose(arquivo);
}

static void limparCadastros(void) {
    FILE *arquivo = fopen(ARQUIVO_DADOS, "w");
    if (arquivo == NULL) {
        fprintf(stderr, "Erro ao limpar o arquivo '%s'.\n", ARQUIVO_DADOS);
        return;
    }
    fclose(arquivo);
    printf("\nTodos os registros de '%s' foram apagados.\n", ARQUIVO_DADOS);
}

int main(void) {
    int opcao = -1;

    while (opcao != 0) {
        printf("\n====================================\n");
        printf("   CADASTRO DE PESSOAS EM ARQUIVO   \n");
        printf("====================================\n");
        printf("1 - Cadastrar pessoa\n");
        printf("2 - Listar pessoas cadastradas\n");
        printf("3 - Limpar todos os cadastros\n");
        printf("0 - Sair\n");
        printf("Opção: ");

        if (scanf("%d", &opcao) != 1) {
            printf("\nEntrada inválida! Digite um número entre 0 e 3.\n");
            limparBuffer();
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1:
                cadastrarPessoas();
                break;
            case 2:
                listarPessoas();
                break;
            case 3:
                limparCadastros();
                break;
            case 0:
                printf("Encerrando programa.\n");
                break;
            default:
                printf("\nOpção inválida!\n");
                break;
        }
    }

    return 0;
}
