#include <stdlib.h>
#include "jogo.h"
#include "pilha.h"
#include "lista.h"

#define NUM_NAIPES 4
#define NUM_VALORES 13
#define NUM_CARTAS 52

struct Jogo{
    Pilha *monte;
    Pilha *descarte;
    Pilha *fundacao[NUM_NAIPES];       // indexada pelo naipe
    Lista *coluna[JOGO_NUM_COLUNAS];   // posicao 0 = carta mais ao fundo
};

void jogo_destruir(Jogo *j){
    if(j == NULL) return;

    pilha_destruir(j->monte);
    pilha_destruir(j->descarte);

    for(int i=0; i < NUM_NAIPES; i++) pilha_destruir(j->fundacao[i]);
    for(int i=0; i < JOGO_NUM_COLUNAS; i++) lista_destruir(j->coluna[i]);
    free(j);
}

Jogo *jogo_criar(void){
    Carta *baralho[NUM_CARTAS], *tmp;
    Jogo *j;

    for(int i=0; i < NUM_CARTAS;i++) baralho[i] = NULL;

    j = malloc(sizeof(Jogo));
    if(j == NULL) return NULL;

    j->monte = NULL;
    j->descarte = NULL;
    for(int i = 0; i < NUM_NAIPES; i++) j->fundacao[i] = NULL;
    for(int i = 0; i < JOGO_NUM_COLUNAS; i++) j->coluna[i] = NULL;

    j->monte = pilha_criar();
    j->descarte = pilha_criar();
    if(j->monte == NULL || j->descarte == NULL) return NULL;

    for(int i = 0; i < NUM_NAIPES; i++){
        j->fundacao[i] = pilha_criar();
        if(j->fundacao[i] == NULL) return NULL;
    }
    for(int i = 0; i < JOGO_NUM_COLUNAS; i++){
        j->coluna[i] = lista_criar();
        if(j->coluna[i] == NULL) return NULL;
    }

    //cria as 52 cartas, todas viradas para baixo
    int idx = 0;
    for(int k = NAIPE_PAUS; k <= NAIPE_OUROS;k++){
        for(int w = 1; w <= NUM_VALORES;w++){
            baralho[idx] = criar_carta((Naipe)k, w);
            if(baralho[idx] == NULL) return NULL;
            idx++;
        }
    }

    //embaralha todas as cartas com a funcao rand() (aleatorização)
    for(int i=NUM_CARTAS-1; i > 0; i--){
        int k = rand()%(i+1);
        tmp = baralho[i];
        baralho[i] = baralho[k];
        baralho[k] = tmp;
    }

    idx = 0;
    //distribuição: a coluna i recebe i+1 cartas e so a ultima virada pra cima
    for(int i=0; i < JOGO_NUM_COLUNAS;i++){
        for(int k=0; k <= i; k++){
            if(k == i) carta_virar(baralho[idx]);
            if(!lista_inserir_fim(j->coluna[i], baralho[idx])) return NULL;
            baralho[idx] = NULL; //carta pertence a lista agora
            idx++;
        }
    }

    //as 24 cartas restante formam o monte
    for(; idx < NUM_CARTAS; idx++){
        if(!pilha_empilhar(j->monte, baralho[idx])) return NULL;
        baralho[idx] = NULL; // carta pertence ao monte agora
    }

    return j;
}

int jogo_tamanho_monte(const Jogo *j){
    if(j == NULL) return -1;

    return pilha_tamanho(j->monte);
}

Carta *jogo_topo_descarte(const Jogo *j){
    if(j == NULL) return NULL;

    return pilha_topo(j->descarte);
}

Carta *jogo_topo_fundacao(const Jogo *j, Naipe naipe){
    if(j == NULL || (int)naipe < NAIPE_PAUS || (int)naipe > NAIPE_OUROS) return NULL;

    return pilha_topo(j->fundacao[naipe]);
}

int jogo_tamanho_coluna(const Jogo *j, int coluna){
    if(j == NULL || coluna < 0 || coluna >= JOGO_NUM_COLUNAS) return -1;

    return lista_tamanho(j->coluna[coluna]);
}

Carta *jogo_carta_coluna(const Jogo *j, int coluna, int pos){
    if(j == NULL || coluna < 0 || coluna >= JOGO_NUM_COLUNAS) return NULL;

    return lista_obter(j->coluna[coluna], pos);
}

//devolve o descarte para o monte
int reciclar_descarte(Jogo *j){
    Carta *c;

    while(!pilha_vazia(j->descarte)){
        c = pilha_desempilhar(j->descarte);
        carta_virar(c); //no monte as cartas ficam pra baixo
        if(!pilha_empilhar(j->monte, c)){
            carta_virar(c);
            pilha_empilhar(j->descarte, c);
            return 0;
        }

    }

    return 1;
}

int jogo_comprar(Jogo *j){
    if(j == NULL) return 0;

    if(pilha_vazia(j->monte)){
        if(pilha_vazia(j->descarte)) return 0;
        if(!reciclar_descarte(j)) return 0;
    }

    Carta *c = pilha_desempilhar(j->monte);
    carta_virar(c);
    if(!pilha_empilhar(j->descarte, c)){
        carta_virar(c);
        pilha_empilhar(j->monte, c);
        return 0;
    }

    return 1;
}


