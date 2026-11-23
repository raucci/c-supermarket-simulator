#include "Supermercado.h"
#include "Uteis.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

unsigned int Hash(char *str) {
    unsigned int hash = 5381;
    int c;
    while ((c = *str++)) hash = ((hash << 5) + hash) + c;   //ASCII usado para facilitar a pesquisa de clientes!
    return hash % TAM_HASH;
}

void LimparTabela(SUPERMERCADO *s) {
    for (int i = 0; i < TAM_HASH; i++) {
        NO_HASH *atual = s->tabela[i];
        while (atual) {
            NO_HASH *temp = atual;
            atual = atual->prox;
            free(temp);
        }
        s->tabela[i] = NULL;
    }
}

void AtualizarHash(SUPERMERCADO *s) {
    LimparTabela(s);
    for (int i = 0; i < s->config.nCaixas; i++) {
        if (!s->caixas[i].aberta) continue;
        NO *atual = s->caixas[i].fila.inicio;
        while (atual) {
            unsigned int h = Hash(atual->cliente.nome);
            NO_HASH *novo = malloc(sizeof(NO_HASH));
            strcpy(novo->nome, atual->cliente.nome);
            novo->caixaID = s->caixas[i].codigo;
            novo->prox = s->tabela[h];
            s->tabela[h] = novo;
            atual = atual->prox;
        }
    }
}

void CarregarConfig(SUPERMERCADO *s) {
    FILE *f = fopen("Configuracao.txt", "r");
    if (!f) return;
    char chave[50];
    int val;
    while (fscanf(f, "%s %d", chave, &val) == 2) {
        if (strcmp(chave, "MAX_ESPERA") == 0) s->config.maxEspera = val;
        else if (strcmp(chave, "N_CAIXAS") == 0) s->config.nCaixas = val;
        else if (strcmp(chave, "TEMPO_ATENDIMENTO_PRODUTO") == 0) s->config.tempoAtendimentoProduto = val;
        else if (strcmp(chave, "MAX_PRECO") == 0) s->config.maxPreco = val;
        else if (strcmp(chave, "MAX_FILA") == 0) s->config.maxFila = val;
        else if (strcmp(chave, "MIN_FILA") == 0) s->config.minFila = val;
    }
    fclose(f);
}

void CarregarPools(SUPERMERCADO *s) { //malloc para produtos
    FILE *f;
    char linha[256];

    f = fopen("produtos.txt", "r");
    if (f) {
        s->totalPoolProdutos = 0;
        while (fgets(linha, sizeof(linha), f)) s->totalPoolProdutos++;
        rewind(f);
        s->poolProdutos = malloc(sizeof(PRODUTO) * s->totalPoolProdutos);
        int i = 0;
        while (fgets(linha, sizeof(linha), f)) {
            if (sscanf(linha, "%d\t%[^\t]\t%f", &s->poolProdutos[i].codigo, s->poolProdutos[i].nome, &s->poolProdutos[i].preco) == 3) i++;
        }
        s->totalPoolProdutos = i;
        fclose(f);
    }

    f = fopen("clientes.txt", "r");
    if (f) {
        s->totalPoolNomes = 0;
        while (fgets(linha, sizeof(linha), f)) s->totalPoolNomes++;
        rewind(f);
        s->poolNomes = malloc(sizeof(char*) * s->totalPoolNomes);
        int i = 0;
        while (fgets(linha, sizeof(linha), f)) {
            int idLixo; char nome[100];
            if (sscanf(linha, "%d\t%[^\r\n]", &idLixo, nome) == 2) {
                s->poolNomes[i] = strdup(nome);
                i++;
            }
        }
        s->totalPoolNomes = i;
        fclose(f);
    }
}

