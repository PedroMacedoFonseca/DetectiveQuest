#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definição da struct Sala
typedef struct Sala {
    char nome[50];          // Nome da sala
    struct Sala *esquerda;  // Ponteiro para sala à esquerda
    struct Sala *direita;   // Ponteiro para sala à direita
} Sala;

// Cria dinamicamente uma nova sala, atribui o nome fornecido e inicializa os filhos como NULL
Sala* criarSala(char nome[]) {
    Sala *novaSala = (Sala*)malloc(sizeof(Sala));  // Alocação dinâmica
    if (novaSala == NULL) {
        printf("Erro ao alocar memória.\n");
        exit(1); 
    }
    strcpy(novaSala->nome, nome); // Copia o nome da sala
    novaSala->esquerda = NULL;    // Inicializa o ponteiro esquerdo
    novaSala->direita = NULL;     // Inicializa o ponteiro direito
    return novaSala;
}

// Permite ao jogador navegar pela mansão a partir de uma sala específica
void explorarSalas(Sala *atual) {
    char escolha;

    while (atual != NULL) {
        printf("\nVocê está na sala: %s\n", atual->nome);

        // Verifica se a sala atual é um nó-folha (sem filhos)
        if (atual->esquerda == NULL && atual->direita == NULL) {
            printf("Não há mais caminhos a explorar nesta sala.\n");
            break; // Sai do loop
        }

        // Mostra as opções disponíveis ao jogador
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

// Monta o mapa da mansão e inicia a exploração
int main() {
    // Criação das salas (nós da árvore)
    Sala *hall = criarSala("Hall de entrada");
    Sala *cozinha = criarSala("Cozinha");
    Sala *salaEstar = criarSala("Sala de estar");
    Sala *jardim = criarSala("Jardim");
    Sala *biblioteca = criarSala("Biblioteca");
    Sala *quarto = criarSala("Quarto do dono");

    // Montagem da árvore (mapa da mansão)
    hall->esquerda = cozinha;
    hall->direita = salaEstar;
    cozinha->esquerda = jardim;
    cozinha->direita = biblioteca;
    salaEstar->direita = quarto;

    // Inicia a exploração a partir do Hall
    printf("Bem-vindo ao Detective Quest!\nExplore a mansão e encontre todos os cômodos.\n");
    explorarSalas(hall);

    free(hall);
    free(cozinha);
    free(salaEstar);
    free(jardim);
    free(biblioteca);
    free(quarto);

    printf("Exploração finalizada. Obrigado por jogar!\n");
    return 0;
}
