#ifndef PILHA_H
#define PILHA_H

#include "cartas.h"

typedef struct Pilha Pilha;

Pilha *pilha_criar(void); //reserva um lugar na memoria para a criação da pilha

void pilha_destruir(Pilha *p); //libera a pilha e todas as cartas contida nela

int pilha_empilhar(Pilha *p, Carta *c); //devolve 1 caso deu certo, 0 caso contrario

Carta *pilha_desempilhar(Pilha *p); //devolve a carta desempilhada

Carta *pilha_topo(const Pilha *p); //devolve o primeiro elemento da pilha

int pilha_tamanho(const Pilha *p); //devolve o tamanho da pilha, caso de erro retorna -1

int pilha_vazia(const Pilha *p); //devolve 1 se a pilha esta vazia, 0 caso contrario

#endif