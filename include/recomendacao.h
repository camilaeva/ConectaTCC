#ifndef RECOMENDACAO_H
#define RECOMENDACAO_H

#include "interesse.h"
#include "hash_professor.h"
#include "vinculo.h"

/*
 * Estrutura que representa uma recomendação de professor
 * para um aluno.
 *
 * Armazena os dados do professor, a quantidade de áreas
 * em comum e o percentual de compatibilidade.
 *
 * O campo prox permite organizar os resultados
 * em uma lista encadeada.
 */
typedef struct ResultadoRecomendacao {
    Professor professor;
    int areasComuns;
    float compatibilidade;

    struct ResultadoRecomendacao *prox;
} ResultadoRecomendacao;

/*
 * Estrutura que representa a lista de recomendações.
 *
 * inicio aponta para o primeiro resultado armazenado.
 * quantidade informa quantas recomendações existem na lista.
 */
typedef struct {
    ResultadoRecomendacao *inicio;
    int quantidade;
} ListaRecomendacoes;

int recomendacao_receber_interesses(
    const ListaInteresses *interesses
);

typedef void (*RecomendacaoProcessarProfessor)(
    const Professor *professor
);

int recomendacao_percorrer_professores(
    const HashProfessor *hash,
    RecomendacaoProcessarProfessor processar
);

typedef void (*RecomendacaoProcessarVinculo)(
    const Vinculo *vinculo
);

int recomendacao_consultar_vinculos(
    const ListaVinculos *lista,
    int idProfessor,
    RecomendacaoProcessarVinculo processar
);


typedef void (*RecomendacaoProcessarAreaComum)(int idArea);

int recomendacao_identificar_areas_comuns(
    const ListaInteresses *interesses,
    const ListaVinculos *vinculos,
    int idProfessor,
    RecomendacaoProcessarAreaComum processar
);

/*
 * Calcula o percentual de compatibilidade entre os interesses
 * do aluno e as áreas de atuação de um professor.
 *
 * Retorna o percentual de compatibilidade ou -1.0f
 * caso os parâmetros sejam inválidos.
 */
float recomendacao_calcular_compatibilidade(
    int areasComuns,
    int totalInteresses
);


/*
 * Inicializa a lista de recomendações.
 *
 * Define o início da lista como NULL
 * e a quantidade de resultados como zero.
 */
void recomendacao_lista_inicializar(
    ListaRecomendacoes *lista
);

/*
 * Insere uma recomendação na lista.
 *
 * Recebe os dados do professor, a quantidade de áreas
 * em comum e o percentual de compatibilidade.
 *
 * Retorna 1 em caso de sucesso ou -1 se os dados
 * forem inválidos ou não houver memória disponível.
 */
int recomendacao_lista_inserir(
    ListaRecomendacoes *lista,
    Professor professor,
    int areasComuns,
    float compatibilidade
);

/*
 * Libera a memória alocada para os resultados
 * armazenados na lista de recomendações.
 */
void recomendacao_lista_liberar(
    ListaRecomendacoes *lista
);


/*
 * Ordena a lista de recomendações pelo percentual
 * de compatibilidade, do maior para o menor.
 *
 * Reorganiza os nós da lista sem criar novos nós
 * ou alterar os dados armazenados.
 *
 * Retorna 1 em caso de sucesso ou -1 se a lista
 * recebida for inválida.
 */
int recomendacao_lista_ordenar(
    ListaRecomendacoes *lista
);


/*
 * Apresenta ao aluno a lista de professores recomendados.
 *
 * Percorre a lista de recomendações, que deve estar
 * previamente ordenada por compatibilidade.
 *
 * Exibe a posição no ranking, o nome do professor,
 * a quantidade de áreas em comum e o percentual
 * de compatibilidade.
 */
void recomendacao_lista_apresentar(
    const ListaRecomendacoes *lista
);


#endif