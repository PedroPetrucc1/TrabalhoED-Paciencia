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
    if(c == NULL) return 0;
    carta_virar(c);
    if(!pilha_empilhar(j->descarte, c)){
        carta_virar(c);
        pilha_empilhar(j->monte, c);
        return 0;
    }

    return 1;
}


int jogo_descarte_para_coluna(Jogo *j, int coluna){
    if(j == NULL || coluna < 0 || coluna >= JOGO_NUM_COLUNAS) return 0;

    Carta *c = pilha_topo(j->descarte);
    if(c == NULL) return 0;

    if(!carta_pode_ir_sobre(c, lista_ultimo(j->coluna[coluna]))) return 0;

    if(!lista_inserir_fim(j->coluna[coluna], c)) return 0;
    pilha_desempilhar(j->descarte);

    return 1;
}

int jogo_descarte_para_fundacao(Jogo *j){
    if(j == NULL) return 0;

    Carta *c = pilha_topo(j->descarte);
    if(c == NULL) return 0;

    Naipe naipe = carta_obter_naipe(c);
    if(!carta_pode_ir_fundacao(c, pilha_topo(j->fundacao[naipe]))) return 0;

    if(!pilha_empilhar(j->fundacao[naipe], c)) return 0;
    pilha_desempilhar(j->descarte);

    return 1;
}

int jogo_coluna_para_fundacao(Jogo *j, int coluna){
    if(j == NULL || coluna < 0 || coluna >= JOGO_NUM_COLUNAS) return 0;

    Carta *c = lista_ultimo(j->coluna[coluna]);
    if(c == NULL || !carta_pra_cima(c)) return 0;

    Naipe naipe = carta_obter_naipe(c);
    if(!carta_pode_ir_fundacao(c, pilha_topo(j->fundacao[naipe]))) return 0;

    if(!pilha_empilhar(j->fundacao[naipe], c)) return 0;
    lista_remover_fim(j->coluna[coluna]);

    Carta *c2 = lista_ultimo(j->coluna[coluna]);
    if(c2 != NULL && !carta_pra_cima(c2)) carta_virar(c2);

    return 1;
}


int jogo_mover_colunas(Jogo *j, int origem, int destino, int qtd){
    if(j == NULL || origem == destino || origem < 0 || destino < 0 || origem >= JOGO_NUM_COLUNAS || destino >= JOGO_NUM_COLUNAS) return 0;

    int tam = lista_tamanho(j->coluna[origem]);
    if(qtd < 1 || qtd > tam) return 0;
    int inicio = tam - qtd;

    Carta *c;
    //as cartas precisam estar viradas pra cima e formar uma sequencia valida
    for(int i=inicio; i < tam; i++){
        c = lista_obter(j->coluna[origem], i);
        if(!carta_pra_cima(c)) return 0;
        if(i > inicio && !carta_pode_ir_sobre(c, lista_obter(j->coluna[origem], i-1))) return 0;
    }

    //a primeira precisa poder ir sobre a ultima, ou ser rei se for vazio
    if(!carta_pode_ir_sobre(lista_obter(j->coluna[origem], inicio), lista_ultimo(j->coluna[destino]))) return 0;

    // copia para o destino na mesma ordem
    for(int i=0; i < qtd; i++){
        c = lista_obter(j->coluna[origem], inicio+i);
        if(!lista_inserir_fim(j->coluna[destino], c)){
            //se uma insercao falhar desfaz tudo
            while(i--) lista_remover_fim(j->coluna[destino]);
            return 0;
        }
    }

    //tirar da origem, como as cartas sao do destino nao destroi nada
    for(int i=0; i < qtd; i++) lista_remover_fim(j->coluna[origem]);
    
    Carta *c2 = lista_ultimo(j->coluna[origem]);
    if(c2 != NULL && !carta_pra_cima(c2)) carta_virar(c2);

    return 1;
}

int jogo_venceu(const Jogo *j){
    if(j == NULL) return 0;

    for(int i=0; i < NUM_NAIPES; i++){
        if(pilha_tamanho(j->fundacao[i]) != NUM_VALORES) return 0;
    }

    return 1;
}
