# ROADMAP.md — Multiplicação de Matrizes Dinâmicas em C

## Fase 1: Modelagem e Gerenciamento de Memória
- [x] Definir `struct Matriz` encapsulando `qnt_linha`, `qnt_coluna` e ponteiro duplo (`int **p_valores`).
- [x] Implementar `criar_matriz` com `malloc`/`calloc` e tratamento de falhas (`NULL`) com rollback parcial.
- [x] Implementar `liberar_matriz` para desalocar linhas, vetor de ponteiros e `struct` (chamar na `main`).

## Fase 2: Entrada, Saída e Aritmética de Ponteiros
- [x] Implementar `ler_tamanho` com validação de tipo (`scanf == 1`) e limites (`0 < dim < MAX_DIM`) — *corrigir typo `qnt_coluna >= MAX_DIM`*.
- [x] Adaptar criação/validação para duas matrizes ($A_{m \times n}$ e $B_{n \times r}$) garantindo compatibilidade ($A.\text{colunas} == B.\text{linhas}$).
- [x] Implementar leitura dos elementos (`ler_elementos`) utilizando aritmética de ponteiros (`*(*(mat->p_valores + i) + j)`).
- [x] Implementar impressão formatada (`imprimir_matriz`) para exibir $A$, $B$ e a resultante $C_{m \times r}$.

## Fase 3: Motor Recursivo de Multiplicação
- [ ] Criar função `multiplicar_matrizes` que aloca a matriz resultante $C_{m \times r}$ e aciona a recursão.
- [ ] Substituir os laços aninhados ($i, j, k$) pela função `multiplicar_recursivo`.
- [ ] Definir caso base de parada quando todas as linhas $m$ forem processadas ($i \ge A.\text{linhas}$).
- [ ] Implementar transição recursiva entre colunas ($j \rightarrow j + 1$) e linhas ($i \rightarrow i + 1$) zerando o acumulador `soma`.

## Fase 4: Testes e Revisão para Entrega (AV1)
- [ ] Testar com matrizes quadradas simples (ex: $2 \times 2$ e $3 \times 3$) e conferir resultados manualmente.
- [ ] Testar com matrizes retangulares de dimensões distintas (ex: $2 \times 3$ multiplicada por $3 \times 4$).
- [ ] Testar casos limite, como matrizes $1 \times 1$, vetores linha/coluna ($1 \times n$ por $n \times 1$) e matrizes incompatíveis.
- [ ] Verificar ausência de *warnings* de compilação (`gcc -Wall -Wextra -pedantic`) e vazamentos de memória.
