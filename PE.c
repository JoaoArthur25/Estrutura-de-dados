#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int topo;
    int tamanhoInfo;
    int tamanhoPilha;
    void *vet; 
} PE;


PE* cria(int tamanhoInfo, int  tamanhoPilha){
    PE* p = (PE*) malloc(sizeof(PE));

    if (p == NULL) return NULL;

    p->vet = malloc(tamanhoInfo * tamanhoPilha);
    if(p->vet == NULL){
        free(p);
        return NULL;
    }

    p->tamanhoPilha = tamanhoPilha;
    p->tamanhoInfo = tamanhoInfo;
    p->topo = -1;

    return p;
}

PE* destroi(PE *p){
    if(p == NULL) return NULL;
    free(p->vet);
    free(p);
    return NULL;
}

int reinicia(PE *p){
    if(p == NULL) return 0;
    p->topo = -1;
    return 1;
}

int testaVazia(PE *p) {
    return (p->topo == -1);
}

int testaCheia(PE *p) {
    return (p->topo == p->tamanhoPilha - 1); 
}

int empilha(PE *p, void *novoValor){
    if (testaCheia(p)) return 0;

    p->topo++;

    memcpy((char*) p->vet + p->topo * p->tamanhoInfo, novoValor, p->tamanhoInfo);
    return 1;
}

int desempilha(PE *p, void *valorDesempilhado){
    if(testaVazia(p)) return 0;

    memcpy(valorDesempilhado, (char*) p->vet + p->topo * p->tamanhoInfo, p->tamanhoInfo);

    p->topo--;
    return 1;
}

int buscaNoTopo(PE *p, void *valorDesempilhado){
    if(testaVazia(p)) return 0;

    memcpy(valorDesempilhado, (char*) p->vet + p->topo * p->tamanhoInfo, p->tamanhoInfo);

    return 1;
}

int numeroElementos(PE *p){
    return (p->topo + 1);
}

int inverte(PE *p) {
    if (testaVazia(p)) return 0;       

    void *temp = malloc(p->tamanhoInfo);          
    if (temp == NULL) return 0;

    int i = 0;                               
    int j = p->topo;                         

    while (i < j) {                           

        void *ei = (char*)p->vet + i * p->tamanhoInfo;  
        void *ej = (char*)p->vet + j * p->tamanhoInfo;  

        memcpy(temp, ei,   p->tamanhoInfo); 
        memcpy(ei,   ej,   p->tamanhoInfo); 
        memcpy(ej,   temp, p->tamanhoInfo); 

        i++;  
        j--;  
    }

    free(temp);      
    return 1;
}
