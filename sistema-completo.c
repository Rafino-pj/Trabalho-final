#define _POSIX_C_SOURCE 200809L

#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM_NOME           100
#define TAM_CPF            12
#define TAM_DATA           11
#define MAX_ENTREGAS_CARGA 50

#define TAM_TABELA 10
#define TAM_LOGIN  30
#define TAM_SENHA  30

#define LARGURA_TELA  50
#define NOME_EMPRESA  "Boa Construck"
#define NOME_PROGRAMA "BoaLog - Gerenciamento Logistico"

#define TAM_ENTRADA 16

typedef struct Produto {
    int id;
    char nome[TAM_NOME];
    double valor;
    struct Produto *anterior;
    struct Produto *proximo;
} Produto;

typedef struct ListaProdutos {
    Produto *inicio;
    Produto *fim;
    int quantidade;
} ListaProdutos;

typedef struct Entrega {
    int idProduto;
    char cpfDestinatario[TAM_CPF];
    char nomeDestinatario[TAM_NOME];
} Entrega;

typedef struct NoEntrega {
    Entrega dados;
    struct NoEntrega *proximo;
} NoEntrega;

typedef struct Fila {
    NoEntrega *inicio;
    NoEntrega *fim;
} Fila;

typedef struct Carga {
    int idCarga;
    char diaSaidaCaminhao[TAM_DATA];
    Entrega entregas[MAX_ENTREGAS_CARGA];
    int qtdEntregas;
    struct Carga *esquerda;
    struct Carga *direita;
} Carga;

typedef struct Usuario {
    char login[TAM_LOGIN];
    char senha[TAM_SENHA];
} Usuario;

typedef struct NoUsuario {
    struct Usuario *info;
    struct NoUsuario *prox;
} NoUsuario;

size_t tamanhoString(const char *s);
size_t copiarString(char *destino, const char *origem, size_t tamanhoDestino);
int compararStrings(const char *a, const char *b);
void removerQuebraDeLinha(char *s);

void imprimirLinha(char caractere);
void imprimirSeparador(void);
void imprimirCentralizado(const char *texto);
void imprimirCabecalho(const char *titulo);
void imprimirTelaAbertura(void);
int lerString(const char *mensagem, char *destino, size_t tamanho);
int lerInteiro(const char *mensagem, int *valor);
int lerReal(const char *mensagem, double *valor);
void pausar(void);

int cadastrarUsuario(Usuario *novoUsuario, NoUsuario *tabelaUsuarios[TAM_TABELA]);
int validarUsuario(Usuario *dadoslogin, NoUsuario *tabelaUsuarios[TAM_TABELA]);

void inicializarListaProdutos(ListaProdutos *lista);
int inserirProduto(ListaProdutos *lista, int id, const char *nome, double valor);
Produto *buscarProdutoPorId(const ListaProdutos *lista, int id);
void listarProdutos(const ListaProdutos *lista);
void liberarListaProdutos(ListaProdutos *lista);

void inicializarFila(Fila *fila);
int filaVazia(const Fila *fila);
int validarCPF(const char *cpf);
int enfileirarEntrega(Fila *fila, Entrega entrega);
Entrega desenfileirarEntrega(Fila *fila);
void listarFila(const Fila *fila);
void liberarFila(Fila *fila);

int inserirCarga(Carga **raiz, Carga novaCarga);
Carga *buscarCarga(Carga *raiz, int idCarga);
void listarCargas(const Carga *raiz);
int buscarCargasPorData(const Carga *raiz, const char *diaSaidaCaminhao);
void liberarArvore(Carga **raiz);

int venderProduto(const ListaProdutos *lista, Carga *raiz);

void gerarRelatorio(const ListaProdutos *listaProdutos,
                    const Fila *filaEntregas,
                    const Carga *raizCargas);

static int dataValida(const char *data) {
    int i, dia, mes;

    if (data == NULL || strlen(data) != 10)
        return 0;

    for (i = 0; i < 10; i++) {
        if (i == 2 || i == 5) {
            if (data[i] != '/')
                return 0;
        } else if (data[i] < '0' || data[i] > '9') {
            return 0;
        }
    }

    dia = (data[0] - '0') * 10 + (data[1] - '0');
    mes = (data[3] - '0') * 10 + (data[4] - '0');

    return dia >= 1 && dia <= 31 && mes >= 1 && mes <= 12;
}

