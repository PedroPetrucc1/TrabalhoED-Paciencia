#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "jogo.h"


// painel que fica ao lado do tabuleiro
static const char *painel[] = {
    "COMANDOS",
    "c         compra carta do monte",
    "d N       descarte -> coluna N",
    "f         descarte -> fundacao",
    "u N       coluna N -> fundacao",
    "m O D Q   move Q cartas de O para D",
    "q         sair",
    "",
    "REGRAS",
    "coluna: cor alternada, valor -1",
    "coluna vazia: so aceita K",
    "fundacao: de A ate K, mesmo naipe",
    "Caso nao tenha mais movimentos validos voce perdeu",
    "",
    "NAIPES",
    "C, O = vermelhas",
    "E, P = pretas"
};

// mostra o estado do jogo
static void desenhar(const Jogo *j){
    Naipe naipes[4] = {NAIPE_PAUS, NAIPE_COPAS, NAIPE_ESPADAS, NAIPE_OUROS};
    char txt[8];
    Carta *c;
    int maior = 0, tam, i, linha, total;
    int np = (int)(sizeof(painel) / sizeof(painel[0]));   // linhas do painel

    printf("\nMonte: %d   Descarte: ", jogo_tamanho_monte(j));
    c = jogo_topo_descarte(j);
    if(c != NULL){
        carta_para_texto(c, txt, sizeof(txt));
        printf("%s", txt);
    }
    else printf("--");

    printf("\nFundacoes: ");
    for(i = 0; i < 4; i++){
        c = jogo_topo_fundacao(j, naipes[i]);
        if(c != NULL){
            carta_para_texto(c, txt, sizeof(txt));
            printf("%-5s", txt);
        }
        else printf("--   ");
    }
    printf("\n\n");

    // descobre a coluna mais alta
    for(i = 0; i < JOGO_NUM_COLUNAS; i++){
        tam = jogo_tamanho_coluna(j, i);
        if(tam > maior) maior = tam;
    }

    total = maior + 1;
    if(np > total) total = np;

    for(linha = 0; linha < total; linha++){
        for(i = 0; i < JOGO_NUM_COLUNAS; i++){
            if(linha == 0) printf("%-5d", i + 1);
            else{
                c = jogo_carta_coluna(j, i, linha - 1);
                if(c != NULL){
                    carta_para_texto(c, txt, sizeof(txt));
                    printf("%-5s", txt);
                }
                else printf("     ");
            }
        }
        if(linha < np) printf("| %s", painel[linha]);
        printf("\n");
    }
    printf("\n");
}

int main(void){
    char linha[64], cmd;
    int a, b, q, ok;
    Jogo *j;

    srand((unsigned)time(NULL));   // partidas diferentes a cada execucao

    j = jogo_criar();
    if(j == NULL){
        printf("Falha ao criar o jogo.\n");
        return 1;
    }

    printf("Paciencia (Klondike)\n");
    desenhar(j);

    while(fgets(linha, sizeof(linha), stdin) != NULL){
        if(sscanf(linha, " %c", &cmd) != 1) continue;   // ignora linha vazia

        ok = 0;
        switch(cmd){
            case 'c':
                ok = jogo_comprar(j);
                break;
            case 'd':
                if(sscanf(linha, " %*c %d", &a) == 1) ok = jogo_descarte_para_coluna(j, a - 1);
                break;
            case 'f':
                ok = jogo_descarte_para_fundacao(j);
                break;
            case 'u':
                if(sscanf(linha, " %*c %d", &a) == 1) ok = jogo_coluna_para_fundacao(j, a - 1);
                break;
            case 'm':
                if(sscanf(linha, " %*c %d %d %d", &a, &b, &q) == 3) ok = jogo_mover_colunas(j, a - 1, b - 1, q);
                break;
            case 'q':
                jogo_destruir(j);
                return 0;
            default:
                break;
        }

        if(!ok) printf("Comando ou movimento invalido.\n");
        desenhar(j);

        if(jogo_venceu(j)){
            printf("Voce venceu!\n");
            break;
        }
    }

    jogo_destruir(j);
    return 0;
}