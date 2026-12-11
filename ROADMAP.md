---

### `ROADMAP.md`

```markdown
# Roadmap do Projeto — Multiplicação de Matrizes 2D (AV1)

Planejamento em 4 etapas para implementação, validação e entrega do trabalho de multiplicação de matrizes $A_{m \times n} \times B_{n \times r}$ em C.

---

## Fase 1: Modelagem e Gerenciamento de Memória
- [x] Definir representação linearizada das matrizes 2D usando ponteiro simples (`double *`).
- [x] Implementar função de alocação dinâmica (`malloc`) com verificação de falha (`NULL`).
- [x] Garantir a liberação completa de memória (`free`) ao encerrar o programa.

## Fase 2: Entrada, Saída e Aritmética de Ponteiros
- [x] Implementar leitura de dimensões ($m, n, r$) com validação de compatibilidade ($A_{m \times n}$ e $B_{n \times r}$).
- [x] Implementar leitura de elementos utilizando aritmética de ponteiros (`*(mat + i * colunas + j)`).
- [x] Implementar impressão formatada das matrizes de entrada e da matriz resultante $C_{m \times r}$.

## Fase 3: Motor Recursivo de Multiplicação
- [x] Substituir os laços aninhados ($i, j, k$) pela função `multiplicar_recursivo`.
- [x] Definir caso base de parada quando todas as linhas $m$ forem processadas ($i \ge m$).
- [x] Implementar transição recursiva entre colunas ($j \rightarrow j + 1$) e linhas ($i \rightarrow i + 1$) zerando o acumulador `soma`.

## Fase 4: Testes e Revisão para Entrega (AV1)
- [ ] Testar com matrizes quadradas simples (ex: $2 \times 2$ e $3 \times 3$) e conferir resultados manualmente.
- [ ] Testar com matrizes retangulares de dimensões distintas (ex: $2 \times 3$ multiplicada por $3 \times 4$).
- [ ] Testar casos limite, como matrizes $1 \times 1$ e vetores linha/coluna ($1 \times n$ por $n \times 1$).
- [ ] Verificar ausência de *warnings* de compilação (`-Wall -Wextra`) e vazamentos de memória.