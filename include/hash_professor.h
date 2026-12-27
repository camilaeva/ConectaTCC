#ifndef HASH_PROFESSOR_H
#define HASH_PROFESSOR_H

#include <stddef.h>
#include "professor.h"

#define TAM_HASH 31

// Nó da lista encadeada usada para tratar colisões.
typedef struct NoHashProfessorNode {
    Professor professor;
    struct NoHashProfessorNode *prox;
} NoHashProfessor;

// Tabela hash de professores.
typedef struct {
    NoHashProfessor *buckets[TAM_HASH];
} HashProfessor;

// Inicializa todos os buckets da tabela.
void hash_professor_inicializar(HashProfessor *hash);

// Insere um professor na tabela hash.
// Retorna 1 se inserido, 0 se o ID já existe e -1 em caso de erro.
int hash_professor_inserir(HashProfessor *hash, Professor professor);

// Busca um professor pelo ID.
// Retorna um ponteiro para o professor ou NULL se não encontrado.
Professor *hash_professor_buscar(HashProfessor *hash, int id);

// Procuro um professor pelo nome e retorno seu endereço.
Professor *hash_professor_buscar_nome(HashProfessor *hash, const char *nome);

// Listo todos os professores armazenados na tabela hash.
void hash_professor_listar(const HashProfessor *hash);

// Remove um professor pelo ID.
// Retorna 1 se removido, 0 se não encontrado e -1 em caso de erro.
int hash_professor_remover(HashProfessor *hash, int id);


// Libera todos os nós da tabela hash.
void hash_professor_liberar(HashProfessor *hash);

#endif
