#include "Supermercado.h"
#include "Uteis.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/*Realizado em 01/03, falta editar os comentarios
    alterar o funcionamento da tabela hash e otimizar a maneira de penalização. procura de clientes:OK
    funcioanmento dos caixas:OK
    falta abrir os caixas automaticamente, add um malloc deve resolver.*/


    //18/09 to alterando a interface do menu pois esta pouco
    //e com explicações mal otimizadas para a uix final do usuario

int main() {
    srand(time(NULL));
    SUPERMERCADO s;

    InicializarSupermercado(&s);

    // O primeiro log quando o programa arranca
    GravarLogCSV("SISTEMA INICIADO");

    int op;
    do {
        printf("\n ===== COMPRA AQUI Lda. ===== \n");
        printf("1. Simular Turno Automatico (1 Hora) \n");
        printf("2. Mostrar Estado das Caixas \n");
        printf("3. Pesquisar Cliente \n");
        printf("4. Estatisticas de Desempenho \n");
        printf("5. Determinar Memoria Utilizada e Desperdicada \n");
        printf("6. Gerir Caixas Manualmente \n");
        printf("0. Sair e Libertar Memoria \n");
        printf("Opcao: ");

        if (scanf("%d", &op) != 1) {
            LimparBuffer();
            continue;
        }

        switch (op) {
           case 1: {
                printf("\n[SIMULACAO] A processar um turno de 1 hora de forma automatica...\n");
                for (int k = 0; k < 360; k++) { // 360 ciclos de 10s = 1 hora
                    Simular(&s);
                }
                printf("\n[LOG] Turno de 1 hora finalizado. Verifique o estado das caixas (Opcao 2).\n");
                GravarLogCSV("UTILIZADOR: Simulou 1 Hora Automatica");
                break;
            }
            case 2:
                MostrarEstado(&s);
                GravarLogCSV("UTILIZADOR: Visualizou o Estado das Caixas");
                break;
            case 3:
                PesquisarPessoa(&s);
                GravarLogCSV("UTILIZADOR: Executou Pesquisa de Cliente");
                break;
            case 4:
                MostrarEstatisticas(&s);
                GravarLogCSV("UTILIZADOR: Visualizou Estatisticas de Desempenho");
                break;
            case 5:
                MostrarMemoria(&s);
                MostrarMemoriaDesperdicada(&s);
                GravarLogCSV("UTILIZADOR: Visualizou Memoria (Utilizada e Desperdicada)");
                break;
            case 6:
                GerirCaixasManualmente(&s);
                GravarLogCSV("UTILIZADOR: Acedeu a Gestao Manual de Caixas");
                break;
            case 0:
                printf("\nA encerrar sistema e a gerar relatorio...\n");
                MostrarEstatisticasFinais(&s);
                LibertarMemoria(&s);
                GravarLogCSV("SISTEMA ENCERRADO");
                break;
            default:
                printf("\nOpcao invalida. Tenta novamente.\n");
        }
    } while (op != 0);

    return 0;
}
