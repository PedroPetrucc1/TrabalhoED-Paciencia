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

Naipe carta_obter_naipe(const Carta *c){
    return c->naipe;
}

int carta_obter_valor(const Carta *c){
    return c->valor;
}

Cor carta_obter_cor(const Carta *c){
    if(c->naipe == NAIPE_COPAS || c->naipe == NAIPE_OUROS) return COR_VERMELHA; //copas e ouros são vermelho, demais são pretas
    else return COR_PRETA;
}

int carta_pra_cima(const Carta *c){
    return c->virada_para_cima;
}

void carta_virar(Carta *c){
    if(c == NULL) return;

    c->virada_para_cima = (c->virada_para_cima + 1)%2; //inverte o estado da carta (0 vira 1 e 1 vira 0)
}



