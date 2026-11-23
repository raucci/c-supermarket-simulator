#ifndef RELOGIO_H
#define RELOGIO_H

typedef struct {
    int hora;
    int minuto;
    int segundo;
    int totalSegundos;
} RELOGIO;

void InicializarRelogio(RELOGIO *r);
void AvancarRelogio(RELOGIO *r, int segundos);
void MostrarHora(RELOGIO r);

#endif
