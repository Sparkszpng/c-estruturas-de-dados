# Estruturas de Dados, Alocação Dinâmica e Arquivos em C

## 1. Descrição

Coleção de quatro programas independentes em linguagem C (padrão C11) implementando estruturas de dados clássicas com alocação dinâmica (`malloc`/`calloc`/`free`), manipulação de matrizes bidimensionais via ponteiros duplos (`int **`) e persistência de registros em arquivo texto (`FILE *`).

## 2. Contexto e Objetivo

Originado nos estudos de algoritmos e estruturas de dados em C durante a graduação em Sistemas de Informação, o repositório reúne implementações consolidadas com foco em gerenciamento explícito de memória, validação de entradas de usuário e tratamento seguro de arquivos.

## 3. Funcionalidades Existentes

- **Fila Circular Dinâmica (`src/fila_circular.c`):** fila FIFO com capacidade definida em tempo de execução, reaproveitamento circular de índices (*wrap-around*), verificação de fila cheia/vazia e liberação explícita de memória.
- **Pilha Dinâmica (`src/pilha_dinamica.c`):** pilha LIFO com operações `empilhar`, `desempilhar`, listagem do topo para a base, verificação de limites e desalocação ao encerrar.
- **Soma de Matrizes Dinâmicas (`src/soma_matrizes_dinamicas.c`):** leitura de dimensões e duas matrizes a partir de arquivo texto (`data/matrizes_exemplo.txt` ou caminho via `argv[1]`), alocação dinâmica 2D com `calloc` (com rollback em caso de falha parcial), cálculo da soma e liberação em ordem inversa.
- **Cadastro de Pessoas em Arquivo (`src/cadastro_pessoas_arquivo.c`):** aplicação CLI com `struct Pessoa` para cadastro incremental (`"a"`), leitura/listagem (`"r"`), limpeza do arquivo (`"w"`), leitura de nomes compostos com `fgets` e validação de sexo (`M`/`F`) e idade (`>= 0`).

## 4. Tecnologias Utilizadas

- Linguagem C (ISO C11)
- Biblioteca padrão C (`stdio.h`, `stdlib.h`, `string.h`, `ctype.h`)
- Validado com `GCC 16.2.0` (`MinGW-W64 x86_64-ucrt-posix-seh`) com `-Wall -Wextra -std=c11`

## 5. Estrutura do Projeto

```text
c-estruturas-de-dados/
├── data/
│   └── matrizes_exemplo.txt          # Entrada 3x3 de teste para soma_matrizes_dinamicas.c
├── src/
│   ├── fila_circular.c               # Fila circular dinâmica (FIFO)
│   ├── pilha_dinamica.c              # Pilha dinâmica (LIFO)
│   ├── soma_matrizes_dinamicas.c     # Matrizes 2D com ponteiros duplos e arquivo
│   └── cadastro_pessoas_arquivo.c    # Persistência de structs em arquivo texto
├── .gitignore
└── README.md
```

## 6. Instruções de Instalação

Requer um compilador C compatível com C11 (`gcc`, `clang` ou `MSVC`).

```bash
git clone https://github.com/Sparkszpng/c-estruturas-de-dados.git
cd c-estruturas-de-dados
```

## 7. Instruções de Execução

Compile e execute cada programa individualmente:

```bash
# 1. Fila circular dinâmica
gcc -Wall -Wextra -std=c11 src/fila_circular.c -o fila_circular
./fila_circular

# 2. Pilha dinâmica
gcc -Wall -Wextra -std=c11 src/pilha_dinamica.c -o pilha_dinamica
./pilha_dinamica

# 3. Soma de matrizes dinâmicas (usando arquivo de exemplo)
gcc -Wall -Wextra -std=c11 src/soma_matrizes_dinamicas.c -o soma_matrizes
./soma_matrizes data/matrizes_exemplo.txt

# 4. Cadastro de pessoas em arquivo
gcc -Wall -Wextra -std=c11 src/cadastro_pessoas_arquivo.c -o cadastro_pessoas
./cadastro_pessoas
```

> No Windows PowerShell/CMD, execute `chcp 65001` previamente caso queira exibir acentuação UTF-8 sem distorção no terminal.

## 8. Demonstrações Reais

Foram gerados diagramas explicativos de memória (FIFO circular com *wrap-around* e LIFO) derivados diretamente das structs implementadas, além de capturas reais da compilação e saída de terminal de todos os 4 programas (disponíveis no pacote de entrega da V4.1 do portfólio).

## 9. Testes Executados

Compilação e testes executados em Windows x64 com `gcc 16.2.0` (`-Wall -Wextra -std=c11`):
- **Compilação:** `4/4` programas compilados com `ExitCode = 0` e **zero warnings**.
- **`fila_circular`:** testados remoção em fila vazia, preenchimento até capacidade `3` (`10.50`, `20.25`, `30.75`), bloqueio em fila cheia, remoção FIFO (`10.50`), reaproveitamento circular com `40.50` (`20.25 -> 30.75 -> 40.50`), recuperação de entrada alfabética (`abc`) e rejeição de capacidade negativa (`-2`).
- **`pilha_dinamica`:** testados remoção em pilha vazia, empilhamento até capacidade `2` (`15.50`, `25.75`), bloqueio em pilha cheia, desempilhamento LIFO (`25.75`), entrada inválida (`xyz`) e capacidade `0`.
- **`soma_matrizes_dinamicas`:** testado com `data/matrizes_exemplo.txt` (matriz soma `3x3` com todos os valores iguais a `10`) e com caminho inexistente (mensagem de erro em `stderr` sem falha de segmentação).
- **`cadastro_pessoas_arquivo`:** testados listagem inicial sem arquivo, cadastro com nomes compostos (`Ana Clara Silva`, `Lucas Mendes`), rejeição de sexo inválido (`X`) e idade negativa (`-5`), listagem após gravação e limpeza do arquivo.

## 10. Aprendizados Técnicos Documentados

- Controle de índices circulares em vetor dinâmico para inserção e remoção em `O(1)` sem deslocamento de elementos.
- Alocação de matrizes 2D com `int **` e liberação defensiva em ordem inversa (incluindo rollback de linhas já alocadas quando `calloc` falha no meio do processo).
- Leitura segura de strings com espaços via `fgets` + `strcspn` e limpeza consistente do buffer de entrada (`limparBuffer`).

## 11. Limitações

- As estruturas `Fila` e `Pilha` possuem capacidade fixa após a alocação inicial (sem redimensionamento dinâmico via `realloc`).
- Em `cadastro_pessoas_arquivo.c`, o parser `fscanf("Nome: %99[^,], ...")` usa vírgula como separador; nomes contendo vírgula quebram a leitura do registro.
- Não possui testes unitários automatizados em framework C nem verificação via Valgrind/AddressSanitizer neste ambiente Windows.

## 12. Referência ao Portfólio Profissional

- Portfólio de Samuel de Melo Chaves: https://portfolio-samuel-de-melo-chaves.figma.site/
- Perfil GitHub: https://github.com/Sparkszpng
