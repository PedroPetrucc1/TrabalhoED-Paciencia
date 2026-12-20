#ifndef CARTAS_H
#define CARTAS_H

#include <stddef.h>

/**
 * @file cartas.h
 * @brief TAD Carta: uma carta de baralho do jogo de paciência.
 *
 * A struct é opaca: sua definição fica em cartas.c e o resto do programa só
 * acessa a carta pelas funções deste módulo. Toda carta criada com
 * criar_carta() deve ser destruída com carta_destruir(), a não ser que tenha
 * sido entregue a uma pilha, lista ou jogo, que passam a ser donos dela.
 */

/**
 * @brief Naipes do baralho.
 *
 * A ordem importa: a validação em criar_carta() considera NAIPE_PAUS o
 * primeiro valor e NAIPE_OUROS o último.
 */
typedef enum {
    NAIPE_PAUS,
    NAIPE_COPAS,
    NAIPE_ESPADAS,
    NAIPE_OUROS
} Naipe;

/** @brief Cor de uma carta. Copas e ouros são vermelhas; paus e espadas, pretas. */
typedef enum {
    COR_VERMELHA,
    COR_PRETA
} Cor;

/** @brief Tipo opaco que representa uma carta. */
typedef struct Carta Carta;

/**
 * @brief Cria uma carta com o naipe e o valor especificados, virada para baixo.
 * @param naipe Naipe da carta.
 * @param valor Valor da carta, de 1 (Ás) a 13 (Rei).
 * @return A nova carta ou NULL caso algo falhe.
 */
Carta *criar_carta(Naipe naipe, int valor);

/**
 * @brief Libera a memória alocada para a carta.
 * @param c Carta a destruir.
 */
void carta_destruir(Carta *c);

/**
 * @brief Consulta o naipe da carta.
 * @param c Carta.
 * @return O naipe da carta.
 */
Naipe carta_obter_naipe(const Carta *c);

/**
 * @brief Consulta o valor da carta.
 * @param c Carta.
 * @return O valor da carta.
 */
int carta_obter_valor(const Carta *c);

/**
 * @brief Consulta a cor da carta.
 * @param c Carta.
 * @return COR_VERMELHA para copas e ouros, COR_PRETA para paus e espadas.
 */
Cor carta_obter_cor(const Carta *c);

/**
 * @brief Informa se a carta está virada para cima.
 * @param c Carta.
 * @return 1 se estiver virada para cima, 0 caso contrário.
 */
int carta_pra_cima(const Carta *c);

/**
 * @brief Vira a carta: se estava para cima passa para baixo, e o contrário.
 * @param c Carta.
 */
void carta_virar(Carta *c);

/**
 * @brief Verifica se uma carta pode ser colocada sobre outra em uma coluna.
 *
 * Regra: cores alternadas e valor exatamente uma unidade menor que o da base.
 * Se base == NULL (coluna vazia), só o Rei pode ser colocado.
 *
 * @param c    Carta a ser movida.
 * @param base Carta no fim da coluna de destino, ou NULL se a coluna estiver vazia.
 * @return 1 se o movimento é válido, 0 caso contrário.
 */
int carta_pode_ir_sobre(const Carta *c, const Carta *base);

/**
 * @brief Verifica se uma carta pode ser colocada em uma fundação.
 *
 * Regra: mesmo naipe e valor exatamente uma unidade maior que o do topo.
 * Se topo == NULL (fundação vazia), só o Ás é aceito.
 *
 * @param c    Carta a ser movida.
 * @param topo Carta no topo da fundação, ou NULL se estiver vazia.
 * @return 1 se o movimento é válido, 0 caso contrário.
 */
int carta_pode_ir_fundacao(const Carta *c, const Carta *topo);

/**
 * @brief Escreve a representação textual da carta em um buffer.
 *
 * Carta virada para cima: valor (A, 2 a 10, J, Q, K) seguido da letra do naipe
 * (P, C, E, O), por exemplo "10P" ou "AC". Carta virada para baixo: "[?]".
 *
 * @param c      Carta.
 * @param buffer Buffer de destino.
 * @param tam    Tamanho do buffer em bytes (mínimo de 4).
 * @return 0 em caso de sucesso, -1 caso contrário.
 */
int carta_para_texto(const Carta *c, char *buffer, size_t tam);

#endif