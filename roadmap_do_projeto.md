# 🗺️ Roadmap — Multiplicação de Matrizes $N$-Dimensionais em C

Este documento descreve o planejamento técnico e as etapas de desenvolvimento para implementar a multiplicação de tensores/matrizes de $N$ dimensões em C, utilizando **alocação dinâmica de memória**, **manipulação de vetores** e **recursão**, sem depender de ponteiros de múltiplos níveis.

---

## 📌 Visão Geral das Fases

| Fase | Objetivo Principal | Pilar Técnico | Critério de Conclusão |
| :--- | :--- | :--- | :--- |
| **1. Modelagem** | Definir regra matemática e layout de memória | Vetores de dados, dimensões e *strides* | Fórmula de mapeamento $N$-D $\rightarrow$ 1D validada |
| **2. Estrutura** | Modularizar arquivos e controle de memória | Alocação dinâmica (`malloc`/`calloc`/`free`) | Alocação e liberação completas sem erros |
| **3. Recursão** | Implementar travessia e cálculo $N$-D | Recursão sobre vetor de coordenadas | Multiplicação funcional para qualquer $N \ge 2$ |
| **4. Validação** | Garantir estabilidade e zero vazamentos | Testes progressivos e análise de memória | Relatório limpo no Valgrind/ASan |

---

## 🚀 Etapas de Desenvolvimento

### Fase 1: Definição Matemática e Modelagem de Dados
- [ ] **Definir a regra de multiplicação $N$-D:** Estabelecer o padrão de multiplicação em lote (*batched matrix multiplication*), onde os primeiros $N-2$ eixos representam dimensões de lote e os dois últimos eixos realizam o produto matricial clássico:
  $$[D_0, \dots, D_{N-3}, M, K] \times [D_0, \dots, D_{N-3}, K, P] \rightarrow [D_0, \dots, D_{N-3}, M, P]$$
- [ ] **Projetar a linearização de memória:** Substituir ponteiros de múltiplos níveis por três vetores dinâmicos unidimensionais por matriz:
  - Vetor de **dados** (contíguo, com tamanho igual ao produtório das dimensões).
  - Vetor de **dimensões** (tamanho $N$).
  - Vetor de **strides** (passos de salto na memória para cada eixo, tamanho $N$).
- [ ] **Validar o mapeamento de coordenadas:** Formalizar a equação que converte um vetor de índices $[i_0, i_1, \dots, i_{N-1}]$ em um índice linear único:
  $$\text{offset} = \sum_{k=0}^{N-1} i_k \cdot \text{stride}_k$$

### Fase 2: Arquitetura Modular e Gerenciamento de Memória
- [ ] **Estruturar diretórios e módulos:** Separar responsabilidades em arquivos `.h` e `.c` (`matriz_nd.h`, `matriz_nd.c`, `io.c`, `main.c`) e configurar um `Makefile`.
- [ ] **Implementar construtores e destrutores:** Criar rotinas dedicadas para alocar os três vetores dinâmicos, calcular os *strides* e liberar toda a memória na ordem inversa da alocação.
- [ ] **Criar validação dimensional:** Verificar antes de alocar a matriz resultante se:
  1. Ambas as matrizes possuem o mesmo número de dimensões $N \ge 2$.
  2. Todas as dimensões externas ($0$ até $N-3$) são idênticas.
  3. As dimensões internas da multiplicação são compatíveis ($K_A = K_B$).

### Fase 3: Motor Recursivo e Processamento
- [ ] **Implementar travessia recursiva:** Substituir laços aninhados fixos por uma função recursiva que percorre o eixo atual (`profundidade` de $0$ até $N-3$), preenchendo um vetor auxiliar de coordenadas.
- [ ] **Implementar o caso base da multiplicação:** Quando a recursão atingir as duas últimas dimensões, executar o produto matricial convencional ($M \times K$ por $K \times P$) usando os *strides* para acessar os elementos no vetor linear.
- [ ] **Criar rotinas recursivas de E/S:** Reutilizar a estrutura recursiva para preencher os valores das matrizes e imprimir fatias 2D legíveis no terminal.

### Fase 4: Testes, Tratamento de Erros e Auditoria
- [ ] **Executar testes progressivos:**
  - [ ] Caso base $N = 2$ (comparação direta com multiplicação matricial padrão).
  - [ ] Caso $N = 3$ (lotes de matrizes / cubos).
  - [ ] Caso $N = 4$ (hipermatrizes).
- [ ] **Testar casos de borda:** Dimensões nulas ou negativas, matrizes de dimensões incompatíveis e tratamento de falha de alocação (`NULL`).
- [ ] **Auditar uso de memória:** Compilar com flags de depuração (`-Wall -Wextra -g`) e validar com **Valgrind** ou **AddressSanitizer** para garantir $0$ bytes vazados (*memory leaks*).