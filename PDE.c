#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int numero;
    char letra;
} Info;

typedef struct No {
    No *acima;
    No *abaixo;
    Info dados;
} No;


typedef struct {
    No *topo;
    No *base;
} PDE;

PDE* cria(){
    PDE *p = (PDE*) malloc(sizeof(PDE));
    if(p == NULL) return NULL;

    p->base = NULL;
    p->topo = NULL;

    return p;
}

void destroi(PDE *p){
    if(p == NULL) return;

    No *atual = p->topo;
    No *prox;

    if(atual == NULL) return;

    while(atual != NULL){
        prox = atual->abaixo;
        free(atual);
        atual = prox;
    }

    free(p);
}

void reinicia(PDE *p){
    if(p == NULL) return;

    No *atual = p->topo;
    No *prox;

    while(atual != NULL){
        prox = atual->abaixo;
        free(atual);
        atual = prox;
    }

    p->topo = NULL;
    p->base = NULL;
}

int testaCheia(PDE *p){
    No *temp = (No*) malloc(sizeof(No));
    if(temp == NULL) return 1;
    free(temp);
    return 0;
}

int testaVazia(PDE *p){
    return p->topo == NULL;
}

int empilha(PDE *p, Info dados){
    No *novoNo = (No*) malloc(sizeof(No));
    if(novoNo == NULL) return 0;

    novoNo->dados = dados;
    novoNo->abaixo = p->topo;
    novoNo->acima = NULL;

    if(p->topo != NULL){
        p->topo->acima = novoNo;
    } else {
        p->base = novoNo;
    }

    p->topo = novoNo;
    return 1;
}

int desempilha(PDE *p, Info *dados){
    if(p == NULL || dados == NULL) return 0;
    if(testaVazia(p)) return 0;

    No *removido = p->topo;

    *dados = removido->dados;
    p->topo = removido->abaixo;

    if(p->topo != NULL){
        p->topo->acima = NULL;
    } else {
        p->base = NULL;
    }

    free(removido);
    return 1;
}

int inverte(PDE *p){
    if(p == NULL) return 0;

    No* anterior = NULL;
    No* atual = p->topo;
    No* prox;

    while(atual != NULL){
        prox = atual->abaixo;
        atual->abaixo = anterior;
        atual->acima = prox;
        anterior = atual;
        atual = prox;
    }

    p->topo = anterior;
    return 1;
}