void CarregarFuncionarios(SUPERMERCADO *s) {        //abre o funcionarios.txt e usa os dados dos funcionarios para mostrar no caixa
    FILE *f = fopen("funcionarios.txt", "r");
    if (!f) return;
    char linha[256];
    for (int i = 0; i < s->config.nCaixas; i++) {
        if (fgets(linha, sizeof(linha), f)) {
            sscanf(linha, "%d\t%[^\r\n]", &s->caixas[i].operador.codigo, s->caixas[i].operador.nome);
            s->caixas[i].operador.clientesAtendidos = 0;
            s->caixas[i].operador.produtosPassados = 0;
            s->caixas[i].operador.totalVendas = 0;
        }
    }
    fclose(f);
}
void InicializarSupermercado(SUPERMERCADO *s) {
    s->totalPoolProdutos = 0; s->totalPoolNomes = 0;
    s->poolProdutos = NULL; s->poolNomes = NULL;
    s->totalAtendidos = 0; s->totalProdutosVendidos = 0;
    s->faturacaoTotal = 0; s->custoOfertas = 0; s->produtosOferecidos = 0;
    for (int i = 0; i < TAM_HASH; i++) s->tabela[i] = NULL;

    InicializarRelogio(&s->relogio);

    s->config.maxEspera = 120;
    s->config.nCaixas = 6;
    s->config.tempoAtendimentoProduto = 6;
    s->config.maxPreco = 40;
    s->config.maxFila = 7;
    s->config.minFila = 3;

    CarregarConfig(s);
    CarregarPools(s);

    s->caixas = malloc(sizeof(CAIXA) * s->config.nCaixas);
    for (int i = 0; i < s->config.nCaixas; i++) {
        s->caixas[i].codigo = i + 1;
        s->caixas[i].aberta = (i == 0); // Apenas a primeira caixa começa aberta
        s->caixas[i].fila.inicio = s->caixas[i].fila.fim = NULL;
        s->caixas[i].fila.totalClientes = 0;
        sprintf(s->caixas[i].operador.nome, "Op_%d", i+1);
    }

    CarregarFuncionarios(s);
    CarregarEstadoInicial(s);
    AtualizarHash(s);
}

void Simular(SUPERMERCADO *s) {     //faz o avanço de tempo
    int passo = 10;
    AvancarRelogio(&s->relogio, passo);
    if (Aleatorio(0, 100) < 40) {
        CLIENTE c;
        c.id = Aleatorio(1, 9999);
        strcpy(c.nome, s->poolNomes[Aleatorio(0, s->totalPoolNomes - 1)]);
        c.totalProdutos = Aleatorio(1, 8);
        c.listaProdutos = NULL;
        c.valorTotal = 0;
        c.tempoAtendimento = 0;
        for (int i = 0; i < c.totalProdutos; i++) {
            NO_PRODUTO *np = malloc(sizeof(NO_PRODUTO));
            np->produto = s->poolProdutos[Aleatorio(0, s->totalPoolProdutos - 1)];
            c.valorTotal += np->produto.preco;
            c.tempoAtendimento += Aleatorio(2, s->config.tempoAtendimentoProduto);
            np->prox = c.listaProdutos;
            c.listaProdutos = np;
        }
        c.instanteEntrada = s->relogio.totalSegundos;
        int m = -1, minF = 999;
        for (int i = 0; i < s->config.nCaixas; i++) {
            if (s->caixas[i].aberta && s->caixas[i].fila.totalClientes < minF) {
                minF = s->caixas[i].fila.totalClientes; m = i;
            }
        }
        if (m != -1) {
            NO *novo = malloc(sizeof(NO));
            novo->cliente = c; novo->prox = NULL;
            if (s->caixas[m].fila.fim) s->caixas[m].fila.fim->prox = novo;
            else s->caixas[m].fila.inicio = novo;
            s->caixas[m].fila.fim = novo;
            s->caixas[m].fila.totalClientes++;
        }
    }
    for (int i = 0; i < s->config.nCaixas; i++) {
        if (s->caixas[i].aberta && s->caixas[i].fila.inicio) {
            CLIENTE *c = &s->caixas[i].fila.inicio->cliente;
            c->tempoAtendimento -= passo;
            if (c->tempoAtendimento <= 0) {
                int espera = s->relogio.totalSegundos - c->instanteEntrada;
                float v = c->valorTotal;
                if (espera > s->config.maxEspera) {
                    float oferta = c->listaProdutos->produto.preco;
                    s->custoOfertas += oferta; s->produtosOferecidos++; v -= oferta;
                    printf("\n[PENALIZACAO] Caixa %d: O cliente '%s' esperou %ds! Produto '%s' oferecido.\n",
                           s->caixas[i].codigo, c->nome, espera, c->listaProdutos->produto.nome);
                }
                s->faturacaoTotal += v; s->totalAtendidos++;
                s->totalProdutosVendidos += c->totalProdutos;
                s->caixas[i].operador.clientesAtendidos++;
                s->caixas[i].operador.produtosPassados += c->totalProdutos;
                s->caixas[i].operador.totalVendas += v;
                NO *temp = s->caixas[i].fila.inicio;
                s->caixas[i].fila.inicio = temp->prox;
                if (!s->caixas[i].fila.inicio) s->caixas[i].fila.fim = NULL;
                NO_PRODUTO *p = temp->cliente.listaProdutos;
                while (p) { NO_PRODUTO *tp = p; p = p->prox; free(tp); }
                free(temp); s->caixas[i].fila.totalClientes--;
            }
        }
    }
    AtualizarHash(s);
}

