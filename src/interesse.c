
#include <stddef.h>
#include <stdlib.h>
#include "interesse.h"

void lista_interesses_inicializar(ListaInteresses *lista) {
    if (lista == NULL) {
        return;
    }

    lista->inicio = NULL;
    lista->quantidade = 0;
}

int interesse_buscar(const ListaInteresses *lista, int idArea) {
    if (lista == NULL || idArea <= 0) {
        return -1;
    }

    const Interesse *atual = lista->inicio;

    while (atual != NULL) {
        if (atual->idArea == idArea) {
            return 1;
        }

        atual = atual->prox;
    }

    return 0;
}


int interesse_inserir(ListaInteresses *lista, int idArea) {
    if (lista == NULL || idArea <= 0) {
        return -1;
    }

    // Verifico se a área já foi selecionada.
    if (interesse_buscar(lista, idArea) == 1) {
        return 0;
    }

    // Verifico se o aluno já atingiu o limite de interesses.
    if (lista->quantidade >= MAX_INTERESSES) {
        return 0;
    }

    Interesse *novo = malloc(sizeof(Interesse));

    if (novo == NULL) {
        return -1;
    }

    novo->idArea = idArea;
    novo->prox = NULL;

    // Se a lista estiver vazia, o novo nó será o primeiro.
    if (lista->inicio == NULL) {
        lista->inicio = novo;
    } else {
        // Percorro a lista até encontrar seu último nó.
        Interesse *atual = lista->inicio;

        while (atual->prox != NULL) {
            atual = atual->prox;
        }

        // Insiro o novo interesse no final da lista.
        atual->prox = novo;
    }

    lista->quantidade++;

    return 1;
}



int interesse_remover(ListaInteresses *lista, int idArea) {
    if (lista == NULL || idArea <= 0) {
        return -1;
    }

    Interesse *atual = lista->inicio;
    Interesse *anterior = NULL;

    while (atual != NULL) {
        if (atual->idArea == idArea) {
            if (anterior == NULL) {
                lista->inicio = atual->prox;
            } else {
                anterior->prox = atual->prox;
            }

            free(atual);
            lista->quantidade--;

            return 1;
        }

        anterior = atual;
        atual = atual->prox;
    }

    return 0;
}

void lista_interesses_liberar(ListaInteresses *lista) {
    if (lista == NULL) {
        return;
    }

    Interesse *atual = lista->inicio;

    while (atual != NULL) {
        Interesse *proximo = atual->prox;
        free(atual);
        atual = proximo;
    }

    lista->inicio = NULL;
    lista->quantidade = 0;
}
