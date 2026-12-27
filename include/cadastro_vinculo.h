
#ifndef CADASTRO_VINCULO_H
#define CADASTRO_VINCULO_H

#include "hash_professor.h"
#include "hash_area.h"
#include "vinculo.h"

// Carrego os vínculos entre professores e áreas a partir do catálogo.
int vinculos_carregar_catalogo(
    const char *caminho,
    HashProfessor *hashProfessores,
    HashArea *hashAreas,
    ListaVinculos *lista
);

#endif