size_t tamanhoString(const char *s) {
    size_t n = 0;
    if (s == NULL) return 0;
    while (s[n] != '\0') n++;
    return n;
}

size_t copiarString(char *destino, const char *origem, size_t tamanhoDestino) {
    size_t i = 0;
    if (destino == NULL || origem == NULL || tamanhoDestino == 0) {
        if (destino != NULL && tamanhoDestino > 0) destino[0] = '\0';
        return 0;
    }
    while (origem[i] != '\0' && i < tamanhoDestino - 1) {
        destino[i] = origem[i];
        i++;
    }
    destino[i] = '\0';
    return i;
}

int compararStrings(const char *a, const char *b) {
    size_t i = 0;
    if (a == NULL) a = "";
    if (b == NULL) b = "";
    while (a[i] != '\0' && a[i] == b[i]) i++;
    return (int)((unsigned char)a[i]) - (int)((unsigned char)b[i]);
}

void removerQuebraDeLinha(char *s) {
    size_t n = tamanhoString(s);
    while (n > 0 && (s[n - 1] == '\n' || s[n - 1] == '\r')) {
        s[n - 1] = '\0';
        n--;
    }
}

void imprimirLinha(char caractere) {
    int i;
    for (i = 0; i < LARGURA_TELA; i++) {
        putchar(caractere);
    }
    putchar('\n');
}

void imprimirSeparador(void) {
    imprimirLinha('-');
}

void imprimirCentralizado(const char *texto) {
    int espacos = (LARGURA_TELA - (int)strlen(texto)) / 2;
    if (espacos < 0) {
        espacos = 0;
    }
    printf("%*s%s\n", espacos, "", texto);
}

void imprimirCabecalho(const char *titulo) {
    putchar('\n');
    imprimirLinha('=');
    imprimirCentralizado(titulo);
    imprimirLinha('=');
}

void imprimirTelaAbertura(void) {
    imprimirLinha('*');
    imprimirLinha('=');
    imprimirCentralizado(NOME_EMPRESA);
    imprimirCentralizado(NOME_PROGRAMA);
    imprimirLinha('=');
    imprimirLinha('*');
}

int lerString(const char *mensagem, char *destino, size_t tamanho) {
    size_t fim;
    int c;

    if (destino == NULL || tamanho < 2) {
        return 0;
    }

    for (;;) {
        printf("%s", mensagem);
        fflush(stdout);

        if (fgets(destino, (int)tamanho, stdin) == NULL) {
            destino[0] = '\0';
            return 0;
        }

        fim = strcspn(destino, "\n");
        if (destino[fim] == '\n') {
            destino[fim] = '\0';
            return 1;
        }

        c = getchar();
        if (c == '\n' || c == EOF) {
            return 1;
        }
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        printf("Texto muito longo. Use no maximo %d caracteres.\n",
               (int)tamanho - 1);
    }
}

int lerInteiro(const char *mensagem, int *valor) {
    char linha[32];
    char *resto;
    long numero;

    while (lerString(mensagem, linha, sizeof linha)) {
        errno = 0;
        numero = strtol(linha, &resto, 10);

        if (resto != linha && *resto == '\0' && errno == 0
                && numero >= INT_MIN && numero <= INT_MAX) {
            *valor = (int)numero;
            return 1;
        }
        printf("Entrada invalida. Digite um numero inteiro.\n");
    }
    return 0;
}

int lerReal(const char *mensagem, double *valor) {
    char linha[32];
    char *virgula;
    char *resto;
    double numero;

    while (lerString(mensagem, linha, sizeof linha)) {
        virgula = strchr(linha, ',');
        if (virgula != NULL) {
            *virgula = '.';
        }
        numero = strtod(linha, &resto);

        if (resto != linha && *resto == '\0'
                && numero >= 0 && numero <= 1e9) {
            *valor = numero;
            return 1;
        }
        printf("Valor invalido. Exemplo: 49,90\n");
    }
    return 0;
}

