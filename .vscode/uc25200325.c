#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "calculadora.h"

#define MAX 512

typedef struct {
    float itens[MAX];
    int topo;
} PilhaFloat;

void pushFloat(PilhaFloat *p, float v) {
    if(p->topo < MAX) p->itens[p->topo++] = v;
}

float popFloat(PilhaFloat *p, int *erro) {
    if(p->topo == 0) { *erro=1; return 0; }
    *erro=0;
    return p->itens[--p->topo];
}

typedef struct {
    char itens[MAX][512];
    int topo;
} PilhaString;

void pushStr(PilhaString *p, const char *s) {
    if(p->topo < MAX) strcpy(p->itens[p->topo++], s);
}

char* popStr(PilhaString *p, int *erro) {
    if(p->topo == 0) { *erro=1; return NULL; }
    *erro=0;
    return p->itens[--p->topo];
}

int ehOperador(char *token) {
    return strcmp(token,"+")==0 || strcmp(token,"-")==0 ||
           strcmp(token,"*")==0 || strcmp(token,"/")==0 ||
           strcmp(token,"%")==0 || strcmp(token,"^")==0;
}

int ehFuncao(char *token) {
    return strcmp(token,"raiz")==0 || strcmp(token,"sen")==0 ||
           strcmp(token,"cos")==0 || strcmp(token,"tg")==0 ||
           strcmp(token,"log")==0;
}

float strToFloat(char *token, int *erro) {
    char *endptr;
    float val = strtof(token,&endptr);
    if(*endptr != '\0') *erro=1;
    return val;
}

float getValor(char *Str) {
    PilhaFloat p; p.topo=0;
    char temp[512]; strcpy(temp,Str);
    char *token = strtok(temp," ");
    int erro=0;

    while(token != NULL) {
        if(ehOperador(token)) {
            float b = popFloat(&p,&erro); if(erro) return NAN;
            float a = popFloat(&p,&erro); if(erro) return NAN;
            if(strcmp(token,"+")==0) pushFloat(&p,a+b);
            else if(strcmp(token,"-")==0) pushFloat(&p,a-b);
            else if(strcmp(token,"*")==0) pushFloat(&p,a*b);
            else if(strcmp(token,"/")==0) { if(b==0) return NAN; pushFloat(&p,a/b); }
            else if(strcmp(token,"%")==0) { if((int)b==0) return NAN; pushFloat(&p,(int)a%(int)b);}
            else if(strcmp(token,"^")==0) pushFloat(&p,pow(a,b));
        }
        else if(ehFuncao(token)) {
            float a = popFloat(&p,&erro); if(erro) return NAN;
            if(strcmp(token,"raiz")==0) { if(a<0) return NAN; pushFloat(&p,sqrt(a)); }
            else if(strcmp(token,"sen")==0) pushFloat(&p,sin(a*M_PI/180.0));
            else if(strcmp(token,"cos")==0) pushFloat(&p,cos(a*M_PI/180.0));
            else if(strcmp(token,"tg")==0) pushFloat(&p,tan(a*M_PI/180.0));
            else if(strcmp(token,"log")==0) { if(a<=0) return NAN; pushFloat(&p,log10(a)); }
        }
        else {
            int convErro=0;
            float val = strToFloat(token,&convErro);
            if(convErro) return NAN;
            pushFloat(&p,val);
        }
        token = strtok(NULL," ");
    }

    float resultado = popFloat(&p,&erro);
    if(p.topo !=0 || erro) return NAN;
    return resultado;
}

char* getInFixa(char *Str) {
    static char resultado[512];
    resultado[0]='\0';
    PilhaString p; p.topo=0;
    char tempStr[512]; strcpy(tempStr,Str);
    char *token = strtok(tempStr," ");
    int erro=0;

    while(token!=NULL) {
        if(ehOperador(token)) {
            char *b = popStr(&p,&erro); if(erro) return NULL;
            char *a = popStr(&p,&erro); if(erro) return NULL;
            char temp[512];
            snprintf(temp,sizeof(temp),"(%s%s%s)",a,token,b);
            pushStr(&p,temp);
        }
        else if(ehFuncao(token)) {
            char *a = popStr(&p,&erro); if(erro) return NULL;
            char temp[512];
            snprintf(temp,sizeof(temp),"%s(%s)",token,a);
            pushStr(&p,temp);
        }
        else {
            pushStr(&p,token);
        }
        token = strtok(NULL," ");
    }

    char *final = popStr(&p,&erro);
    if(p.topo!=0 || erro) return NULL;
    strcpy(resultado,final);
    return resultado;
}