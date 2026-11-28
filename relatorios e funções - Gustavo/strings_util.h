/*
 * strings_util.h
 * Funcoes utilitarias de string usadas por todo o grupo.
 * Autor: Gustavo
 *
 * Nenhuma funcao daqui usa <string.h>: tudo e feito com laco manual,
 * como pede a disciplina (cadeia de caracteres).
 */
#ifndef STRINGS_UTIL_H
#define STRINGS_UTIL_H

#include <stddef.h>

/* Recebe: s (string terminada em '\0').
 * Retorna: numero de caracteres antes do '\0' (0 se s for NULL). */
size_t tamanhoString(const char *s);

/* Recebe: destino, origem e tamanho TOTAL do buffer de destino (inclui o '\0').
 * Faz: copia origem para destino sem estourar o buffer; o resultado sempre
 *      termina em '\0'. Se a origem for maior, ela e truncada.
 * Retorna: quantidade de caracteres copiados (0 se algum ponteiro for NULL
 *          ou tamanhoDestino for 0). */
size_t copiarString(char *destino, const char *origem, size_t tamanhoDestino);

/* Recebe: duas strings.
 * Retorna: 0 se iguais; valor negativo se a < b; positivo se a > b
 *          (ordem pelo codigo dos caracteres). NULL e tratado como "". */
int compararStrings(const char *a, const char *b);

/* Recebe: s (string modificavel).
 * Faz: remove '\n' e '\r' do final (sobra do fgets). Nao faz nada se s for NULL. */
void removerQuebraDeLinha(char *s);

#endif