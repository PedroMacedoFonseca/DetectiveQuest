#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Cada sala possui um nome, uma pista opcional, e ponteiros para as salas à esquerda e à direita
typedef struct Sala {
    char nome[50];          // Nome do cômodo
    char pista[100];        // Pista encontrada no cômodo (pode ser vazia)
    struct Sala *esquerda;  // Ponteiro para a sala à esquerda
    struct Sala *direita;   // Ponteiro para a sala à direita
} Sala;

// Estrutura para BST que armazena as pistas coletadas em ordem alfabética
typedef struct PistaNode {
    char pista[100];             // Conteúdo da pista
    struct PistaNode *esquerda;  // Filho à esquerda
    struct PistaNode *direita;   // Filho à direita
} PistaNode;

// Cria dinamicamente um novo cômodo, atribuindo nome e pista
Sala* criarSala(char nome[], char pista[]) {
    Sala *novaSala = (Sala*)malloc(sizeof(Sala));
    if (novaSala == NULL) {
        printf("Erro ao alocar memória.\n");
        exit(1);
    }
    strcpy(novaSala->nome, nome);
    strcpy(novaSala->pista, pista);
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    return novaSala;
}

// Cria um nó da BST para armazenar uma pista
PistaNode* criarPistaNode(char pista[]) {
    PistaNode *novoNode = (PistaNode*)malloc(sizeof(PistaNode));
    if (novoNode == NULL) {
        printf("Erro ao alocar memória para pista.\n");
        exit(1);
    }
    strcpy(novoNode->pista, pista);
    novoNode->esquerda = NULL;
    novoNode->direita = NULL;
    return novoNode;
}

// Insere uma nova pista na BST em ordem alfabética
PistaNode* inserirPista(PistaNode *raiz, char pista[]) {
    if (raiz == NULL) {
        return criarPistaNode(pista);
    }

    if (strcmp(pista, raiz->pista) < 0) {
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    } else if (strcmp(pista, raiz->pista) > 0) {
        raiz->direita = inserirPista(raiz->direita, pista);
    }
    // Se a pista já existir, não insere duplicata
    return raiz;
}

// Exibe todas as pistas da BST em ordem alfabética (in-order traversal)
void exibirPistas(PistaNode *raiz) {
    if (raiz != NULL) {
        exibirPistas(raiz->esquerda);
        printf("- %s\n", raiz->pista);
        exibirPistas(raiz->direita);
    }
}

// Permite navegar pelas salas e coletar pistas
void explorarSalasComPistas(Sala *atual, PistaNode **raizPistas) {
    char escolha;

    while (atual != NULL) {
        printf("\nVocê está na sala: %s\n", atual->nome);

        // Se houver pista na sala, adiciona à BST e informa o jogador
        if (strlen(atual->pista) > 0) {
            printf("Você encontrou uma pista: %s\n", atual->pista);
            *raizPistas = inserirPista(*raizPistas, atual->pista);
        }

        // Mostra opções de navegação
        printf("Escolha o caminho:\n");
        if (atual->esquerda != NULL) printf("e - esquerda\n");
        if (atual->direita != NULL) printf("d - direita\n");
        printf("s - sair da exploração\n");
        printf("Opção: ");
        scanf(" %c", &escolha);

        // Processa a escolha do jogador
        if (escolha == 'e' && atual->esquerda != NULL) {
            atual = atual->esquerda;
        } else if (escolha == 'd' && atual->direita != NULL) {
            atual = atual->direita;
        } else if (escolha == 's') {
            printf("Saindo da exploração...\n");
            break;
        } else {
            printf("Opção inválida! Tente novamente.\n");
        }
    }
}

// Monta o mapa da mansão, inicializa a BST de pistas e inicia a exploração
int main() {
    // Criação das salas com pistas
    Sala *hall = criarSala("Hall de Entrada", "");
    Sala *cozinha = criarSala("Cozinha", "Pegadas de lama perto da pia");
    Sala *salaEstar = criarSala("Sala de Estar", "Um relógio parado às 15h");
    Sala *jardim = criarSala("Jardim", "Um vaso quebrado com flores murchas");
    Sala *biblioteca = criarSala("Biblioteca", "Um livro fora do lugar");
    Sala *quarto = criarSala("Quarto do dono", "Carta rasgada no chão");

    // Montagem da árvore da mansão
    hall->esquerda = cozinha;
    hall->direita = salaEstar;
    cozinha->esquerda = jardim;
    cozinha->direita = biblioteca;
    salaEstar->direita = quarto;

    // Inicializa a BST de pistas vazia
    PistaNode *raizPistas = NULL;

    // Inicia a exploração
    printf("Bem-vindo ao Detective Quest - Nível Aventureiro!\nExplore a mansão e colete pistas.\n");
    explorarSalasComPistas(hall, &raizPistas);

    // Exibe todas as pistas coletadas em ordem alfabética
    printf("\nPistas coletadas em ordem alfabética:\n");
    exibirPistas(raizPistas);

    // Libera memória das salas
    free(hall);
    free(cozinha);
    free(salaEstar);
    free(jardim);
    free(biblioteca);
    free(quarto);

    // Função para liberar memória da BST poderia ser implementada
    printf("\nExploração finalizada. Obrigado por jogar!\n");
    return 0;
}