void MostrarEstado(SUPERMERCADO *s) {
    printf("\n===== ESTADO ATUAL =====\n");
    printf("Hora: "); MostrarHora(s->relogio); printf("\n");
    for (int i = 0; i < s->config.nCaixas; i++) {
        printf("Caixa %d [%s] | Operador: %s | Fila: %d\n",
               s->caixas[i].codigo, s->caixas[i].aberta ? "ON " : "OFF",
               s->caixas[i].operador.nome, s->caixas[i].fila.totalClientes);
        NO *atual = s->caixas[i].fila.inicio;
        if (atual) {
            printf("   -> Clientes: ");
            while (atual) { printf("'%s' ", atual->cliente.nome); atual = atual->prox; }
            printf("\n");
        }
    }
}

void PesquisarPessoa(SUPERMERCADO *s) {         //pesquisa cliente usando hash O1
    char nome[100];
    printf("\nNome do cliente: ");
    scanf(" %[^\n]", nome);
    unsigned int h = Hash(nome);
    NO_HASH *at = s->tabela[h];
    while (at) {
        if (strcmp(at->nome, nome) == 0) {
            printf("\n>>> ENCONTRADO: '%s' esta na Caixa %d!\n", at->nome, at->caixaID);
            return;
        }
        at = at->prox;
    }
    printf("\n[AVISO] '%s' nao encontrado.\n", nome);
}

void MostrarEstatisticas(SUPERMERCADO *s) {         //tabela mostrando o estado atual do mercado
    printf("\n--- Estatisticas ---\nAtendidos: %d\nProdutos: %d\nFaturacao: %.2f EUR\nOfertas: %.2f EUR (%d itens)\n", s->totalAtendidos, s->totalProdutosVendidos, s->faturacaoTotal, s->custoOfertas, s->produtosOferecidos);
    int mP = -1, idP = -1;
    for(int i=0; i<s->config.nCaixas; i++) {
        if(s->caixas[i].operador.clientesAtendidos > mP) { mP = s->caixas[i].operador.clientesAtendidos; idP = i; }
    }
    if(idP != -1) printf("Melhor Caixa: %d (%d clientes)\n", s->caixas[idP].codigo, mP);
}

