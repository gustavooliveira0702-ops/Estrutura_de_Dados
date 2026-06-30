#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define TAM_FILA 5
#define TAM_PILHA 3

//ESTRUTURA QUE REPRESENTA A PEÇA
typedef struct {
    char nome;
    int id;
} Peca;

//ESTRUTURA DA FILA CIRCULAR
typedef struct {
    Peca fila[TAM_FILA];
    int inicio;
    int fim;
    int quantidade;
} Fila;

//PILHA
typedef struct {
    Peca pecas[TAM_PILHA];
    int topo;
} Pilha;

//GERAR UMA NOVA PEÇA AUTOMATICAMENTE
Peca gerarPeca(int id) {
    char tipo[] = {'I', 'O', 'T', 'L'};
        Peca nova;

        nova.nome = tipo[rand() % 4];
        nova.id = id;

        return nova;
}

//INICIALIZA FILA
void inicializarFila(Fila *f) {
    f->inicio = 0;
    f->fim = 0;
    f->quantidade = 0;
}

//INICIALIZA PILHA
void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

//VERIFICAR SE TA VAZIO A FILA
int filaVazia(Fila *f) {
    return f->quantidade == 0;
}

//VERIFICA SE TA CHEIO A FILA
int filaCheia(Fila *f) {
    return f->quantidade == TAM_FILA;
}

//VERIFICA PILHA VAZIA
int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

//VERIFICA PILHA CHEIA
int pilhaCheia(Pilha *p) {
    return p->topo == TAM_PILHA - 1;
}

//INSERE UMA PECA NA FILA
void enqueue (Fila *f, Peca p) {
    if (filaCheia(f)) {
        printf("\nA fila está cheia!\n");
        return;
    }

    f->fila[f->fim] = p;
    f->fim = (f->fim + 1) % TAM_FILA;
    f->quantidade++;
}

//REMOVE UMA PEÇA DA FILA
Peca dequeue (Fila *f) {
    if (filaVazia(f)) {
        printf("\nA fila está vazia\n");
        Peca vazia = {'\0', -1};
        return vazia;
    }

    Peca removida = f->fila[f->inicio];
    printf("\nPeça jogada: [%c %d]\n", removida.nome, removida.id);
    f->inicio = (f->inicio + 1) % TAM_FILA;
    f->quantidade--;

    return removida;
}

//Empilhar
void push(Pilha *p, Peca x) {
    if (pilhaCheia(p)) {
        printf("\nPilha de reserva cheia\n");
        return;
    }
    p->topo++;
    p->pecas[p->topo] = x;
}

//DESEMPILHAR
Peca pop(Pilha *p) {
    Peca removida = p->pecas[p->topo];
    p->topo--;
    return removida;
}

//EXIBE A FILA
void exibirFila(Fila *f) {
    printf("Fila de peças: \n");

    if (filaVazia(f)) {
        printf("Fila vazia!\n");
        return;
    }

    int i;
    int pos = f->inicio;

    for (i = 0; i < f->quantidade; i++) {
        printf("[%c %d] ", f->fila[pos].nome, f->fila[pos].id);
        pos = (pos + 1) % TAM_FILA;
    }
    printf("\n");
}

//EXIBIR PILHA
void exibirPilha(Pilha *p) {
    printf("Pilha (Topo->Base): ");

    if (pilhaVazia(p)) {
        printf("Vazia");
    } else {
        for (int i = p->topo; i >= 0; i--) {
            printf("[%c %d] ", p->pecas[i].nome, p->pecas[i].id);
        }
    }
    printf("\n");
}

//TROCA A PEÇA DA FRENTE DA FILA COM O TOPO DA PILHA
void trocarPecaAtual(Fila *fila, Pilha *pilha) {
    if (filaVazia(fila)) {
        printf("\nFila vazia!\n");
        return;
    }

    if (pilhaVazia(pilha)) {
        printf("\nPilha vazia!\n");
        return;
    }

    Peca aux = fila->fila[fila->inicio];
    fila->fila[fila->inicio] = pilha->pecas[pilha->topo];
    pilha->pecas[pilha->topo] = aux;

    printf("\nTroca realizada com sucesso!\n");
}

//TROCA MULTIPLA
void trocaMultipla(Fila *fila, Pilha *pilha) {
        
        if (fila->quantidade < 3) {
            printf("\n A fila não possui 3 peças!\n");
            return;
        }

        if (pilha->topo < 2) {
            printf("\nA pilha não possui 3 peças!\n");
            return;
        }

        for (int i = 0; i < 3; i++) {
            int posFila = (fila->inicio + i) % TAM_FILA;
            int posPilha = pilha->topo - i;

            Peca aux = fila->fila[posFila];
            fila->fila[posFila] = pilha->pecas[posPilha];
            pilha->pecas[posPilha] = aux;
        }
        printf("Troca múltipla realizada!\n");
}

int main () {
    srand(time(NULL));

    Fila fila;
    Pilha reserva;

    inicializarFila(&fila);
    inicializarPilha(&reserva);

    int proximoID = 0;

    //INICIALIZA A FILA COM 5 PEÇAS
    for (int i = 0; i < TAM_FILA; i++) {
        enqueue(&fila, gerarPeca(proximoID++));
    }

    int opcao;

    do{

        exibirFila(&fila);
        exibirPilha(&reserva);

        printf("\nMenu\n");
        printf("1 - Jogar peça \n");
        printf("2 - Reserva Peça\n");
        printf("3 - Usar peça reservada\n");
        printf("4 - Troca peça atual\n");
        printf("5 - Trocar os 3 primeiros da fila\n");
        printf("0 - Sair\n");
        printf("Opção: ");
        scanf("%d", &opcao);

        switch (opcao) {

            case 1: {
            Peca p = dequeue(&fila);
            printf("\nPeça Jogada: [%c %d]\n", p.nome, p.id);
            enqueue(&fila, gerarPeca(proximoID++));
            break;
            }

            case 2: {
                if (pilhaCheia(&reserva)) {
                    printf("\nReserva cheia!\n");
                } else {
                    Peca p = dequeue(&fila);
                    push(&reserva, p);
                    printf("\nPeça reservada: [%c %d]\n", p.nome, p.id);
                    enqueue(&fila, gerarPeca(proximoID++));
                }
                break;
            }

            case 3: 

            if (pilhaVazia(&reserva)) {
                printf("\nNenhuma peça reservada\n");
            } else {
                Peca p = pop(&reserva);
                printf("\n Usando peça reservada: [%c %d]\n", p.nome, p.id);
            break;
            }

            case 4:
               trocarPecaAtual(&fila, &reserva);
               break;

            case 5:
               trocaMultipla(&fila, &reserva);
               break;

            case 0:
            printf("\nEncerrando...\n");
            break;

            default:
            printf("\nOpção invalida!\n");
        }
    } while (opcao != 0);
    return 0;
}
