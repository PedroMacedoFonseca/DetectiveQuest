# Detective Quest: Um Projeto de Estruturas de Dados em C

Bem-vindo ao Detective Quest, um projeto acadêmico que demonstra a aplicação de diferentes estruturas de dados em C através de um mini-jogo de mistério e exploração. O projeto é dividido em três níveis de complexidade crescente, cada um introduzindo novas estruturas e mecânicas de jogo.

## 📜 Visão Geral do Projeto

O objetivo principal é ilustrar como estruturas de dados fundamentais podem ser combinadas para criar um programa interativo. A jornada do detetive evolui da simples exploração de um mapa para a coleta organizada de pistas e, finalmente, para a resolução de um crime usando uma lógica de associação de dados eficiente.

-   **Nível Novato:** Foco na **Árvore Binária** para criar e navegar pelo mapa da mansão.
-   **Nível Aventureiro:** Introduz uma **Árvore de Busca Binária (BST)** para armazenar e organizar as pistas coletadas.
-   **Nível Mestre:** Adiciona uma **Tabela Hash** para associar pistas a suspeitos, permitindo a resolução do mistério.

---

## 🕵️‍♂️ Níveis da Investigação

### Nível 1: Novato (`NivelNovato.c`)

A porta de entrada para o mistério. O jogador aprende a se movimentar pela mansão, que é representada por uma estrutura de árvore.

-   **Objetivo:** Explorar todos os cômodos da mansão.
-   **Estrutura Principal:** **Árvore Binária**, onde cada nó é uma `Sala` e as arestas (`esquerda`, `direita`) são os caminhos possíveis.
-   **Funcionalidades:**
    -   Criação de um mapa estático usando nós de uma árvore.
    -   Navegação interativa (esquerda/direita) pela estrutura da árvore.

### Nível 2: Aventureiro (`NivelAventureiro.c`)

A investigação se aprofunda. Agora, além de explorar, o jogador pode encontrar pistas em diferentes salas. Para gerenciar essas pistas de forma ordenada, uma nova estrutura é introduzida.

-   **Objetivo:** Explorar a mansão e coletar todas as pistas disponíveis.
-   **Estruturas Utilizadas:**
    -   **Árvore Binária:** Para o mapa da mansão.
    -   **Árvore de Busca Binária (BST):** Para armazenar as pistas coletadas. A inserção na BST mantém as pistas sempre em ordem alfabética.
-   **Funcionalidades:**
    -   Coleta de pistas ao visitar as salas.
    -   Armazenamento das pistas em uma BST para evitar duplicatas e mantê-las ordenadas.
    -   Exibição da lista de pistas coletadas em ordem alfabética ao final da exploração.

### Nível 3: Mestre (`NivelMestre.c`)

O clímax da investigação. Com as pistas em mãos, o jogador precisa conectar os pontos para acusar um culpado. Uma Tabela Hash é implementada para criar uma associação rápida e eficiente entre cada pista e um suspeito.

-   **Objetivo:** Coletar pistas e usar a lógica de dedução para acusar o suspeito correto com base nas evidências.
-   **Estruturas Utilizadas:**
    -   **Árvore Binária:** Mapa da mansão.
    -   **Árvore de Busca Binária (BST):** Armazenamento ordenado das pistas.
    -   **Tabela Hash:** Mapeamento `chave -> valor` (Pista -> Suspeito) para consulta rápida. Utiliza o método de encadeamento separado para tratar colisões.
-   **Funcionalidades:**
    -   Sistema completo de exploração e coleta.
    -   Ao final, o jogador pode acusar um suspeito.
    -   O programa percorre as pistas coletadas (na BST), consulta a Tabela Hash para verificar a qual suspeito cada pista aponta e determina se a acusação é válida.
