#include <stdio.h>
#include "lista.h"

int main(){
    Lista *l = lista_criar();

    printf("vazia: %d\n", lista_vazia(l));                          // 1
    printf("primeiro vazia: %p\n", lista_primeiro(l));              // NULL
    printf("remover inicio vazia: %p\n", lista_remover_inicio(l));  // NULL
    printf("remover fim vazia: %p\n", lista_remover_fim(l));        // NULL

    for(int i = 0; i < 5; i++)
        lista_inserir_fim(l, criar_carta(NAIPE_PAUS, 1+i));

    lista_inserir_inicio(l, criar_carta(NAIPE_COPAS, 13));

    printf("tamanho: %d\n", lista_tamanho(l));                      // 6
    printf("primeiro valor: %d\n", carta_obter_valor(lista_primeiro(l)));  // 13
    printf("ultimo valor: %d\n", carta_obter_valor(lista_ultimo(l)));      // 5
    printf("obter pos 2: %d\n", carta_obter_valor(lista_obter(l, 2)));     // 2
    printf("obter pos 6: %p\n", lista_obter(l, 6));                 // NULL

    Carta *c = lista_remover_inicio(l);
    printf("removido inicio: %d\n", carta_obter_valor(c));          // 13
    carta_destruir(c);

    c = lista_remover_fim(l);
    printf("removido fim: %d\n", carta_obter_valor(c));             // 5
    carta_destruir(c);

    printf("tamanho final: %d\n", lista_tamanho(l));                // 4

    lista_destruir(l);   // destroi o que sobra
    return 0;
}