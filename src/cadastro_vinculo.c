#include <stdio.h>
#include <string.h>
#include "cadastro_vinculo.h"

// Retiro espaços e quebras de linha das extremidades do texto.
static void aparar_espacos(char *texto) {
    char *inicio = texto;

    // Avanço até o primeiro caractere que não seja espaço.
    while (*inicio != '\0' && *inicio <= ' ') {
        inicio++;
    }

    // Se não houver conteúdo, deixo o texto vazio.
    if (*inicio == '\0') {
        texto[0] = '\0';
        return;
    }

    // Encontro o último caractere que não seja espaço.
    char *fim = inicio + strlen(inicio) - 1;

    while (fim > inicio && *fim <= ' ') {
        fim--;
    }

    // Finalizo o texto após o último caractere válido.
    *(fim + 1) = '\0';

    // Retiro os espaços que estavam no início.
    memmove(texto, inicio, strlen(inicio) + 1);
}

// Carrego os vínculos entre professores e áreas do catálogo.
int vinculos_carregar_catalogo(
    const char *caminho,
    HashProfessor *hashProfessores,
    HashArea *hashAreas,
    ListaVinculos *lista
) {
    if (caminho == NULL ||
        hashProfessores == NULL ||
        hashAreas == NULL ||
        lista == NULL) {
        return -1;
    }

    // Abro o arquivo que contém os vínculos.
    FILE *arquivo = fopen(caminho, "r");

    if (arquivo == NULL) {
        return -1;
    }

    char linha[512];
    int quantidade = 0;

    // Leio o arquivo linha por linha.
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        // Verifico se a linha foi lida completamente.
        if (strchr(linha, '\n') == NULL && !feof(arquivo)) {
            fclose(arquivo);
            return -1;
        }

        // Retiro a quebra de linha, caso exista.
        linha[strcspn(linha, "\r\n")] = '\0';

        // Ignoro linhas vazias e comentários.
        aparar_espacos(linha);

        if (linha[0] == '\0' || linha[0] == '#') {
            continue;
        }

        // Separo o nome do professor do nome da área.
        char *separador = strchr(linha, '|');

        if (separador == NULL) {
            fclose(arquivo);
            return -1;
        }

        // Verifico se existe mais de um separador.
        if (strchr(separador + 1, '|') != NULL) {
            fclose(arquivo);
            return -1;
        }

        // Divido a linha em dois campos.
        *separador = '\0';

        char *nomeProfessor = linha;
        char *nomeArea = separador + 1;

        // Retiro espaços extras dos dois nomes.
        aparar_espacos(nomeProfessor);
        aparar_espacos(nomeArea);

        if (nomeProfessor[0] == '\0' || nomeArea[0] == '\0') {
            fclose(arquivo);
            return -1;
        }

        // Localizo o professor cadastrado pelo nome.
        Professor *professor = hash_professor_buscar_nome(
            hashProfessores,
            nomeProfessor
        );

        // Localizo a área cadastrada pelo nome.
        Area *area = hash_area_buscar_nome(
            hashAreas,
            nomeArea
        );

        // Interrompo o carregamento se algum registro não existir.
        if (professor == NULL || area == NULL) {
            fclose(arquivo);
            return -1;
        }

        // Armazeno o vínculo usando os IDs dos dois registros.
        int resultado = vinculo_inserir(
            lista,
            professor->id,
            area->id
        );

        if (resultado != 1) {
            fclose(arquivo);
            return -1;
        }

        quantidade++;
    }

        // Fecho o arquivo após terminar a leitura.
    fclose(arquivo);

    // Eu rejeito o catálogo se nenhum vínculo foi carregado.
    if (quantidade == 0) {
        return -1;
    }

    return quantidade;
}
