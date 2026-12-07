#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define PILHA_OK        0
#define PILHA_VAZIA    -1
#define PILHA_SEM_MEM  -2
#define PILHA_ERRO_ARQ -3

#define FILA_OK         0
#define FILA_VAZIA     -1
#define FILA_SEM_MEM   -2
#define FILA_ERRO_ARQ  -3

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

typedef struct {
    int id;
    char nome[64];
} Jogador;

typedef struct NoFila {
    Jogador jogador;
    struct NoFila* prox;
} NoFila;

typedef struct {
    NoFila* inicio;
    NoFila* fim;
} Fila;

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

void pilha_inverter (Pilha* p) {
    No* anterior = NULL;
    No* atual = p->topo;
    while (atual != NULL) {
        No* prox = atual->prox;
        atual->prox = anterior;
        anterior = atual;
        atual = prox;
    }
    p->topo = anterior;
}

int pilha_salvar (const Pilha* p, const char* caminho) {
    FILE* f = fopen(caminho, "wb");
    if (f == NULL) {
        return PILHA_ERRO_ARQ;
    }
    for (const No* atual = p->topo; atual != NULL; atual = atual->prox) {
        if (fwrite(&atual->acao, sizeof atual->acao, 1, f) != 1) {
            fclose(f);
            return PILHA_ERRO_ARQ;
        }
    }
    if (fclose(f) != 0) {
        return PILHA_ERRO_ARQ;
    }
    return PILHA_OK;
}

int pilha_carregar (Pilha* p, const char* caminho) {
    pilha_destruir(p);
    FILE* f = fopen(caminho, "rb");
    if (f == NULL) {
        return PILHA_OK;
    }
    Acao a;
    while (fread(&a, sizeof a, 1, f) == 1) {
        if (pilha_push(p, a) != PILHA_OK) {
            pilha_destruir(p);
            fclose(f);
            return PILHA_SEM_MEM;
        }
    }
    if (ferror(f)) {
        pilha_destruir(p);
        fclose(f);
        return PILHA_ERRO_ARQ;
    }
    fclose(f);
    pilha_inverter(p);
    return PILHA_OK;
}

void inicializar_fila (Fila* f) {
    f->inicio = NULL;
    f->fim = NULL;
}

int fila_esta_vazia (const Fila* f) {
    return f->inicio == NULL;
}

int fila_enfileirar (Fila* f, Jogador jogador) {
    NoFila* novo = malloc (sizeof *novo);
    if (novo == NULL) {
        return FILA_SEM_MEM;
    }
    novo->jogador = jogador;
    novo->prox = NULL;
    if (fila_esta_vazia(f)) {
        f->inicio = novo;
    } else {
        f->fim->prox = novo;
    }
    f->fim = novo;
    return FILA_OK;
}

int fila_desenfileirar (Fila* f, Jogador* removido) {
    if (fila_esta_vazia(f)) {
        return FILA_VAZIA;
    }
    NoFila* no = f->inicio;
    if (removido != NULL) *removido = no->jogador;
    f->inicio = no->prox;
    if (f->inicio == NULL) {
        f->fim = NULL;
    }
    free (no);
    return FILA_OK;
}

int fila_frente (const Fila* f, Jogador* destino) {
    if (fila_esta_vazia(f)) {
        return FILA_VAZIA;
    }
    if (destino != NULL) *destino = f->inicio->jogador;
    return FILA_OK;
}

void fila_exibir (const Fila* f) {
    if (fila_esta_vazia(f)) {
        printf("(fila vazia)\n");
        return;
    }
    for (const NoFila* atual = f->inicio; atual != NULL; atual = atual->prox) {
        printf("[%d] %s%s%s\n", atual->jogador.id, atual->jogador.nome,
               atual == f->inicio ? " <- inicio" : "", atual == f->fim ? " <- fim" : "");
    }
}

void fila_destruir (Fila* f) {
    while (!fila_esta_vazia(f)) {
        fila_desenfileirar(f, NULL);
    }
}

int fila_tamanho (const Fila* f) {
    int total = 0;
    for (const NoFila* atual = f->inicio; atual != NULL; atual = atual->prox) {
        total++;
    }
    return total;
}

