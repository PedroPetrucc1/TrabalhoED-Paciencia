#ifndef JOGO_H
#define JOGO_H

#include "cartas.h"

#define JOGO_NUM_COLUNAS 7 

typedef struct Jogo Jogo;

Jogo *jogo_criar(void); //cria as 52 cartas e as embaaralha

void jogo_destruir(Jogo *j);

int jogo_comprar(Jogo *j); //compra uma carta do monte para o descarte, se o monte acabou o descarte vira o monte de novo. Retorna 1 se sucesso, 0 caso contrario

int jogo_descarte_para_coluna(Jogo *j, int coluna); //move o topo do descarte para a coluna, caso seja aplicavel a jogada

int jogo_descarte_para_fundacao(Jogo *j); //move o topo do descarte para a fundação caso seja aplicavel a jogada

int jogo_coluna_para_fundacao(Jogo *j, int coluna); //move o topo da coluna para a fundação e, se houver, vira a proxima carta da coluna

int jogo_mover_colunas(Jogo *j, int origem, int destino, int qtd); //move a ultima da coluna para o fim de outra

int jogo_venceu(const Jogo *j); //se as 4 fundações estiverem completas retorna 1

int jogo_tamanho_monte(const Jogo *j); // quantidade de cartas no monte

Carta *jogo_topo_descarte(const Jogo *j); // topo do descarte

Carta *jogo_topo_fundacao(const Jogo *j, Naipe naipe); // topo da fundacao do naipe

int jogo_tamanho_coluna(const Jogo *j, int coluna); // quantidade de cartas da coluna

Carta *jogo_carta_coluna(const Jogo *j, int coluna, int pos); // carta na posicao pos da coluna

#endif