void MostrarMemoria(SUPERMERCADO *s) {      //mostra em bytes a memoria do programa
    size_t t = sizeof(SUPERMERCADO) + (sizeof(CAIXA) * s->config.nCaixas);
    for(int i=0; i<s->config.nCaixas; i++) t += (sizeof(NO) * s->caixas[i].fila.totalClientes);
    printf("Memoria estimada: %zu bytes\n", t);
}

void LibertarMemoria(SUPERMERCADO *s) {     //limpa toda a memoria e evita memory leaks
    for (int i = 0; i < s->config.nCaixas; i++) {
        NO *at = s->caixas[i].fila.inicio;
        while (at) {
            NO *t = at;
            at = at->prox;
            NO_PRODUTO *p = t->cliente.listaProdutos;
            while (p) {
                NO_PRODUTO *tp = p;
                p = p->prox;
                free(tp);
            }
            free(t);
        }
    }
    free(s->caixas);
    free(s->poolProdutos);
    for (int i = 0; i < s->totalPoolNomes; i++) free(s->poolNomes[i]);
    free(s->poolNomes);
    LimparTabela(s);
}



void CarregarEstadoInicial(SUPERMERCADO *s) {
    FILE *f = fopen("Dados.txt", "r");
    if (!f) return;

    int nCaixasFicheiro;
    if (fscanf(f, "%d", &nCaixasFicheiro) != 1) { fclose(f); return; }

    int limite = (nCaixasFicheiro < s->config.nCaixas) ? nCaixasFicheiro : s->config.nCaixas;

    for (int i = 0; i < limite; i++) {
        int estado, nClientes;
        char lixo[50];

        fscanf(f, "%s %d", lixo, &estado);
        s->caixas[i].aberta = estado;

        fscanf(f, "%d", &nClientes);

        for (int j = 0; j < nClientes; j++) {
            char nomeCliente[100];
            int nProdutos;


            fscanf(f, " %[^:]: %d", nomeCliente, &nProdutos);


            CLIENTE c;
            c.id = Aleatorio(1, 9999);
            strcpy(c.nome, nomeCliente);
            c.totalProdutos = nProdutos;
            c.listaProdutos = NULL;
            c.valorTotal = 0;
            c.tempoAtendimento = 0;
            c.instanteEntrada = 0;

            for(int p = 0; p < nProdutos; p++) {
                NO_PRODUTO *np = malloc(sizeof(NO_PRODUTO));
                np->produto = s->poolProdutos[Aleatorio(0, s->totalPoolProdutos - 1)];
                c.valorTotal += np->produto.preco;
                c.tempoAtendimento += Aleatorio(2, s->config.tempoAtendimentoProduto);
                np->prox = c.listaProdutos;
                c.listaProdutos = np;
            }


            NO *novo = malloc(sizeof(NO));
            novo->cliente = c;
            novo->prox = NULL;
            if (s->caixas[i].fila.fim) s->caixas[i].fila.fim->prox = novo;
            else s->caixas[i].fila.inicio = novo;
            s->caixas[i].fila.fim = novo;
            s->caixas[i].fila.totalClientes++;
        }
    }
    fclose(f);
}

void GerirCaixasDinamicas(SUPERMERCADO *s) {
    int clientesEspera = 0, caixasAbertas = 0;
    for (int i = 0; i < s->config.nCaixas; i++) {
        if (s->caixas[i].aberta) {
            clientesEspera += s->caixas[i].fila.totalClientes;
            caixasAbertas++;
        }
    }

    if (caixasAbertas == 0) return;
    float media = (float)clientesEspera / caixasAbertas;


    if (media > s->config.maxFila && caixasAbertas < s->config.nCaixas) {
        for (int i = 0; i < s->config.nCaixas; i++) {
            if (!s->caixas[i].aberta) {
                s->caixas[i].aberta = 1;
                printf("\n[GESTAO] Media alta (%.1f). Caixa %d ABERTA para otimizacao!\n", media, s->caixas[i].codigo);
                break;
            }
        }
    }

    else if (media < s->config.minFila && caixasAbertas > 1) {
        int piorCaixa = -1, minClientes = 999;
        for (int i = 0; i < s->config.nCaixas; i++) {
            if (s->caixas[i].aberta && s->caixas[i].fila.totalClientes < minClientes) {
                minClientes = s->caixas[i].fila.totalClientes;
                piorCaixa = i;
            }
        }
        if (piorCaixa != -1) {
            s->caixas[piorCaixa].aberta = 0;
            printf("\n[GESTAO] Media baixa (%.1f). Caixa %d FECHADA. Clientes em espera serao atendidos.\n", media, s->caixas[piorCaixa].codigo);

        }
    }
}


