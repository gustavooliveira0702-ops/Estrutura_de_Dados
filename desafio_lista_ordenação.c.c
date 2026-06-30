#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_COMPONENTES 20

// estrutura do componente da torre de fuga
struct Componentes {
    char nome[30];
    char tipo[20];
    int prioridade;
};

int comparacoes = 0;

// nó da lista encadeada
struct No {
    struct Componentes dados;
    struct No *proximo;
};

void bubbleSortNome(struct Componentes v[], int n);
void insertionSortTipo(struct Componentes v[], int n);
void selectionSortPrioridade(struct Componentes v[], int n);

void medirTempo(void (*func)(struct Componentes[], int), struct Componentes v[], int n);

// protótipos (vetor)
void inserirComponente(struct Componentes inventario[], int *total);
void removerComponente(struct Componentes inventario[], int *total);
void listarComponentes(struct Componentes inventario[], int total);
void buscarComponente(struct Componentes inventario[], int total);

void ordenarVetor(struct Componentes inventario[], int total);
void buscaBinariaVetor(struct Componentes inventario[], int total);

// protótipos (lista)
void inserirComponenteLista(struct No **inicio);
void removerComponenteLista(struct No **inicio);
void listarLista(struct No *inicio);
void buscarLista(struct No *inicio);



void bubbleSortNome(struct Componentes v[], int n) {
    struct Componentes aux;
    for (int i = 0; i < n - 1; i++){
        for(int j = 0; j < n - i - 1; j++) {
            comparacoes++;
     if (strcmp(v[j].nome, v[j+1].nome) > 0) {
        aux = v[j];
        v[j] = v[j + 1];
        v[j + 1] = aux;
     }
    }
    }
} 

void insertionSortTipo(struct Componentes v[], int n) {
    if (n <= 1) {
        return;
    }

    for (int i = 1; i < n; ++i) {
        struct Componentes key = v[i];
        int j = i - 1;

        while (j >= 0) {
            comparacoes++;

            if (strcmp(v[j].tipo, key.tipo) > 0) {
                v[j + 1] = v[j];
                --j;
            } else {
                break;
            }
        }

        v[j + 1] = key;
    }
}

void selectionSortPrioridade(struct Componentes v[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min = i;
       for (int j = i + 1; j < n; j++) {
        comparacoes++;
    if (v[j].prioridade < v[min].prioridade) {
        min = j;
    }
         } 
         if (min != i) {
            struct Componentes temp = v[i];
            v[i] = v[min];
            v[min] = temp;
       }
    }
}



void medirTempo(void (*func)(struct Componentes[], int), struct Componentes v[], int n) {
    clock_t inicio, fim;
    int comparacoes = 0;

    inicio = clock();
    func(v, n);
    fim = clock();
   double tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

   printf("\nComparacoes: %d\n", comparacoes);
   printf("Tempo de execucao: %.6f segundos\n", tempo);
}