int fila_salvar (const Fila* f, const char* caminho) {
    FILE* arq = fopen(caminho, "wb");
    if (arq == NULL) {
        return FILA_ERRO_ARQ;
    }
    for (const NoFila* atual = f->inicio; atual != NULL; atual = atual->prox) {
        if (fwrite(&atual->jogador, sizeof atual->jogador, 1, arq) != 1) {
            fclose(arq);
            return FILA_ERRO_ARQ;
        }
    }
    if (fclose(arq) != 0) {
        return FILA_ERRO_ARQ;
    }
    return FILA_OK;
}

int fila_carregar (Fila* f, const char* caminho) {
    fila_destruir(f);
    FILE* arq = fopen(caminho, "rb");
    if (arq == NULL) {
        return FILA_OK;
    }
    Jogador j;
    while (fread(&j, sizeof j, 1, arq) == 1) {
        if (fila_enfileirar(f, j) != FILA_OK) {
            fila_destruir(f);
            fclose(arq);
            return FILA_SEM_MEM;
        }
    }
    if (ferror(arq)) {
        fila_destruir(f);
        fclose(arq);
        return FILA_ERRO_ARQ;
    }
    fclose(arq);
    return FILA_OK;
}

static Acao nova_acao (int id, const char* desc) {
    Acao a;
    a.id = id;
    snprintf(a.descricao, 64, "%s", desc);
    return a;
}

static Jogador novo_jogador (int id, const char* nome) {
    Jogador j;
    j.id = id;
    snprintf(j.nome, 64, "%s", nome);
    return j;
}

