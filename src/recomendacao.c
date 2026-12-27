#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include "recomendacao.h"

/*
 * Recebe e valida a lista de interesses
 * que será utilizada pelo motor.
 */
int recomendacao_receber_interesses(
    const ListaInteresses *interesses
) {
    // Verifico se a lista foi informada.
    if (interesses == NULL) {
        return -1;
    }

    // O aluno precisa ter selecionado pelo menos uma área.
    if (interesses->inicio == NULL ||
        interesses->quantidade <= 0) {
        return -1;
    }

    // Verifico se a quantidade respeita o limite.
    if (interesses->quantidade > MAX_INTERESSES) {
        return -1;
    }

    int quantidadePercorrida = 0;

    const Interesse *atual = interesses->inicio;

    // Percorro a lista recebida.
    while (atual != NULL) {
        // IDs de áreas devem ser positivos.
        if (atual->idArea <= 0) {
            return -1;
        }

        quantidadePercorrida++;

        // Verifico se há interesses duplicados.
        const Interesse *outro = atual->prox;

        while (outro != NULL) {
            if (atual->idArea == outro->idArea) {
                return -1;
            }

            outro = outro->prox;
        }

        atual = atual->prox;
    }

    // Confiro a quantidade armazenada na lista.
    if (quantidadePercorrida != interesses->quantidade) {
        return -1;
    }

    // Retorno a quantidade de interesses recebidos.
    return quantidadePercorrida;
}

int recomendacao_percorrer_professores(
    const HashProfessor *hash,
    RecomendacaoProcessarProfessor processar
) {
    if (hash == NULL || processar == NULL) {
        return -1;
    }

    int quantidade = 0;

    for (int i = 0; i < TAM_HASH; i++) {
        const NoHashProfessor *atual = hash->buckets[i];

        while (atual != NULL) {
            processar(&atual->professor);

            quantidade++;

            atual = atual->prox;
        }
    }

    return quantidade;
}

int recomendacao_consultar_vinculos(
    const ListaVinculos *lista,
    int idProfessor,
    RecomendacaoProcessarVinculo processar
) {
    if (lista == NULL || idProfessor < 0 || processar == NULL) {
        return -1;
    }

    int quantidade = 0;

    const Vinculo *atual = lista->inicio;

    while (atual != NULL) {
        if (atual->idProfessor == idProfessor) {
            processar(atual);
            quantidade++;
        }

        atual = atual->prox;
    }

    return quantidade;
}

int recomendacao_identificar_areas_comuns(
    const ListaInteresses *interesses,
    const ListaVinculos *vinculos,
    int idProfessor,
    RecomendacaoProcessarAreaComum processar
) {
    if (interesses == NULL ||
        vinculos == NULL ||
        idProfessor < 0 ||
        processar == NULL) {
        return -1;
    }

    int quantidade = 0;

    const Vinculo *vinculo = vinculos->inicio;

    while (vinculo != NULL) {

        if (vinculo->idProfessor == idProfessor) {

            const Interesse *interesse = interesses->inicio;

            while (interesse != NULL) {

                if (interesse->idArea == vinculo->idArea) {

                    processar(vinculo->idArea);
                    quantidade++;

                    break;
                }

                interesse = interesse->prox;
            }
        }

        vinculo = vinculo->prox;
    }

    return quantidade;
}

/*
 * Calcula o percentual de compatibilidade entre os interesses
 * de um aluno e as áreas de atuação de um professor.
 *
 * Recebe a quantidade de áreas em comum e o total de interesses
 * do aluno, retornando o percentual de compatibilidade.
 *
 * Retorna -1.0f caso os valores recebidos sejam inválidos.
 */
float recomendacao_calcular_compatibilidade(
    int areasComuns,
    int totalInteresses
) {
    if (totalInteresses <= 0 ||
        areasComuns < 0 ||
        areasComuns > totalInteresses) {
        return -1.0f;
    }

    /*
     * Converte areasComuns para float para que a divisão
     * seja realizada com valores decimais, evitando
     * a divisão inteira.
     */
    return ((float) areasComuns / totalInteresses) * 100.0f;
}

/*
 * Inicializa a lista de recomendações.
 *
 * A lista começa vazia, sem nenhum nó alocado.
 */
void recomendacao_lista_inicializar(
    ListaRecomendacoes *lista
) {
    if (lista == NULL) {
        return;
    }

    lista->inicio = NULL;
    lista->quantidade = 0;
}

/*
 * Insere um resultado de recomendação na lista.
 *
 * Cada nó armazena uma cópia dos dados do professor,
 * a quantidade de áreas em comum e o percentual
 * de compatibilidade calculado.
 *
 * A inserção é realizada no final da lista,
 * preservando a ordem em que os resultados são recebidos.
 */
