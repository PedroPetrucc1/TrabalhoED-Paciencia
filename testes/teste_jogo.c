#include <stdio.h>
#include <stdlib.h>
#include "jogo.h"

int main(void){
    srand(1); // partida sempre igual
    Jogo *j = jogo_criar();

    printf("jogo criado: %d\n", j != NULL);                                    // 1
    printf("tamanho do monte: %d\n", jogo_tamanho_monte(j));                   // 24
    printf("topo descarte: %p\n", (void *)jogo_topo_descarte(j));              // NULL
    for(int n = 0; n < 4; n++)
        printf("topo fundacao %d: %p\n", n, (void *)jogo_topo_fundacao(j, (Naipe)n)); // NULL as 4 vezes

    int total = jogo_tamanho_monte(j);
    int viradas = 0;
    for(int i = 0; i < JOGO_NUM_COLUNAS; i++){
        printf("coluna %d: tamanho %d, ultima virada para cima: %d\n", i, jogo_tamanho_coluna(j, i), carta_pra_cima(jogo_carta_coluna(j, i, i))); // tamanho i+1 e 1
        for(int pos = 0; pos <= i; pos++){
            total++;
            if(carta_pra_cima(jogo_carta_coluna(j, i, pos))) viradas++;
        }
    }
    printf("total de cartas (monte + colunas): %d\n", total);                  // 52
    printf("cartas viradas para cima nas colunas: %d\n", viradas);             // 7


    printf("tamanho coluna 7: %d\n", jogo_tamanho_coluna(j, 7));               // -1, invalido
    printf("tamanho coluna -1: %d\n", jogo_tamanho_coluna(j, -1));             // -1, invalido
    printf("carta coluna -1, pos 0: %p\n", (void *)jogo_carta_coluna(j, -1, 0)); // NULL
    printf("carta coluna 0, pos 1: %p\n", (void *)jogo_carta_coluna(j, 0, 1)); // NULL
    printf("topo fundacao naipe invalido: %p\n", (void *)jogo_topo_fundacao(j, (Naipe)4)); // NULL

    printf("monte de jogo NULL: %d\n", jogo_tamanho_monte(NULL));              // -1
    printf("descarte de jogo NULL: %p\n", (void *)jogo_topo_descarte(NULL));   // NULL

    printf("comprar: %d\n", jogo_comprar(j));                                // 1
    printf("monte: %d\n", jogo_tamanho_monte(j));                            // 23
    printf("descarte virada para cima: %d\n", carta_pra_cima(jogo_topo_descarte(j))); // 1

    for(int n = 1; n < 24; n++) jogo_comprar(j);                             // esvazia o monte
    printf("monte: %d\n", jogo_tamanho_monte(j));                            // 0

    printf("comprar apos reciclar: %d\n", jogo_comprar(j));                  // 1
    printf("monte: %d\n", jogo_tamanho_monte(j));                            // 23

    
    jogo_destruir(j);
    jogo_destruir(NULL);
    return 0;
}