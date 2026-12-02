#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Fruta {
    char nome[20];
    struct Fruta* proxima;
} Fruta;

Fruta *insere (struct Fruta* fruta, char nome[20]) {
    Fruta* nova_fruta = malloc(sizeof(Fruta));
    if (nova_fruta == NULL) {
        return fruta;
    }
    strncpy(nova_fruta->nome, nome, sizeof(nova_fruta->nome) - 1);
    nova_fruta->nome[sizeof(nova_fruta->nome) - 1] = '\0';
    nova_fruta->proxima = fruta;
    return nova_fruta;
}

void libera (struct Fruta* fruta) {
    while(fruta != NULL) {
        Fruta* proxima = fruta->proxima;
        free(fruta);
        fruta = proxima;
    }
}

int main() {
    Fruta* fruta = NULL;
    fruta = insere(fruta, "laranja");
    fruta = insere(fruta, "banana");
    fruta = insere(fruta, "melancia");

    for (Fruta *p = fruta; p != NULL; p = p->proxima){
        printf("%s\n", p->nome);
    }

    libera(fruta);

return 0;
}