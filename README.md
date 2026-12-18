# C — Estruturas de Dados, Alocação Dinâmica e Arquivos

Implementações em **C (C11)** cobrindo estruturas de dados clássicas com alocação dinâmica de memória (`malloc`/`calloc`/`free`), manipulação de ponteiros duplos (`int **`) e persistência de registros em arquivo texto (`FILE *`).

## Estrutura do Repositório

```text
c-estruturas-de-dados/
├── data/
│   └── matrizes_exemplo.txt          # Arquivo de entrada para soma de matrizes dinâmicas
└── src/
    ├── fila_circular.c               # Fila circular (FIFO) com alocação dinâmica
    ├── pilha_dinamica.c              # Pilha (LIFO) com alocação dinâmica
    ├── soma_matrizes_dinamicas.c     # Soma de matrizes 2D com ponteiros duplos e arquivo
    └── cadastro_pessoas_arquivo.c    # Cadastro e listagem de registros em arquivo texto
```

---

## Programas

### 1. Fila Circular Dinâmica (`src/fila_circular.c`)
Implementação de uma fila circular (FIFO) sobre vetor alocado dinamicamente em tempo de execução, com menu interativo para inserção, remoção, exibição e liberação segura de memória.

```bash
gcc -Wall -Wextra -std=c11 src/fila_circular.c -o fila_circular
./fila_circular
```

### 2. Pilha Dinâmica (`src/pilha_dinamica.c`)
Implementação de uma pilha (LIFO) com capacidade definida pelo usuário, operações `empilhar` (push), `desempilhar` (pop), exibição do topo para a base e liberação de memória ao encerrar.

```bash
gcc -Wall -Wextra -std=c11 src/pilha_dinamica.c -o pilha_dinamica
./pilha_dinamica
```

### 3. Soma de Matrizes Dinâmicas (`src/soma_matrizes_dinamicas.c`)
Lê as dimensões e os elementos de duas matrizes a partir de um arquivo texto, aloca dinamicamente três matrizes 2D com ponteiros duplos (`int **`), calcula a matriz soma e libera todos os blocos de memória na ordem inversa da alocação.

```bash
gcc -Wall -Wextra -std=c11 src/soma_matrizes_dinamicas.c -o soma_matrizes
./soma_matrizes data/matrizes_exemplo.txt
```

### 4. Cadastro de Pessoas em Arquivo (`src/cadastro_pessoas_arquivo.c`)
Aplicação CLI com `struct` e manipulação de arquivos (`fopen`, `fprintf`, `fscanf`, `fgets`) permitindo cadastrar novas pessoas (com suporte a nomes compostos), listar registros salvos e limpar o arquivo de dados.

```bash
gcc -Wall -Wextra -std=c11 src/cadastro_pessoas_arquivo.c -o cadastro_pessoas
./cadastro_pessoas
```

---

## Requisitos

- Compilador C compatível com **C11** (`gcc`, `clang` ou `MSVC`).
