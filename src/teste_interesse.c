#include <stdio.h>
#include "interesse.h"

/* Confere se a lista tem exatamente os IDs esperados, na mesma ordem. */
static int lista_confere(const ListaInteresses *lista,
                         const int *esperado, int quantidade) {
    const Interesse *atual = lista->inicio;

    for (int i = 0; i < quantidade; i++) {
        if (atual == NULL || atual->idArea != esperado[i]) {
            return 0;
        }
        atual = atual->prox;
    }

    return atual == NULL;
}

int main(void) {
    ListaInteresses lista;
    lista_interesses_inicializar(&lista);

    /* Teste 1: lista vazia */
    if (interesse_buscar(&lista, 1) != 0) {
        printf("FALHA: busca em lista vazia.\n");
        return 1;
    }

    if (interesse_remover(&lista, 1) != 0) {
        printf("FALHA: remover de lista vazia.\n");
        return 1;
    }

    /* Teste 2: inserir quatro interesses */
    if (interesse_inserir(&lista, 1) != 1 ||
        interesse_inserir(&lista, 2) != 1 ||
        interesse_inserir(&lista, 3) != 1 ||
        interesse_inserir(&lista, 4) != 1) {
        printf("FALHA: inserção de interesses.\n");
        return 1;
    }

    /* Teste 3: quantidade e ordem (a inserção é feita no final) */
    int ordemInicial[] = {1, 2, 3, 4};

    if (lista.quantidade != 4 ||
        !lista_confere(&lista, ordemInicial, 4)) {
        printf("FALHA: quantidade ou ordem dos interesses.\n");
        return 1;
    }

    /* Teste 4: impedir interesse duplicado */
    if (interesse_inserir(&lista, 2) != 0 ||
        lista.quantidade != 4) {
        printf("FALHA: interesse duplicado.\n");
        return 1;
    }

    /* Teste 5: impedir mais de quatro interesses */
    if (interesse_inserir(&lista, 5) != 0 ||
        lista.quantidade != 4 ||
        interesse_buscar(&lista, 5) != 0) {
        printf("FALHA: limite de interesses.\n");
        return 1;
    }

    /* Teste 6: buscar interesse existente e inexistente */
    if (interesse_buscar(&lista, 3) != 1) {
        printf("FALHA: busca de interesse existente.\n");
        return 1;
    }

    if (interesse_buscar(&lista, 10) != 0) {
        printf("FALHA: busca de interesse inexistente.\n");
        return 1;
    }

    /* Teste 7: IDs inválidos em todas as operações */
    if (interesse_inserir(&lista, 0) != -1 ||
        interesse_inserir(&lista, -1) != -1 ||
        interesse_buscar(&lista, 0) != -1 ||
        interesse_remover(&lista, 0) != -1 ||
        interesse_remover(&lista, -1) != -1 ||
        lista.quantidade != 4) {
        printf("FALHA: validação de IDs.\n");
        return 1;
    }

    /* Teste 8: ponteiro NULL */
    if (interesse_inserir(NULL, 1) != -1 ||
        interesse_buscar(NULL, 1) != -1 ||
        interesse_remover(NULL, 1) != -1) {
        printf("FALHA: validação de lista NULL.\n");
        return 1;
    }

    lista_interesses_liberar(NULL);
    lista_interesses_inicializar(NULL);

    /* Teste 9: remover um nó do meio (lista: 1, 2, 3, 4) */
    int aposMeio[] = {1, 2, 4};

    if (interesse_remover(&lista, 3) != 1 ||
        interesse_buscar(&lista, 3) != 0 ||
        lista.quantidade != 3 ||
        !lista_confere(&lista, aposMeio, 3)) {
        printf("FALHA: remover interesse do meio.\n");
        return 1;
    }

    /* Teste 10: remover o último nó */
    int aposUltimo[] = {1, 2};

    if (interesse_remover(&lista, 4) != 1 ||
        lista.quantidade != 2 ||
        !lista_confere(&lista, aposUltimo, 2)) {
        printf("FALHA: remover interesse do final.\n");
        return 1;
    }

    /* Teste 11: remover o primeiro nó */
    int aposPrimeiro[] = {2};

    if (interesse_remover(&lista, 1) != 1 ||
        lista.quantidade != 1 ||
        !lista_confere(&lista, aposPrimeiro, 1)) {
        printf("FALHA: remover interesse do início.\n");
        return 1;
    }

    /* Teste 12: remover interesse inexistente */
    if (interesse_remover(&lista, 30) != 0 ||
        lista.quantidade != 1) {
        printf("FALHA: remover interesse inexistente.\n");
        return 1;
    }

    /* Teste 13: a remoção libera vagas para novos interesses */
    int aposReinsercao[] = {2, 8, 5, 9};

    if (interesse_inserir(&lista, 8) != 1 ||
        interesse_inserir(&lista, 5) != 1 ||
        interesse_inserir(&lista, 9) != 1 ||
        lista.quantidade != 4 ||
        !lista_confere(&lista, aposReinsercao, 4)) {
        printf("FALHA: reinserção após remoção.\n");
        return 1;
    }

    if (interesse_inserir(&lista, 11) != 0) {
        printf("FALHA: limite após reinserção.\n");
        return 1;
    }

    /* Teste 14: liberar lista preenchida */
    lista_interesses_liberar(&lista);

    if (lista.inicio != NULL || lista.quantidade != 0) {
        printf("FALHA: lista de interesses não foi liberada.\n");
        return 1;
    }

    /* Teste 15: liberar novamente lista vazia */
    lista_interesses_liberar(&lista);

    if (lista.inicio != NULL || lista.quantidade != 0) {
        printf("FALHA: liberação repetida de interesses.\n");
        return 1;
    }

    /* Teste 16: reutilizar lista após liberação */
    if (interesse_inserir(&lista, 7) != 1 ||
        lista.quantidade != 1) {
        printf("FALHA: reutilização da lista.\n");
        return 1;
    }

    lista_interesses_liberar(&lista);

    /* Teste 17: ordem de inserção preservada (3, 8, 5, 2) */
    ListaInteresses ordem;
    lista_interesses_inicializar(&ordem);

    int ordemEsperada[] = {3, 8, 5, 2};

    if (interesse_inserir(&ordem, 3) != 1 ||
        interesse_inserir(&ordem, 8) != 1 ||
        interesse_inserir(&ordem, 5) != 1 ||
        interesse_inserir(&ordem, 2) != 1 ||
        !lista_confere(&ordem, ordemEsperada, 4)) {
        printf("FALHA: ordem de inserção dos interesses.\n");
        lista_interesses_liberar(&ordem);
        return 1;
    }

    lista_interesses_liberar(&ordem);

    printf("Todos os testes de interesses passaram!\n");

    return 0;
}