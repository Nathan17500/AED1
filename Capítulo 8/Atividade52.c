#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PILHA_OK        0
#define PILHA_VAZIA    -1
#define PILHA_SEM_MEM  -2

typedef struct {
    int id;
    char descricao[64];
} Acao;

typedef struct No {
    Acao acao;
    struct No* prox;
} No;

typedef struct {
    No* topo;
} Pilha;

void inicializar_pilha (Pilha* p) {
    p->topo = NULL;
}

int pilha_push (Pilha* p, Acao acao) {
    No *novo = malloc (sizeof *novo);
    if (novo == NULL) {
        return PILHA_SEM_MEM;
    }
    novo->acao = acao;
    novo->prox = p->topo;
    p->topo = novo;
    return PILHA_OK;
}

int pilha_pop (Pilha* p, Acao* removida) {
    if (p->topo == NULL) {
        return PILHA_VAZIA;
    }
    No* no = p->topo;
    if (removida != NULL) *removida = no->acao;
    p->topo = no->prox;
    free (no);
    return PILHA_OK;
}

void pilha_exibir (const Pilha* p) {
    if (p->topo == NULL) {
        printf("(pilha vazia)\n");
        return;
    }
    for (const No* atual = p->topo; atual != NULL; atual = atual->prox) {
        printf("[%d] %s%s\n", atual->acao.id, atual->acao.descricao, atual == p->topo ? " <- topo" : "");
    }
}    

void pilha_destruir (Pilha* p) {
    while (pilha_pop(p, NULL) == PILHA_OK) { }
}

static Acao nova_acao (int id, const char* desc) {
    Acao a;
    a.id = id;
    snprintf(a.descricao, 64, "%s", desc);
    return a;
}

static void remover_e_informar (Pilha* p) {
    Acao r;
    if (pilha_pop(p, &r) == PILHA_VAZIA) {
        printf("pop: nada para remover (pilha vazia)\n");
    } else {
        printf("pop: removida [%d] %s\n", r.id, r.descricao);
    }
}

int main() {
    Pilha p;
    inicializar_pilha(&p);

    printf("== Pilha vazia ==\n");
    pilha_exibir(&p);
    remover_e_informar(&p);

    printf("\n== Um elemento ==\n");
    pilha_push(&p, nova_acao(1, "Abrir chamado"));
    pilha_exibir(&p);
    remover_e_informar(&p);
    pilha_exibir(&p);
    remover_e_informar(&p);

    printf("\n== Varios elementos ==\n");
    pilha_push(&p, nova_acao(10, "Abrir chamado"));
    pilha_push(&p, nova_acao(11, "Consultar cliente"));
    pilha_push(&p, nova_acao(12, "Registrar reclamacao"));
    pilha_push(&p, nova_acao(13, "Encaminhar setor"));
    pilha_exibir(&p);

    printf("\nRemovendo todos:\n");
    for (int i = 0; i < 5; i++) {
        remover_e_informar(&p);
    }
    pilha_exibir(&p);
    pilha_destruir(&p);
    return 0;
}