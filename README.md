# Multiplicação de Matrizes Dinâmicas em C

Trabalho em grupo desenvolvido em linguagem C para a avaliação **AV1 (20% da nota)** da disciplina de **Algoritmos e Estrutura de Dados** da **Universidade do Estado do Rio de Janeiro (UERJ)**.

O programa tem como objetivo multiplicar duas matrizes $A_{m \times n}$ e $B_{n \times r}$, resultando em $C_{m \times r}$, com alocação dinâmica, ponteiro duplo, aritmética de ponteiros e recursão.

## 🎯 Objetivos Acadêmicos
- **`struct` e alocação dinâmica:** `malloc`/`calloc` e `free`, com tratamento de falhas (`NULL`), *rollback* parcial e liberação completa.
- **Validação de entrada:** dimensões inteiras de `1` a `MAX_DIM` e compatibilidade ($A.\text{colunas} = B.\text{linhas}$).
- **Aritmética de ponteiros:** acesso aos elementos da matriz com ponteiro duplo, como em `*(*(mat->p_valores + i) + j)`.
- **Recursão:** uma função recursiva substituirá os laços $i, j, k$ da multiplicação.

## 📐 Modelagem

A `struct Matriz` contém:
- `qnt_linha`: número de linhas.
- `qnt_coluna`: número de colunas.
- `p_valores`: ponteiro duplo (`double **`) para o vetor de linhas.

$$C[i][j] = \sum_{k=0}^{n-1} A[i][k] \cdot B[k][j]$$

## 📁 Árvore de Arquivos

```text
.
├── include/
│   ├── entrada.h
│   └── matriz.h
├── src/
│   ├── main.c
│   ├── entrada.c
│   └── matriz.c
├── Makefile
├── README.md
└── ROADMAP.md
```

## ⚙️ Estrutura do Código

| Arquivo | Responsabilidade |
|---|---|
| `main.c` | fluxo do programa |
| `entrada.c` | leitura e validação do teclado |
| `matriz.c` | criação, preenchimento, impressão e liberação |
| `*.h` | `struct` e protótipos |

A multiplicação (`multiplicar_matrizes` e `multiplicar_recursivo`) ainda será implementada.

## 🚀 Como Compilar e Executar

Rode os comandos na raiz do projeto.

### Windows (PowerShell)
Requer `gcc` (MSYS2 UCRT64) no `PATH`.

```powershell
mingw32-make
.\multiplicacao_matrizes.exe
```

Para instalar o `make`, no terminal do MSYS2:

```bash
pacman -S mingw-w64-ucrt-x86_64-make
```

### macOS (Terminal)
Instale as ferramentas uma vez com `xcode-select --install`.

```bash
make
./multiplicacao_matrizes
```

### Sem Makefile

```bash
gcc -Wall -Wextra -pedantic -Iinclude src/main.c src/matriz.c src/entrada.c -o multiplicacao_matrizes
```

## 📊 Status do Projeto

Detalhes em [`ROADMAP.md`](./ROADMAP.md).
- [x] **Fase 1:** Modelagem e Gerenciamento de Memória
- [x] **Fase 2:** Entrada, Saída e Aritmética de Ponteiros *(em andamento)*
- [ ] **Fase 3:** Motor Recursivo de Multiplicação
- [ ] **Fase 4:** Testes e Revisão para Entrega (AV1)
