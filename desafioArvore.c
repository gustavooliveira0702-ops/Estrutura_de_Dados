#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_HASH 10

// ESTRUTURA DAS SALAS 

typedef struct Sala {
    char nome[50];
    char pista[100];
    struct Sala *esquerda;
    struct Sala *direita;
} Sala;

// ÁRVORE BST DAS PISTAS 

typedef struct PistaNode {
    char pista[100];
    struct PistaNode *esquerda;
    struct PistaNode *direita;
} PistaNode;

//TABELA HASH 

typedef struct HashNode {
    char pista[100];
    char suspeito[50];
    struct HashNode *proximo;
} HashNode;

HashNode *tabelaHash[TAM_HASH];

// criarSala – cria dinamicamente um cômodo.

Sala *criarSala(char nome[], char pista[]) {
    Sala *nova = (Sala *)malloc(sizeof(Sala));

    strcpy(nova->nome, nome);
    strcpy(nova->pista, pista);

    nova->esquerda = NULL;
    nova->direita = NULL;

    return nova;
}


// inserirPista() – insere a pista na BST.


PistaNode *inserirPista(PistaNode *raiz, char pista[]) {

    if (strlen(pista) == 0)
        return raiz;

    if (raiz == NULL) {

        PistaNode *novo = (PistaNode *)malloc(sizeof(PistaNode));

        strcpy(novo->pista, pista);

        novo->esquerda = NULL;
        novo->direita = NULL;

        return novo;
    }

    if (strcmp(pista, raiz->pista) < 0)
        raiz->esquerda = inserirPista(raiz->esquerda, pista);
    else if (strcmp(pista, raiz->pista) > 0)
        raiz->direita = inserirPista(raiz->direita, pista);

    return raiz;
}


// Exibe pistas em ordem alfabética.


void exibirPistas(PistaNode *raiz) {

    if (raiz != NULL) {
        exibirPistas(raiz->esquerda);
        printf("- %s\n", raiz->pista);
        exibirPistas(raiz->direita);
    }
}

// Função Hash


int funcaoHash(char chave[]) {

    int soma = 0;

    for (int i = 0; chave[i] != '\0'; i++)
        soma += chave[i];

    return soma % TAM_HASH;
}


// inserirNaHash() – associa pista ao suspeito.


void inserirNaHash(char pista[], char suspeito[]) {

    int indice = funcaoHash(pista);

    HashNode *novo = (HashNode *)malloc(sizeof(HashNode));

    strcpy(novo->pista, pista);
    strcpy(novo->suspeito, suspeito);

    novo->proximo = tabelaHash[indice];
    tabelaHash[indice] = novo;
}

// encontrarSuspeito() – procura o suspeito pela pista.

char *encontrarSuspeito(char pista[]) {

    int indice = funcaoHash(pista);

    HashNode *aux = tabelaHash[indice];

    while (aux != NULL) {

        if (strcmp(aux->pista, pista) == 0)
            return aux->suspeito;

        aux = aux->proximo;
    }

    return NULL;
}

// Conta quantas pistas apontam para um suspeito.

int contarPistas(PistaNode *raiz, char suspeito[]) {

    if (raiz == NULL)
        return 0;

    int total = 0;

    char *resultado = encontrarSuspeito(raiz->pista);

    if (resultado != NULL && strcmp(resultado, suspeito) == 0)
        total++;

    total += contarPistas(raiz->esquerda, suspeito);
    total += contarPistas(raiz->direita, suspeito);

    return total;
}
// verificarSuspeitoFinal() – julgamento.

void verificarSuspeitoFinal(PistaNode *raiz) {

    char acusado[50];

    printf("\nDigite o nome do suspeito: ");
    scanf(" %49[^\n]", acusado);

    int quantidade = contarPistas(raiz, acusado);

    if (quantidade >= 2)
        printf("\n%s é o culpado! (%d pistas encontradas)\n", acusado, quantidade);
    else
        printf("\nNão existem pistas suficientes contra %s.\n", acusado);
}

// explorarSalas() – exploração da mansão.

void explorarSalas(Sala *inicio, PistaNode **arvorePistas) {

    Sala *atual = inicio;

    char opcao;

    while (atual != NULL) {

        printf("\nVocê está em: %s\n", atual->nome);

        if (strlen(atual->pista) > 0) {

            printf("Pista encontrada: %s\n", atual->pista);

            *arvorePistas = inserirPista(*arvorePistas, atual->pista);
        }

        printf("\n(e) Esquerda\n");
        printf("(d) Direita\n");
        printf("(s) Sair\n");

        printf("Escolha: ");
        scanf(" %c", &opcao);

        if (opcao == 'e') {

            if (atual->esquerda != NULL)
                atual = atual->esquerda;
            else
                printf("Não existe sala à esquerda.\n");

        } else if (opcao == 'd') {

            if (atual->direita != NULL)
                atual = atual->direita;
            else
                printf("Não existe sala à direita.\n");

        } else if (opcao == 's') {

            break;

        } else {

            printf("Opção inválida.\n");
        }
    }
}

// MAIN

int main() {

    for (int i = 0; i < TAM_HASH; i++)
        tabelaHash[i] = NULL;

    // Mapa da mansão

    Sala *hall = criarSala("Hall", "");
    Sala *biblioteca = criarSala("Biblioteca", "Livro Rasgado");
    Sala *cozinha = criarSala("Cozinha", "Faca Ensanguentada");
    Sala *escritorio = criarSala("Escritorio", "Bilhete Misterioso");
    Sala *jardim = criarSala("Jardim", "Pegadas");

    hall->esquerda = biblioteca;
    hall->direita = cozinha;

    biblioteca->esquerda = escritorio;
    cozinha->direita = jardim;

    // Hash das pistas

    inserirNaHash("Livro Rasgado", "Mordomo");
    inserirNaHash("Bilhete Misterioso", "Mordomo");
    inserirNaHash("Faca Ensanguentada", "Cozinheiro");
    inserirNaHash("Pegadas", "Jardineiro");

    PistaNode *arvorePistas = NULL;

    printf("===== DETECTIVE QUEST =====\n");

    explorarSalas(hall, &arvorePistas);

    printf("\nPistas coletadas:\n");
    exibirPistas(arvorePistas);

    verificarSuspeitoFinal(arvorePistas);

    return 0;
}