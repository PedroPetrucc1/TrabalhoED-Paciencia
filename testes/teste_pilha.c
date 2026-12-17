#include <stdio.h>
#include "pilha.h"

int main(){
    Pilha *p = pilha_criar();

    printf("topo vazia: %p\n", pilha_topo(p)); //tem que ser NULL
    printf("desempilhar vazia: %p\n", pilha_desempilhar(p)); // NULL

    for(int i = 0; i < 20; i++)                                    // 2 realloc
        pilha_empilhar(p, criar_carta(NAIPE_PAUS, 1+i%13));

    printf("tamanho: %d\n", pilha_tamanho(p));                  //20
    printf("topo valor: %d\n", carta_obter_valor(pilha_topo(p)));// 7

    carta_destruir(pilha_desempilhar(p));                       
    pilha_destruir(p);                                      
    return 0;
}