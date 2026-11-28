/*
 * relatorio.h
 * Opcao 5 do menu: relatorios.
 * Autor: Gustavo
 *
 * DEPENDENCIAS (combinar assinaturas com o grupo):
 *   produto.h  (Miguel)   : void listarProdutos(const Produto *inicio);
 *   fila.h     (Pedro)    : void listarFila(const Fila *fila);
 *   arvore.h   (Vinicius) : void listarCargas(const NoCarga *raiz);
 *   interface.h (Alisson) : void imprimirCabecalho(const char *titulo);
 *                           void imprimirSeparador(void);
 *
 * Os tipos Produto, Fila e NoCarga vem dos .h de cada um.
 */
#ifndef RELATORIO_H
#define RELATORIO_H

#include "produto.h"
#include "fila.h"
#include "arvore.h"

/* ---- Padrao de colunas dos relatorios (valido para TODO o grupo) ----
 * Quem implementa listarProdutos / listarFila / listarCargas deve usar
 * estes formatos no printf para que as colunas fiquem alinhadas.
 * Texto sempre alinhado a esquerda (%-Ns), numeros a direita.
 */
#define COL_ID      6
#define COL_NOME    30
#define COL_CPF     11
#define COL_DIA     10

/* Produto:  id | nome | valor */
#define FMT_PRODUTO_CAB "%-6s | %-30s | %12s\n"
#define FMT_PRODUTO     "%-6d | %-30s | %12.2f\n"

/* Entrega:  idProduto | CPF | nome do destinatario */
#define FMT_ENTREGA_CAB "%-9s | %-11s | %-30s\n"
#define FMT_ENTREGA     "%-9d | %-11s | %-30s\n"

/* Carga:    idCarga | dia de saida */
#define FMT_CARGA_CAB   "%-8s | %-10s\n"
#define FMT_CARGA       "%-8d | %-10s\n"

/* Recebe: lista de produtos, fila de entregas pendentes e raiz da arvore de
 *         cargas (qualquer um pode estar vazio/NULL).
 * Faz: mostra um submenu, le a opcao com fgets (entrada invalida nao trava)
 *      e chama a listagem correspondente. Repete ate o usuario voltar (0).
 * Retorna: nada. */
void gerarRelatorio(const Produto *listaProdutos,
                    const Fila *filaEntregas,
                    const NoCarga *raizCargas);

#endif