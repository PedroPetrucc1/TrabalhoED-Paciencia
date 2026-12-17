#include <stdlib.h>
#include "pilha.h"

#define CAPACIDADE_INICIAL 8 //espaco inicial de 8 cartas

struct Pilha {
    Carta **dado;
    int tamanho;
    int capacidade;
};

Pilha *pilha_criar(void){
    Pilha *p = malloc(sizeof(Pilha));
    if(p == NULL) return NULL; //tratamento de falha

    p->dado = malloc(CAPACIDADE_INICIAL * sizeof(Carta *));
    if(p->dado == NULL){
        free(p);
        return NULL;
    }

    p->tamanho = 0;
    p->capacidade = CAPACIDADE_INICIAL; //capacidade inicial pre-setada

    return p;
}

int pilha_empilhar(Pilha *p, Carta *c){
    if(p == NULL || c == NULL) return 0; // tratamento de falhas

    if(p->capacidade == p->tamanho){
        int nova_capacidade = p->capacidade*2; //caso esteja cheio dobra a capacidade
        Carta **temp = realloc(p->dado, nova_capacidade * sizeof(Carta *)); //temp para se o realloc falhar o p->dado continua valido 
        if(temp ==  NULL) return 0;
        
        p->dado = temp;
        p->capacidade = nova_capacidade;
    }

    p->dado[p->tamanho] = c;
    p->tamanho++;
    return 1;
}

int pilha_vazia(const Pilha *p){
    if( p == NULL || p->tamanho == 0) return 1;
    else return 0;
}

Carta *pilha_desempilhar(Pilha *p){
    if(p == NULL) return NULL;
    if(pilha_vazia(p)) return NULL;

    Carta *topo = p->dado[p->tamanho - 1];
    p->tamanho--; //agora o topo é dado[tamanho]
    return topo;
}

void pilha_destruir(Pilha *p){
    if(p == NULL) return;
    Carta *c;
    while((c = pilha_desempilhar(p)) != NULL) carta_destruir(c);

    free(p->dado);
    free(p);
}

Carta *pilha_topo(const Pilha *p){
    if(p == NULL || pilha_vazia(p)) return NULL;
    
    return p->dado[p->tamanho - 1];
}

int pilha_tamanho(const Pilha *p){
    if(p == NULL) return -1;
    
    return p->tamanho;
}
