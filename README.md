# Módulo de Busca Interno (Beta) — Árvores Balanceadas (AVL vs. Rubro-Negra)

Este repositório contém o código-fonte completo e funcional de uma solução de engenharia desenvolvida em **C**. O objetivo deste projeto é substituir uma estrutura antiga baseada em Árvores de Busca Binária (BST) convencionais — que sofria com problemas críticos de desbalanceamento e degradação de desempenho para $O(n)$ — por estruturas auto-balanceáveis (**Árvore AVL** e **Árvore Rubro-Negra**), garantindo estabilidade e complexidade temporal estrita de $O(\log n)$.

---

## 🚀 Funcionalidades Implementadas

O sistema é modular e unificado por uma interface interativa via console (`main.c`), permitindo alternar dinamicamente e testar duas abras de balanceamento automático:

1. **Árvore AVL:**
   * Balanceamento rigoroso baseado em altura matemática através do Fator de Balanceamento ($FB \in \{-1, 0, 1\}$).
   * Execução de rotações simples (LL, RR) e duplas (LR, RL) para correção imediata após inserções ou remoções.
2. **Árvore Rubro-Negra:**
   * Balanceamento flexível baseado em um sistema de coloração de nós (Preto ou Vermelho).
   * Implementação rigorosa das 5 propriedades fundamentais das árvores rubro-negras.
   * Utilização de nós folha sentinelas estáticos (`NIL`) para otimização de memória e prevenção de *segmentation faults*.
   * Ajustes ágeis prioritariamente por **recolorização** (custo $O(1)$) e rotações de ponteiros apenas em casos estritos.

---

## 🛠️ Operações Disponíveis em Ambos os Módulos

* **Inserção de Elementos:** Inserção de chaves inteiras (relevância da página) com reestruturação automática em tempo de execução.
* **Remoção de Elementos:** Exclusão de nós (incluindo cenários complexos como a remoção da própria raiz), seguida do algoritmo de correção de balanceamento (`deleteFixup`).
* **Busca de Elementos:** Procura eficiente de chaves na estrutura.
* **Testes de Estresse e Benchmarking:**
  * Inserção em lote de **10.000 chaves aleatórias** para avaliação de escrita.
  * Execução em massa de **1.000.000 (1 Milhão) de buscas** para auditoria de latência e leitura.
* **Visualização da Estrutura:** Impressão textual da árvore rotacionada em 90° (deitada) diretamente no console, exibindo de forma clara as alturas (na AVL) e as cores `(B)` para Preto ou `(R)` para Vermelho (na Rubro-Negra).

---

## 📋 Dependências e Requisitos

* **Sistema Operacional:** Windows (O sistema utiliza a API nativa do Windows para medição de tempo de alta precisão).
* **Compilador:** Qualquer compilador compatível com o padrão C99 ou superior (ex: **GCC** via MinGW, **Clang** ou o compilador do **Microsoft Visual Studio**).
* **Bibliotecas Padrão Utilizadas:**
  * `<stdio.h>` e `<stdlib.h>` (I/O e alocação de memória).
  * `<time.h>` (Inicialização da semente de números aleatórios).
  * `<windows.h>` (Necessária para as estruturas `LARGE_INTEGER`, `QueryPerformanceFrequency` e `QueryPerformanceCounter`).

---

## ⚙️ Instruções de Compilação e Execução

### Via Prompt de Comando / Terminal (GCC)

1. Certifique-se de que todos os arquivos fonte (`main.c`, `arvore_AVL.c`, `arvore_rubro.c`) estejam na mesma pasta.
2. Abra o terminal na pasta do projeto e execute o seguinte comando para compilar:
   ```bash
   gcc main.c arvore_AVL.c arvore_rubro.c -o nome_qualquer.exe
