#include <stdio.h>
#include <string.h>
#include "missao.h"

#define ARQUIVO "agenda.bin"

static const char *nome (Resultado_Operacao r) {
    switch (r) {
        case OPERACAO_OK:            return "OPERACAO_OK";
        case MISSAO_NAO_ENCONTRADA:  return "MISSAO_NAO_ENCONTRADA";
        case ERRO_ALOCACAO:          return "ERRO_ALOCACAO";
        case ARGUMENTO_INVALIDO:     return "ARGUMENTO_INVALIDO";
        case LISTA_VAZIA:            return "LISTA_VAZIA";
        case SEM_SUCESSOR:           return "SEM_SUCESSOR";
        case SEM_ANTECESSOR:         return "SEM_ANTECESSOR";
        case DADOS_INVALIDOS:        return "DADOS_INVALIDOS";
        case LOTE_INVALIDO:          return "LOTE_INVALIDO";
        case ERRO_ABERTURA:          return "ERRO_ABERTURA";
        case ERRO_ESCRITA:           return "ERRO_ESCRITA";
        case ID_DUPLICADO:           return "ID_DUPLICADO";
        case AGENDA_NAO_VAZIA:       return "AGENDA_NAO_VAZIA";
        case ARQUIVO_CORROMPIDO:     return "ARQUIVO_CORROMPIDO";
        case ERRO_LEITURA:           return "ERRO_LEITURA";
    }
    return "?";
}

static void titulo (const char *texto) {
    printf("\n=== %s ===\n", texto);
}

static void estado (const Agenda *ag) {
    exibirAgenda(ag);
    printf("(total: %d | pendentes: %d)\n", contarMissoes(ag), contarPendentes(ag));
}

static void removida (const char *operacao, Resultado_Operacao r, const Missao *m) {
    printf("%s -> %s", operacao, nome(r));
    if (r == OPERACAO_OK) {
        printf(" (removida: [%d] %s)", m->id, m->titulo);
    }
    printf("\n");
}

