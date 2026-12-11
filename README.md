# Multiplicação de Matrizes 2D com Recursão e Ponteiros em C

Projeto desenvolvido em linguagem C para a avaliação **AV1 (20% da nota)**, implementando o produto entre duas matrizes bidimensionais $A_{m \times n}$ e $B_{n \times r}$, resultando na matriz $C_{m \times r}$.

## 🎯 Objetivos Acadêmicos
* **Alocação Dinâmica de Memória:** Uso de `malloc` e `free` para gerenciar matrizes em blocos contínuos de memória (`double *`), evitando fragmentação.
* **Aritmética de Ponteiros:** Mapeamento linear 2D $\rightarrow$ 1D utilizando a fórmula de deslocamento `*(mat + i * colunas + j)`.
* **Recursão:** Substituição dos laços iterativos tradicionais ($i, j, k$) por uma única função recursiva que controla a travessia de linhas, colunas e o somatório do produto escalar.

## 📐 Modelagem Matemática e Memória

Cada matriz de dimensões $\text{linhas} \times \text{colunas}$ é armazenada como um vetor unidimensional contínuo de tamanho $\text{linhas} \times \text{colunas}$.

Para acessar o elemento na linha $i$ e coluna $j$:
$$\text{Endereço} = \text{base} + (i \times \text{colunas}) + j$$

Para a multiplicação $C = A \times B$:
$$C[i][j] = \sum_{k=0}^{n-1} A[i][k] \cdot B[k][j]$$

## ⚙️ Estrutura do Código
* `alocar_matriz`: Reserva o bloco contínuo de memória e valida o ponteiro retornado.
* `ler_matriz`: Preenche os valores via entrada padrão utilizando deslocamento de ponteiros.
* `multiplicar_recursivo`: Executa o cálculo completo percorrendo recursivamente as linhas ($i$), colunas ($j$) e o índice de acumulação ($k$).
* `imprimir_matriz`: Exibe a matriz formatada no terminal.

## 🚀 Como Compilar e Executar

```bash
gcc main.c -o multiplicacao_matrizes -Wall -Wextra
./multiplicacao_matrizes