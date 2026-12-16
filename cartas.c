#include <stdlib.h>
#include "cartas.h"

struct Carta{
    Naipe naipe;
    int valor;
    int virada_para_cima; // 1 se a carta estiver virada para cima, 0 caso contrário
};

Carta *criar_carta(Naipe naipe, int valor){

    Carta *c = malloc(sizeof(Carta));

    if(c == NULL) return NULL;

    if(valor < 1 || valor > 13){ // range de Ás(1) a K(13)
        free(c);
        return NULL;
    }
    if(naipe < NAIPE_PAUS || naipe > NAIPE_OUROS){
        free(c);
        return NULL;
    }

    c->naipe = naipe;
    c->valor = valor;
    c->virada_para_cima = 0;

    return c;
}

void carta_destruir(Carta *c){ //libera o espaço da carta na memoria
    if (c == NULL) return;
    
    free(c);
}