/* Sessao 1: constroi, manipula, ordena e salva. */
static int sessao1 (void) {
    Agenda *ag = criarAgenda();
    if (ag == NULL) {
        printf("Falha ao criar a agenda.\n");
        return 1;
    }

    Missao out;

    titulo("1. Insercao");
    Missao m1 = criarMissao(1, "Resgatar o prefeito", 5);
    Missao m2 = criarMissao(2, "Colher flores", 1);
    Missao m3 = criarMissao(3, "Pescar", 2);
    Missao m4 = criarMissao(4, "Defender a cidade", 4);
    Missao m5 = criarMissao(5, "Consertar a ponte", 3);
    Missao m6 = criarMissao(6, "Treinar guardas", 5);

    printf("inserirFim(3) em lista vazia: %d\n", inserirFim(ag, &m3));
    printf("inserirInicio(2): %d\n", inserirInicio(ag, &m2));
    printf("inserirFim(5): %d\n", inserirFim(ag, &m5));
    printf("inserirApos(2, missao 1) -> %s\n", nome(inserirApos(ag, 2, &m1)));
    printf("inserirAntes(5, missao 4) -> %s\n", nome(inserirAntes(ag, 5, &m4)));
    printf("inserirAntes(2, missao 6) -> %s  (novo primeiro no)\n", nome(inserirAntes(ag, 2, &m6)));
    estado(ag);

    titulo("2. Insercoes recusadas");
    printf("id repetido -> %s\n", nome(inserirApos(ag, 1, &m3)));
    Missao ruim = criarMissao(9, "Fora da faixa", 9);
    printf("prioridade 9 -> %s\n", nome(inserirApos(ag, 1, &ruim)));
    Missao fantasma = criarMissao(8, "Sem referencia", 3);
    printf("referencia 99 -> %s\n", nome(inserirApos(ag, 99, &fantasma)));

    titulo("3. Importar lote (tudo ou nada)");
    Missao lote_bom[2] = { criarMissao(10, "Vigiar a muralha", 2), criarMissao(11, "Forjar espadas", 3) };
    Missao lote_ruim[2] = { criarMissao(12, "Valida", 2), criarMissao(1, "Id repetido", 2) };
    printf("lote valido   -> %s\n", nome(importarLote(ag, lote_bom, 2)));
    printf("lote com id repetido -> %s\n", nome(importarLote(ag, lote_ruim, 2)));
    printf("missao 12 entrou? %s (nada foi inserido)\n", missaoExiste(ag, 12) ? "sim" : "nao");
    estado(ag);

    titulo("4. Busca e alteracao");
    printf("missaoExiste(4): %d | missaoExiste(77): %d\n", missaoExiste(ag, 4), missaoExiste(ag, 77));
    Missao novos = criarMissao(0, "Defender a cidade (concluida)", 4);
    novos.concluida = 1;
    printf("alterarMissao(4) -> %s\n", nome(alterarMissao(ag, 4, &novos)));
    printf("alterarMissao(77) -> %s\n", nome(alterarMissao(ag, 77, &novos)));
    estado(ag);

    titulo("5. Ordenar (prioridade decrescente, empate por id)");
    printf("ordenarAgenda -> %s\n", nome(ordenarAgenda(ag)));
    estado(ag);

    titulo("6. Remocoes");
    removida("removerInicio", removerInicio(ag, &out), &out);
    removida("removerFim", removerFim(ag, &out), &out);
    removida("removerPorId(5)", removerPorId(ag, 5, &out), &out);
    removida("removerApos(3)", removerApos(ag, 3, &out), &out);
    estado(ag);

    titulo("7. Casos especiais do encadeamento");
    printf("-- Caso A: remover antes do primeiro no nao existe --\n");
    removida("removerAntes(6)", removerAntes(ag, 6, &out), &out);
    printf("-- Caso B: remover o antecessor do segundo no troca o 'inicio' --\n");
    removida("removerAntes(4)", removerAntes(ag, 4, &out), &out);
    estado(ag);

    printf("-- Caso C: lista de um unico no --\n");
    Agenda *unica = criarAgenda();
    if (unica == NULL) {
        liberarAgenda(ag);
        return 1;
    }
    Missao solo = criarMissao(50, "Missao solitaria", 1);
    Missao outra;
    inserirFim(unica, &solo);
    removida("removerApos(50)", removerApos(unica, 50, &outra), &outra);
    removida("removerAntes(50)", removerAntes(unica, 50, &outra), &outra);
    removida("removerFim", removerFim(unica, &outra), &outra);
    printf("Ao remover o unico no, 'inicio' volta a NULL:\n");
    estado(unica);
    removida("removerFim em lista vazia", removerFim(unica, &outra), &outra);
    liberarAgenda(unica);

    titulo("8. Salvar");
    printf("salvarAgenda -> %s\n", nome(salvarAgenda(ag, ARQUIVO)));

    titulo("9. Encerrando a sessao 1");
    liberarAgenda(ag);
    printf("Agenda liberada. Fim do programa.\n");
    return 0;
}

/* Sessao 2: novo processo, agenda nova, restaurada do arquivo. */
static int sessao2 (void) {
    Agenda *ag = criarAgenda();
    if (ag == NULL) {
        printf("Falha ao criar a agenda.\n");
        return 1;
    }

    titulo("Sessao 2: restaurando do arquivo " ARQUIVO);
    Resultado_Operacao r = carregarAgenda(ag, ARQUIVO);
    printf("carregarAgenda -> %s\n", nome(r));
    estado(ag);

    printf("carregar de novo, sem limpar -> %s\n", nome(carregarAgenda(ag, ARQUIVO)));

    titulo("Encerrando");
    printf("limparAgenda removeu %d missoes.\n", limparAgenda(ag));
    liberarAgenda(ag);
    printf("Agenda liberada. Fim do programa.\n");
    return r == OPERACAO_OK ? 0 : 1;
}

int main (int argc, char **argv) {
    if (argc > 1 && strcmp(argv[1], "restaurar") == 0) {
        return sessao2();
    }
    return sessao1();
}
