#ifndef CARTAS_H
#define CARTAS_H

#include <stddef.h>

typedef enum { //naipes do baralho
    NAIPE_PAUS,
    NAIPE_COPAS,
    NAIPE_ESPADAS,
    NAIPE_OUROS
} Naipe;

typedef enum { //cor de cada carta
    COR_VERMELHA,
    COR_PRETA
} Cor;

typedef struct Carta Carta; //tipo opaco que representa carta

Carta *criar_carta(Naipe naipe, int valor); //cria uma carta com o naipe e valor especificados

void carta_destruir(Carta *c); //libera a memória alocada para a carta

Naipe carta_obter_naipe(const Carta *c); //retorna o naipe da carta

int carta_obter_valor(const Carta *c); //retorna o valor da carta

Cor carta_obter_cor(const Carta *c); //retorna a cor da carta

int carta_pra_cima (const Carta *c); //retorna 1 se a carta estiver virada para cima, 0 caso contrário

void carta_virar (Carta *c); //vira a carta para cima ou para baixo

int carta_pode_ir_sobre(const Carta *c, const Carta *base);

/** 
 *Regra: So pode ir em cima se for cores alternadas e valor menor que a carta base 
 * se base == NULL so pode empilhar se a carta for um rei
 * retorna 1 se é valido, 0 caso contrário
*/

int carta_pode_ir_fundacao (const Carta *c, const Carta *topo);

/** 
 *Regra: So pode ir pra fundacao se for mesmo naipe e valor maior que a carta topo
 * se topo == NULL so pode ir pra fundacao se a carta for um Ás
*/

int carta_para_texto (const Carta *c, char *buffer, size_t tam); 
//converte a carta para uma representação textual
// carta vira para baixo representarei como "[?]""

#endif