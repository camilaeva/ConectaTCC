#include <stdio.h>
#include "hash_area.h"
#include "cadastro_area.h"
#include "interesse.h"
#include "cadastro_professor.h"
#include "cadastro_vinculo.h"
#include "hash_professor.h"
#include "vinculo.h"
#include "recomendacao.h"
#ifdef _WIN32
#include <windows.h>
#endif


/*
 * Exibe os interesses selecionados pelo aluno.
 */
void listar_interesses(
    const ListaInteresses *lista,
    HashArea *hashAreas
) {
    if (lista == NULL || lista->inicio == NULL) {
        printf("\nNenhum interesse selecionado.\n");
        return;
    }

    printf("\n===== INTERESSES SELECIONADOS =====\n");

    const Interesse *atual = lista->inicio;

    while (atual != NULL) {
        Area *area = hash_area_buscar(
            hashAreas,
            atual->idArea
        );

        if (area != NULL) {
            printf("ID: %d | Nome: %s\n",
                   area->id,
                   area->nome);
        }

        atual = atual->prox;
    }

    printf("Total de interesses: %d/%d\n",
           lista->quantidade,
           MAX_INTERESSES);
}

/*
 * Reúne os dados necessários para processar
 * as recomendações.
 *
 * Os callbacks utilizados no módulo de recomendação
 * não recebem um parâmetro de contexto. Por isso,
 * usamos um ponteiro global temporário.
 */
typedef struct {
    const ListaInteresses *interesses;
    const ListaVinculos *vinculos;
    ListaRecomendacoes *resultados;
    int totalInteresses;
    int erro;
} ContextoRecomendacao;

/* Contexto acessado pelo callback de cada professor. */
static ContextoRecomendacao *contextoAtual = NULL;

/*
 * Callback chamado quando uma área em comum
 * é encontrada. Não precisamos guardar o ID,
 * pois a função de identificação já retorna
 * a quantidade de áreas comuns.
 */
static void ignorar_area_comum(int idArea) {
    (void) idArea;
}

/*
 * Callback executado para cada professor da hash.
 * Calcula a compatibilidade e guarda o resultado.
 */
static void processar_professor_recomendacao(
    const Professor *professor
) {
    if (contextoAtual == NULL || professor == NULL) {
        return;
    }

    /* Conta as áreas do professor que são interesses do aluno. */
    int areasComuns = recomendacao_identificar_areas_comuns(
        contextoAtual->interesses,
        contextoAtual->vinculos,
        professor->id,
        ignorar_area_comum
    );

    if (areasComuns < 0) {
        contextoAtual->erro = 1;
        return;
    }

    /* Converte a quantidade de áreas comuns em percentual. */
    float compatibilidade = recomendacao_calcular_compatibilidade(
        areasComuns,
        contextoAtual->totalInteresses
    );

    if (compatibilidade < 0.0f) {
        contextoAtual->erro = 1;
        return;
    }

    /*
     * Guarda somente professores com pelo menos
     * uma área em comum. Assim, o ranking não
     * fica preenchido com compatibilidade de 0%.
     */
    if (compatibilidade > 0.0f) {
        int resultadoInsercao = recomendacao_lista_inserir(
            contextoAtual->resultados,
            *professor,
            areasComuns,
            compatibilidade
        );

        if (resultadoInsercao != 1) {
            contextoAtual->erro = 1;
        }
    }
}


/*
 * Dados usados para imprimir os nomes das áreas em comum.
 * O callback recebe o ID da área e consulta seu nome na hash.
 */
static HashArea *hashAreasParaApresentacao = NULL;
static int primeiraAreaImpressa = 1;

static void apresentar_nome_area_comum(int idArea) {
    if (hashAreasParaApresentacao == NULL) {
        return;
    }

    Area *area = hash_area_buscar(hashAreasParaApresentacao, idArea);
    if (area == NULL) {
        return;
    }

    if (!primeiraAreaImpressa) {
        printf(", ");
    }

    printf("%s", area->nome);
    primeiraAreaImpressa = 0;
}

/*
 * Percorre o ranking já ordenado e apresenta também
 * os nomes das áreas que cada professor compartilha
 * com os interesses selecionados pelo aluno.
 */
