
#ifndef CADASTRO_PROFESSOR_H
#define CADASTRO_PROFESSOR_H

#include "hash_professor.h"

// Cadastra um professor e atribui um ID automaticamente.
// Retorna 1 se cadastrado, 0 se o nome for inválido
// e -1 em caso de erro.
int professor_cadastrar(
    HashProfessor *hash,
    const char *nome,
    int *proximoId
);

// Carrega os professores de um arquivo de catálogo.
// Retorna a quantidade de professores carregados
// ou -1 em caso de erro.
int professores_carregar_catalogo(
    const char *caminho,
    HashProfessor *hash,
    int *proximoId
);

#endif
