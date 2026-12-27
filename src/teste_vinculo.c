#include <stdio.h>
#include "vinculo.h"

/* Conta quantos nós a lista possui. */
static int contar_vinculos(const ListaVinculos *lista) {
    int total = 0;
    const Vinculo *atual = lista->inicio;

    while (atual != NULL) {
        total++;
        atual = atual->prox;
    }

    return total;
}

int main(void) {
    ListaVinculos lista;
    lista_vinculos_inicializar(&lista);

    /* Teste 1: lista vazia */
    if (vinculo_buscar(&lista, 1, 10) != 0) {
        printf("FALHA: busca em lista vazia.\n");
        return 1;
    }

    if (vinculo_remover(&lista, 1, 10) != 0) {
        printf("FALHA: remover de lista vazia.\n");
        return 1;
    }

    /* Teste 2: inserir vínculos */
    if (vinculo_inserir(&lista, 1, 10) != 1 ||
        vinculo_inserir(&lista, 1, 20) != 1 ||
        vinculo_inserir(&lista, 2, 10) != 1) {
        printf("FALHA: inserção de vínculos.\n");
        return 1;
    }

    /* Teste 3: a inserção é feita no início da lista */
    /* Ordem esperada: (2,10) -> (1,20) -> (1,10) */
    const Vinculo *no = lista.inicio;

    if (no == NULL || no->idProfessor != 2 || no->idArea != 10 ||
        (no = no->prox) == NULL || no->idProfessor != 1 || no->idArea != 20 ||
        (no = no->prox) == NULL || no->idProfessor != 1 || no->idArea != 10 ||
        no->prox != NULL) {
        printf("FALHA: ordem dos vínculos (inserção no início).\n");
        return 1;
    }

    /* Teste 4: impedir vínculo duplicado */
    if (vinculo_inserir(&lista, 1, 10) != 0) {
        printf("FALHA: vínculo duplicado.\n");
        return 1;
    }

    if (contar_vinculos(&lista) != 3) {
        printf("FALHA: duplicado alterou a quantidade de vínculos.\n");
        return 1;
    }

    /* Teste 5: IDs inválidos em todas as operações */
    if (vinculo_inserir(&lista, -1, 10) != -1 ||
        vinculo_inserir(&lista, 1, -10) != -1 ||
        vinculo_buscar(&lista, -1, 10) != -1 ||
        vinculo_remover(&lista, -1, 10) != -1 ||
        vinculo_remover(&lista, 1, -10) != -1) {
        printf("FALHA: validação de IDs negativos.\n");
        return 1;
    }

    /* Teste 6: remover um nó do meio */
    if (vinculo_remover(&lista, 1, 20) != 1 ||
        vinculo_buscar(&lista, 1, 20) != 0 ||
        contar_vinculos(&lista) != 2) {
        printf("FALHA: remover vínculo do meio.\n");
        return 1;
    }

    /* Teste 7: remover o último nó */
    if (vinculo_remover(&lista, 1, 10) != 1 ||
        vinculo_buscar(&lista, 1, 10) != 0 ||
        contar_vinculos(&lista) != 1) {
        printf("FALHA: remover vínculo do final.\n");
        return 1;
    }

    /* Teste 8: remover o primeiro (e agora único) nó */
    if (vinculo_remover(&lista, 2, 10) != 1 ||
        vinculo_buscar(&lista, 2, 10) != 0) {
        printf("FALHA: remover vínculo do início.\n");
        return 1;
    }

    /* Teste 9: a lista ficou vazia */
    if (lista.inicio != NULL) {
        printf("FALHA: lista deveria estar vazia.\n");
        return 1;
    }

    /* Teste 10: remover vínculo inexistente */
    if (vinculo_remover(&lista, 5, 50) != 0) {
        printf("FALHA: remoção de vínculo inexistente.\n");
        return 1;
    }

    /* Teste 11: liberar lista preenchida */
    if (vinculo_inserir(&lista, 10, 100) != 1 ||
        vinculo_inserir(&lista, 20, 200) != 1) {
        printf("FALHA: preparar lista para liberar.\n");
        return 1;
    }

    lista_vinculos_liberar(&lista);

    if (lista.inicio != NULL) {
        printf("FALHA: lista de vínculos não foi liberada.\n");
        return 1;
    }

    /* Teste 12: liberar lista vazia novamente */
    lista_vinculos_liberar(&lista);

    if (lista.inicio != NULL) {
        printf("FALHA: liberação repetida de vínculos.\n");
        return 1;
    }

    /* Teste 13: reutilizar a lista após liberação */
    if (vinculo_inserir(&lista, 3, 30) != 1 ||
        contar_vinculos(&lista) != 1) {
        printf("FALHA: reutilização da lista.\n");
        return 1;
    }

    lista_vinculos_liberar(&lista);

    printf("Todos os testes de vínculos passaram!\n");

    return 0;
}