int main() {

    struct Componentes inventario[MAX_COMPONENTES];
    int totalItens = 0;

    struct No *inicio = NULL;

    int opcao, estrutura;

    do {
        printf("\n===== ESCOLHA A ESTRUTURA =====\n");
        printf("1 - Vetor\n");
        printf("2 - Lista Encadeada\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &estrutura);
        getchar();

        if (estrutura == 0)
            break;

        do {
            printf("\n===== OPERACOES =====\n");
            printf("1 - Inserir Componente\n");
            printf("2 - Remover Componente\n");
            printf("3 - Listar Componentes\n");
            printf("4 - Buscar Componente\n");
            printf("5 - Ordenar (vetor)\n");
            printf("6 - Busca Binaria (vetor)\n");
            printf("0 - Voltar\n");
            printf("Opcao: ");
            scanf("%d", &opcao);
            getchar();

            switch (opcao) {

                case 1:
                    if (estrutura == 1)
                        inserirComponente(inventario, &totalItens);
                    else
                        inserirComponenteLista(&inicio);
                    break;

                case 2:
                    if (estrutura == 1)
                        removerComponente(inventario, &totalItens);
                    else
                        removerComponenteLista(&inicio);
                    break;

                case 3:
                    if (estrutura == 1)
                        listarComponentes(inventario, totalItens);
                    else
                        listarLista(inicio);
                    break;

                case 4:
                    if (estrutura == 1)
                        buscarComponente(inventario, totalItens);
                    else
                        buscarLista(inicio);
                    break;

                case 5:{
                    int op;

                    printf("\n ------- ESCOLHA A ORDENACAO -------\n");
                    printf("1 - Bubble (Nome)\n");
                    printf("2 - Insertion (Tipo)\n");
                    printf("3 - Selection (Prioridade)\n");
                    printf("opcao: ");
                    scanf("%d", &op);
                    getchar();

                    if (op == 1)
                       medirTempo(bubbleSortNome, inventario, totalItens);

                       else if (op == 2)
                       medirTempo(insertionSortTipo, inventario, totalItens);

                       else if (op == 3)
                       medirTempo(selectionSortPrioridade, inventario, totalItens);

                       else
                       printf("Opcao Invalida!\n");
                       listarComponentes(inventario, totalItens);
                    
                    break;
                }

                case 6:
                    if (estrutura == 1)
                        buscaBinariaVetor(inventario, totalItens);
                    else
                        printf("Disponivel apenas para vetor!\n");
                    break;
            }

        } while (opcao != 0);

    } while (1);

    return 0;
}

// ================= VETOR =================

void inserirComponente(struct Componentes inventario[], int *total) {

    if (*total >= MAX_COMPONENTES) {
        printf("Estrutura cheia!\n");
        return;
    }

    printf("Nome do componente: ");
    fgets(inventario[*total].nome, 30, stdin);
    inventario[*total].nome[strcspn(inventario[*total].nome, "\n")] = '\0';

    printf("Tipo do componente: ");
    fgets(inventario[*total].tipo, 20, stdin);
    inventario[*total].tipo[strcspn(inventario[*total].tipo, "\n")] = '\0';

    printf("Prioridade (1-10): ");
    scanf("%d", &inventario[*total].prioridade);
    getchar();

    (*total)++;

    printf("Componente cadastrado!\n");
}

void removerComponente(struct Componentes inventario[], int *total) {

    char nome[30];
    int pos = -1;

    printf("Nome do componente: ");
    fgets(nome, 30, stdin);
    nome[strcspn(nome, "\n")] = '\0';

    for (int i = 0; i < *total; i++) {
        if (strcmp(inventario[i].nome, nome) == 0) {
            pos = i;
            break;
        }
    }

    if (pos == -1) {
        printf("Nao encontrado!\n");
        return;
    }

    for (int i = pos; i < *total - 1; i++) {
        inventario[i] = inventario[i + 1];
    }

    (*total)--;

    printf("Componente removido!\n");
}

void listarComponentes(struct Componentes inventario[], int total) {

    if (total == 0) {
        printf("Nenhum componente!\n");
        return;
    }

    printf("\n===== COMPONENTES =====\n");

    for (int i = 0; i < total; i++) {
        printf("Nome: %s | Tipo: %s | Prioridade: %d\n",
               inventario[i].nome,
               inventario[i].tipo,
               inventario[i].prioridade);
    }
}

void buscarComponente(struct Componentes inventario[], int total) {

    char nome[30];
    int comp = 0;

    printf("Nome: ");
    fgets(nome, 30, stdin);
    nome[strcspn(nome, "\n")] = '\0';

    for (int i = 0; i < total; i++) {
        comp++;

        if (strcmp(inventario[i].nome, nome) == 0) {
            printf("\nENCONTRADO!\n");
            printf("Nome: %s\n", inventario[i].nome);
            printf("Tipo: %s\n", inventario[i].tipo);
            printf("Prioridade: %d\n", inventario[i].prioridade);
            printf("Comparacoes: %d\n", comp);
            return;
        }
    }

    printf("Nao encontrado. Comparacoes: %d\n", comp);
}


void buscaBinariaVetor(struct Componentes inventario[], int total) {

    char nome[30];
    int ini = 0, fim = total - 1, comp = 0;

    printf("Nome: ");
    fgets(nome, 30, stdin);
    nome[strcspn(nome, "\n")] = '\0';

    while (ini <= fim) {

        comp++;

        int meio = (ini + fim) / 2;
        int r = strcmp(nome, inventario[meio].nome);

        if (r == 0) {
            printf("Encontrado!\n");
            printf("Nome: %s\n", inventario[meio].nome);
            printf("Tipo: %s\n", inventario[meio].tipo);
            printf("Prioridade: %d\n", inventario[meio].prioridade);
            printf("Comparacoes: %d\n", comp);
            return;
        }

        if (r > 0)
            ini = meio + 1;
        else
            fim = meio - 1;
    }

    printf("Nao encontrado!\n");
}

// ================= LISTA ENCADEADA =================

void inserirComponenteLista(struct No **inicio) {

    struct No *novo = malloc(sizeof(struct No));

    printf("Nome: ");
    fgets(novo->dados.nome, 30, stdin);
    novo->dados.nome[strcspn(novo->dados.nome, "\n")] = '\0';

    printf("Tipo: ");
    fgets(novo->dados.tipo, 20, stdin);
    novo->dados.tipo[strcspn(novo->dados.tipo, "\n")] = '\0';

    printf("Prioridade: ");
    scanf("%d", &novo->dados.prioridade);
    getchar();

    novo->proximo = *inicio;
    *inicio = novo;

    printf("Inserido na lista!\n");
}

void removerComponenteLista(struct No **inicio) {

    struct No *atual = *inicio;
    struct No *ant = NULL;
    char nome[30];

    printf("Nome: ");
    fgets(nome, 30, stdin);
    nome[strcspn(nome, "\n")] = '\0';

    while (atual != NULL) {

        if (strcmp(atual->dados.nome, nome) == 0) {

            if (ant == NULL)
                *inicio = atual->proximo;
            else
                ant->proximo = atual->proximo;

            free(atual);

            printf("Removido!\n");
            return;
        }

        ant = atual;
        atual = atual->proximo;
    }

    printf("Nao encontrado!\n");
}

void listarLista(struct No *inicio) {

    if (inicio == NULL) {
        printf("Lista vazia!\n");
        return;
    }

    while (inicio != NULL) {
        printf("Nome: %s | Tipo: %s | Prioridade: %d\n",
               inicio->dados.nome,
               inicio->dados.tipo,
               inicio->dados.prioridade);

        inicio = inicio->proximo;
    }
}

void buscarLista(struct No *inicio) {

    char nome[30];
    int comp = 0;

    printf("Nome: ");
    fgets(nome, 30, stdin);
    nome[strcspn(nome, "\n")] = '\0';

    while (inicio != NULL) {

        comp++;

        if (strcmp(inicio->dados.nome, nome) == 0) {
            printf("Encontrado!\n");
            printf("Nome: %s\n", inicio->dados.nome);
            printf("Tipo: %s\n", inicio->dados.tipo);
            printf("Prioridade: %d\n", inicio->dados.prioridade);
            printf("Comparacoes: %d\n", comp);
            return;
        }

        inicio = inicio->proximo;
    }

    printf("Nao encontrado! Comparacoes: %d\n", comp);
}
    