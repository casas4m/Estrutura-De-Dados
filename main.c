#include <stdio.h>
#include "caminho.h"

void ExibirHistorico(Posicao *P) {
    while (P != NULL) {
        printf("(%d,%d)", P->X, P->Y);

        if (P->Proximo != NULL)
            printf(" -> ");

        P = P->Proximo;
    }
    printf("\n");
}

int main() {

    Caminho *C = InicializarCaminho("LLLLLLLNNNNN", 2, 2);

    if (C == NULL) {
        printf("Erro ao inicializar.\n");
        return 1;
    }

    printf("Final: (%d,%d)\n", C->Fim->X, C->Fim->Y);

    printf("Historico:\n");
    ExibirHistorico(HistoricoPosicoes(C));

    printf("Distancia total: %d\n", CalcularDistanciaTotal(C));
    printf("Geometrica: %.2f\n", CalcularDistanciaGeometrica(C));
    printf("Manhattan: %d\n", CalcularDistanciaManhattan(C));
    printf("Instrucoes: %d\n", ContarInstrucoes(C));

    DestruirCaminho(C);

    return 0;
}