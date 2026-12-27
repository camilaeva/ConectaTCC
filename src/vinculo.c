
#include <stdlib.h>
#include "vinculo.h"

/* Inicializa a lista de vínculos como vazia. */
void lista_vinculos_inicializar(ListaVinculos *lista) {
    if (lista == NULL) {
        return;
    }

    lista->inicio = NULL;
}

/* Insere um vínculo professor-área no início da lista.
   Retorna 1 se inserido, 0 se já existe e -1 em caso de erro. */
int vinculo_inserir(ListaVinculos *lista, int idProfessor, int idArea) {
    if (lista == NULL || idProfessor < 0 || idArea < 0) {
        return -1;
    }

    /* Impede vínculos duplicados. */
    if (vinculo_buscar(lista, idProfessor, idArea) == 1) {
        return 0;
    }

    Vinculo *novo = malloc(sizeof(Vinculo));

    if (novo == NULL) {
        return -1;
    }

    novo->idProfessor = idProfessor;
    novo->idArea = idArea;

    /* Insere no início da lista. */
    novo->prox = lista->inicio;
    lista->inicio = novo;

    return 1;
}

/* Busca um vínculo exato.
   Retorna 1 se encontrado, 0 se não encontrado,
   e -1 se os argumentos forem inválidos. */
int vinculo_buscar(const ListaVinculos *lista, int idProfessor, int idArea) {
    if (lista == NULL || idProfessor < 0 || idArea < 0) {
        return -1;
    }

    const Vinculo *atual = lista->inicio;

    while (atual != NULL) {
        if (atual->idProfessor == idProfessor &&
            atual->idArea == idArea) {
            return 1;
        }

        atual = atual->prox;
    }

    return 0;
}

int vinculo_remover(ListaVinculos *lista, int idProfessor, int idArea) {
    if (lista == NULL || idProfessor < 0 || idArea < 0) {
        return -1;
    }

    Vinculo *atual = lista->inicio;
    Vinculo *anterior = NULL;

    while (atual != NULL) {
        if (atual->idProfessor == idProfessor &&
            atual->idArea == idArea) {

            if (anterior == NULL) {
                lista->inicio = atual->prox;
            } else {
                anterior->prox = atual->prox;
            }

            free(atual);
            return 1;
        }

        anterior = atual;
        atual = atual->prox;
    }

    return 0;
}


/*Essa função libera todos os nós da lista de vínculos e deixa o início apontando para NULL*/

void lista_vinculos_liberar(ListaVinculos *lista) {
    if (lista == NULL) {
        return;
    }

    Vinculo *atual = lista->inicio;

    while (atual != NULL) {
        Vinculo *proximo = atual->prox;
        free(atual);
        atual = proximo;
    }

    lista->inicio = NULL;
}
