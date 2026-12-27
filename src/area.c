
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "cadastro_area.h"

// Retiro os espaços e as quebras de linha das extremidades do texto.
static void aparar_espacos(char *texto) {
    char *inicio = texto;

    // Avanço até o primeiro caractere que não seja espaço.
    while (isspace((unsigned char)*inicio)) {
        inicio++;
    }

    // Se o texto estiver vazio ou só tiver espaços, deixo-o vazio.
    if (*inicio == '\0') {
        texto[0] = '\0';
        return;
    }

    // Encontro o último caractere que não seja espaço.
    char *fim = inicio + strlen(inicio) - 1;

    while (fim > inicio && isspace((unsigned char)*fim)) {
        fim--;
    }

    // Finalizo o texto após o último caractere válido.
    *(fim + 1) = '\0';

    // Retiro os espaços iniciais, se existirem.
    memmove(texto, inicio, strlen(inicio) + 1);
}

// Cadastra uma área e atribui seu ID automaticamente.
int area_cadastrar(HashArea *hash, const char *nome, int *proximoId) {
    if (hash == NULL || nome == NULL || proximoId == NULL) {
        return 0;
    }

    if (nome[0] == '\0' || *proximoId < 1) {
        return 0;
    }

    // Verifico se o nome cabe no campo da estrutura Area.
    if (strlen(nome) >= sizeof(((Area *)0)->nome)) {
        return 0;
    }

    Area novaArea;

    // Atribuo o próximo ID disponível.
    novaArea.id = *proximoId;

    // Copio o nome para o registro da área.
    strcpy(novaArea.nome, nome);

    // Insiro a área na tabela hash.
    int resultado = hash_area_inserir(hash, novaArea);

    if (resultado == 1) {
        // Só avanço o ID quando a inserção dá certo.
        (*proximoId)++;
    }

    return resultado;
}

// Carrega as áreas cadastradas no arquivo de catálogo.
int areas_carregar_catalogo(
    const char *caminho,
    HashArea *hash,
    int *proximoId
) {
    if (caminho == NULL || hash == NULL || proximoId == NULL) {
        return -1;
    }

    // Abro o arquivo de áreas para leitura.
    FILE *arquivo = fopen(caminho, "r");

    if (arquivo == NULL) {
        return -1;
    }

    char linha[256];
    int quantidade = 0;

    // Leio o catálogo linha por linha.
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        // Verifico se a linha foi lida completamente.
        if (strchr(linha, '\n') == NULL && !feof(arquivo)) {
            fclose(arquivo);
            return -1;
        }

        // Retiro a quebra de linha, caso exista.
        linha[strcspn(linha, "\r\n")] = '\0';

        // Removo espaços desnecessários.
        aparar_espacos(linha);

        // Ignoro linhas vazias e comentários iniciados por #.
        if (linha[0] == '\0' || linha[0] == '#') {
            continue;
        }

        // Cadastro a área e gero seu ID automaticamente.
        int resultado = area_cadastrar(hash, linha, proximoId);

        if (resultado != 1) {
            fclose(arquivo);
            return -1;
        }

        quantidade++;
    }

        // Eu verifico se ocorreu algum erro durante a leitura.
    if (ferror(arquivo)) {
        fclose(arquivo);
        return -1;
    }

    // Eu fecho o arquivo após terminar a leitura.
    fclose(arquivo);

    // Eu rejeito o catálogo se nenhuma área foi carregada.
    if (quantidade == 0) {
        return -1;
    }

    // Eu retorno a quantidade de áreas carregadas.
    return quantidade;
}
