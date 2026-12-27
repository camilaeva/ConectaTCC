#ifndef VINCULO_H
#define VINCULO_H

/* Um nó representa a associação de um professor a uma área. */
typedef struct Vinculo {
    int idProfessor;
    int idArea;
    struct Vinculo *prox;
} Vinculo;

/* Lista independente dos nós de colisão da tabela hash. */
typedef struct {
    Vinculo *inicio;
} ListaVinculos;

/* Inicializa a lista como vazia. */
void lista_vinculos_inicializar(ListaVinculos *lista);

int vinculo_inserir(ListaVinculos *lista,
                     int idProfessor,
                     int idArea);

int vinculo_buscar(const ListaVinculos *lista,
                   int idProfessor,
                   int idArea);

int vinculo_remover(ListaVinculos *lista, int idProfessor, int idArea);

void lista_vinculos_liberar(ListaVinculos *lista);

#endif
