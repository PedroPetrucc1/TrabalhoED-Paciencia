#ifndef JOGO_H
#define JOGO_H

#include "cartas.h"

/**
 * @file jogo.h
 * @brief TAD Jogo: estado e regras de uma partida de Paciência (Klondike).
 *
 * Compra de 1 carta, sem pontuação. O jogo é o dono das 52 cartas durante
 * toda a partida: cada carta está sempre em um só lugar. O monte, o descarte 
 * e as fundações são pilhas, e as colunas são listas. A interface só enxerga 
 * o jogo por estas funções e nunca acessa as estruturas internas.
 *
 * As colunas são numeradas de 0 a JOGO_NUM_COLUNAS - 1. Dentro de uma coluna,
 * a posição 0 é a carta mais ao fundo e a última é a que fica à mostra.
 * Todo movimento inválido devolve 0 e não altera o jogo.
 */

/** @brief Número de colunas do tabuleiro. */
#define JOGO_NUM_COLUNAS 7

/** @brief Tipo opaco que representa uma partida. */
typedef struct Jogo Jogo;

/**
 * @brief Cria uma partida: cria as 52 cartas, embaralha e distribui.
 *
 * A coluna i recebe i + 1 cartas, só a última virada para cima. As 24
 * restantes formam o monte, viradas para baixo. O embaralhamento usa rand();
 *
 * @return A nova partida, ou NULL se alguma alocação de memória falhar.
 */
Jogo *jogo_criar(void);

/**
 * @brief Destrói o jogo e todas as cartas que ainda estiverem nele.
 * @param j Jogo a destruir.
 */
void jogo_destruir(Jogo *j);

/**
 * @brief Compra uma carta do monte para o descarte, virada para cima.
 *
 * Se o monte estiver vazio, o descarte volta para o monte (virado para baixo)
 * e a compra é feita em seguida.
 *
 * @param j Jogo.
 * @return 1 em caso de sucesso, 0 caso contrário.
 */
int jogo_comprar(Jogo *j);

/**
 * @brief Move o topo do descarte para o fim de uma coluna.
 *
 * Vale a regra de carta_pode_ir_sobre(): cores alternadas e valor uma unidade
 * menor, coluna vazia só aceita Rei.
 *
 * @param j      Jogo.
 * @param coluna Coluna de destino, de 0 a JOGO_NUM_COLUNAS - 1.
 * @return 1 se o movimento foi feito, 0 se for inválido.
 */
int jogo_descarte_para_coluna(Jogo *j, int coluna);

/**
 * @brief Move o topo do descarte para a fundação do seu naipe.
 *
 * Vale a regra de carta_pode_ir_fundacao(): começa pelo Ás e segue em ordem
 * crescente, no mesmo naipe.
 *
 * @param j Jogo.
 * @return 1 se o movimento foi feito, 0 se for inválido.
 */
int jogo_descarte_para_fundacao(Jogo *j);

/**
 * @brief Move a última carta de uma coluna para a fundação do seu naipe.
 *
 * A carta precisa estar virada para cima. Depois do movimento, se a nova
 * última carta da coluna estiver virada para baixo, ela é virada para cima.
 *
 * @param j      Jogo.
 * @param coluna Coluna de origem, de 0 a JOGO_NUM_COLUNAS - 1.
 * @return 1 se o movimento foi feito, 0 se for inválido.
 */
int jogo_coluna_para_fundacao(Jogo *j, int coluna);

/**
 * @brief Move as últimas qtd cartas de uma coluna para o fim de outra.
 *
 * As qtd cartas precisam estar viradas para cima e formar uma sequência válida
 * e a primeira delas precisa poder ir sobre a última carta do destino. A ordem 
 * das cartas é preservada. Depois do movimento, se a nova última carta da 
 * origem estiver virada para baixo, ela é virada para cima.
 *
 * @param j       Jogo.
 * @param origem  Coluna de origem.
 * @param destino Coluna de destino
 * @param qtd     Quantidade de cartas a mover.
 * @return 1 se o movimento foi feito, 0 se for inválido.
 */
int jogo_mover_colunas(Jogo *j, int origem, int destino, int qtd);

/**
 * @brief Informa se a partida foi vencida, ou seja, as quatro fundações completas.
 * @param j Jogo.
 * @return 1 se venceu, 0 caso contrário
 */
int jogo_venceu(const Jogo *j);

/**
 * @brief Informa a quantidade de cartas no monte.
 * @param j Jogo.
 * @return O número de cartas, ou -1 se j for NULL.
 */
int jogo_tamanho_monte(const Jogo *j);

/**
 * @brief Consulta a carta do topo do descarte.
 * @param j Jogo.
 * @return A carta ou NULL se não for possível retornar uma carta.
 */
Carta *jogo_topo_descarte(const Jogo *j);

/**
 * @brief Consulta a carta do topo da fundação de um naipe.
 * @param j     Jogo.
 * @param naipe Naipe da fundação.
 * @return A carta ou NULL se não for possível retornar uma carta.
 */
Carta *jogo_topo_fundacao(const Jogo *j, Naipe naipe);

/**
 * @brief Informa a quantidade de cartas de uma coluna.
 * @param j      Jogo.
 * @param coluna Coluna, de 0 a JOGO_NUM_COLUNAS - 1.
 * @return O número de cartas, ou -1 caso falhe.
 */
int jogo_tamanho_coluna(const Jogo *j, int coluna);

/**
 * @brief Consulta a carta de uma posição de uma coluna.
 * @param j      Jogo.
 * @param coluna Coluna, de 0 a JOGO_NUM_COLUNAS - 1.
 * @param pos    Posição na coluna.
 * @return A carta ou NULL se não for possível retornar a carta/
 */
Carta *jogo_carta_coluna(const Jogo *j, int coluna, int pos);

#endif