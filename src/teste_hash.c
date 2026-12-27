#include <stdio.h>
#include <string.h>
#include "hash_professor.h"

/* Conta os nós de um compartimento da tabela. */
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

/* Retorna 1 se todos os compartimentos estão vazios. */
static int tabela_vazia(const HashProfessor *hash) {
    for (int i = 0; i < TAM_HASH; i++) {
        if (hash->buckets[i] != NULL) {
            return 0;
        }
    }

    return 1;
}

int main(void) {
    HashProfessor hash;
    hash_professor_inicializar(&hash);

    /* Os IDs 1, 32 e 63 caem no mesmo compartimento (resto 1 na divisão por 31). */
    Professor p1 = {1, "Professor A"};
    Professor p2 = {32, "Professor B"};
    Professor p3 = {63, "Professor C"};

    /* Teste 1: tabela recém-inicializada */
    if (!tabela_vazia(&hash) ||
        hash_professor_buscar(&hash, 1) != NULL ||
        hash_professor_buscar_nome(&hash, "Professor A") != NULL) {
        printf("FALHA: tabela inicial deveria estar vazia.\n");
        return 1;
    }

    /* Teste 2: colisão tratada por encadeamento, com inserção no início */
    if (hash_professor_inserir(&hash, p1) != 1 ||
        hash_professor_inserir(&hash, p2) != 1) {
        printf("FALHA: inserção de professores.\n");
        return 1;
    }

    if (contar_bucket(&hash, 1) != 2 ||
        hash.buckets[1]->professor.id != 32 ||
        hash.buckets[1]->prox == NULL ||
        hash.buckets[1]->prox->professor.id != 1) {
        printf("FALHA: encadeamento da colisão.\n");
        return 1;
    }

    /* Teste 3: buscar por ID dentro de uma cadeia */
    Professor *achado1 = hash_professor_buscar(&hash, 1);
    Professor *achado2 = hash_professor_buscar(&hash, 32);

    if (achado1 == NULL || strcmp(achado1->nome, "Professor A") != 0 ||
        achado2 == NULL || strcmp(achado2->nome, "Professor B") != 0) {
        printf("FALHA: busca por ID.\n");
        return 1;
    }

    /* Teste 4: impedir ID duplicado */
    Professor repetido = {32, "Outro Nome"};

    if (hash_professor_inserir(&hash, repetido) != 0 ||
        contar_bucket(&hash, 1) != 2 ||
        strcmp(hash_professor_buscar(&hash, 32)->nome, "Professor B") != 0) {
        printf("FALHA: ID duplicado.\n");
        return 1;
    }

    /* Teste 5: valores inválidos */
    Professor invalido = {-1, "Invalido"};

    if (hash_professor_inserir(&hash, invalido) != -1 ||
        hash_professor_inserir(NULL, p1) != -1 ||
        hash_professor_buscar(&hash, -1) != NULL ||
        hash_professor_buscar(NULL, 1) != NULL ||
        hash_professor_buscar_nome(&hash, NULL) != NULL ||
        hash_professor_buscar_nome(NULL, "Professor A") != NULL ||
        hash_professor_remover(&hash, -1) != -1 ||
        hash_professor_remover(NULL, 1) != -1 ||
        contar_nos(&hash) != 2) {
        printf("FALHA: validação de parâmetros inválidos.\n");
        return 1;
    }

    /* Teste 6: elemento inexistente (compartimento vazio e cadeia sem o ID) */
    if (hash_professor_buscar(&hash, 2) != NULL ||
        hash_professor_buscar(&hash, 63) != NULL ||
        hash_professor_remover(&hash, 2) != 0 ||
        hash_professor_remover(&hash, 63) != 0) {
        printf("FALHA: busca ou remoção de ID inexistente.\n");
        return 1;
    }

    /* Teste 7: buscar por nome */
    Professor *porNome = hash_professor_buscar_nome(&hash, "Professor B");

    if (porNome == NULL || porNome->id != 32 ||
        hash_professor_buscar_nome(&hash, "Nome Inexistente") != NULL) {
        printf("FALHA: busca por nome.\n");
        return 1;
    }

    /* Teste 8: remoção no início, no meio e no fim de uma cadeia */
    /* Cadeia esperada após inserir o 63: 63 -> 32 -> 1 */
    if (hash_professor_inserir(&hash, p3) != 1 ||
        contar_bucket(&hash, 1) != 3 ||
        hash.buckets[1]->professor.id != 63) {
        printf("FALHA: preparar cadeia com três professores.\n");
        return 1;
    }

    /* Meio (32): o nó tem anterior e próximo */
    if (hash_professor_remover(&hash, 32) != 1 ||
        hash_professor_buscar(&hash, 32) != NULL ||
        hash_professor_buscar(&hash, 63) == NULL ||
        hash_professor_buscar(&hash, 1) == NULL ||
        contar_bucket(&hash, 1) != 2) {
        printf("FALHA: remover professor do meio da cadeia.\n");
        return 1;
    }

    /* Fim (1): o nó tem anterior */
    if (hash_professor_remover(&hash, 1) != 1 ||
        hash_professor_buscar(&hash, 1) != NULL ||
        contar_bucket(&hash, 1) != 1) {
        printf("FALHA: remover professor do fim da cadeia.\n");
        return 1;
    }

    /* Início (63): o compartimento fica vazio */
    if (hash_professor_remover(&hash, 63) != 1 ||
        hash.buckets[1] != NULL) {
        printf("FALHA: remover professor do início da cadeia.\n");
        return 1;
    }

    /* Remover de novo o mesmo ID */
    if (hash_professor_remover(&hash, 63) != 0) {
        printf("FALHA: remover professor já removido.\n");
        return 1;
    }

    /* Teste 9: o ID 0 é válido */
    Professor zero = {0, "Professor Zero"};

    if (hash_professor_inserir(&hash, zero) != 1 ||
        hash_professor_buscar(&hash, 0) == NULL ||
        contar_bucket(&hash, 0) != 1 ||
        hash_professor_remover(&hash, 0) != 1 ||
        !tabela_vazia(&hash)) {
        printf("FALHA: professor com ID 0.\n");
        return 1;
    }

    /* Teste 10: distribuição do catálogo real (IDs de 1 a 34) */
    for (int id = 1; id <= 34; id++) {
        Professor p;
        p.id = id;
        snprintf(p.nome, sizeof(p.nome), "Professor %d", id);

        if (hash_professor_inserir(&hash, p) != 1) {
            printf("FALHA: inserir professor %d.\n", id);
            return 1;
        }
    }

    if (contar_nos(&hash) != 34) {
        printf("FALHA: total de professores na tabela.\n");
        return 1;
    }

    /* Compartimentos 1, 2 e 3 recebem 2 professores; os demais, 1 */
    for (int i = 0; i < TAM_HASH; i++) {
        int esperado = (i >= 1 && i <= 3) ? 2 : 1;

        if (contar_bucket(&hash, i) != esperado) {
            printf("FALHA: tamanho da cadeia do compartimento %d.\n", i);
            return 1;
        }
    }

    for (int id = 1; id <= 34; id++) {
        Professor *p = hash_professor_buscar(&hash, id);

        if (p == NULL || p->id != id) {
            printf("FALHA: buscar professor %d.\n", id);
            return 1;
        }
    }

    /* Teste 11: liberar, liberar de novo e reutilizar a tabela */
    hash_professor_liberar(&hash);

    if (!tabela_vazia(&hash)) {
        printf("FALHA: tabela não foi liberada.\n");
        return 1;
    }

    hash_professor_liberar(&hash);
    hash_professor_liberar(NULL);

    if (!tabela_vazia(&hash)) {
        printf("FALHA: liberação repetida.\n");
        return 1;
    }

    Professor novo = {5, "Professor Novo"};

    if (hash_professor_inserir(&hash, novo) != 1 ||
        contar_nos(&hash) != 1) {
        printf("FALHA: reutilização da tabela após liberação.\n");
        return 1;
    }

    hash_professor_liberar(&hash);

    printf("Todos os testes de hash de professores passaram!\n");

    return 0;
}