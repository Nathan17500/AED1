
#include <stdio.h>
#include <stdlib.h>

typedef struct Lista {
    int info;
    struct Lista* prox;
} Lista;

int maiores (Lista* l, int n) {
    int contador = 0;
    if (l == NULL) {
        return 0;
    }
    while (l != NULL) {
        if (l->info > n) {
            contador++; 
        }
        l = l->prox;
    }

    return contador;
}