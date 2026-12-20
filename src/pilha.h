#ifndef PILHA_H
#define PILHA_H

#include "cartas.h"

/**
 * @file pilha.h
 * @brief TAD Pilha de cartas, em vetor dinâmico.
 *
 * Usada no monte, no descarte e nas fundações. A pilha é dona das cartas que
 * estão nela, empilhar transfere a carta para a pilha, desempilhar devolve a
 * carta a quem chamou, e destruir a pilha destrói as cartas que ainda
 * estiverem nela. O vetor começa com capacidade para 8 cartas e dobra a
 * capacidade quando necessário.
 */

/** @brief Tipo opaco que representa a pilha. */
typedef struct Pilha Pilha;

/**
 * @brief Cria uma pilha vazia.
 * @return A nova pilha.
 */
Pilha *pilha_criar(void);

/**
 * @brief Destrói a pilha e todas as cartas que ainda estiverem nela.
 * @param p Pilha a ser destruida.
 */
void pilha_destruir(Pilha *p);

/**
 * @brief Coloca uma carta no topo da pilha, aumentando a capacidade se preciso.
 * @param p Pilha.
 * @param c Carta a empilhar.
 * @return 1 em caso de sucesso, 0 caso contrário.
 */
int pilha_empilhar(Pilha *p, Carta *c);

/**
 * @brief Remove a carta do topo da pilha.
 * @param p Pilha.
 * @return A carta removida.
 */
Carta *pilha_desempilhar(Pilha *p);

/**
 * @brief Consulta a carta do topo, sem removê-la.
 * @param p Pilha.
 * @return A carta do topo.
 */
Carta *pilha_topo(const Pilha *p);

/**
 * @brief Informa a quantidade de cartas na pilha.
 * @param p Pilha.
 * @return O número de cartas, ou -1 caso falhe.
 */
int pilha_tamanho(const Pilha *p);

/**
 * @brief Informa se a pilha está vazia.
 * @param p Pilha.
 * @return 1 se estiver vazia, 0 caso contrário.
 */
int pilha_vazia(const Pilha *p);

#endif