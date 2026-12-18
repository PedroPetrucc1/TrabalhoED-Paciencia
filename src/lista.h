#ifndef LISTA_H
#define LISTA_H

#include "cartas.h"

typedef struct Lista Lista;

Lista *lista_criar(void); // cria uma lista vazia

void lista_destruir(Lista *l); //destroi a lista e suas cartas

int lista_inserir_inicio(Lista *l, Carta *c); //insere um elemento no inicio, retorna 1 caso sucesso e 0 caso falhe

int lista_inserir_fim(Lista *l, Carta *c); //insere um elemento no final, retorna 1 caso sucesso e 0 caso falhe

Carta *lista_remover_inicio(Lista *l); //remove um elemento do inicio, retorna a Carta removida

Carta *lista_remover_fim(Lista *l); //remove um elemento do final, retorna a Carta removida

Carta *lista_primeiro(const Lista *l); // retorna a primeira Carta da lista

Carta *lista_ultimo(const Lista *l); // retorna a ultima Carta da lista

Carta *lista_obter(const Lista *l, int pos); // retorna a carta que esta na posição desejada, retorna NULL se nao houver carta nesse posicao ou se a lista for NULL
//lista indexada em 1

int lista_tamanho(const Lista *l); //retorna o tamanho da lista, retorna -1 se a lista for NULL

int lista_vazia(const Lista *l); // retorna 1 se for vazia, 0 caso contrario

#endif