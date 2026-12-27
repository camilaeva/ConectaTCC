#include <stdio.h>
#include <string.h>
#include "cadastro_area.h"
#include "hash_area.h"

/* Confere se todos os compartimentos estão vazios. */
static int tabela_vazia(const HashArea *hash) {
    for (int i = 0; i < TAM_HASH_AREA; i++) {
        if (hash->buckets[i] != NULL) {
            return 0;
        }
    }

    return 1;
}

/* Conta os nós de um compartimento. */
static int contar_bucket(const HashArea *hash, int indice) {
    int total = 0;
    const NoHashArea *atual = hash->buckets[indice];

    while (atual != NULL) {
        total++;
        atual = atual->prox;
    }

    return total;
}

/* Conta todos os nós da tabela. */
static int contar_nos(const HashArea *hash) {
    int total = 0;

    for (int i = 0; i < TAM_HASH_AREA; i++) {
        total += contar_bucket(hash, i);
    }

    return total;
}

int main(void) {
    HashArea hash;
    int proximoId = 1;

    /* Teste 1: tabela recém-inicializada */
    hash_area_inicializar(&hash);

    if (!tabela_vazia(&hash) ||
        hash_area_buscar(&hash, 1) != NULL ||
        hash_area_buscar_nome(&hash, "Inteligencia Artificial") != NULL) {
        printf("FALHA: tabela inicial deveria estar vazia.\n");
        return 1;
    }

    /* Teste 2: cadastrar uma área e conferir o ID gerado */
    if (area_cadastrar(&hash, "Inteligencia Artificial", &proximoId) != 1 ||
        proximoId != 2) {
        printf("FALHA: cadastro de area.\n");
        return 1;
    }

    Area *area = hash_area_buscar(&hash, 1);

    if (area == NULL || area->id != 1 ||
        strcmp(area->nome, "Inteligencia Artificial") != 0) {
        printf("FALHA: busca por ID apos cadastro.\n");
        return 1;
    }

    /* Teste 3: buscar pelo nome */
    Area *porNome = hash_area_buscar_nome(&hash, "Inteligencia Artificial");

    if (porNome == NULL || porNome->id != 1 ||
        hash_area_buscar_nome(&hash, "Area Inexistente") != NULL) {
        printf("FALHA: busca por nome.\n");
        return 1;
    }

    /* Teste 4: impedir ID duplicado */
    Area duplicada = {1, "Outra Area"};

    if (hash_area_inserir(&hash, duplicada) != 0 ||
        contar_nos(&hash) != 1 ||
        strcmp(hash_area_buscar(&hash, 1)->nome, "Inteligencia Artificial") != 0) {
        printf("FALHA: ID duplicado.\n");
        return 1;
    }

    /* Teste 5: valores invalidos */
    Area invalida = {-1, "Invalida"};

    if (hash_area_inserir(&hash, invalida) != 0 ||
        hash_area_inserir(NULL, invalida) != 0 ||
        area_cadastrar(NULL, "Teste", &proximoId) != 0 ||
        area_cadastrar(&hash, NULL, &proximoId) != 0 ||
        area_cadastrar(&hash, "Teste", NULL) != 0 ||
        area_cadastrar(&hash, "", &proximoId) != 0 ||
        hash_area_buscar(&hash, -1) != NULL ||
        hash_area_buscar(NULL, 1) != NULL ||
        hash_area_buscar_nome(&hash, NULL) != NULL ||
        hash_area_buscar_nome(NULL, "Inteligencia Artificial") != NULL ||
        hash_area_remover(&hash, -1) != 0 ||
        hash_area_remover(NULL, 1) != 0 ||
        contar_nos(&hash) != 1) {
        printf("FALHA: validacao de parametros invalidos.\n");
        return 1;
    }

    /* Teste 6: carregar o catalogo real */
    /* O teste deve ser executado da raiz do projeto, pois usa o caminho data/. */
    hash_area_liberar(&hash);
    hash_area_inicializar(&hash);
    proximoId = 1;

       
    int quantidade = areas_carregar_catalogo("data/areas_catalogo.txt", &hash, &proximoId);

    if (quantidade < 0 || quantidade != 86 || proximoId != 87) {
        printf("FALHA: catalogo de areas (%d areas, proximo ID %d).\n",
               quantidade, proximoId);
        hash_area_liberar(&hash);
        return 1;
    }

    if (contar_nos(&hash) != 86) {
        printf("FALHA: quantidade de nos apos carregar o catalogo.\n");
        hash_area_liberar(&hash);
        return 1;
    }

    /* Teste 7: conferir todas as areas carregadas pelo ID */
    for (int id = 1; id <= 86; id++) {
        Area *encontrada = hash_area_buscar(&hash, id);

        if (encontrada == NULL || encontrada->id != id ||
            encontrada->nome[0] == '\0') {
            printf("FALHA: area de ID %d.\n", id);
            hash_area_liberar(&hash);
            return 1;
        }
    }

    /* Teste 8: colisao e insercao no inicio da cadeia */
    /* IDs 1 e 102 caem no mesmo compartimento (102 % 101 = 1). */
    Area colisao = {102, "Area de Colisao"};

    if (hash_area_inserir(&hash, colisao) != 1 ||
        contar_bucket(&hash, 1) != 2 ||
        hash.buckets[1]->area.id != 102 ||
        hash.buckets[1]->prox == NULL ||
        hash.buckets[1]->prox->area.id != 1) {
        printf("FALHA: colisao na hash de areas.\n");
        hash_area_liberar(&hash);
        return 1;
    }

    /* Teste 9: remover area do meio da cadeia (ID 1) */
    if (hash_area_remover(&hash, 1) != 1 ||
        hash_area_buscar(&hash, 1) != NULL ||
        hash_area_buscar(&hash, 102) == NULL ||
        contar_bucket(&hash, 1) != 1) {
        printf("FALHA: remover area do meio da cadeia.\n");
        hash_area_liberar(&hash);
        return 1;
    }

    /* Teste 10: remover area do fim da cadeia (ID 102) */
    if (hash_area_remover(&hash, 102) != 1 ||
        hash_area_buscar(&hash, 102) != NULL ||
        hash.buckets[1] != NULL) {
        printf("FALHA: remover area do fim da cadeia.\n");
        hash_area_liberar(&hash);
        return 1;
    }

    /* Teste 11: remover area inexistente e ID invalido */
    if (hash_area_remover(&hash, 500) != 0 ||
        hash_area_remover(&hash, 102) != 0 ||
        contar_nos(&hash) != 85) {
        printf("FALHA: remocao de area inexistente.\n");
        hash_area_liberar(&hash);
        return 1;
    }

    /* Teste 12: liberar, liberar de novo e reutilizar */
    hash_area_liberar(&hash);

    if (!tabela_vazia(&hash)) {
        printf("FALHA: tabela nao foi liberada.\n");
        return 1;
    }

    hash_area_liberar(&hash);
    hash_area_liberar(NULL);
    hash_area_inicializar(NULL);

    if (!tabela_vazia(&hash)) {
        printf("FALHA: liberacao repetida.\n");
        return 1;
    }

    Area nova = {5, "Area Nova"};

    if (hash_area_inserir(&hash, nova) != 1 ||
        contar_nos(&hash) != 1) {
        printf("FALHA: reutilizacao da tabela apos liberacao.\n");
        return 1;
    }

    hash_area_liberar(&hash);

    /* Teste 13: carregar catalogo inexistente */
    if (areas_carregar_catalogo("data/arquivo_inexistente.txt", &hash, &proximoId) != -1 ||
        areas_carregar_catalogo(NULL, &hash, &proximoId) != -1 ||
        areas_carregar_catalogo("data/areas_catalogo.txt", NULL, &proximoId) != -1 ||
        areas_carregar_catalogo("data/areas_catalogo.txt", &hash, NULL) != -1) {
        printf("FALHA: carregamento com caminho ou ponteiro invalido.\n");
        return 1;
    }

    printf("Todos os testes de areas passaram!\n");

    return 0;
}