#include "Uteis.h"
#include <stdlib.h>
#include <stdio.h>

int Aleatorio(int min, int max) {
    if (min > max) return min;
    return min + rand() % (max - min + 1);
}

void LimparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