int recomendacao_lista_inserir(
    ListaRecomendacoes *lista,
    Professor professor,
    int areasComuns,
    float compatibilidade
) {
    if (lista == NULL ||
        areasComuns < 0 ||
        compatibilidade < 0.0f ||
        compatibilidade > 100.0f) {
        return -1;
    }

    /*
     * Aloca memória para um novo nó da lista.
     * Se a alocação falhar, retorna erro.
     */
    ResultadoRecomendacao *novo =
        malloc(sizeof(ResultadoRecomendacao));

    if (novo == NULL) {
        return -1;
    }

    /*
     * Preenche os campos do novo resultado.
     * O professor é copiado para dentro do nó.
     */
    novo->professor = professor;
    novo->areasComuns = areasComuns;
    novo->compatibilidade = compatibilidade;
    novo->prox = NULL;

    /*
     * Se a lista estiver vazia, o novo nó será
     * o primeiro elemento.
     */
    if (lista->inicio == NULL) {
        lista->inicio = novo;
    }
    else {
        /*
         * Caso contrário, percorre a lista até
         * encontrar o último nó.
         */
        ResultadoRecomendacao *atual = lista->inicio;

        while (atual->prox != NULL) {
            atual = atual->prox;
        }

        /*
         * O último nó passa a apontar para
         * o novo resultado.
         */
        atual->prox = novo;
    }

    /*
     * Atualiza a quantidade de recomendações
     * armazenadas na lista.
     */
    lista->quantidade++;

    return 1;
}

/*
 * Libera todos os nós da lista de recomendações.
 *
 * Percorre a lista, libera cada nó e, ao final,
 * deixa a lista vazia.
 */
void recomendacao_lista_liberar(
    ListaRecomendacoes *lista
) {
    if (lista == NULL) {
        return;
    }

    ResultadoRecomendacao *atual = lista->inicio;

    while (atual != NULL) {
        ResultadoRecomendacao *proximo = atual->prox;

        free(atual);

        atual = proximo;
    }

    lista->inicio = NULL;
    lista->quantidade = 0;
}

/*
 * Ordena os resultados de recomendação em ordem
 * decrescente de compatibilidade.
 *
 * Utiliza o método de ordenação por inserção
 * adaptado para uma lista simplesmente encadeada.
 *
 * Os nós são reorganizados por meio dos ponteiros,
 * sem alocar ou liberar memória.
 *
 * Quando dois resultados possuem a mesma
 * compatibilidade, a ordem original é preservada.
 */
int recomendacao_lista_ordenar(
    ListaRecomendacoes *lista
) {
    if (lista == NULL) {
        return -1;
    }

    /*
     * Lista vazia ou com apenas um elemento
     * já está ordenada.
     */
    if (lista->inicio == NULL ||
        lista->inicio->prox == NULL) {
        return 1;
    }

    /*
     * Ponteiro para o início da lista ordenada.
     * Inicialmente, ela está vazia.
     */
    ResultadoRecomendacao *ordenada = NULL;

    /*
     * Percorre os nós da lista original.
     */
    ResultadoRecomendacao *atual = lista->inicio;

    while (atual != NULL) {

        /*
         * Guarda o próximo nó antes de modificar
         * os ponteiros do nó atual.
         */
        ResultadoRecomendacao *proximo = atual->prox;

        /*
         * Se a lista ordenada estiver vazia ou
         * o resultado atual tiver compatibilidade
         * maior que o primeiro nó, ele será inserido
         * no início da lista ordenada.
         */
        if (ordenada == NULL ||
            atual->compatibilidade > ordenada->compatibilidade) {

            atual->prox = ordenada;
            ordenada = atual;
        }
        else {

            /*
             * Procura a posição correta para inserir
             * o resultado atual.
             *
             * O operador >= mantém a ordem original
             * entre resultados com a mesma compatibilidade.
             */
            ResultadoRecomendacao *anterior = ordenada;

            while (anterior->prox != NULL &&
                   anterior->prox->compatibilidade >=
                       atual->compatibilidade) {

                anterior = anterior->prox;
            }

            /*
             * Insere o nó atual após o nó anterior,
             * ajustando os ponteiros da lista.
             */
            atual->prox = anterior->prox;
            anterior->prox = atual;
        }

        /*
         * Continua o processamento utilizando
         * o próximo nó da lista original.
         */
        atual = proximo;
    }

    /*
     * Atualiza o início da lista para apontar
     * para o primeiro elemento ordenado.
     */
    lista->inicio = ordenada;

    return 1;
}


/*
 * Apresenta os professores recomendados ao aluno.
 *
 * Percorre a lista de recomendações e exibe os resultados
 * em formato de ranking.
 *
 * A lista deve estar ordenada previamente pela função
 * recomendacao_lista_ordenar().
 */
void recomendacao_lista_apresentar(
    const ListaRecomendacoes *lista
) {
    /*
     * Verifica se a lista recebida é válida
     * e se possui recomendações armazenadas.
     */
    if (lista == NULL || lista->inicio == NULL) {
        printf("\nNenhum professor recomendado foi encontrado.\n");
        return;
    }

    printf("\n========================================\n");
    printf("       PROFESSORES RECOMENDADOS\n");
    printf("========================================\n");

    /*
     * Ponteiro para percorrer os resultados
     * armazenados na lista encadeada.
     */
    const ResultadoRecomendacao *atual = lista->inicio;

    /*
     * Contador utilizado para numerar
     * a posição de cada professor no ranking.
     */
    int posicao = 1;

    /*
     * Percorre a lista e apresenta cada recomendação.
     */
    while (atual != NULL) {
        printf("\n%dº lugar\n", posicao);
        printf("Professor: %s\n", atual->professor.nome);
        printf("Areas em comum: %d\n", atual->areasComuns);
        printf("Compatibilidade: %.2f%%\n",
               atual->compatibilidade);

        /*
         * Avança para o próximo resultado
         * e incrementa a posição no ranking.
         */
        atual = atual->prox;
        posicao++;
    }

    printf("\n========================================\n");
}
