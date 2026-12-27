#include <stdlib.h>
#include <string.h>
#include "hash_area.h"
#include <stdio.h>

// Calculo em qual compartimento a área será armazenada.
static int hash_area_calcular(int id) {
    return id % TAM_HASH_AREA;
}

// Inicializo todos os compartimentos como vazios.
void hash_area_inicializar(HashArea *hash) {
    if (hash == NULL) {
        return;
    }

    for (int i = 0; i < TAM_HASH_AREA; i++) {
        hash->buckets[i] = NULL;
    }
}

// Insiro uma área, tratando possíveis colisões com encadeamento.
int hash_area_inserir(HashArea *hash, Area area) {
    if (hash == NULL || area.id < 1) {
        return 0;
    }

    int indice = hash_area_calcular(area.id);
    NoHashArea *atual = hash->buckets[indice];

    // Verifico se já existe uma área com esse ID.
    while (atual != NULL) {
        if (atual->area.id == area.id) {
            return 0;
        }

        atual = atual->prox;
    }

    // Crio um novo nó para armazenar a área.
    NoHashArea *novo = malloc(sizeof(NoHashArea));

    if (novo == NULL) {
        return -1;
    }

    novo->area = area;

    // Insiro o novo nó no início da lista do compartimento.
    novo->prox = hash->buckets[indice];
    hash->buckets[indice] = novo;

    return 1;
}

// Busco uma área usando seu ID.
Area *hash_area_buscar(HashArea *hash, int id) {
    if (hash == NULL || id < 1) {
        return NULL;
    }

    int indice = hash_area_calcular(id);
    NoHashArea *atual = hash->buckets[indice];

    // Percorro os nós do compartimento até encontrar o ID.
    while (atual != NULL) {
        if (atual->area.id == id) {
            return &atual->area;
        }

        atual = atual->prox;
    }

    return NULL;
}

// Procuro uma área pelo nome percorrendo os compartimentos da hash.
Area *hash_area_buscar_nome(HashArea *hash, const char *nome) {
    if (hash == NULL || nome == NULL) {
        return NULL;
    }

    // Percorro todos os compartimentos da tabela.
    for (int i = 0; i < TAM_HASH_AREA; i++) {
        NoHashArea *atual = hash->buckets[i];

        // Percorro a lista de colisões deste compartimento.
        while (atual != NULL) {
            if (strcmp(atual->area.nome, nome) == 0) {
                return &atual->area;
            }

            atual = atual->prox;
        }
    }

    return NULL;
}


// Removo uma área da tabela pelo seu ID.
int hash_area_remover(HashArea *hash, int id) {
    if (hash == NULL || id < 1) {
        return 0;
    }

    int indice = hash_area_calcular(id);
    NoHashArea *atual = hash->buckets[indice];
    NoHashArea *anterior = NULL;

    // Procuro o nó que contém a área desejada.
    while (atual != NULL) {
        if (atual->area.id == id) {
            // Ajusto os ponteiros para retirar o nó da lista.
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

// Libero todos os nós da tabela hash.
void hash_area_liberar(HashArea *hash) {
    if (hash == NULL) {
        return;
    }

    for (int i = 0; i < TAM_HASH_AREA; i++) {
        NoHashArea *atual = hash->buckets[i];

        // Libero cada nó da lista de colisões.
        while (atual != NULL) {
            NoHashArea *temporario = atual;
            atual = atual->prox;
            free(temporario);
        }

        hash->buckets[i] = NULL;
    }
}


// Listo todas as áreas percorrendo cada bucket da tabela.
void hash_area_listar(const HashArea *hash) {
    if (hash == NULL) {
        return;
    }

    // Percorro todos os buckets da tabela hash.
    for (int i = 0; i < TAM_HASH_AREA; i++) {
        const NoHashArea *atual = hash->buckets[i];

        // Percorro a lista encadeada de cada bucket.
        while (atual != NULL) {
            printf("ID: %d | Nome: %s\n",
                   atual->area.id,
                   atual->area.nome);

            atual = atual->prox;
        }
    }
}