static void apresentar_recomendacoes_com_areas(
    const ListaRecomendacoes *lista,
    const ListaInteresses *interesses,
    const ListaVinculos *vinculos,
    HashArea *hashAreas
) {
    if (lista == NULL || lista->inicio == NULL) {
        printf("\nNenhum professor foi encontrado com areas compativeis com os interesses selecionados.\n");
        return;
    }

    hashAreasParaApresentacao = hashAreas;

    printf("\n========================================\n");
    printf("       PROFESSORES RECOMENDADOS\n");
    printf("========================================\n");

    const ResultadoRecomendacao *atual = lista->inicio;
    int colocacao = 1;

    while (atual != NULL) {
        printf("\n%d lugar\n", colocacao);
        printf("Professor: %s\n", atual->professor.nome);
        printf("Areas em comum: ");

        primeiraAreaImpressa = 1;

        int quantidadeAreas = recomendacao_identificar_areas_comuns(
            interesses,
            vinculos,
            atual->professor.id,
            apresentar_nome_area_comum
        );

        if (quantidadeAreas <= 0) {
            printf("Nenhuma");
        }

        printf("\nCompatibilidade: %.2f%%\n", atual->compatibilidade);

        atual = atual->prox;
        colocacao++;
    }

    printf("\n========================================\n");

    hashAreasParaApresentacao = NULL;
}

