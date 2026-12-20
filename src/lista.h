#ifndef LISTA_H
#define LISTA_H

#include "cartas.h"

/**
 * @file lista.h
 * @brief TAD Lista de cartas: circular, duplamente encadeada, com nó sentinela.
 *
 * Usada nas colunas do tabuleiro. A lista é dona das cartas que estão nela:
 * inserir transfere a carta para a lista, remover devolve a carta a quem
 * chamou, e destruir a lista destrói as cartas que ainda estiverem nela.
 * Inserções e remoções são feitas nas extremidades e custam O(1); a consulta
 * por posição (lista_obter) custa O(n). A lista é indexada a partir de 0.
 */

/** @brief Tipo opaco que representa a lista. */
typedef struct Lista Lista;

/**
 * @brief Cria uma lista vazia.
 * @return A nova lista.
 */
Lista *lista_criar(void);

/**
 * @brief Destrói a lista e todas as cartas que ainda estiverem nela.
 * @param l Lista a destruir.
 */
void lista_destruir(Lista *l);

/**
 * @brief Insere uma carta no início da lista.
 * @param l Lista.
 * @param c Carta a inserir.
 * @return 1 em caso de sucesso, 0 caso contrário.
 */
int lista_inserir_inicio(Lista *l, Carta *c);

/**
 * @brief Insere uma carta no fim da lista.
 * @param l Lista.
 * @param c Carta a inserir.
 * @return 1 em caso de sucesso, 0 caso contrário.
 */
int lista_inserir_fim(Lista *l, Carta *c);

/**
 * @brief Remove a primeira carta da lista.
 * @param l Lista.
 * @return A carta removida.
 */
Carta *lista_remover_inicio(Lista *l);

/**
 * @brief Remove a última carta da lista.
 * @param l Lista.
 * @return A carta removida.
 */
Carta *lista_remover_fim(Lista *l);

/**
 * @brief Consulta a primeira carta.
 * @param l Lista.
 * @return A primeira carta.
 */
Carta *lista_primeiro(const Lista *l);

/**
 * @brief Consulta a última carta.
 * @param l Lista.
 * @return A última carta.
 */
Carta *lista_ultimo(const Lista *l);

/**
 * @brief Consulta a carta de uma posição, sem removê-la. Custa O(n).
 * @param l   Lista.
 * @param pos Posição desejada: 0 é a primeira carta e tamanho - 1 é a última.
 * @return A carta.
 */
Carta *lista_obter(const Lista *l, int pos);

/**
 * @brief Informa a quantidade de cartas na lista.
 * @param l Lista.
 * @return O número de cartas, ou -1 se a lista for NULL.
 */
int lista_tamanho(const Lista *l);

/**
 * @brief Informa se a lista está vazia.
 * @param l Lista.
 * @return 1 se estiver vazia (ou for NULL), 0 caso contrário.
 */
int lista_vazia(const Lista *l);

#endif