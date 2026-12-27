#ifndef HASH_AREA_H
#define HASH_AREA_H

#include "area.h"

#define TAM_HASH_AREA 101

// Cada nó guarda uma área que foi inserida na tabela hash.
typedef struct NoHashArea {
    Area area;
    struct NoHashArea *prox;
} NoHashArea;

// Organizo os nós em compartimentos da tabela hash.
typedef struct {
    NoHashArea *buckets[TAM_HASH_AREA];
} HashArea;

// Inicializo todos os compartimentos da tabela.
void hash_area_inicializar(HashArea *hash);

// Insiro uma área na tabela, evitando IDs repetidos.
int hash_area_inserir(HashArea *hash, Area area);

// Procuro uma área pelo seu ID e retorno seu endereço.
Area *hash_area_buscar(HashArea *hash, int id);

// Procuro uma área pelo nome e retorno seu endereço.
Area *hash_area_buscar_nome(HashArea *hash, const char *nome);

// Listo todas as áreas armazenadas na tabela hash.
void hash_area_listar(const HashArea *hash);

// Removo uma área pelo ID.
int hash_area_remover(HashArea *hash, int id);

// Libero a memória ocupada pelos nós da tabela.
void hash_area_liberar(HashArea *hash);

#endif