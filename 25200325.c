#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "caminho.h"

/* ===== AUXILIARES ===== */

static Comando *criarComando(char d) {
    Comando *n = malloc(sizeof(Comando));
    if (!n) return NULL;
    n->Direcao = d;
    n->Proximo = NULL;
    return n;
}

static Posicao *criarPosicao(int x, int y) {
    Posicao *p = malloc(sizeof(Posicao));
    if (!p) return NULL;
    p->X = x;
    p->Y = y;
    p->Proximo = NULL;
    return p;
}

static void liberarComandos(Comando *c) {
    while (c) {
        Comando *aux = c;
        c = c->Proximo;
        free(aux);
    }
}

static void liberarPosicoes(Posicao *p) {
    while (p) {
        Posicao *aux = p;
        p = p->Proximo;
        free(aux);
    }
}

/* ===== FUNÇÕES OBRIGATÓRIAS ===== */

Caminho *InicializarCaminho(const char *Sequencia, int xInicial, int yInicial) {

    if (!Sequencia) return NULL;

    Caminho *C = malloc(sizeof(Caminho));
    if (!C) return NULL;

    C->Inicio = criarPosicao(xInicial, yInicial);
    if (!C->Inicio) { free(C); return NULL; }

    C->Historico = C->Inicio;
    C->Instrucoes = NULL;
    C->Fim = NULL;
    C->N = 0;

    Posicao *atualPos = C->Inicio;
    Comando *ultimoCmd = NULL;

    int x = xInicial;
    int y = yInicial;

    for (int i = 0; Sequencia[i]; i++) {

        char d = Sequencia[i];

        if (d!='N' && d!='S' && d!='L' && d!='O') {
            DestruirCaminho(C);
            return NULL;
        }

        // criar comando
        Comando *novoCmd = criarComando(d);
        if (!novoCmd) {
            DestruirCaminho(C);
            return NULL;
        }

        if (!C->Instrucoes)
            C->Instrucoes = novoCmd;
        else
            ultimoCmd->Proximo = novoCmd;

        ultimoCmd = novoCmd;
        C->N++;

        // atualizar posição REAL
        if (d == 'N') y++;
else if (d == 'S') y--;
else if (d == 'L') x++;
else if (d == 'O') x--;

Posicao *nova = criarPosicao(x, y);
atualPos->Proximo = nova;
atualPos = nova;
    }

    C->Fim = atualPos;

    return C;
}
void DestruirCaminho(Caminho *C) {
    if (!C) return;
    liberarComandos(C->Instrucoes);
    liberarPosicoes(C->Inicio);
    free(C);
}

/* ===== MELHOR VERSÃO (SEM CRIAR MEMÓRIA NOVA) ===== */

Posicao *DeterminarFim(Caminho *C) {

    if (!C || !C->Inicio) return NULL;

    Posicao *atual = C->Inicio;

    while (atual->Proximo)
        atual = atual->Proximo;

    return atual;
}

Posicao *HistoricoPosicoes(Caminho *C) {
    return (C ? C->Historico : NULL);
}

int CalcularDistanciaTotal(Caminho *C) {
    return (C ? C->N : -1);
}

double CalcularDistanciaGeometrica(Caminho *C) {

    if (!C || !C->Inicio || !C->Fim)
        return -1.0;

    int dx = C->Fim->X - C->Inicio->X;
    int dy = C->Fim->Y - C->Inicio->Y;

    return sqrt(dx*dx + dy*dy);
}

int CalcularDistanciaManhattan(Caminho *C) {

    if (!C || !C->Inicio || !C->Fim)
        return -1;

    return abs(C->Fim->X - C->Inicio->X)
         + abs(C->Fim->Y - C->Inicio->Y);
}

int ContarInstrucoes(Caminho *C) {
    return (C ? C->N : -1);
}