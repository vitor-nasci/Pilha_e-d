#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#define TAM 5

// ================= PILHA ESTÁTICA =================
struct PilhaEstatica {
    int dados[TAM];
    int topo;
};

void inicializarEstatica(struct PilhaEstatica *p) {
    p->topo = -1;
}

int estaVaziaEstatica(struct PilhaEstatica *p) {
    return (p->topo == -1);
}

int estaCheiaEstatica(struct PilhaEstatica *p) {
    return (p->topo == TAM - 1);
}

void pushEstatica(struct PilhaEstatica *p, int valor) {
    if (estaCheiaEstatica(p)) {
        printf("Pilha estática cheia!\n");
        return;
    }
    p->dados[++p->topo] = valor;
}

int popEstatica(struct PilhaEstatica *p) {
    if (estaVaziaEstatica(p)) {
        printf("Pilha estática vazia!\n");
        return -1;
    }
    return p->dados[p->topo--];
}

void imprimirEstatica(struct PilhaEstatica *p) {
    printf("Pilha Estática:\n");
    int i;
	for (i = p->topo; i >= 0; i--) {
        printf("%d\n", p->dados[i]);
    }
}

// ================= PILHA DINÂMICA =================
struct No {
    int dado;
    struct No *prox;
};

struct PilhaDinamica {
    struct No *topo;
};

void inicializarDinamica(struct PilhaDinamica *p) {
    p->topo = NULL;
}

int estaVaziaDinamica(struct PilhaDinamica *p) {
    return (p->topo == NULL);
}

void pushDinamica(struct PilhaDinamica *p, int valor) {
    struct No *novo = (struct No*) malloc(sizeof(struct No));
    novo->dado = valor;
    novo->prox = p->topo;
    p->topo = novo;
}

int popDinamica(struct PilhaDinamica *p) {
    if (estaVaziaDinamica(p)) {
        printf("Pilha dinâmica vazia!\n");
        return -1;
    }
    struct No *temp = p->topo;
    int valor = temp->dado;
    p->topo = temp->prox;
    free(temp);
    return valor;
}

void imprimirDinamica(struct PilhaDinamica *p) {
    printf("Pilha Dinâmica:\n");
    struct No *aux = p->topo;
    while (aux != NULL) {
        printf("%d\n", aux->dado);
        aux = aux->prox;
    }
}

// ================= MAIN (TESTES) =================
int main() {
	setlocale(LC_ALL, "Portuguese");

    // ----- TESTE PILHA ESTÁTICA -----
    struct PilhaEstatica pe;
    inicializarEstatica(&pe);

    pushEstatica(&pe, 10);
    pushEstatica(&pe, 20);
    pushEstatica(&pe, 30);

    imprimirEstatica(&pe);

    printf("Pop Estática: %d\n", popEstatica(&pe));
    imprimirEstatica(&pe);


    printf("\n----------------------\n\n");

    // ----- TESTE PILHA DINÂMICA -----
    struct PilhaDinamica pd;
    inicializarDinamica(&pd);

    pushDinamica(&pd, 100);
    pushDinamica(&pd, 200);
    pushDinamica(&pd, 300);

    imprimirDinamica(&pd);

    printf("Pop Dinâmica: %d\n", popDinamica(&pd));
    imprimirDinamica(&pd);

    return 0;
}
