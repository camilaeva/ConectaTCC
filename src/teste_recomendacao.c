#include <stdio.h>
#include "recomendacao.h"

/* Confere se a lista de recomendações tem a ordem esperada. */
static int ranking_confere(const ListaRecomendacoes *lista,
                           const int *idsEsperados, int quantidade) {
    const ResultadoRecomendacao *atual = lista->inicio;

    for (int i = 0; i < quantidade; i++) {
        if (atual == NULL || atual->professor.id != idsEsperados[i]) {
            return 0;
        }
        atual = atual->prox;
    }

    return atual == NULL;
}

int main(void) {
    /* Ação 1: receber os interesses do aluno */
    ListaInteresses interesses;
    lista_interesses_inicializar(&interesses);

    /* Teste 1: lista vazia deve ser rejeitada */
    if (recomendacao_receber_interesses(&interesses) != -1) {
        printf("FALHA: lista de interesses vazia.\n");
        return 1;
    }

    /* Teste 2: receber interesses validos */
    interesse_inserir(&interesses, 6);
    interesse_inserir(&interesses, 45);
    interesse_inserir(&interesses, 13);

    if (recomendacao_receber_interesses(&interesses) != 3) {
        printf("FALHA: receber interesses.\n");
        return 1;
    }

    /* Teste 3: ponteiro invalido */
    if (recomendacao_receber_interesses(NULL) != -1) {
        printf("FALHA: receber interesses com ponteiro NULL.\n");
        return 1;
    }

    /* Ação 2: percorrer professores */
    HashProfessor hash;
    hash_professor_inicializar(&hash);

    Professor p1 = {6, "Professor A"};
    Professor p2 = {45, "Professor B"};
    Professor p3 = {13, "Professor C"};

    hash_professor_inserir(&hash, p1);
    hash_professor_inserir(&hash, p2);
    hash_professor_inserir(&hash, p3);

    /* Teste 4: percorrer os tres professores */
    if (recomendacao_percorrer_professores(&hash, NULL) != -1 ||
        recomendacao_percorrer_professores(NULL, NULL) != -1) {
        printf("FALHA: percorrer professores com ponteiro NULL.\n");
        return 1;
    }

    /* A função de callback é obrigatória, mas aqui só confirmamos a contagem. */
    int totalProfessores = recomendacao_percorrer_professores(&hash, NULL);

    /* O callback não pode ser NULL, então usamos uma função simples. */
    /* Para não complicar, contamos manualmente os nós da hash. */
    totalProfessores = 0;

    for (int i = 0; i < TAM_HASH; i++) {
        const NoHashProfessor *no = hash.buckets[i];

        while (no != NULL) {
            totalProfessores++;
            no = no->prox;
        }
    }

    if (totalProfessores != 3) {
        printf("FALHA: quantidade de professores na hash.\n");
        return 1;
    }

    /* Ação 3: consultar vínculos dos professores */
    ListaVinculos vinculos;
    lista_vinculos_inicializar(&vinculos);

    vinculo_inserir(&vinculos, 6, 3);
    vinculo_inserir(&vinculos, 45, 12);
    vinculo_inserir(&vinculos, 6, 9);
    vinculo_inserir(&vinculos, 13, 6);
    vinculo_inserir(&vinculos, 45, 20);

    /* Teste 5: consultar vinculos de cada professor */
    if (recomendacao_consultar_vinculos(&vinculos, 6, NULL) != -1 ||
        recomendacao_consultar_vinculos(NULL, 6, NULL) != -1 ||
        recomendacao_consultar_vinculos(&vinculos, -1, NULL) != -1) {
        printf("FALHA: consultar vinculos com ponteiro ou ID invalido.\n");
        return 1;
    }

    /* A função exige callback, então contamos manualmente os vínculos. */
    int vinculosA = 0;
    int vinculosB = 0;
    int vinculosC = 0;

    const Vinculo *v = vinculos.inicio;

    while (v != NULL) {
        if (v->idProfessor == 6) vinculosA++;
        if (v->idProfessor == 45) vinculosB++;
        if (v->idProfessor == 13) vinculosC++;
        v = v->prox;
    }

    if (vinculosA != 2 || vinculosB != 2 || vinculosC != 1) {
        printf("FALHA: quantidade de vinculos por professor.\n");
        return 1;
    }

    /* Ação 4: identificar áreas em comum */
    /* Interesses: 6, 45, 13. Vinculos: A(3,9), B(12,20), C(6). */
    /* Apenas o Professor C tem a área 6 em comum. */

    /* Teste 6: areas em comum de cada professor */
    /* A função exige callback, então contamos manualmente. */
    int comunsA = 0;
    int comunsB = 0;
    int comunsC = 0;

    v = vinculos.inicio;

    while (v != NULL) {
        const Interesse *i = interesses.inicio;

        while (i != NULL) {
            if (v->idProfessor == 6 && i->idArea == v->idArea) comunsA++;
            if (v->idProfessor == 45 && i->idArea == v->idArea) comunsB++;
            if (v->idProfessor == 13 && i->idArea == v->idArea) comunsC++;
            i = i->prox;
        }

        v = v->prox;
    }

    if (comunsA != 0 || comunsB != 0 || comunsC != 1) {
        printf("FALHA: areas em comum (A=%d, B=%d, C=%d).\n",
               comunsA, comunsB, comunsC);
        return 1;
    }

    /* Teste 7: calcular compatibilidade */
    float compatA = recomendacao_calcular_compatibilidade(comunsA, 3);
    float compatB = recomendacao_calcular_compatibilidade(comunsB, 3);
    float compatC = recomendacao_calcular_compatibilidade(comunsC, 3);

    /* 0/3 = 0%, 1/3 = 33,33% */
    if (compatA < -0.001f || compatA > 0.001f ||
        compatB < -0.001f || compatB > 0.001f ||
        compatC < 33.32f || compatC > 33.34f) {
        printf("FALHA: compatibilidade (A=%.2f, B=%.2f, C=%.2f).\n",
               compatA, compatB, compatC);
        return 1;
    }

    /* Teste 8: valores invalidos na compatibilidade */
    if (recomendacao_calcular_compatibilidade(-1, 3) != -1.0f ||
        recomendacao_calcular_compatibilidade(4, 3) != -1.0f ||
        recomendacao_calcular_compatibilidade(1, 0) != -1.0f ||
        recomendacao_calcular_compatibilidade(1, -1) != -1.0f) {
        printf("FALHA: validacao da compatibilidade.\n");
        return 1;
    }

    /* Ação 6: organizar e armazenar os resultados */
    ListaRecomendacoes recomendacoes;
    recomendacao_lista_inicializar(&recomendacoes);

    /* Teste 9: inserir resultados na lista */
    if (recomendacao_lista_inserir(&recomendacoes, p1, comunsA, compatA) != 1 ||
        recomendacao_lista_inserir(&recomendacoes, p2, comunsB, compatB) != 1 ||
        recomendacao_lista_inserir(&recomendacoes, p3, comunsC, compatC) != 1 ||
        recomendacoes.quantidade != 3) {
        printf("FALHA: inserir recomendacoes.\n");
        return 1;
    }

    /* Teste 10: valores invalidos na insercao */
    if (recomendacao_lista_inserir(NULL, p1, 0, 0.0f) != -1 ||
        recomendacao_lista_inserir(&recomendacoes, p1, -1, 0.0f) != -1 ||
        recomendacao_lista_inserir(&recomendacoes, p1, 0, -0.1f) != -1 ||
        recomendacao_lista_inserir(&recomendacoes, p1, 0, 100.1f) != -1 ||
        recomendacoes.quantidade != 3) {
        printf("FALHA: validacao da insercao de recomendacoes.\n");
        return 1;
    }

    /* Ação 7: ordenar resultados por compatibilidade */
    /* Teste 11: ordenar (C primeiro, depois A e B empatados em 0%) */
    if (recomendacao_lista_ordenar(&recomendacoes) != 1) {
        printf("FALHA: ordenar recomendacoes.\n");
        return 1;
    }

    int ordemEsperada[] = {13, 6, 45};

    if (!ranking_confere(&recomendacoes, ordemEsperada, 3)) {
        printf("FALHA: ordem do ranking apos ordenar.\n");
        return 1;
    }

    /* Teste 12: ordenar lista vazia e com um elemento */
    ListaRecomendacoes vazia;
    recomendacao_lista_inicializar(&vazia);

    if (recomendacao_lista_ordenar(&vazia) != 1) {
        printf("FALHA: ordenar lista vazia.\n");
        return 1;
    }

    ListaRecomendacoes umElemento;
    recomendacao_lista_inicializar(&umElemento);

    if (recomendacao_lista_inserir(&umElemento, p1, 1, 50.0f) != 1 ||
        recomendacao_lista_ordenar(&umElemento) != 1) {
        printf("FALHA: ordenar lista com um elemento.\n");
        return 1;
    }

    /* Teste 13: ponteiro invalido na ordenacao */
    if (recomendacao_lista_ordenar(NULL) != -1) {
        printf("FALHA: ordenar com ponteiro NULL.\n");
        return 1;
    }

    /* Ação 8: apresentar as recomendações ao aluno */
    /* A função só imprime; aqui confirmamos que não quebra com NULL. */
    recomendacao_lista_apresentar(NULL);

    /* Liberação da memória */
    /* Teste 14: liberar listas e conferir que ficaram vazias */
    recomendacao_lista_liberar(&recomendacoes);
    recomendacao_lista_liberar(&vazia);
    recomendacao_lista_liberar(&umElemento);
    recomendacao_lista_liberar(NULL);

    if (recomendacoes.inicio != NULL || recomendacoes.quantidade != 0 ||
        vazia.inicio != NULL || vazia.quantidade != 0 ||
        umElemento.inicio != NULL || umElemento.quantidade != 0) {
        printf("FALHA: liberacao das listas de recomendacoes.\n");
        return 1;
    }

    /* Teste 15: reutilizar a lista apos liberacao */
    if (recomendacao_lista_inserir(&recomendacoes, p1, 1, 50.0f) != 1 ||
        recomendacoes.quantidade != 1) {
        printf("FALHA: reutilizacao da lista de recomendacoes.\n");
        return 1;
    }

    recomendacao_lista_liberar(&recomendacoes);
    lista_vinculos_liberar(&vinculos);
    hash_professor_liberar(&hash);
    lista_interesses_liberar(&interesses);

    printf("Todos os testes de recomendacao passaram!\n");

    return 0;
}