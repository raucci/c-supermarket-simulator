#include "Relogio.h"
#include <stdio.h>

void InicializarRelogio(RELOGIO *r) {       //relogio que mostra horario atual do supermercado
    r->hora = 8;
    r->minuto = 0;
    r->segundo = 0;
    r->totalSegundos = 8 * 3600;
}

void AvancarRelogio(RELOGIO *r, int segundos) {
    r->totalSegundos += segundos;
    r->hora = (r->totalSegundos / 3600) % 24;
    r->minuto = (r->totalSegundos / 60) % 60;
    r->segundo = r->totalSegundos % 60;
}

void MostrarHora(RELOGIO r) {
    printf("%02d:%02d:%02d", r.hora, r.minuto, r.segundo);
}
