#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define HASH_SIZE 101  // Tamanho da tabela hash

// Estrutura da sala
typedef struct Sala {
    char nome[50];          // Nome do cômodo
    char pista[100];        // Pista encontrada neste cômodo
    struct Sala *esquerda;  // Ponteiro para sala à esquerda
    struct Sala *direita;   // Ponteiro para sala à direita
} Sala;

// Estrutura para BST de pistas coletadas
typedef struct PistaNode {
    char pista[100];
    struct PistaNode *esquerda;
    struct PistaNode *direita;
} PistaNode;

// Estrutura para tabela hash de pista -> suspeito
typedef struct HashNode {
    char pista[100];
    char suspeito[50];
    struct HashNode *proximo;
} HashNode;

// Cria dinamicamente uma sala
Sala* criarSala(char nome[], char pista[]) {
    Sala *novaSala = (Sala*)malloc(sizeof(Sala));
    if (!novaSala) {
        printf("Erro de alocação de memória.\n");
        exit(1);
    }
    strcpy(novaSala->nome, nome);
    strcpy(novaSala->pista, pista);
    novaSala->esquerda = NULL;
    novaSala->direita = NULL;
    return novaSala;
}

// Cria nó da BST para pistas
PistaNode* criarPistaNode(char pista[]) {
    PistaNode *novo = (PistaNode*)malloc(sizeof(PistaNode));
    if (!novo) {
        printf("Erro de alocação de memória para pista.\n");
        exit(1);
    }
    strcpy(novo->pista, pista);
    novo->esquerda = NULL;
    novo->direita = NULL;
    return novo;
}

// Insere pista na BST em ordem alfabética
PistaNode* inserirPista(PistaNode *raiz, char pista[]) {
    if (!raiz) return criarPistaNode(pista);
    if (strcmp(pista, raiz->pista) < 0)
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    else if (strcmp(pista, raiz->pista) > 0)
        raiz->direita = inserirPista(raiz->direita, pista);
    return raiz;
}

// Função hash simples (djb2)
unsigned int hash(char *str) {
    unsigned long hash = 5381;
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    return hash % HASH_SIZE;
}

// Insere uma pista e seu suspeito na tabela hash
void inserirNaHash(HashNode *tabela[], char pista[], char suspeito[]) {
    unsigned int idx = hash(pista);
    HashNode *novo = (HashNode*)malloc(sizeof(HashNode));
    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);
    novo->proximo = tabela[idx];
    tabela[idx] = novo;
}

// Encontra suspeito associado a uma pista
char* encontrarSuspeito(HashNode *tabela[], char pista[]) {
    unsigned int idx = hash(pista);
    HashNode *atual = tabela[idx];
    while (atual) {
        if (strcmp(atual->pista, pista) == 0)
            return atual->suspeito;
        atual = atual->proximo;
    }
    return NULL; // Pista não encontrada
}

// Exploração da mansão

void explorarSalas(Sala *atual, PistaNode **raizPistas, HashNode *tabela[]) {
    char escolha;

    while (atual != NULL) {
        printf("\nVocê está na sala: %s\n", atual->nome);

        if (strlen(atual->pista) > 0) {
            printf("Você encontrou uma pista: %s\n", atual->pista);
            *raizPistas = inserirPista(*raizPistas, atual->pista);
        }

        printf("Escolha o caminho:\n");
        if (atual->esquerda) printf("e - esquerda\n");
        if (atual->direita) printf("d - direita\n");
        printf("s - sair da exploração\n");
        printf("Opção: ");
        scanf(" %c", &escolha);

        if (escolha == 'e' && atual->esquerda)
            atual = atual->esquerda;
        else if (escolha == 'd' && atual->direita)
            atual = atual->direita;
        else if (escolha == 's') {
            printf("Saindo da exploração...\n");
            break;
        } else
            printf("Opção inválida! Tente novamente.\n");
    }
}


// Exibição de pistas BST
void exibirPistas(PistaNode *raiz) {
    if (!raiz) return;
    exibirPistas(raiz->esquerda);
    printf("- %s\n", raiz->pista);
    exibirPistas(raiz->direita);
}

// Verificação de culpado
void verificarSuspeitoFinal(PistaNode *raizPistas, HashNode *tabela[], char suspeitoEscolhido[]) {
    int cont = 0;

    // Função recursiva para percorrer BST e contar pistas para suspeito
    void contarPistas(PistaNode *n) {
        if (!n) return;
        char *suspeito = encontrarSuspeito(tabela, n->pista);
        if (suspeito && strcmp(suspeito, suspeitoEscolhido) == 0)
            cont++;
        contarPistas(n->esquerda);
        contarPistas(n->direita);
    }

    contarPistas(raizPistas);

    printf("\nVocê acusou: %s\n", suspeitoEscolhido);
    printf("Pistas que apontam para ele: %d\n", cont);
    if (cont >= 2)
        printf("Parabéns! Há pistas suficientes para sustentar a acusação.\n");
    else
        printf("Infelizmente, não há pistas suficientes. O culpado continua livre.\n");
}

int main() {
    // Criação das salas
    Sala *hall = criarSala("Hall de Entrada", "");
    Sala *cozinha = criarSala("Cozinha", "Pegadas de lama");
    Sala *salaEstar = criarSala("Sala de Estar", "Relógio parado");
    Sala *jardim = criarSala("Jardim", "Vaso quebrado");
    Sala *biblioteca = criarSala("Biblioteca", "Livro fora do lugar");
    Sala *quarto = criarSala("Quarto do dono", "Carta rasgada");

    // Montagem da árvore da mansão
    hall->esquerda = cozinha;
    hall->direita = salaEstar;
    cozinha->esquerda = jardim;
    cozinha->direita = biblioteca;
    salaEstar->direita = quarto;

    // Inicializa BST de pistas coletadas
    PistaNode *raizPistas = NULL;

    // Inicializa tabela hash
    HashNode *tabela[HASH_SIZE] = {NULL};
    // Associa pistas a suspeitos
    inserirNaHash(tabela, "Pegadas de lama", "Suspeito A");
    inserirNaHash(tabela, "Relógio parado", "Suspeito B");
    inserirNaHash(tabela, "Vaso quebrado", "Suspeito A");
    inserirNaHash(tabela, "Livro fora do lugar", "Suspeito C");
    inserirNaHash(tabela, "Carta rasgada", "Suspeito B");

    printf("Bem-vindo ao Detective Quest - Nível Mestre!\nExplore a mansão e colete pistas.\n");

    explorarSalas(hall, &raizPistas, tabela);

    printf("\nPistas coletadas:\n");
    exibirPistas(raizPistas);

    char suspeitoEscolhido[50];
    printf("\nQuem você acusa como culpado? ");
    scanf("%s", suspeitoEscolhido);

    verificarSuspeitoFinal(raizPistas, tabela, suspeitoEscolhido);

    // Libera memória (simplificado)
    free(hall); free(cozinha); free(salaEstar); free(jardim); free(biblioteca); free(quarto);
    printf("\nExploração finalizada. Obrigado por jogar!\n");

    return 0;
}