int main(void) {
    #ifdef _WIN32
        SetConsoleOutputCP(CP_UTF8);
        SetConsoleCP(CP_UTF8);
    #endif
    
    HashArea hashAreas;
    ListaInteresses interesses;
    HashProfessor hashProfessores;
    ListaVinculos vinculos;
    ListaRecomendacoes recomendacoes;

    int proximoIdProfessor = 1;
    int proximoId = 1;
    int idArea;
    char opcao;

    /* Inicializa todas as estruturas utilizadas no programa. */
    hash_area_inicializar(&hashAreas);
    lista_interesses_inicializar(&interesses);
    hash_professor_inicializar(&hashProfessores);
    lista_vinculos_inicializar(&vinculos);
    recomendacao_lista_inicializar(&recomendacoes);

    

    /* Carrega o catálogo de áreas. */
    int quantidade = areas_carregar_catalogo(
        "data/areas_catalogo.txt",
        &hashAreas,
        &proximoId
    );

    if (quantidade < 0) {
        printf("Erro ao carregar o catalogo de areas.\n");

        /* Libera as estruturas inicializadas antes de encerrar. */
        recomendacao_lista_liberar(&recomendacoes);
        lista_vinculos_liberar(&vinculos);
        hash_professor_liberar(&hashProfessores);
        lista_interesses_liberar(&interesses);
        hash_area_liberar(&hashAreas);

        return 1;
    }

    /* Carrega os professores do catálogo para a tabela hash. */
    int quantidadeProfessores = professores_carregar_catalogo(
        "data/professores_catalogo.txt",
        &hashProfessores,
        &proximoIdProfessor
    );

    if (quantidadeProfessores < 0) {
        printf("Erro ao carregar o catalogo de professores.\n");

        recomendacao_lista_liberar(&recomendacoes);
        lista_vinculos_liberar(&vinculos);
        hash_professor_liberar(&hashProfessores);
        lista_interesses_liberar(&interesses);
        hash_area_liberar(&hashAreas);

        return 1;
    }

    /*
     * Carrega os vínculos professor-área.
     * O carregamento associa os nomes aos IDs
     * existentes nas estruturas.
     */
    int quantidadeVinculos = vinculos_carregar_catalogo(
        "data/vinculos_catalogo.txt",
        &hashProfessores,
        &hashAreas,
        &vinculos
    );

    if (quantidadeVinculos < 0) {
        printf("Erro ao carregar os vinculos.\n");

        recomendacao_lista_liberar(&recomendacoes);
        lista_vinculos_liberar(&vinculos);
        hash_professor_liberar(&hashProfessores);
        lista_interesses_liberar(&interesses);
        hash_area_liberar(&hashAreas);

        return 1;
    }

    printf("\n====================================\n");
    printf("       CONECTATCC - AREAS\n");
    printf("====================================\n");

    printf("Areas carregadas: %d\n\n", quantidade);

    /* Exibe as áreas disponíveis para seleção. */
    hash_area_listar(&hashAreas);

    /*
     * O aluno seleciona áreas enquanto não atingir
     * o limite máximo de interesses.
     */
    while (interesses.quantidade < MAX_INTERESSES) {
        printf("\nDigite o ID da area que deseja selecionar: ");

        if (scanf("%d", &idArea) != 1) {
            printf("Entrada invalida. Digite um numero inteiro.\n");

            /* Descarta os caracteres da entrada inválida. */
            int caractere;
            while ((caractere = getchar()) != '\n' &&
                   caractere != EOF) {
            }

            continue;
        }

        /* Verifica se a área existe na tabela hash. */
        Area *areaSelecionada = hash_area_buscar(
            &hashAreas,
            idArea
        );

        if (areaSelecionada == NULL) {
            printf("Area nao encontrada.\n");
            continue;
        }

        /* Insere a área na lista de interesses do aluno. */
        int resultado = interesse_inserir(
            &interesses,
            areaSelecionada->id
        );

        if (resultado == 1) {
            printf("\nArea selecionada com sucesso!\n");
        } else if (resultado == 0) {
            if (interesse_buscar(&interesses, idArea) == 1) {
                printf("Essa area ja foi selecionada.\n");
            } else {
                printf("Nao foi possivel inserir a area.\n");
            }
        } else {
            printf("Erro ao inserir o interesse.\n");
        }

        /* Exibe os interesses selecionados até o momento. */
        listar_interesses(&interesses, &hashAreas);

        /* Pergunta se o aluno deseja remover algum interesse. */
        printf("\nDeseja remover algum interesse? (S/N): ");

        if (scanf(" %c", &opcao) != 1) {
            printf("Erro ao ler a opcao.\n");
            break;
        }

        if (opcao == 'S' || opcao == 's') {
            printf("Digite o ID da area que deseja remover: ");

            if (scanf("%d", &idArea) != 1) {
                printf("Entrada invalida.\n");
                break;
            }

            int resultadoRemocao = interesse_remover(
                &interesses,
                idArea
            );

            if (resultadoRemocao == 1) {
                printf("Interesse removido com sucesso!\n");
            } else if (resultadoRemocao == 0) {
                printf("Essa area nao esta na lista de interesses.\n");
            } else {
                printf("Erro ao remover o interesse.\n");
            }

            /* Exibe a lista atualizada após a remoção. */
            listar_interesses(&interesses, &hashAreas);
        }

        /* Encerra caso o limite máximo de interesses seja atingido. */
        if (interesses.quantidade >= MAX_INTERESSES) {
            printf("\nLimite de interesses atingido!\n");
            break;
        }

        /* Pergunta se o aluno deseja continuar selecionando áreas. */
        printf("\nDeseja selecionar outra area? (S/N): ");

        if (scanf(" %c", &opcao) != 1) {
            printf("Erro ao ler a opcao.\n");
            break;
        }

        if (opcao == 'N' || opcao == 'n') {
            break;
        }

        if (opcao != 'S' && opcao != 's') {
            printf("Opcao invalida. A selecao sera encerrada.\n");
            break;
        }
    }

    /* Exibe a seleção final do aluno. */
    printf("\n===== SELECAO FINALIZADA =====\n");
    listar_interesses(&interesses, &hashAreas);

    /*
     * ==============================
     * AÇÃO: GERAR RECOMENDAÇÕES
     * ==============================
     */

    /* Valida os interesses e obtém sua quantidade. */
    int totalInteresses = recomendacao_receber_interesses(
        &interesses
    );

    if (totalInteresses < 0) {
        printf("\nNao ha interesses validos para gerar recomendacoes.\n");
    } else {
        /* Prepara os dados que serão usados pelos callbacks. */
        ContextoRecomendacao contexto;

        contexto.interesses = &interesses;
        contexto.vinculos = &vinculos;
        contexto.resultados = &recomendacoes;
        contexto.totalInteresses = totalInteresses;
        contexto.erro = 0;

        /* Permite que o callback acesse o contexto atual. */
        contextoAtual = &contexto;

        /* Percorre todos os professores e calcula suas compatibilidades. */
        int quantidadeProcessada = recomendacao_percorrer_professores(
            &hashProfessores,
            processar_professor_recomendacao
        );

        /* O processamento terminou; remove o contexto global temporário. */
        contextoAtual = NULL;

        if (quantidadeProcessada < 0 || contexto.erro != 0) {
            printf("\nErro ao gerar as recomendacoes.\n");
        } else {
            /* Ordena os resultados da maior para a menor compatibilidade. */
            int resultadoOrdenacao =
                recomendacao_lista_ordenar(&recomendacoes);

            if (resultadoOrdenacao < 0) {
                printf("\nErro ao ordenar as recomendacoes.\n");
            } else if (recomendacoes.quantidade == 0) {
                /*
                 * Nenhum professor possui áreas em comum
                 * com os interesses escolhidos pelo aluno.
                 */
                printf("\nNenhum professor foi encontrado com areas compativeis com os interesses selecionados.\n");
            } else {
                /* Exibe somente professores compatíveis. */
                apresentar_recomendacoes_com_areas(
                    &recomendacoes,
                    &interesses,
                    &vinculos,
                    &hashAreas
                );
            }
        }
    }

    /* Libera toda a memória utilizada pelo programa. */
    recomendacao_lista_liberar(&recomendacoes);
    lista_vinculos_liberar(&vinculos);
    hash_professor_liberar(&hashProfessores);
    lista_interesses_liberar(&interesses);
    hash_area_liberar(&hashAreas);

    return 0;
}
