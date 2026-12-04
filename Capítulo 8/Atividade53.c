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

int pilha_esta_vazia (const Pilha* p) {
    return p->topo == NULL;
}

int pilha_tamanho (const Pilha* p) {
    int total = 0;
    for (const No* atual = p->topo; atual != NULL; atual = atual->prox) {
        total++;
    }
    return total;
}

int pilha_topo (const Pilha* p, Acao* destino) {
    if (pilha_esta_vazia(p)) {
        return PILHA_VAZIA;
    }
    if (destino != NULL) *destino = p->topo->acao;
    return PILHA_OK;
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
    if (pilha_esta_vazia(p)) {
        return PILHA_VAZIA;
    }
    No* no = p->topo;
    if (removida != NULL) *removida = no->acao;
    p->topo = no->prox;
    free (no);
    return PILHA_OK;
}

void pilha_exibir (const Pilha* p) {
    if (pilha_esta_vazia(p)) {
        printf("(pilha vazia)\n");
        return;
    }
    for (const No* atual = p->topo; atual != NULL; atual = atual->prox) {
        printf("[%d] %s%s\n", atual->acao.id, atual->acao.descricao, atual == p->topo ? " <- topo" : "");
    }
}

void pilha_destruir (Pilha* p) {
    while (!pilha_esta_vazia(p)) {
        pilha_pop(p, NULL);
    }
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

static void consultar_e_informar (const Pilha* p) {
    Acao a;
    if (pilha_topo(p, &a) == PILHA_VAZIA) {
        printf("peek: nenhuma acao para desfazer\n");
    } else {
        printf("peek: proxima a desfazer [%d] %s\n", a.id, a.descricao);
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

    printf("\n== Peek em pilha vazia ==\n");
    Acao saida = nova_acao(-1, "intocada");
    printf("esta_vazia: %d\n", pilha_esta_vazia(&p));
    printf("pilha_topo retornou: %d (PILHA_VAZIA = %d)\n", pilha_topo(&p, &saida), PILHA_VAZIA);
    printf("saida apos falha: [%d] %s\n", saida.id, saida.descricao);
    consultar_e_informar(&p);

    printf("\n== Peek com varios elementos ==\n");
    pilha_push(&p, nova_acao(20, "Abrir chamado"));
    pilha_push(&p, nova_acao(21, "Consultar cliente"));
    pilha_push(&p, nova_acao(22, "Encaminhar setor"));

    const No* topo_antes = p.topo;
    int tamanho_antes = pilha_tamanho(&p);
    printf("antes do peek (tamanho %d):\n", tamanho_antes);
    pilha_exibir(&p);

    printf("pilha_topo retornou: %d (PILHA_OK = %d)\n", pilha_topo(&p, &saida), PILHA_OK);
    consultar_e_informar(&p);
    consultar_e_informar(&p);

    int tamanho_depois = pilha_tamanho(&p);
    printf("depois do peek (tamanho %d):\n", tamanho_depois);
    pilha_exibir(&p);
    printf("tamanho igual: %s\n", tamanho_antes == tamanho_depois ? "sim" : "nao");
    printf("topo inalterado: %s\n", p.topo == topo_antes ? "sim" : "nao");

    printf("\n== Peek e pop ==\n");
    remover_e_informar(&p);
    consultar_e_informar(&p);
    printf("tamanho: %d\n", pilha_tamanho(&p));

    pilha_destruir(&p);
    printf("\nApos destruir: esta_vazia = %d\n", pilha_esta_vazia(&p));
    consultar_e_informar(&p);
    return 0;
}