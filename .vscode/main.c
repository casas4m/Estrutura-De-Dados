#include <stdio.h>
#include <string.h>
#include "calculadora.h"

int main() {

    char exp[][512] = {
        "3 4 + 5 *",
        "7 2 * 4 +",
        "8 5 2 4 + * +",
        "6 2 / 3 + 4 *",
        "9 5 2 8 * 4 + * +",
        "2 3 + log 5 /",
        "10 log 3 ^ 2 +",
        "45 60 + 30 cos *",
        "0.5 45 sen 2 ^ +"
    };

    int i;
    char copia[512];

    for(i = 0; i < 9; i++) {

        strcpy(copia, exp[i]);

        printf("Posfixa: %s\n", exp[i]);

        char *infixa = getInFixa(copia);

        if(infixa == NULL)
            printf("Infixa: ERRO\n");
        else
            printf("Infixa: %s\n", infixa);

        strcpy(copia, exp[i]);

        printf("Valor: %.6f\n", getValor(copia));

        printf("--------------------------\n");
    }

    return 0;
}