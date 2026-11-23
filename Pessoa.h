#ifndef PESSOA_H
#define PESSOA_H

#define MAX_NOME 100

typedef struct {
    int codigo;
    char nome[MAX_NOME];
    float preco;
    int tempoCompra;
    int tempoCaixa;
} PRODUTO;

typedef struct no_produto {
    PRODUTO produto;
    struct no_produto *prox;
} NO_PRODUTO;

typedef struct {
    int id;
    char nome[MAX_NOME];
    NO_PRODUTO *listaProdutos;
    int totalProdutos;
    float valorTotal;
    int instanteEntrada;
    int tempoAtendimento;
} CLIENTE;

typedef struct {
    int codigo;
    char nome[MAX_NOME];
    int clientesAtendidos;
    int produtosPassados;
    float totalVendas;
} FUNCIONARIO;

#endif
