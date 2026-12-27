#include <stdio.h>
#include <string.h>
#include "cadastro_professor.h"
#include "hash_professor.h"

/* Confere se todos os compartimentos estão vazios. */
static int tabela_vazia(const HashProfessor *hash) {
    for (int i = 0; i < TAM_HASH; i++) {
        if (hash->buckets[i] != NULL) {
            return 0;
        }
    }

    return 1;
}

/* Conta os nós de um compartimento. */
static int contar_bucket(const HashProfessor *hash, int indice) {
    int total = 0;
    const NoHashProfessor *atual = hash->buckets[indice];

    while (atual != NULL) {
        total++;
        atual = atual->prox;
    }

    return total;
}

/* Conta todos os nós da tabela. */
static int contar_nos(const HashProfessor *hash) {
    int total = 0;

    for (int i = 0; i < TAM_HASH; i++) {
        total += contar_bucket(hash, i);
    }

    return total;
}

int main(void) {
    HashProfessor hash;
    int proximoId = 1;

    /* Teste 1: tabela recém-inicializada */
    hash_professor_inicializar(&hash);

    if (!tabela_vazia(&hash) ||
        hash_professor_buscar(&hash, 1) != NULL ||
        hash_professor_buscar_nome(&hash, "Qualquer Nome") != NULL) {
        printf("FALHA: tabela inicial deveria estar vazia.\n");
        return 1;
    }

    /* Teste 2: carregar o catalogo real */
    /* O teste deve ser executado da raiz do projeto, pois usa o caminho data/. */
    int quantidade = professores_carregar_catalogo(
        "data/professores_catalogo.txt",
        &hash,
        &proximoId
    );

    if (quantidade < 0 || quantidade != 34 || proximoId != 35) {
        printf("FALHA: catalogo de professores (%d carregados, proximo ID %d).\n",
               quantidade, proximoId);
        hash_professor_liberar(&hash);
        return 1;
    }

    if (contar_nos(&hash) != 34) {
        printf("FALHA: quantidade de nos apos carregar o catalogo.\n");
        hash_professor_liberar(&hash);
        return 1;
    }

    /* Teste 3: conferir todos os professores carregados pelo ID */
    for (int id = 1; id <= 34; id++) {
        Professor *professor = hash_professor_buscar(&hash, id);

        if (professor == NULL || professor->id != id ||
            professor->nome[0] == '\0') {
            printf("FALHA: professor de ID %d.\n", id);
            hash_professor_liberar(&hash);
            return 1;
        }
    }

    /* Teste 4: distribuicao na hash (IDs 1 a 34, 31 compartimentos) */
    /* Compartimentos 1, 2 e 3 recebem 2 professores; os demais, 1. */
    for (int i = 0; i < TAM_HASH; i++) {
        int esperado = (i >= 1 && i <= 3) ? 2 : 1;

        if (contar_bucket(&hash, i) != esperado) {
            printf("FALHA: tamanho da cadeia do compartimento %d.\n", i);
            hash_professor_liberar(&hash);
            return 1;
        }
    }

    /* Teste 5: buscar por nome */
    Professor *primeiro = hash_professor_buscar(&hash, 1);

    if (primeiro == NULL) {
        printf("FALHA: professor de ID 1 nao encontrado.\n");
        hash_professor_liberar(&hash);
        return 1;
    }

    Professor *porNome = hash_professor_buscar_nome(&hash, primeiro->nome);

    if (porNome == NULL || porNome->id != 1 ||
        hash_professor_buscar_nome(&hash, "Nome Inexistente") != NULL) {
        printf("FALHA: busca por nome.\n");
        hash_professor_liberar(&hash);
        return 1;
    }

    /* Teste 6: liberar, liberar de novo e reutilizar */
    hash_professor_liberar(&hash);

    if (!tabela_vazia(&hash)) {
        printf("FALHA: tabela nao foi liberada.\n");
        return 1;
    }

    hash_professor_liberar(&hash);
    hash_professor_liberar(NULL);
    hash_professor_inicializar(NULL);

    if (!tabela_vazia(&hash)) {
        printf("FALHA: liberacao repetida.\n");
        return 1;
    }

    Professor novo = {5, "Professor Novo"};

    if (hash_professor_inserir(&hash, novo) != 1 ||
        contar_nos(&hash) != 1) {
        printf("FALHA: reutilizacao da tabela apos liberacao.\n");
        return 1;
    }

    hash_professor_liberar(&hash);

    /* Teste 7: carregar catalogo inexistente ou com ponteiro invalido */
    if (professores_carregar_catalogo("data/arquivo_inexistente.txt", &hash, &proximoId) != -1 ||
        professores_carregar_catalogo(NULL, &hash, &proximoId) != -1 ||
        professores_carregar_catalogo("data/professores_catalogo.txt", NULL, &proximoId) != -1 ||
        professores_carregar_catalogo("data/professores_catalogo.txt", &hash, NULL) != -1) {
        printf("FALHA: carregamento com caminho ou ponteiro invalido.\n");
        return 1;
    }

    printf("Todos os testes de catalogo de professores passaram!\n");

    return 0;
}