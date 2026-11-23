#ifndef SUPERMERCADO_H
#define SUPERMERCADO_H
#include "Pessoa.h"
#include "Relogio.h"
#define TAM_HASH 100


typedef struct no {
    CLIENTE cliente;
    struct no *prox;
} NO;

typedef struct {
    NO *inicio;
    NO *fim;
    int totalClientes;
} FILA;

typedef struct {
    int codigo;
    int aberta;
    FILA fila;
    FUNCIONARIO operador;
} CAIXA;

typedef struct {
    int maxEspera;
    int nCaixas;
    int tempoAtendimentoProduto;
    int maxPreco;
    int maxFila;
    int minFila;
} CONFIG;

typedef struct no_hash {
    char nome[MAX_NOME];
    int caixaID;
    struct no_hash *prox;
} NO_HASH;

typedef struct {
    CONFIG config;
    CAIXA *caixas;
    PRODUTO *poolProdutos;
    int totalPoolProdutos;
    char **poolNomes;
    int totalPoolNomes;
    NO_HASH *tabela[TAM_HASH];
    RELOGIO relogio;
    int totalAtendidos;
    int totalProdutosVendidos;
    float faturacaoTotal;
    float custoOfertas;
    int produtosOferecidos;
} SUPERMERCADO;

        // Funções do programa, inserir aqui as funçoes que achar necessario

void CarregarFuncionarios(SUPERMERCADO *s);
void InicializarSupermercado(SUPERMERCADO *s);
void Simular(SUPERMERCADO *s);
void MostrarEstatisticas(SUPERMERCADO *s);
void MostrarMemoria(SUPERMERCADO *s);
void LibertarMemoria(SUPERMERCADO *s);
void MostrarEstado(SUPERMERCADO *s);
void PesquisarPessoa(SUPERMERCADO *s);
void CarregarEstadoInicial(SUPERMERCADO *s);
void MostrarMemoriaDesperdicada(SUPERMERCADO *s);
void MostrarEstatisticasFinais(SUPERMERCADO *s);
void GerirCaixasDinamicas(SUPERMERCADO *s);
void GerirCaixasManualmente(SUPERMERCADO *s);
void GravarLogCSV(char *acao);
#endif
