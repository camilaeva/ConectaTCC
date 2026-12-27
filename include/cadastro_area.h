#ifndef CADASTRO_AREA_H
#define CADASTRO_AREA_H

#include "hash_area.h"

// Cadastra uma área e atribui seu ID automaticamente.
int area_cadastrar(HashArea *hash, const char *nome, int *proximoId);

// Carrega as áreas do arquivo de catálogo.
int areas_carregar_catalogo(
    const char *caminho,
    HashArea *hash,
    int *proximoId
);

#endif