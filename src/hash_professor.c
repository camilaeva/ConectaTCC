#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

#include "hash_professor.h"

// Inicializa todos os buckets da tabela como vazios.
void hash_professor_inicializar(HashProfessor *hash) {
    if (hash == NULL) {
        return;
    }

    for (int i = 0; i < TAM_HASH; i++) {
        hash->buckets[i] = NULL;
    }
}

// Insere um professor, tratando colisões por encadeamento.
int hash_professor_inserir(HashProfessor *hash, Professor professor) {
    if (hash == NULL || professor.id < 0) {
        return -1;
    }

    int indice = professor.id % TAM_HASH;

    // Impede a inserção de um ID que já esteja na tabela.
    NoHashProfessor *atual = hash->buckets[indice];

    while (atual != NULL) {
        if (atual->professor.id == professor.id) {
            return 0;
        }

        atual = atual->prox;
    }

    // Aloca um novo nó para armazenar o professor.
    NoHashProfessor *novo = malloc(sizeof(NoHashProfessor));

    if (novo == NULL) {
        return -1;
    }

    novo->professor = professor;

    // Insere o novo nó no início da lista do bucket.
    novo->prox = hash->buckets[indice];
    hash->buckets[indice] = novo;

    return 1;
}


// Busca um professor pelo ID na tabela hash.
Professor *hash_professor_buscar(HashProfessor *hash, int id) {
    if (hash == NULL || id < 0) {
        return NULL;
    }

    int indice = id % TAM_HASH;
    NoHashProfessor *atual = hash->buckets[indice];

    // Percorre a lista do bucket até encontrar o ID.
    while (atual != NULL) {
        if (atual->professor.id == id) {
            return &atual->professor;
        }

        atual = atual->prox;
    }

    return NULL;
}

// Procuro um professor pelo nome percorrendo a tabela hash.
Professor *hash_professor_buscar_nome(HashProfessor *hash, const char *nome) {
    if (hash == NULL || nome == NULL) {
        return NULL;
    }

    // Percorro todos os compartimentos da tabela.
    for (int i = 0; i < TAM_HASH; i++) {
        NoHashProfessor *atual = hash->buckets[i];

        // Percorro a lista de colisões do compartimento.
        while (atual != NULL) {
            if (strcmp(atual->professor.nome, nome) == 0) {
                return &atual->professor;
            }

            atual = atual->prox;
        }
    }

    return NULL;
}


int hash_professor_remover(HashProfessor *hash, int id) {
    if (hash == NULL || id < 0) {
        return -1;
    }

    int indice = id % TAM_HASH;

    NoHashProfessor *atual = hash->buckets[indice];
    NoHashProfessor *anterior = NULL;

    // Percorre a lista até encontrar o professor.
    while (atual != NULL) {
        if (atual->professor.id == id) {

            // Se for o primeiro nó, atualiza o início do bucket.
            if (anterior == NULL) {
                hash->buckets[indice] = atual->prox;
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

// Libera todos os nós e deixa os buckets vazios.
void hash_professor_liberar(HashProfessor *hash) {
    if (hash == NULL) {
        return;
    }
    for (int i = 0; i < TAM_HASH; i++) {
        NoHashProfessor *atual = hash->buckets[i];

        // Libera cada nó da lista encadeada do bucket.
        while (atual != NULL) {
            NoHashProfessor *temporario = atual;
            atual = atual->prox;
            free(temporario);
        }

        hash->buckets[i] = NULL;
    }

}
   
// Listo todos os professores percorrendo cada bucket da tabela.
void hash_professor_listar(const HashProfessor *hash) {
    if (hash == NULL) {
        return;
    }

    // Percorro todos os buckets da tabela hash.
    for (int i = 0; i < TAM_HASH; i++) {
        const NoHashProfessor *atual = hash->buckets[i];

        // Percorro a lista encadeada de cada bucket.
        while (atual != NULL) {
            printf("ID: %d | Nome: %s\n",
                   atual->professor.id,
                   atual->professor.nome);

            atual = atual->prox;
        }
    }
} 

