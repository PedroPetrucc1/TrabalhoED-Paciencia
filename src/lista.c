#include <stdlib.h>

#include "lista.h"

typedef struct No No;

struct No{
    Carta *carta;
    No *proximo;
    No *anterior;
};

struct Lista{
    No *sentinela;
    int tamanho;
};

Lista *lista_criar(void){
    Lista *l = malloc(sizeof(Lista));
    if(l == NULL) return NULL;

    l->sentinela = malloc(sizeof(No));
    if(l->sentinela == NULL){
        free(l); //evita vazamento
        return NULL;
    }

    l->sentinela->carta = NULL;
    l->sentinela->proximo = l->sentinela; //lista vazia entao sentinela aponta para si mesmo
    l->sentinela->anterior = l->sentinela;
    l->tamanho = 0;

    return l;
}

int lista_inserir_inicio(Lista *l, Carta *c){
    if(l == NULL || c == NULL) return 0;

    No *novo = malloc(sizeof(No));
    if(novo == NULL) return 0;

    //novo elemento fica entre a sentinela e o antigo primeiro elemento
    novo->carta = c;
    novo->proximo = l->sentinela->proximo;
    l->sentinela->proximo->anterior = novo;
    novo->anterior = l->sentinela;
    l->sentinela->proximo = novo;
    l->tamanho++;

    return 1;
}

int lista_inserir_fim(Lista *l, Carta *c){
    if(l == NULL || c == NULL) return 0;

    No *novo = malloc(sizeof(No));
    if(novo == NULL) return 0;

    //novo elemento fica entre o antigo ultimo elemento e a sentinela
    novo->carta = c;
    novo->proximo = l->sentinela;
    novo->anterior = l->sentinela->anterior;
    l->sentinela->anterior->proximo = novo;
    l->sentinela->anterior = novo;
    l->tamanho++;

    return 1;
}

int lista_vazia(const Lista *l){
    if(l == NULL || l->tamanho == 0) return 1;
    else return 0;
}

Carta *lista_remover_inicio(Lista *l){
    if(lista_vazia(l)) return NULL;

    //o 2a elemento, se existir, vira o primeiro (sentinela->prox = sentinela->prox->prox). Caso nao existe o sentinela->proximo = sentinela
    No *atual = l->sentinela->proximo;
    Carta *valor = atual->carta;
    l->sentinela->proximo = atual->proximo;
    l->sentinela->proximo->anterior = l->sentinela;
    free(atual);
    l->tamanho--;
    return valor;
}


Carta *lista_remover_fim(Lista *l){
    if(lista_vazia(l)) return NULL;

    //o penultimo elemento, se existir, vira o ultimo (sentinela->ant = sentinela->ant->ant). Caso nao existe o sentinela->anterior = sentinela
    No *atual = l->sentinela->anterior;
    Carta *valor = atual->carta;
    l->sentinela->anterior = atual->anterior;
    l->sentinela->anterior->proximo = l->sentinela;
    free(atual);
    l->tamanho--;
    return valor;
}