void pausar(void) {
    int c;
    printf("\nPressione ENTER para continuar...");
    fflush(stdout);
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static unsigned int calcularHash(const char *login) {
    unsigned int soma = 0;
    for (int i = 0; login[i] != '\0'; i++) {
        soma = soma * 31 + (unsigned char)login[i];
    }
    return soma % TAM_TABELA;
}

int cadastrarUsuario(Usuario *novoUsuario, NoUsuario *tabelaUsuarios[TAM_TABELA]) {
    if (novoUsuario == NULL || tabelaUsuarios == NULL) {
        return 0;
    }

    size_t tamLogin = strnlen(novoUsuario->login, TAM_LOGIN);
    size_t tamSenha = strnlen(novoUsuario->senha, TAM_SENHA);

    if (tamLogin == 0 || tamLogin >= TAM_LOGIN || tamSenha == 0 || tamSenha >= TAM_SENHA) {
        return 0;
    }

    unsigned int indice = calcularHash(novoUsuario->login);

    NoUsuario *atual = tabelaUsuarios[indice];
    while (atual != NULL) {
        if (strcmp(atual->info->login, novoUsuario->login) == 0) {
            return 0;
        }
        atual = atual->prox;
    }

    Usuario *usuarioAlocado = (Usuario *)malloc(sizeof(Usuario));
    if (usuarioAlocado == NULL) {
        return -1;
    }

    memcpy(usuarioAlocado->login, novoUsuario->login, tamLogin + 1);
    memcpy(usuarioAlocado->senha, novoUsuario->senha, tamSenha + 1);

    NoUsuario *novoNo = (NoUsuario *)malloc(sizeof(NoUsuario));
    if (novoNo == NULL) {
        free(usuarioAlocado);
        return -1;
    }

    novoNo->info = usuarioAlocado;
    novoNo->prox = tabelaUsuarios[indice];
    tabelaUsuarios[indice] = novoNo;

    return 1;
}

int validarUsuario(Usuario *dadoslogin, NoUsuario *tabelaUsuarios[TAM_TABELA]) {
    if (dadoslogin == NULL || tabelaUsuarios == NULL) {
        return 0;
    }

    if (strnlen(dadoslogin->login, TAM_LOGIN) >= TAM_LOGIN ||
        strnlen(dadoslogin->senha, TAM_SENHA) >= TAM_SENHA) {
        return 0;
    }

    unsigned int indice = calcularHash(dadoslogin->login);

    NoUsuario *atual = tabelaUsuarios[indice];
    while (atual != NULL) {
        if (strcmp(atual->info->login, dadoslogin->login) == 0) {
            if (strcmp(atual->info->senha, dadoslogin->senha) == 0) {
                return 1;
            }
            return 0;
        }
        atual = atual->prox;
    }

    return 0;
}

void inicializarListaProdutos(ListaProdutos *lista) {
    if (lista == NULL) return;
    lista->inicio = NULL;
    lista->fim = NULL;
    lista->quantidade = 0;
}

int inserirProduto(ListaProdutos *lista, int id, const char *nome, double valor) {
    Produto *novo;

    if (lista == NULL || nome == NULL || nome[0] == '\0') return 0;
    if (id <= 0 || valor < 0) return 0;

    if (buscarProdutoPorId(lista, id) != NULL) return 0;

    novo = (Produto *)malloc(sizeof(Produto));
    if (novo == NULL) return -1;

    novo->id = id;
    strncpy(novo->nome, nome, TAM_NOME - 1);
    novo->nome[TAM_NOME - 1] = '\0';
    novo->valor = valor;
    novo->proximo = NULL;

    if (lista->inicio == NULL) {
        novo->anterior = NULL;
        lista->inicio = novo;
        lista->fim = novo;
    } else {
        novo->anterior = lista->fim;
        lista->fim->proximo = novo;
        lista->fim = novo;
    }

    lista->quantidade++;
    return 1;
}

Produto *buscarProdutoPorId(const ListaProdutos *lista, int id) {
    Produto *atual;
    if (lista == NULL) return NULL;

    for (atual = lista->inicio; atual != NULL; atual = atual->proximo) {
        if (atual->id == id) return atual;
    }
    return NULL;
}

void listarProdutos(const ListaProdutos *lista) {
    Produto *atual;

    if (lista == NULL || lista->inicio == NULL) {
        printf("Nenhum produto cadastrado.\n");
        return;
    }

    printf("%-6s | %-30s | %12s\n", "ID", "NOME", "VALOR (R$)");
    printf("-------+--------------------------------+-------------\n");

    for (atual = lista->inicio; atual != NULL; atual = atual->proximo) {
        printf("%-6d | %-30s | %12.2f\n", atual->id, atual->nome, atual->valor);
    }
}

void liberarListaProdutos(ListaProdutos *lista) {
    Produto *atual, *proximo;
    if (lista == NULL) return;

    atual = lista->inicio;
    while (atual != NULL) {
        proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }

    lista->inicio = NULL;
    lista->fim = NULL;
    lista->quantidade = 0;
}

void inicializarFila(Fila *fila) {
    if (fila == NULL) return;
    fila->inicio = NULL;
    fila->fim = NULL;
}

int validarCPF(const char *cpf) {
    if (cpf == NULL) return 0;
    if (strlen(cpf) != 11) return 0;

    for (int i = 0; i < 11; i++) {
        if (cpf[i] < '0' || cpf[i] > '9') {
            return 0;
        }
    }
    return 1;
}

int filaVazia(const Fila *fila) {
    if (fila == NULL) return 1;
    return fila->inicio == NULL;
}

int enfileirarEntrega(Fila *fila, Entrega entrega) {
    NoEntrega *novo;

    if (fila == NULL) return 0;
    if (entrega.idProduto <= 0) return 0;
    if (entrega.nomeDestinatario[0] == '\0') return 0;

    if (!validarCPF(entrega.cpfDestinatario)) {
        printf("CPF invalido! Digite 11 numeros.\n");
        return 0;
    }

    novo = (NoEntrega *)malloc(sizeof(NoEntrega));
    if (novo == NULL) return -1;

    novo->dados = entrega;
    novo->proximo = NULL;

    if (fila->inicio == NULL) {
        fila->inicio = novo;
        fila->fim = novo;
    } else {
        fila->fim->proximo = novo;
        fila->fim = novo;
    }

    return 1;
}

Entrega desenfileirarEntrega(Fila *fila) {
    Entrega entrega = {0, "", ""};

    if (filaVazia(fila)) {
        printf("Nenhuma entrega disponivel na fila.\n");
        return entrega;
    }

    NoEntrega *aux = fila->inicio;
    entrega = aux->dados;
    fila->inicio = aux->proximo;

    if (fila->inicio == NULL) {
        fila->fim = NULL;
    }

    free(aux);
    return entrega;
}

void listarFila(const Fila *fila) {
    NoEntrega *atual;

    if (fila == NULL || fila->inicio == NULL) {
        printf("Nenhuma entrega cadastrada.\n");
        return;
    }

    printf("%-10s | %-11s | %-30s\n",
           "ID PRODUTO", "CPF", "DESTINATARIO");
    printf("----------------------------------------------------------\n");

    for (atual = fila->inicio; atual != NULL; atual = atual->proximo) {
        printf("%-10d | %-11s | %-30s\n",
               atual->dados.idProduto,
               atual->dados.cpfDestinatario,
               atual->dados.nomeDestinatario);
    }
}

void liberarFila(Fila *fila) {
    NoEntrega *atual;
    NoEntrega *proximo;

    if (fila == NULL) return;

    atual = fila->inicio;
    while (atual != NULL) {
        proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }

    fila->inicio = NULL;
    fila->fim = NULL;
}

static void imprimirCarga(const Carga *carga) {
    int i;

    printf("Carga %d | Saida: %s | Entregas: %d/%d\n",
           carga->idCarga,
           carga->diaSaidaCaminhao,
           carga->qtdEntregas,
           MAX_ENTREGAS_CARGA);

    if (carga->qtdEntregas <= 0) {
        printf("  Nenhuma entrega na carga.\n");
        return;
    }

    for (i = 0; i < carga->qtdEntregas; i++) {
        printf("  %d) Produto %d | CPF %s | %s\n",
               i + 1,
               carga->entregas[i].idProduto,
               carga->entregas[i].cpfDestinatario,
               carga->entregas[i].nomeDestinatario);
    }
}

int inserirCarga(Carga **raiz, Carga novaCarga) {
    Carga *atual, *novo;

    if (raiz == NULL) return 0;
    if (novaCarga.idCarga <= 0 || !dataValida(novaCarga.diaSaidaCaminhao)) return 0;
    if (novaCarga.qtdEntregas < 0 || novaCarga.qtdEntregas > MAX_ENTREGAS_CARGA) return 0;
    if (buscarCarga(*raiz, novaCarga.idCarga) != NULL) return 0;

    novo = (Carga *)malloc(sizeof(Carga));
    if (novo == NULL) return -1;

    *novo = novaCarga;
    novo->esquerda = NULL;
    novo->direita = NULL;

    if (*raiz == NULL) {
        *raiz = novo;
        return 1;
    }

    atual = *raiz;
    while (atual != NULL) {
        if (novaCarga.idCarga < atual->idCarga) {
            if (atual->esquerda == NULL) {
                atual->esquerda = novo;
                return 1;
            }
            atual = atual->esquerda;
        } else if (novaCarga.idCarga > atual->idCarga) {
            if (atual->direita == NULL) {
                atual->direita = novo;
                return 1;
            }
            atual = atual->direita;
        } else {
            free(novo);
            return 0;
        }
    }

    free(novo);
    return 0;
}

Carga *buscarCarga(Carga *raiz, int idCarga) {
    Carga *atual = raiz;

    while (atual != NULL) {
        if (idCarga == atual->idCarga)
            return atual;
        else if (idCarga < atual->idCarga)
            atual = atual->esquerda;
        else
            atual = atual->direita;
    }

    return NULL;
}

void listarCargas(const Carga *raiz) {
    if (raiz == NULL) return;

    listarCargas(raiz->esquerda);
    imprimirCarga(raiz);
    printf("----------------------------------------\n");
    listarCargas(raiz->direita);
}

int buscarCargasPorData(const Carga *raiz, const char *diaSaidaCaminhao) {
    int achadas = 0;

    if (raiz == NULL || diaSaidaCaminhao == NULL) return 0;

    achadas += buscarCargasPorData(raiz->esquerda, diaSaidaCaminhao);

    if (strcmp(raiz->diaSaidaCaminhao, diaSaidaCaminhao) == 0) {
        imprimirCarga(raiz);
        achadas++;
    }

    achadas += buscarCargasPorData(raiz->direita, diaSaidaCaminhao);

    return achadas;
}

void liberarArvore(Carga **raiz) {
    if (raiz == NULL || *raiz == NULL) return;

    liberarArvore(&((*raiz)->esquerda));
    liberarArvore(&((*raiz)->direita));

    free(*raiz);
    *raiz = NULL;
}

static int lerLinha(char *buffer, int tamanho) {
    size_t n;
    if (fgets(buffer, tamanho, stdin) == NULL) return 0;

    n = strlen(buffer);
    if (n > 0 && buffer[n - 1] == '\n') {
        buffer[n - 1] = '\0';
    } else {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    return 1;
}

static int mostrarCargasCompativeis(const Carga *no, const char *data) {
    int encontradas = 0;

    if (no == NULL) return 0;

    encontradas += mostrarCargasCompativeis(no->esquerda, data);

    if (strcmp(no->diaSaidaCaminhao, data) == 0 &&
        no->qtdEntregas < MAX_ENTREGAS_CARGA) {
        printf("%-8d | %-12s | %2d/%d\n",
               no->idCarga, no->diaSaidaCaminhao,
               no->qtdEntregas, MAX_ENTREGAS_CARGA);
        encontradas++;
    }

    encontradas += mostrarCargasCompativeis(no->direita, data);

    return encontradas;
}

int venderProduto(const ListaProdutos *lista, Carga *raiz) {
    char entrada[TAM_NOME];
    char data[TAM_DATA];
    int id, idCargaEscolhida, encontradas, confirmar;
    Produto *produto;
    Carga *cargaDestino;
    Entrega novaEntrega;

    if (lista == NULL) return -1;

    printf("Id do produto: ");
    if (!lerLinha(entrada, sizeof(entrada))) return -1;

    if (sscanf(entrada, "%d", &id) != 1 || id <= 0) {
        printf("Id invalido. Digite um numero inteiro positivo.\n");
        return -1;
    }

    produto = buscarProdutoPorId(lista, id);
    if (produto == NULL) {
        printf("Produto com id %d nao encontrado.\n", id);
        return -1;
    }
    printf("Produto: %s | R$ %.2f\n", produto->nome, produto->valor);

    printf("Data de entrega desejada (DD/MM/AAAA): ");
    if (!lerLinha(data, sizeof(data))) return -1;

    if (!dataValida(data)) {
        printf("Data invalida. Use o formato DD/MM/AAAA.\n");
        return -1;
    }

    if (raiz == NULL) {
        printf("Nenhuma carga cadastrada. Nao ha carga disponivel.\n");
        return 0;
    }

    printf("\nCargas compativeis com a data %s:\n", data);
    printf("%-8s | %-12s | %s\n", "CARGA", "SAIDA", "ENTREGAS");
    printf("---------+--------------+---------\n");

    encontradas = mostrarCargasCompativeis(raiz, data);

    if (encontradas == 0) {
        printf("(nenhuma)\n");
        printf("Nao ha carga disponivel para a data %s.\n", data);
        return 0;
    }

    printf("\nO produto \"%s\" pode entrar em %d carga(s) acima.\n",
           produto->nome, encontradas);

    if (!lerInteiro("\nDeseja programar a entrega em uma dessas cargas? (1-Sim / 0-Nao): ", &confirmar) || confirmar != 1) {
        return encontradas;
    }

    if (!lerInteiro("Informe o ID da carga desejada: ", &idCargaEscolhida)) {
        return -1;
    }

    cargaDestino = buscarCarga(raiz, idCargaEscolhida);
    if (cargaDestino == NULL || strcmp(cargaDestino->diaSaidaCaminhao, data) != 0) {
        printf("Carga %d nao encontrada ou nao sai na data %s.\n", idCargaEscolhida, data);
        return -1;
    }

    if (cargaDestino->qtdEntregas >= MAX_ENTREGAS_CARGA) {
        printf("A carga %d ja atingiu a capacidade maxima.\n", idCargaEscolhida);
        return -1;
    }

    memset(&novaEntrega, 0, sizeof(novaEntrega));
    novaEntrega.idProduto = produto->id;

    if (!lerString("Nome do destinatario: ", novaEntrega.nomeDestinatario, sizeof(novaEntrega.nomeDestinatario)) ||
        novaEntrega.nomeDestinatario[0] == '\0') {
        printf("Nome invalido.\n");
        return -1;
    }

    if (!lerString("CPF (11 digitos): ", novaEntrega.cpfDestinatario, sizeof(novaEntrega.cpfDestinatario)) ||
        !validarCPF(novaEntrega.cpfDestinatario)) {
        printf("CPF invalido! Digite 11 numeros.\n");
        return -1;
    }

    cargaDestino->entregas[cargaDestino->qtdEntregas++] = novaEntrega;
    printf("Venda concluida! Entrega adicionada diretamente na Carga %d (saida %s).\n",
           cargaDestino->idCarga, cargaDestino->diaSaidaCaminhao);

    return encontradas;
}

static int lerOpcaoRelatorio(void) {
    char buf[TAM_ENTRADA];
    size_t i = 0;
    int valor = 0;

    if (fgets(buf, sizeof(buf), stdin) == NULL) return 0;
    removerQuebraDeLinha(buf);

    if (buf[0] == '\0') return -1;
    while (buf[i] != '\0') {
        if (buf[i] < '0' || buf[i] > '9') return -1;
        valor = valor * 10 + (buf[i] - '0');
        i++;
    }
    return valor;
}

static void mostrarProdutos(const ListaProdutos *lista) {
    imprimirCabecalho("PRODUTOS CADASTRADOS");
    listarProdutos(lista);
    imprimirSeparador();
}

static void mostrarEntregas(const Fila *fila) {
    imprimirCabecalho("ENTREGAS PENDENTES");
    listarFila(fila);
    imprimirSeparador();
}

static void mostrarCargas(const Carga *raiz) {
    imprimirCabecalho("CARGAS E ENTREGAS");
    if (raiz == NULL) {
        printf("Nenhuma carga cadastrada.\n");
    } else {
        listarCargas(raiz);
    }
    imprimirSeparador();
}

void gerarRelatorio(const ListaProdutos *listaProdutos,
                    const Fila *filaEntregas,
                    const Carga *raizCargas) {
    int opcao;
    do {
        imprimirCabecalho("RELATORIOS");
        printf("1 - Produtos cadastrados\n");
        printf("2 - Entregas pendentes (fila)\n");
        printf("3 - Cargas e entregas\n");
        printf("4 - Todos\n");
        printf("0 - Voltar\n");
        printf("Escolha: ");

        opcao = lerOpcaoRelatorio();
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

static int opcaoValidarUsuario(NoUsuario *tabela[TAM_TABELA]) {
    Usuario dados;

    imprimirCabecalho("VALIDACAO DE USUARIO");
    if (!lerString("Login: ", dados.login, sizeof dados.login) ||
        !lerString("Senha: ", dados.senha, sizeof dados.senha)) {
        return 0;
    }
    if (dados.login[0] == '\0' || dados.senha[0] == '\0') {
        printf("Login e senha nao podem ficar vazios.\n");
        return 0;
    }
    if (!validarUsuario(&dados, tabela)) {
        printf("Login ou senha incorretos.\n");
        return 0;
    }
    printf("Acesso liberado.\n");
    return 1;
}

static void opcaoCadastrarProduto(ListaProdutos *lista) {
    int id, resultado;
    char nome[TAM_NOME];
    double valor;

    imprimirCabecalho("CADASTRO DE PRODUTOS");
    if (!lerInteiro("Id: ", &id) ||
        !lerString("Nome: ", nome, sizeof nome) ||
        !lerReal("Valor (R$): ", &valor)) {
        return;
    }

    resultado = inserirProduto(lista, id, nome, valor);
    if (resultado == 1) {
        printf("Produto cadastrado.\n");
    } else if (resultado == 0) {
        printf("Dados invalidos ou id ja cadastrado.\n");
    } else {
        printf("Sem memoria.\n");
    }
}

static void cadastrarEntrega(const ListaProdutos *lista, Fila *fila) {
    Entrega entrega;
    int resultado;

    memset(&entrega, 0, sizeof entrega);
    if (!lerInteiro("Id do produto: ", &entrega.idProduto)) {
        return;
    }
    if (buscarProdutoPorId(lista, entrega.idProduto) == NULL) {
        printf("Produto nao encontrado.\n");
        return;
    }
    if (!lerString("Nome do destinatario: ", entrega.nomeDestinatario,
                   sizeof entrega.nomeDestinatario) ||
        !lerString("CPF (11 digitos): ", entrega.cpfDestinatario,
                   sizeof entrega.cpfDestinatario)) {
        return;
    }
    if (entrega.nomeDestinatario[0] == '\0') {
        printf("O nome nao pode ficar vazio.\n");
        return;
    }

    resultado = enfileirarEntrega(fila, entrega);
    if (resultado == 1) {
        printf("Entrega adicionada a fila.\n");
    } else if (resultado == 0) {
        printf("Entrega nao cadastrada.\n");
    } else {
        printf("Sem memoria.\n");
    }
}

static void montarCarga(Fila *fila, Carga **raiz) {
    Carga nova;
    const NoEntrega *no;
    int i, resultado;

    if (filaVazia(fila)) {
        printf("Fila vazia: cadastre entregas antes de montar a carga.\n");
        return;
    }

    memset(&nova, 0, sizeof nova);
    if (!lerInteiro("Id da carga: ", &nova.idCarga)) {
        return;
    }
    if (buscarCarga(*raiz, nova.idCarga) != NULL) {
        printf("Ja existe uma carga com esse id.\n");
        return;
    }
    if (!lerString("Dia de saida (DD/MM/AAAA): ", nova.diaSaidaCaminhao,
                   sizeof nova.diaSaidaCaminhao)) {
        return;
    }

    for (no = fila->inicio;
         no != NULL && nova.qtdEntregas < MAX_ENTREGAS_CARGA;
         no = no->proximo) {
        nova.entregas[nova.qtdEntregas++] = no->dados;
    }

    resultado = inserirCarga(raiz, nova);
    if (resultado == 1) {
        for (i = 0; i < nova.qtdEntregas; i++) {
            desenfileirarEntrega(fila);
        }
        printf("Carga montada com %d entrega(s).\n", nova.qtdEntregas);
    } else if (resultado == 0) {
        printf("Carga nao cadastrada: confira o id e a data.\n");
    } else {
        printf("Sem memoria.\n");
    }
}

static void opcaoEntregasECargas(const ListaProdutos *lista, Fila *fila,
                                 Carga **raiz) {
    int opcao;

    imprimirCabecalho("ENTREGAS E CARGAS");
    printf("1 - Cadastrar entrega\n");
    printf("2 - Montar carga com as entregas da fila\n");
    printf("0 - Voltar\n");
    if (!lerInteiro("Escolha uma opcao: ", &opcao)) {
        return;
    }

    switch (opcao) {
        case 1: cadastrarEntrega(lista, fila); break;
        case 2: montarCarga(fila, raiz);       break;
        case 0:                                break;
        default: printf("Opcao inexistente.\n");
    }
}

static void opcaoVenderProduto(const ListaProdutos *lista, Carga *raiz) {
    imprimirCabecalho("VENDA DE PRODUTO");
    venderProduto(lista, raiz);
}

static void opcaoRelatorios(const ListaProdutos *lista, const Fila *fila, const Carga *raiz) {
    gerarRelatorio(lista, fila, raiz);
}

static void mostrarMenu(void) {
    imprimirCabecalho("MENU PRINCIPAL");
    printf("1 - Validar usuario\n");
    printf("2 - Cadastrar produtos\n");
    printf("3 - Cadastrar entregas e montar cargas\n");
    printf("4 - Vender produto\n");
    printf("5 - Relatorios\n");
    printf("6 - Sair\n");
    imprimirSeparador();
}

int main(void) {
    ListaProdutos produtos;
    Fila entregas;
    Carga *cargas = NULL;
    NoUsuario *usuarios[TAM_TABELA] = { NULL };
    Usuario usuarioTeste = { "admin", "1234" };
    int opcao;
    int logado = 0;

    inicializarListaProdutos(&produtos);
    inicializarFila(&entregas);
    if (cadastrarUsuario(&usuarioTeste, usuarios) != 1) {
        printf("Nao foi possivel cadastrar o usuario inicial.\n");
    }

    imprimirTelaAbertura();

    do {
        mostrarMenu();
        if (!lerInteiro("Escolha uma opcao: ", &opcao)) {
            break;
        }

        if (opcao >= 2 && opcao <= 5 && !logado) {
            printf("Acesso negado: valide o usuario na opcao 1.\n");
            pausar();
            continue;
        }

        switch (opcao) {
            case 1: logado = opcaoValidarUsuario(usuarios);              break;
            case 2: opcaoCadastrarProduto(&produtos);                    break;
            case 3: opcaoEntregasECargas(&produtos, &entregas, &cargas); break;
            case 4: opcaoVenderProduto(&produtos, cargas);               break;
            case 5: opcaoRelatorios(&produtos, &entregas, cargas);       break;
            case 6:                                                      break;
            default: printf("Opcao inexistente.\n");
        }

        if (opcao != 6) {
            pausar();
        }
    } while (opcao != 6);

    liberarListaProdutos(&produtos);
    liberarFila(&entregas);
    liberarArvore(&cargas);

    printf("\nPrograma encerrado.\n");
    return 0;
}
