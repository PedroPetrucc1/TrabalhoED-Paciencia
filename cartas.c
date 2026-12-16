#include <stdlib.h>
#include <stdio.h>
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

int carta_pode_ir_sobre(const Carta *c, const Carta *base){
    if(base == NULL && c->valor == 13) return 1; //um monte vazio so pode ser começado por um K (13)
    else if (base == NULL) return 0;
    else if(carta_obter_cor(base) != carta_obter_cor(c) && base->valor == c->valor+1) return 1; //cor diferente e a carta a ser inserida é 1 menor que a base
    else return 0;
}


int carta_pode_ir_fundacao (const Carta *c, const Carta *topo){
    if(topo == NULL && c->valor == 1) return 1; //fundaçao vazia e a carta é um Ás
    else if(topo == NULL) return 0;
    else if(c->naipe == topo->naipe && c->valor == topo->valor+1) return 1; //mesmo naipe e a carta que iremos inserir é a proxima na sequencia
    else return 0;
}

int carta_para_texto(const Carta *c, char *buffer, size_t tam){ //se retorna -1 é pois deu erro, se retorna 0 deu certo
    static const char *nomes_valor[] = {"", "A", "2", "3", "4", "5", "6", "7", "8", "9", "10", "J", "Q", "K"};

    char letra_naipe;

    if(c == NULL || buffer == NULL || tam < 4) return -1;

    if(!(c->virada_para_cima)){
            snprintf(buffer, tam, "[?]");
            return 0;
    }

    switch (c->naipe){
        case NAIPE_PAUS: letra_naipe = 'P'; break;
        case NAIPE_COPAS: letra_naipe = 'C'; break;
        case NAIPE_ESPADAS: letra_naipe = 'E'; break;
        case NAIPE_OUROS: letra_naipe = 'O'; break;
        default:         return -1;
    }


    snprintf(buffer, tam, "%s%c", nomes_valor[c->valor], letra_naipe);
    return 0;
}

