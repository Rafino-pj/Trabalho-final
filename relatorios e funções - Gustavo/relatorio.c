/*
 * relatorio.c
 * Implementacao da opcao 5 (relatorios).
 * Autor: Gustavo
 */
#include <stdio.h>
#include "relatorio.h"
#include "strings_util.h"
#include "interface.h"

#define TAM_ENTRADA 16

/* Le uma opcao numerica do submenu.
 * Retorna: o numero lido, ou -1 se a entrada for invalida/vazia/EOF. */
static int lerOpcao(void) {
    char buf[TAM_ENTRADA];
    size_t i = 0;
    int valor = 0;

    if (fgets(buf, sizeof(buf), stdin) == NULL) return 0; /* EOF: volta */
    removerQuebraDeLinha(buf);

    if (buf[0] == '\0') return -1;
    while (buf[i] != '\0') {
        if (buf[i] < '0' || buf[i] > '9') return -1;
        valor = valor * 10 + (buf[i] - '0');
        i++;
    }
    return valor;
}

static void mostrarProdutos(const Produto *lista) {
    imprimirCabecalho("PRODUTOS CADASTRADOS");
    if (lista == NULL) {
        printf("Nenhum produto cadastrado.\n");
    } else {
        printf(FMT_PRODUTO_CAB, "ID", "NOME", "VALOR");
        imprimirSeparador();
        listarProdutos(lista);
    }
    imprimirSeparador();
}

static void mostrarEntregas(const Fila *fila) {
    imprimirCabecalho("ENTREGAS PENDENTES");
    if (fila == NULL || filaVazia(fila)) {
        printf("Nenhuma entrega pendente na fila.\n");
    } else {
        printf(FMT_ENTREGA_CAB, "ID PROD.", "CPF", "DESTINATARIO");
        imprimirSeparador();
        listarFila(fila);
    }
    imprimirSeparador();
}

static void mostrarCargas(const NoCarga *raiz) {
    imprimirCabecalho("CARGAS E ENTREGAS");
    if (raiz == NULL) {
        printf("Nenhuma carga cadastrada.\n");
    } else {
        listarCargas(raiz); /* imprime cada carga seguida de suas entregas */
    }
    imprimirSeparador();
}

void gerarRelatorio(const Produto *listaProdutos,
                    const Fila *filaEntregas,
                    const NoCarga *raizCargas) {
    int opcao;
    do {
        imprimirCabecalho("RELATORIOS");
        printf("1 - Produtos cadastrados\n");
        printf("2 - Entregas pendentes (fila)\n");
        printf("3 - Cargas e entregas\n");
        printf("4 - Todos\n");
        printf("0 - Voltar\n");
        printf("Escolha: ");

        opcao = lerOpcao();
        switch (opcao) {
            case 1: mostrarProdutos(listaProdutos); break;
            case 2: mostrarEntregas(filaEntregas);  break;
            case 3: mostrarCargas(raizCargas);      break;
            case 4:
                mostrarProdutos(listaProdutos);
                mostrarEntregas(filaEntregas);
                mostrarCargas(raizCargas);
                break;
            case 0: break;
            default: printf("Opcao invalida. Digite um numero de 0 a 4.\n");
        }
    } while (opcao != 0);
}