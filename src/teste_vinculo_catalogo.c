#include <stdio.h>
#include "cadastro_professor.h"
#include "cadastro_area.h"
#include "cadastro_vinculo.h"
#include "vinculo.h"

/* Confere se as quantidades carregadas batem com o catalogo. */
static int quantidades_ok(int professores, int areas, int vinculos) {
    return professores == 34 && areas == 86 && vinculos == 172;
}

int main(void) {
    HashProfessor hashProfessores;
    HashArea hashAreas;
    ListaVinculos lista;

    int proximoIdProfessor = 1;
    int proximoIdArea = 1;

    /* Teste 1: inicializar as estruturas */
    hash_professor_inicializar(&hashProfessores);
    hash_area_inicializar(&hashAreas);
    lista_vinculos_inicializar(&lista);

    /* Teste 2: carregar os tres catalogos reais */
    /* O teste deve ser executado da raiz do projeto, pois usa o caminho data/. */
    int quantidadeProfessores = professores_carregar_catalogo(
        "data/professores_catalogo.txt",
        &hashProfessores,
        &proximoIdProfessor
    );

    if (quantidadeProfessores < 0) {
        printf("FALHA: carregar catalogo de professores.\n");
        goto finalizar;
    }

    int quantidadeAreas = areas_carregar_catalogo(
        "data/areas_catalogo.txt",
        &hashAreas,
        &proximoIdArea
    );

    if (quantidadeAreas < 0) {
        printf("FALHA: carregar catalogo de areas.\n");
        goto finalizar;
    }

    int quantidadeVinculos = vinculos_carregar_catalogo(
        "data/vinculos_catalogo.txt",
        &hashProfessores,
        &hashAreas,
        &lista
    );

    if (quantidadeVinculos < 0) {
        printf("FALHA: carregar catalogo de vinculos.\n");
        goto finalizar;
    }

    /* Teste 3: conferir as quantidades esperadas */
    if (!quantidades_ok(quantidadeProfessores, quantidadeAreas, quantidadeVinculos)) {
        printf("FALHA: quantidades do catalogo (%d professores, %d areas, %d vinculos).\n",
               quantidadeProfessores, quantidadeAreas, quantidadeVinculos);
        goto finalizar;
    }

    /* Teste 4: conferir que a lista tem exatamente 172 nos */
    int totalNos = 0;
    const Vinculo *atual = lista.inicio;

    while (atual != NULL) {
        totalNos++;
        atual = atual->prox;
    }

    if (totalNos != 172) {
        printf("FALHA: a lista tem %d vinculos, esperados 172.\n", totalNos);
        goto finalizar;
    }

    /* Teste 5: todo vinculo deve apontar para professor e area existentes */
    atual = lista.inicio;

    while (atual != NULL) {
        Professor *professor = hash_professor_buscar(&hashProfessores, atual->idProfessor);
        Area *area = hash_area_buscar(&hashAreas, atual->idArea);

        if (professor == NULL || area == NULL) {
            printf("FALHA: vinculo com ID invalido (professor %d, area %d).\n",
                   atual->idProfessor, atual->idArea);
            goto finalizar;
        }

        atual = atual->prox;
    }

    /* Teste 6: nao deve haver vinculo duplicado */
    /* Se houvesse duplicata, vinculos_carregar_catalogo teria retornado -1,
       porque vinculo_inserir recusa duplicado. Aqui confirmamos de novo. */
    atual = lista.inicio;

    while (atual != NULL) {
        const Vinculo *outro = atual->prox;

        while (outro != NULL) {
            if (outro->idProfessor == atual->idProfessor &&
                outro->idArea == atual->idArea) {
                printf("FALHA: vinculo duplicado (professor %d, area %d).\n",
                       atual->idProfessor, atual->idArea);
                goto finalizar;
            }

            outro = outro->prox;
        }

        atual = atual->prox;
    }

    /* Teste 7: carregar catalogo de vinculos inexistente */
    if (vinculos_carregar_catalogo(
            "data/arquivo_inexistente.txt",
            &hashProfessores,
            &hashAreas,
            &lista) != -1) {
        printf("FALHA: catalogo de vinculos inexistente deveria retornar -1.\n");
        goto finalizar;
    }

    /* Teste 8: carregar com ponteiro invalido */
    if (vinculos_carregar_catalogo(NULL, &hashProfessores, &hashAreas, &lista) != -1 ||
        vinculos_carregar_catalogo("data/vinculos_catalogo.txt", NULL, &hashAreas, &lista) != -1 ||
        vinculos_carregar_catalogo("data/vinculos_catalogo.txt", &hashProfessores, NULL, &lista) != -1 ||
        vinculos_carregar_catalogo("data/vinculos_catalogo.txt", &hashProfessores, &hashAreas, NULL) != -1) {
        printf("FALHA: carregamento com ponteiro invalido deveria retornar -1.\n");
        goto finalizar;
    }

    printf("Todos os testes de catalogo de vinculos passaram!\n");
    lista_vinculos_liberar(&lista);
    hash_area_liberar(&hashAreas);
    hash_professor_liberar(&hashProfessores);

    return 0;

finalizar:
    lista_vinculos_liberar(&lista);
    hash_area_liberar(&hashAreas);
    hash_professor_liberar(&hashProfessores);

    return 1;
}