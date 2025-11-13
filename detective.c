#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// -------------------------------------------------------------
// Struct Sala: representa um cômodo da mansão (nó da árvore)
// -------------------------------------------------------------
typedef struct Sala {
    char nome[50];
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

// -------------------------------------------------------------
// Função: criarSala()
// Cria dinamicamente uma nova sala com o nome informado
// -------------------------------------------------------------
Sala* criarSala(const char *nome) {
    Sala *nova = (Sala*) malloc(sizeof(Sala));
    if (nova == NULL) {
        printf("Erro ao alocar memória para a sala.\n");
        exit(1);
    }
    strcpy(nova->nome, nome);
    nova->esquerda = NULL;
    nova->direita = NULL;
    return nova;
}

// -------------------------------------------------------------
// Função: explorarSalas()
// Permite que o jogador explore a mansão a partir de uma sala
// -------------------------------------------------------------
void explorarSalas(Sala *atual) {
    char escolha;

    while (1) {
        printf("\nVocê está em: %s\n", atual->nome);

        // Caso a sala não tenha caminhos, a exploração termina
        if (atual->esquerda == NULL && atual->direita == NULL) {
            printf("Fim do caminho! Você chegou ao último cômodo.\n");
            break;
        }

        printf("Deseja ir para a (e) esquerda, (d) direita ou (s) sair da exploração? ");
        scanf(" %c", &escolha);

        if (escolha == 'e' || escolha == 'E') {
            if (atual->esquerda != NULL) {
                atual = atual->esquerda;
            } else {
                printf("Não há caminho à esquerda!\n");
            }
        } else if (escolha == 'd' || escolha == 'D') {
            if (atual->direita != NULL) {
                atual = atual->direita;
            } else {
                printf("Não há caminho à direita!\n");
            }
        } else if (escolha == 's' || escolha == 'S') {
            printf("\nExploração encerrada. Você saiu da mansão.\n");
            break;
        } else {
            printf("Opção inválida! Tente novamente.\n");
        }
    }
}

// -------------------------------------------------------------
// Função: liberarMansao()
// Libera a memória alocada para todas as salas da mansão
// -------------------------------------------------------------
void liberarMansao(Sala *raiz) {
    if (raiz == NULL) return;
    liberarMansao(raiz->esquerda);
    liberarMansao(raiz->direita);
    free(raiz);
}

// -------------------------------------------------------------
// Função principal (main)
// Monta o mapa da mansão e inicia a exploração
// -------------------------------------------------------------
int main() {
    // Criação manual da árvore da mansão
    Sala *hall = criarSala("Hall de Entrada");
    Sala *salaEstar = criarSala("Sala de Estar");
    Sala *cozinha = criarSala("Cozinha");
    Sala *biblioteca = criarSala("Biblioteca");
    Sala *jardim = criarSala("Jardim");
    Sala *porao = criarSala("Porão");
    Sala *quarto = criarSala("Quarto Secreto");

    // Estrutura da mansão (árvore binária)
    //              Hall
    //            /      \
    //     Sala Estar   Cozinha
    //      /     \        \
    // Biblioteca Jardim   Porão
    //                      \
    //                     Quarto Secreto

    hall->esquerda = salaEstar;
    hall->direita = cozinha;

    salaEstar->esquerda = biblioteca;
    salaEstar->direita = jardim;

    cozinha->direita = porao;
    porao->direita = quarto;

    // Início da exploração
    printf("===== DETECTIVE QUEST =====\n");
    printf("Bem-vindo à mansão Enigma!\n");
    printf("Explore os cômodos e descubra os segredos escondidos...\n");

    explorarSalas(hall);

    // Libera memória antes de encerrar
    liberarMansao(hall);

    printf("\nPrograma encerrado com sucesso.\n");
    return 0;
}
