
#include <stdio.h>
#include <string.h>
#include <limits.h>
#include <ctype.h>

#include "cadastro_professor.h"

// Retiro os espaços e tabulações do início e do final do texto.
static void aparar_espacos(char *texto) {
    // Encontro o primeiro caractere que não é espaço.
    char *inicio = texto;

    while (isspace((unsigned char)*inicio)) {
        inicio++;
    }

    // Retiro os espaços que ficaram no final do texto.
    char *fim = inicio + strlen(inicio);

    while (fim > inicio && isspace((unsigned char)*(fim - 1))) {
        fim--;
    }

    // Desloco o texto para o início do vetor e finalizo com '\0'.
    size_t tamanho = (size_t)(fim - inicio);
    memmove(texto, inicio, tamanho);
    texto[tamanho] = '\0';
}

// Cadastra um professor e atribui um ID automaticamente.
int professor_cadastrar(
    HashProfessor *hash,
    const char *nome,
    int *proximoId
) {
    // Verifico se os parâmetros necessários foram informados.
    if (hash == NULL || nome == NULL || proximoId == NULL) {
        return -1;
    }

    // Não cadastro nomes vazios.
    if (nome[0] == '\0') {
        return 0;
    }

    // Verifico se posso atribuir um novo ID sem causar overflow.
    if (*proximoId < 1 || *proximoId == INT_MAX) {
        return -1;
    }

    // Crio uma estrutura para armazenar os dados do professor.
    Professor professor;
    professor.id = *proximoId;

    // Copio o nome para a estrutura, respeitando o tamanho do vetor.
    strncpy(professor.nome, nome, sizeof(professor.nome) - 1);
    professor.nome[sizeof(professor.nome) - 1] = '\0';

    // Insiro o professor na tabela hash.
    int resultado = hash_professor_inserir(hash, professor);

    // Só avanço o ID se a inserção for concluída com sucesso.
    if (resultado == 1) {
        (*proximoId)++;
    }

    return resultado;
}

// Carrego os professores a partir de um arquivo de catálogo.
int professores_carregar_catalogo(
    const char *caminho,
    HashProfessor *hash,
    int *proximoId
) {
    // Verifico se os parâmetros necessários foram informados.
    if (caminho == NULL || hash == NULL || proximoId == NULL) {
        return -1;
    }

    // Abro o arquivo no modo de leitura.
    FILE *arquivo = fopen(caminho, "r");

    // Se não conseguir abrir o arquivo, informo o erro.
    if (arquivo == NULL) {
        return -1;
    }

    char linha[256];
    int quantidade = 0;

    // Leio o arquivo linha por linha.
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {

        // Verifico se a linha ultrapassou o tamanho do vetor.
        if (strchr(linha, '\n') == NULL && !feof(arquivo)) {
            fclose(arquivo);
            return -1;
        }

        // Retiro a quebra de linha do final do texto.
        linha[strcspn(linha, "\r\n")] = '\0';

        // Retiro espaços desnecessários do início e do final.
        aparar_espacos(linha);

        // Ignoro linhas vazias.
        if (linha[0] == '\0') {
            continue;
        }

        // Ignoro linhas de comentário iniciadas por '#'.
        if (linha[0] == '#') {
            continue;
        }

        // Verifico se o nome cabe no vetor da estrutura Professor.
        if (strlen(linha) >= sizeof(((Professor *)0)->nome)) {
            fclose(arquivo);
            return -1;
        }

        // Cadastro o professor e atribuo seu ID automaticamente.
        int resultado = professor_cadastrar(hash, linha, proximoId);

        // Se ocorrer algum erro, interrompo o carregamento.
        if (resultado != 1) {
            fclose(arquivo);
            return -1;
        }

        // Contabilizo o professor que foi carregado.
        quantidade++;
    }

    // Verifico se ocorreu algum erro durante a leitura.
    if (ferror(arquivo)) {
        fclose(arquivo);
        return -1;
    }

    // Fecho o arquivo após terminar a leitura.
    fclose(arquivo);

        // Eu rejeito o catálogo se nenhum professor foi carregado.
    if (quantidade == 0) {
        return -1;
    }

    // Eu retorno a quantidade de professores carregados.
    return quantidade;
}
