# Multiplicação de Matrizes Dinâmicas em C

Trabalho em grupo desenvolvido em linguagem C para a avaliação **AV1 (20% da nota)** da disciplina de **Algoritmos e Estrutura de Dados** da **Universidade do Estado do Rio de Janeiro (UERJ)**.

O programa realiza a multiplicação entre duas matrizes bidimensionais $A_{m \times n}$ e $B_{n \times r}$, resultando na matriz $C_{m \times r}$, utilizando alocação dinâmica de memória com ponteiro duplo, aritmética de ponteiros e recursão.

## 🎯 Objetivos Acadêmicos
- **Modelagem com `struct` e Alocação Dinâmica:** Uso de `malloc`/`calloc` e `free` para gerenciar a estrutura `Matriz` (`qnt_linha`, `qnt_coluna` e `int **p_valores`), incluindo tratamento de falhas (`NULL`) com *rollback* parcial e liberação completa de memória.
- **Validação de Entrada:** Leitura segura das dimensões com checagem de tipo (`scanf == 1`), limites (`0 < dim < MAX_DIM`) e compatibilidade matricial ($A.\text{colunas} == B.\text{linhas}$).
- **Aritmética de Ponteiros:** Acesso e manipulação dos elementos sem uso de colchetes, utilizando a expressão `*(*(mat->p_valores + i) + j)`.
- **Recursão:** Substituição dos laços iterativos tradicionais ($i, j, k$) por uma função recursiva que controla a travessia das linhas, colunas e o somatório do produto escalar.

## 📐 Modelagem Matemática e Estrutura de Dados

Cada matriz é representada por uma `struct Matriz`:
- `qnt_linha`: número de linhas da matriz.
- `qnt_coluna`: número de colunas da matriz.
- `p_valores`: ponteiro duplo (`int **`) que aponta para um vetor de ponteiros de linhas, onde cada linha é alocada dinamicamente.

O acesso ao elemento na linha $i$ e coluna $j$ é feito por aritmética de ponteiros:
$$\text{valor} = \text{*}(\text{*}(mat\rightarrow p\_valores + i) + j)$$

Para a multiplicação $C = A \times B$:
$$C[i][j] = \sum_{k=0}^{n-1} A[i][k] \cdot B[k][j]$$

## ⚙️ Estrutura do Código

- `criar_matriz`: Aloca a `struct Matriz`, o vetor de ponteiros e cada linha com verificação de `NULL` e *rollback* parcial em caso de erro.
- `liberar_matriz`: Desaloca cada linha, o vetor de ponteiros e a própria `struct` ao final da execução na `main`.
- `ler_tamanho`: Lê e valida as dimensões das matrizes ($m, n, r$), garantindo compatibilidade entre $A$ e $B$.
- `ler_elementos`: Preenche os valores das matrizes via entrada padrão usando aritmética de ponteiros.
- `imprimir_matriz`: Exibe formatadas no terminal as matrizes $A$, $B$ e a resultante $C_{m \times r}$.
- `multiplicar_matrizes`: Aloca a matriz resultante $C_{m \times r}$ e aciona o processamento recursivo.
- `multiplicar_recursivo`: Executa o cálculo completo percorrendo recursivamente as linhas ($i$), colunas ($j$) e o acumulador do produto escalar (`soma`).

## 📊 Status do Projeto

O acompanhamento detalhado das tarefas está disponível no arquivo [`ROADMAP.md`](./ROADMAP.md):
- [x] **Fase 1:** Modelagem e Gerenciamento de Memória
- [ ] **Fase 2:** Entrada, Saída e Aritmética de Ponteiros *(em andamento)*
- [ ] **Fase 3:** Motor Recursivo de Multiplicação
- [ ] **Fase 4:** Testes e Revisão para Entrega (AV1)

## 🚀 Como Compilar e Executar

Para compilar verificando possíveis *warnings* e aderência ao padrão da linguagem:

```bash
gcc main.c -o multiplicacao_matrizes -Wall -Wextra -pedantic
./multiplicacao_matrizes
