#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct{
    void* dados;
    struct No* prox;
}No;


typedef struct{
    int tamanhoInfo;
    No* topo;
}Pilha;

Pilha* criar(int tamanhoInfo){

    Pilha *p = (Pilha*) malloc(sizeof(Pilha));

    p->tamanhoInfo = tamanhoInfo;
    p->topo = NULL;

    return p;
}

Pilha* destroi(Pilha *p){
    No *atual = p->topo;
    No *prox;

    while(atual != NULL){
        prox = atual->prox;
        free(atual->dados);
        free(atual);
        atual = prox;
    }

    free(p);
    return NULL;
}

int reinicia(Pilha *p){
    No *atual = p->topo;
    No *prox;

    while(atual != NULL){
        prox = atual->prox;
        free(atual->dados);
        free(atual);
        atual = prox;
    }

    p->topo = NULL;
    return 1;
}

int testaVazia(Pilha *p) {
    return (p->topo == NULL);  
}

int testaCheia(Pilha *p){
    No *temp = (No*) malloc(sizeof(No));
    if(temp == NULL) return 1;
    free(temp);
    return 0;
}

int  empilhar(Pilha *p, void* novoNo){

    No *temp = (No*) malloc(sizeof(No));
    if(temp == NULL) return 0;

    temp->dados = malloc(sizeof(p->tamanhoInfo));
    if(temp->dados == NULL){
        free(temp);
        return 0;
    }

    memcpy(temp->dados, novoNo, p->tamanhoInfo);

    temp->prox = p->topo;
    p->topo = temp;

    return 1;
}

int desempilha(Pilha *p, void* noExcluido){

    No *temp = (No*) malloc(sizeof(No));
    if(temp == NULL) return 0;

    memcpy(noExcluido, temp->dados, p->tamanhoInfo);

    p->topo = temp->prox;

    free(temp->dados);
    free(temp);

    return 1;
}

int buscaNoTopo(Pilha *p, void* noBuscado){

    if(testaVazia(p)) return 0;

    memcpy(noBuscado, p->topo->dados, p->tamanhoInfo);

    return 1;
}

int numElementos(Pilha *p){
    int contador = 0;
    
    No *atual = p->topo;

    while(atual != NULL){
        contador++;
        atual = atual->prox;
    }

    return contador;
}

int buscaBase(Pilha *p, void* noBuscado){

    if(testaVazia(p)) return 0;
    No *atual = p->topo;

    while(atual->prox != NULL){
        atual = atual->prox;
    }

    memcpy(noBuscado, atual->dados, p->tamanhoInfo);
    return 1;

}

int inverte(Pilha *p){
    if(testaVazia(p)) return 0;

    No *ant = NULL;
    No *atual = p->topo;
    No *prox;

    while(atual != NULL){

        prox = atual->prox;
        atual->prox = ant;
        ant = atual;
        atual = prox;
    }

    p->topo = ant;
    return 1;
}

typedef struct{
    void* dados;
    struct NoPSE* abaixo;
} NoPSE;

typedef struct{
    int tamInfo;
    NoPSE* topo;
} PSE;

PSE* cria(int tamInfo){

    PSE *p = (PSE*) malloc(sizeof(PSE));

    p->tamInfo = tamInfo;
    p->topo = NULL;

    return p;
}

PSE* destroi(PSE* p){
    NoPSE *atual = (NoPSE*) malloc(sizeof(NoPSE));
    NoPSE *prox;

    while(atual != NULL){
        prox = atual->abaixo;
        free(atual->dados);
        free(atual);
        atual = prox;
    }

    free(p);
    return NULL;
}

int reinicia(PSE *p){
    NoPSE *atual = (NoPSE*) malloc(sizeof(NoPSE));
    NoPSE *prox;

    while(atual != NULL){
        prox = atual->abaixo;
        free(atual->dados);
        free(atual);
        atual = prox;
    }

    p->topo = NULL;
    return 1;
}

int empilha(PSE *p, void* novoNo){
    
    NoPSE *temp = (NoPSE*) malloc(sizeof(NoPSE));
    if(temp == NULL) return 0;

    temp->dados = malloc(sizeof(p->tamInfo));
    if(temp->dados == NULL){
        free(temp);
        return 0;
    }

    memcpy(temp->dados, novoNo, p->tamInfo);

    temp->abaixo = p->topo;
    p->topo = temp;

    return 1;
}

int desempilha(PSE *p, void* noDesempilhado){

    NoPSE *temp = (NoPSE*) malloc(sizeof(NoPSE));
    if(temp == NULL) return 0;

    temp = p->topo;

    memcpy(noDesempilhado, temp->dados, p->tamInfo);

    p->topo = temp->abaixo;

    free(temp->dados);
    free(temp);

    return 1;
}

int testaVazia(PSE *p) {
    return (p->topo == NULL);  
}

int testaCheia(PSE *p){
    No *temp = (No*) malloc(sizeof(No));
    if(temp == NULL) return 1;
    free(temp);
    return 0;
}

int buscaTopo(PSE *p, void* noBuscado){
    if(testaVazia(p)) return 0;

    memcpy(noBuscado, p->topo->dados, p->tamInfo);

    return 1;
}

int numElementos(PSE *p){

    int contador = 0;

    NoPSE *atual = p->topo;

    while(atual != NULL){
        contador++;
        atual = atual->abaixo;
    }

    return contador;
}

int buscaBase(PSE *p, void* noBuscado){

    if(testaVazia(p)) return 0;

    NoPSE *atual = p->topo;

    while(atual->abaixo != NULL){
        atual = atual->abaixo;
    }

    memcpy(noBuscado, atual->dados, p->tamInfo);

    return 1;
}

int inverte(PSE *p){

    NoPSE *ant = NULL;
    NoPSE *atual = p->topo;
    NoPSE *prox;

    while(atual != NULL){
        prox = atual->abaixo;
        atual->abaixo = ant;
        ant = atual;
        atual = prox;
    }

    p->topo = ant;
    return 1;
}