void MostrarMemoriaDesperdicada(SUPERMERCADO *s) {
    int bytesDesperdicados = 0;

    for (int i = 0; i < s->totalPoolNomes; i++) {
        int tamanhoReal = strlen(s->poolNomes[i]) + 1;
        bytesDesperdicados += (100 - tamanhoReal);
    }
    printf("Memoria desperdicada (Strings/Arrays nao preenchidos): %d bytes\n", bytesDesperdicados);
}



void MostrarEstatisticasFinais(SUPERMERCADO *s) {
    printf("\n=============================================\n");
    printf("        RELATORIO FINAL DE DESEMPENHO        \n");
    printf("=============================================\n");
    printf("Total de Clientes Atendidos: %d\n", s->totalAtendidos);
    printf("Total de Produtos Vendidos: %d\n", s->totalProdutosVendidos);
    printf("Faturacao Total do Mercado: %.2f EUR\n", s->faturacaoTotal);
    printf("Prejuizo com Penalizacoes: %.2f EUR (%d itens)\n", s->custoOfertas, s->produtosOferecidos);

    int melhorCaixa = -1;
    int maxAtendidos = -1;
    for (int i = 0; i < s->config.nCaixas; i++) {
        if (s->caixas[i].operador.clientesAtendidos > maxAtendidos) {
            maxAtendidos = s->caixas[i].operador.clientesAtendidos;
            melhorCaixa = s->caixas[i].codigo;
        }
    }

    if (melhorCaixa != -1 && maxAtendidos > 0) {
        printf("Caixa Mais Eficiente: Caixa %d (Atendeu %d clientes)\n", melhorCaixa, maxAtendidos);
    }
    printf("=============================================\n");
}



void GravarLogCSV(char *acao) {
    FILE *f = fopen("historico.csv", "a");
    if (!f) return;

    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    char dataHora[26];
    strftime(dataHora, 26, "%Y-%m-%d %H:%M:%S", tm_info);

    fprintf(f, "%s;%s\n", dataHora, acao);
    fclose(f);
}

void GerirCaixasManualmente(SUPERMERCADO *s) {
    int idCaixa, acao;
    printf("\n--- GESTAO MANUAL DE CAIXAS ---\n");
    printf("Insira o numero da caixa (1 a %d): ", s->config.nCaixas);
    if (scanf("%d", &idCaixa) != 1 || idCaixa < 1 || idCaixa > s->config.nCaixas) {
        printf("Caixa invalida.\n");
        LimparBuffer();
        return;
    }

    printf("Deseja (1) ABRIR ou (0) FECHAR a Caixa %d? ", idCaixa);
    if (scanf("%d", &acao) == 1) {
        if (acao == 1) {
            s->caixas[idCaixa - 1].aberta = 1;
            printf("[SUCESSO] Caixa %d forçada a ABRIR.\n", idCaixa);
        } else if (acao == 0) {
            s->caixas[idCaixa - 1].aberta = 0;
            printf("[SUCESSO] Caixa %d forçada a FECHAR (clientes atuais serao atendidos).\n", idCaixa);
        } else {
            printf("Acao invalida.\n");
        }
    }
    LimparBuffer();
}
