# 🧮 Multiplicação de Matrizes $N$-Dimensionais em C

Implementação estruturada em C para multiplicação de matrizes de $N$ dimensões arbitrárias definidas em tempo de execução. O projeto aplica conceitos fundamentais de sistemas e algoritmos: **alocação dinâmica de memória**, **linearização de vetores** e **recursão**.

---

## 🎯 Requisitos Técnicos Atendidos

* **Alocação Dinâmica:** Toda a memória para dados, metadados de dimensões e vetores auxiliares de coordenadas é alocada dinamicamente em tempo de execução.
* **Manipulação de Vetores:** Os dados $N$-dimensionais são armazenados de forma contígua em um vetor 1D, indexados matematicamente via vetores de `dimensoes` e `strides`.
* **Recursão:** Utilizada para substituir laços aninhados de profundidade variável, permitindo percorrer qualquer quantidade $N$ de eixos sem alterar o código-fonte.

---

## 🏗️ Arquitetura Sugerida do Projeto

```text
matriz-nd-c/
├── include/
│   └── matriz_nd.h       # Definição da struct MatrizND e protótipos
├── src/
│   ├── matriz_nd.c       # Alocação, cálculo de strides e multiplicação recursiva
│   ├── io.c              # Leitura de parâmetros e impressão recursiva de fatias
│   └── main.c            # Fluxo principal e orquestração
├── Makefile              # Automação da compilação
├── README.md             # Documentação geral do projeto
└── ROADMAP.md            # Cronograma e checklist de desenvolvimento
```

---

## 🧠 Como a Lógica Funciona

### 1. Representação em Memória (Linearização)
Em vez de utilizar ponteiros de múltiplos níveis (`double ***...`), cada matriz $N$-D é representada por uma estrutura contendo:
* `double *dados`: vetor linear contíguo com tamanho $\prod_{k=0}^{N-1} D_k$.
* `int *dimensoes`: vetor de tamanho $N$ com o tamanho de cada eixo.
* `int *strides`: vetor de tamanho $N$ indicando quantos elementos pular no vetor `dados` ao incrementar o índice de cada eixo.

### 2. Travessia Recursiva
Como $N$ é conhecido apenas durante a execução, uma função recursiva recebe um vetor `int *coordenadas_atuais` e o índice do eixo atual (`eixo`):
* **Passo Recursivo (`eixo < N - 2`):** Itera de $0$ até `dimensoes[eixo] - 1`, atualiza `coordenadas_atuais[eixo]` e chama a si mesma para `eixo + 1`.
* **Caso Base (`eixo == N - 2`):** Com os índices externos fixados, realiza o somatório tradicional de multiplicação de matrizes nos dois últimos eixos.

---

## 📋 Acompanhamento

Consulte o arquivo [ROADMAP.md](./ROADMAP.md) para acompanhar o progresso detalhado de cada fase de implementação e validação.