int concluir_atendimento (Fila* f, Pilha* p) {
    Jogador j;
    if (fila_frente(f, &j) == FILA_VAZIA) {
        return FILA_VAZIA;
    }
    char texto[128];
    snprintf(texto, sizeof texto, "Atendimento concluido: %s", j.nome);
    if (pilha_push(p, nova_acao(j.id, texto)) != PILHA_OK) {
        return FILA_SEM_MEM;
    }
    fila_desenfileirar(f, NULL);
    return FILA_OK;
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

static void atender_e_informar (Fila* f) {
    Jogador j;
    if (fila_desenfileirar(f, &j) == FILA_VAZIA) {
        printf("desenfileirar: ninguem para atender (fila vazia)\n");
    } else {
        printf("desenfileirar: atendido [%d] %s\n", j.id, j.nome);
    }
}

static void atender_proximo (Fila* f, Pilha* p, int confirmado) {
    Jogador j;
    if (fila_frente(f, &j) == FILA_VAZIA) {
        printf("proximo: nenhum jogador aguardando\n");
        return;
    }
    printf("proximo: [%d] %s\n", j.id, j.nome);
    if (!confirmado) {
        printf("atendimento nao confirmado: jogador continua na fila\n");
        return;
    }
    if (concluir_atendimento(f, p) == FILA_OK) {
        printf("atendimento confirmado: [%d] %s saiu da fila e foi registrado na pilha\n", j.id, j.nome);
    } else {
        printf("falha ao registrar: jogador continua na fila\n");
    }
}

static void informar_extremos (const Fila* f) {
    printf("inicio NULL: %s | fim NULL: %s\n", f->inicio == NULL ? "sim" : "nao", f->fim == NULL ? "sim" : "nao");
}

static void executar_demonstracao (void) {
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

    printf("\n== Inverter ==\n");
    pilha_push(&p, nova_acao(31, "Primeira"));
    pilha_push(&p, nova_acao(32, "Segunda"));
    pilha_push(&p, nova_acao(33, "Terceira"));
    printf("antes (tamanho %d):\n", pilha_tamanho(&p));
    pilha_exibir(&p);
    pilha_inverter(&p);
    printf("depois (tamanho %d):\n", pilha_tamanho(&p));
    pilha_exibir(&p);
    pilha_inverter(&p);

    printf("\n== Arquivo inexistente ==\n");
    const char* arquivo = "historico.bin";
    remove(arquivo);
    Pilha q;
    inicializar_pilha(&q);
    pilha_push(&q, nova_acao(99, "Sera descartada"));
    printf("carregar retornou: %d\n", pilha_carregar(&q, arquivo));
    printf("pilha iniciou vazia: %s\n", pilha_esta_vazia(&q) ? "sim" : "nao");

    printf("\n== Salvar e carregar ==\n");
    printf("salvar retornou: %d\n", pilha_salvar(&p, arquivo));
    printf("carregar retornou: %d\n", pilha_carregar(&q, arquivo));
    printf("pilha salva:\n");
    pilha_exibir(&p);
    printf("pilha carregada:\n");
    pilha_exibir(&q);

    printf("\n== Arquivo com ultimo registro incompleto ==\n");
    FILE* f = fopen(arquivo, "ab");
    if (f != NULL) {
        fwrite("abc", 1, 3, f);
        fclose(f);
    }
    printf("carregar retornou: %d\n", pilha_carregar(&q, arquivo));
    pilha_exibir(&q);

    remove(arquivo);
    pilha_destruir(&p);
    pilha_destruir(&q);

    Fila fila;
    inicializar_fila(&fila);

    printf("\n== Fila vazia ==\n");
    informar_extremos(&fila);
    fila_exibir(&fila);
    atender_e_informar(&fila);
    informar_extremos(&fila);

    printf("\n== Fila com um elemento ==\n");
    fila_enfileirar(&fila, novo_jogador(1, "Ana"));
    informar_extremos(&fila);
    printf("inicio == fim: %s\n", fila.inicio == fila.fim ? "sim" : "nao");
    fila_exibir(&fila);
    atender_e_informar(&fila);
    informar_extremos(&fila);
    fila_exibir(&fila);
    atender_e_informar(&fila);

    printf("\n== Fila com varios elementos ==\n");
    fila_enfileirar(&fila, novo_jogador(10, "Bruno"));
    fila_enfileirar(&fila, novo_jogador(11, "Carla"));
    fila_enfileirar(&fila, novo_jogador(12, "Diego"));
    fila_enfileirar(&fila, novo_jogador(13, "Elisa"));
    fila_exibir(&fila);

    const NoFila* inicio_antes = fila.inicio;
    const NoFila* fim_antes = fila.fim;
    fila_exibir(&fila);
    printf("inicio inalterado: %s | fim inalterado: %s\n",
           fila.inicio == inicio_antes ? "sim" : "nao", fila.fim == fim_antes ? "sim" : "nao");

    printf("\nAtendendo em ordem de chegada:\n");
    for (int i = 0; i < 5; i++) {
        atender_e_informar(&fila);
        informar_extremos(&fila);
    }
    fila_exibir(&fila);

    printf("\n== Reuso apos esvaziar ==\n");
    fila_enfileirar(&fila, novo_jogador(20, "Fabio"));
    fila_enfileirar(&fila, novo_jogador(21, "Gabi"));
    fila_exibir(&fila);
    atender_e_informar(&fila);
    fila_enfileirar(&fila, novo_jogador(22, "Hugo"));
    fila_exibir(&fila);

    fila_destruir(&fila);
    printf("\nApos destruir:\n");
    informar_extremos(&fila);
    fila_exibir(&fila);

    printf("\n== Consulta do proximo em fila vazia ==\n");
    Jogador proximo = novo_jogador(-1, "intocado");
    printf("fila_esta_vazia: %d\n", fila_esta_vazia(&fila));
    printf("fila_frente retornou: %d (FILA_VAZIA = %d)\n", fila_frente(&fila, &proximo), FILA_VAZIA);
    printf("saida apos falha: [%d] %s\n", proximo.id, proximo.nome);
    atender_proximo(&fila, &p, 1);
    printf("pilha:\n");
    pilha_exibir(&p);

    printf("\n== Atendimento com confirmacao ==\n");
    fila_enfileirar(&fila, novo_jogador(101, "Ana"));
    fila_enfileirar(&fila, novo_jogador(102, "Bruno"));
    fila_enfileirar(&fila, novo_jogador(103, "Carla"));
    printf("fila:\n");
    fila_exibir(&fila);
    printf("pilha:\n");
    pilha_exibir(&p);

    const NoFila* inicio_peek = fila.inicio;
    const NoFila* fim_peek = fila.fim;
    printf("\nfila_frente retornou: %d (FILA_OK = %d)\n", fila_frente(&fila, &proximo), FILA_OK);
    printf("frente: [%d] %s\n", proximo.id, proximo.nome);
    fila_frente(&fila, NULL);
    printf("inicio inalterado: %s | fim inalterado: %s\n",
           fila.inicio == inicio_peek ? "sim" : "nao", fila.fim == fim_peek ? "sim" : "nao");

    printf("\n-- Atendente nao confirma --\n");
    atender_proximo(&fila, &p, 0);
    printf("fila:\n");
    fila_exibir(&fila);
    printf("pilha:\n");
    pilha_exibir(&p);

    printf("\n-- Atendente confirma --\n");
    atender_proximo(&fila, &p, 1);
    printf("nova fila:\n");
    fila_exibir(&fila);
    printf("pilha:\n");
    pilha_exibir(&p);
    consultar_e_informar(&p);

    printf("\n-- Confirmando os demais --\n");
    atender_proximo(&fila, &p, 1);
    informar_extremos(&fila);
    atender_proximo(&fila, &p, 1);
    informar_extremos(&fila);
    printf("fila:\n");
    fila_exibir(&fila);
    printf("pilha (tamanho %d):\n", pilha_tamanho(&p));
    pilha_exibir(&p);
    consultar_e_informar(&p);

    printf("\n-- Fila vazia novamente --\n");
    atender_proximo(&fila, &p, 1);
    printf("pilha (tamanho %d):\n", pilha_tamanho(&p));
    pilha_exibir(&p);

    fila_destruir(&fila);
    pilha_destruir(&p);
}

#define ARQ_FILA "jogadores.bin"
#define ARQ_HISTORICO "acoes.bin"

static int ler_linha (char* destino, size_t tamanho) {
    if (fgets(destino, (int) tamanho, stdin) == NULL) {
        return 0;
    }
    destino[strcspn(destino, "\n")] = '\0';
    return 1;
}

static int ler_numero (const char* prompt, int* destino) {
    char linha[256];
    printf("%s", prompt);
    if (!ler_linha(linha, sizeof linha)) {
        return -1;
    }
    char* fim;
    long valor = strtol(linha, &fim, 10);
    if (fim == linha || *fim != '\0') {
        return 0;
    }
    *destino = (int) valor;
    return 1;
}

static int confirmar (const char* prompt) {
    char linha[256];
    printf("%s", prompt);
    if (!ler_linha(linha, sizeof linha)) {
        return 0;
    }
    return linha[0] == 's' || linha[0] == 'S';
}

static int proximo_id_livre (const Fila* f, const Pilha* p) {
    int maior = 0;
    for (const NoFila* atual = f->inicio; atual != NULL; atual = atual->prox) {
        if (atual->jogador.id > maior) maior = atual->jogador.id;
    }
    for (const No* atual = p->topo; atual != NULL; atual = atual->prox) {
        if (atual->acao.id > maior) maior = atual->acao.id;
    }
    return maior + 1;
}

static void cadastrar_jogador (Fila* f, const Pilha* p) {
    char nome[256];
    printf("Nome do jogador: ");
    if (!ler_linha(nome, sizeof nome) || nome[0] == '\0') {
        printf("cadastro cancelado: nome vazio\n");
        return;
    }
    Jogador j = novo_jogador(proximo_id_livre(f, p), nome);
    if (fila_enfileirar(f, j) == FILA_OK) {
        printf("cadastrado no fim da fila: [%d] %s\n", j.id, j.nome);
    } else {
        printf("falha ao cadastrar: memoria insuficiente\n");
    }
}

static void consultar_proximo (const Fila* f) {
    Jogador j;
    if (fila_frente(f, &j) == FILA_VAZIA) {
        printf("nenhum jogador aguardando\n");
    } else {
        printf("proximo jogador: [%d] %s\n", j.id, j.nome);
    }
}

static void atender_com_confirmacao (Fila* f, Pilha* p) {
    Jogador j;
    if (fila_frente(f, &j) == FILA_VAZIA) {
        printf("nenhum jogador aguardando\n");
        return;
    }
    printf("proximo jogador: [%d] %s\n", j.id, j.nome);
    if (!confirmar("Confirmar atendimento? (s/n): ")) {
        printf("atendimento nao confirmado: jogador continua na fila\n");
        return;
    }
    if (concluir_atendimento(f, p) == FILA_OK) {
        printf("atendimento concluido: [%d] %s registrado no historico\n", j.id, j.nome);
    } else {
        printf("falha ao registrar: jogador continua na fila\n");
    }
}

static void auditar_historico (const Pilha* p) {
    printf("historico (%d acao(oes), da mais recente para a mais antiga):\n", pilha_tamanho(p));
    pilha_exibir(p);
}

static int escolher_arquivos (const char* titulo) {
    int opcao = 0;
    printf("%s: 1) fila  2) historico  3) ambos  0) nenhum\n", titulo);
    int lido = ler_numero("Escolha: ", &opcao);
    if (lido == -1) {
        printf("\n");
        return 0;
    }
    if (lido == 0 || opcao < 0 || opcao > 3) {
        printf("escolha invalida: nada sera feito\n");
        return 0;
    }
    return opcao;
}

static void salvar_arquivos (const Fila* f, const Pilha* p, int opcao) {
    if (opcao == 1 || opcao == 3) {
        if (fila_salvar(f, ARQ_FILA) == FILA_OK) {
            printf("fila salva em %s (%d jogador(es))\n", ARQ_FILA, fila_tamanho(f));
        } else {
            printf("erro ao salvar a fila\n");
        }
    }
    if (opcao == 2 || opcao == 3) {
        if (pilha_salvar(p, ARQ_HISTORICO) == PILHA_OK) {
            printf("historico salvo em %s (%d acao(oes))\n", ARQ_HISTORICO, pilha_tamanho(p));
        } else {
            printf("erro ao salvar o historico\n");
        }
    }
}

static void carregar_arquivos (Fila* f, Pilha* p, int opcao) {
    if (opcao == 1 || opcao == 3) {
        int r = fila_carregar(f, ARQ_FILA);
        if (r == FILA_OK) {
            printf("fila restaurada: %d jogador(es)\n", fila_tamanho(f));
        } else {
            printf("erro ao carregar a fila (retorno %d)\n", r);
        }
    }
    if (opcao == 2 || opcao == 3) {
        int r = pilha_carregar(p, ARQ_HISTORICO);
        if (r == PILHA_OK) {
            printf("historico restaurado: %d acao(oes)\n", pilha_tamanho(p));
        } else {
            printf("erro ao carregar o historico (retorno %d)\n", r);
        }
    }
}

static void mostrar_menu (void) {
    printf("\n===== Gerenciador de suporte =====\n");
    printf("1) Cadastrar jogador\n");
    printf("2) Consultar proximo jogador\n");
    printf("3) Exibir fila\n");
    printf("4) Atender proximo jogador\n");
    printf("5) Consultar ultima acao\n");
    printf("6) Auditar historico\n");
    printf("7) Salvar\n");
    printf("8) Carregar\n");
    printf("9) Executar demonstracao\n");
    printf("0) Sair\n");
}

int main() {
    Fila fila;
    Pilha historico;
    inicializar_fila(&fila);
    inicializar_pilha(&historico);

    printf("Restaurando estado salvo (arquivo ausente inicia vazio):\n");
    carregar_arquivos(&fila, &historico, 3);

    int opcao = -1;
    while (opcao != 0) {
        mostrar_menu();
        int lido = ler_numero("Opcao: ", &opcao);
        if (lido == -1) {
            printf("\n");
            opcao = 0;
        } else if (lido == 0) {
            printf("opcao invalida\n");
            opcao = -1;
            continue;
        }
        switch (opcao) {
            case 1:
                cadastrar_jogador(&fila, &historico);
                break;
            case 2:
                consultar_proximo(&fila);
                break;
            case 3:
                printf("fila (%d jogador(es)):\n", fila_tamanho(&fila));
                fila_exibir(&fila);
                break;
            case 4:
                atender_com_confirmacao(&fila, &historico);
                break;
            case 5:
                consultar_e_informar(&historico);
                break;
            case 6:
                auditar_historico(&historico);
                break;
            case 7:
                salvar_arquivos(&fila, &historico, escolher_arquivos("Salvar"));
                break;
            case 8:
                carregar_arquivos(&fila, &historico, escolher_arquivos("Carregar (substitui o conteudo atual, nunca soma)"));
                break;
            case 9:
                executar_demonstracao();
                printf("\n== Fim da demonstracao ==\n");
                break;
            case 0:
                salvar_arquivos(&fila, &historico, escolher_arquivos("Salvar antes de sair"));
                break;
            default:
                printf("opcao invalida\n");
                break;
        }
    }

    fila_destruir(&fila);
    pilha_destruir(&historico);
    printf("fila e historico liberados. Ate logo.\n");
    return 0;
}