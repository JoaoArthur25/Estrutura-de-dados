#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int cauda;
    int frente;
    int tamanhoVetor;
    int tamanhoFila;
    Info *vet;
} FEC;

typedef struct {
    int id;
    char nome[50];
} Info;

FEC* cria(int tamanhoVetor) {
    FEC *p = (FEC*) malloc(sizeof(FEC));
    if (p == NULL) return NULL;

    p->cauda = -1;
    p->frente = 0;
    p->tamanhoFila = 0;
    p->tamanhoVetor = tamanhoVetor;

    p->vet = malloc(tamanhoVetor * sizeof(Info));
    if (p->vet == NULL) {
        free(p);
        return NULL;
    }

    return p;
}

FEC* destroi(FEC *p) {
    if (p == NULL) return NULL;

    free(p->vet);
    free(p);

    return NULL;
}

int reinicia(FEC *p){
    if (p == NULL) return 0;
    
    p->cauda = -1;
    p->frente = 0;
    p->tamanhoFila = 0;

    return 1;
}

int testaCheia(FEC *p){
    if (p == NULL) return 0;
    return (p->tamanhoFila == p->tamanhoVetor);
}

int testaVazia(FEC *p){
    if(p==NULL) return 0;
    return(p->tamanhoFila == 0);
}

int inserir(FEC *p, Info *dado){
    if (p == NULL) return 0;
    if (p->tamanhoFila == p->tamanhoVetor) return 0;

    p->cauda = (p->cauda + 1) % p->tamanhoVetor;

    p->vet[p->cauda] = dado; 

    p->tamanhoFila++;
    return 1;
}

int remover(FEC *p, Info *dado){
    if (p == NULL || dado == NULL) return 0;
    if (p->tamanhoFila == 0) return 0;

    *dado = p->vet[p->frente];

    p->frente = (p->frente + 1) % p->tamanhoVetor;
    p->tamanhoFila--;

    return 1;
}

int buscaNaCauda(FEC *p, Info *dado){
    if (p == NULL || dado == NULL) return 0;
    if(testaVazia(p)) return 0;

    *dado = p->vet[p->cauda];

    return 1;
}

int buscaNaFrente(FEC *p, Info *dado){
    if (p == NULL || dado == NULL) return 0;
    if(testaVazia(p)) return 0;

    *dado = p->vet[p->frente];

    return 1;
}
