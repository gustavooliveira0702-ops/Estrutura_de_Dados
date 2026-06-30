#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

// Criação do Territorio - nome, cor e quantidade de tropas.
struct Territorio {
    char nome[30];
    char cor[10];
    int tropas;
};



//Vetor de missões
char missoes [5][60] = {
    "Conquiste apenas um território",
    "Conquiste todos os territórios de uma única cor",
    "Conquiste todos os territórios",
    "Conquiste 3 territórios de cores distintas",
    "Conquiste 5 territórios de cores distintas"
};


void atribuirMissao(char *destino, char missoes[][60], int missaototal) {
    int sorteio = rand() % missaototal; // sorteia um número, para escolher uma missão aleatória.
    strcpy(destino, missoes[sorteio]); //copia a missão que foi sorteada
}

void exibirMissao(char *missao) {
    printf("Missão a ser cumprida: %s\n", missao);
    printf("%s\n", missao);
}

int verificarMissao(char *missao, char *corJogador, struct Territorio *mapa, int tamanho){

    int i;

    //1 Conquiste apenas um território
    if (strcmp(missao, "Conquiste apenas um território") == 0) {
        int contador = 0;

        for (i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0) {
                contador++;
            }
        }
        return contador == 1;
    }

    //2 Conquiste todos os territórios de uma única cor
    if (strcmp(missao, "Conquiste todos os territórios de uma única cor") == 0) {
  

        for (i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) != 0) {
                return 0;// se encontrar um territorio que não seja do jogador, a missão não foi cumprida.
            }
        }
        return 1; //se todos os territórios forem do jogador, a missão foi cumprida.
    }

    //3 conquiste todos os territórios
    if (strcmp(missao, "Conquiste todos os territórios") == 0) {
        for (i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) != 0) {
                return 0;
            }
        }
       return 1;
    }
    //4 conquiste 3 cores distintas
    if (strcmp(missao, "Conquiste 3 territórios de cores distintas") == 0) {
     char cores[10][10];
     int qntdcores = 0;

        for (i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0) {
                int j, existe = 0;
                for (j = 0; j < qntdcores; j++) {
                    if (strcmp(cores[j], mapa[i].cor) == 0){
                        existe = 1;
                  } 
                }
                if (!existe) {
                    strcpy(cores[qntdcores], mapa[i].cor);
                    qntdcores++;
                }
            }
        }
        return qntdcores >= 3;
    }
    
    //5 conquiste 5 cores distintas

    if (strcmp(missao, "Conquiste 5 territórios de cores distintas") == 0) {
        char cores [10][10];
        int qntdcores = 0;

        for (i = 0; i < tamanho; i++) {
            if (strcmp(mapa[i].cor, corJogador) == 0) {
                int j, existe = 0;
                for (j = 0; j < qntdcores; j++) {
                    if (strcmp(cores[j], mapa[i].cor) == 0){
                        existe = 1;
                  } 
                }
                if (!existe) {
                    strcpy(cores[qntdcores], mapa[i].cor);
                    qntdcores++;
                }
            }
        }
        return qntdcores >= 5;
    }
     return 0;
}

        

// Função de ataque
void atacar(struct Territorio *atacante, struct Territorio *defensor) {
    int dadoAtaque = rand() % 6 + 1; // gera um número aleatório do dado.
    int dadoDefesa = rand() % 6 + 1;

    printf("\nDado do atacante: %d\n", dadoAtaque);
    printf("Dado do defensor: %d\n", dadoDefesa);

    if (dadoAtaque > dadoDefesa) {
        printf("\nO atacante venceu a batalha!\n");
        strcpy(defensor->cor, atacante->cor);
        if (defensor->tropas > 0) {
            defensor->tropas -= 1; // O defensor perde uma tropa.
        }
    } else {
        printf("\nO defensor venceu a batalha!\n");
        if (atacante->tropas > 0) {
            atacante->tropas -= 1; // O atacante perde uma tropa.
        }
    }
}

int main() {
    srand(time(NULL));

    int quantidade, i;
    char corJogador [20];

    //missão do jogador
    char *missaoJogador = malloc(100);

    if (missaoJogador == NULL) {
        printf("Erro ao alocar memoria da missao\n");
        return 1;
    }

    atribuirMissao(missaoJogador, missoes, 5); //sorteia e atribui missão

    exibirMissao(missaoJogador); //mostra missão

    printf("Digite a quantidade de territórios: ");
    if (scanf("%d", &quantidade) != 1 || quantidade <= 0) {
        printf("Quantidade inválida.\n");
        return 1;
    }

    struct Territorio *territorios = calloc(quantidade, sizeof(struct Territorio));
    if (territorios == NULL) {
        printf("Falha na alocação de memória.\n");
        return 1;
    }

    printf("Cadastro de territórios:\n");
    for (i = 0; i < quantidade; i++) {
        printf("Território %d:\n", i + 1);
        printf("Nome: ");
        scanf("%29s", territorios[i].nome);
        printf("Cor: ");
        scanf("%9s", territorios[i].cor);
        printf("Quantidade de tropas: ");
        scanf("%d", &territorios[i].tropas);
        printf("\n");
    }

    printf("Territórios cadastrados:\n");
    for (i = 0; i < quantidade; i++) {
        printf("Território %d:\n", i + 1);
        printf("Nome: %s\n", territorios[i].nome);
        printf("Cor: %s\n", territorios[i].cor);
        printf("Quantidade de tropas: %d\n", territorios[i].tropas);
        printf("\n");
    }

    printf("Digite a cor do jogador: ");
    scanf("%19s", corJogador);

    int atacante, defensor;
    printf("Escolha o território atacante (1-%d): ", quantidade);
    scanf("%d", &atacante);
    printf("Escolha o território defensor (1-%d): ", quantidade);
    scanf("%d", &defensor);

    atacante -= 1;
    defensor -= 1;

    if (atacante < 0 || atacante >= quantidade || defensor < 0 || defensor >= quantidade) {
        printf("Território inválido.\n");
    } else if (strcmp(territorios[atacante].cor, territorios[defensor].cor) == 0) {
        printf("\nNão é permitido atacar um território da mesma cor!\n");
    } else {
        atacar(&territorios[atacante], &territorios[defensor]);

        if (verificarMissao(missaoJogador, corJogador, territorios, quantidade)) {
            printf("MISSÃO CUMPRIDA!\n");
        }
        
        printf("\nMapa atualizado:\n");
        for (i = 0; i < quantidade; i++) {
            printf("\nTerritório %d\n", i + 1);
            printf("Nome: %s\n", territorios[i].nome);
            printf("Cor: %s\n", territorios[i].cor);
            printf("Quantidade de tropas: %d\n", territorios[i].tropas);
        }
    }

    

    free(missaoJogador);
    free(territorios);
    return 0;
}

