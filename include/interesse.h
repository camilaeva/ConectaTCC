
#ifndef INTERESSE_H
#define INTERESSE_H

#define MAX_INTERESSES 4

typedef struct Interesse {
    int idArea;
    struct Interesse *prox;
} Interesse;

typedef struct {
    Interesse *inicio;
    int quantidade;
} ListaInteresses;

void lista_interesses_inicializar(ListaInteresses *lista);

int interesse_inserir(ListaInteresses *lista, int idArea);

int interesse_buscar(const ListaInteresses *lista, int idArea);

int interesse_remover(ListaInteresses *lista, int idArea);

void lista_interesses_liberar(ListaInteresses *lista);

#endif
