#ifndef PILHA_H
#define PILHA_H

#include "cartas.h"

typedef struct Pilha Pilha;

Pilha *pilha_criar(void);

void pilha_destruir(Pilha *p); //libera a pilha e todas as cartas contida nela

int pilha_empilhar(Pilha *p, Carta *c);

Carta *pilha_desempilhar(Pilha *p);

Carta *pilha_topo(const Pilha *p);

int pilha_tamanho(const Pilha *p);

int pilha_vazia(const Pilha *p);

#endif