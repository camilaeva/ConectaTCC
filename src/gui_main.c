#define UNICODE
#define _UNICODE

#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <wchar.h>

#include "hash_area.h"
#include "cadastro_area.h"
#include "interesse.h"
#include "hash_professor.h"
#include "cadastro_professor.h"
#include "vinculo.h"
#include "cadastro_vinculo.h"
#include "recomendacao.h"

#define ID_COMBO_AREAS       101
#define ID_BTN_ADICIONAR     102
#define ID_LISTA_INTERESSES  103
#define ID_BTN_REMOVER       104
#define ID_BTN_ENCONTRAR     105
#define ID_LISTA_RESULTADOS  106

#define ALTURA_CARD 100

/* Estruturas de dados do projeto (as mesmas do main.c do terminal). */
static HashArea hashAreas;
static ListaInteresses interesses;
static HashProfessor hashProfessores;
static ListaVinculos vinculos;
static ListaRecomendacoes recomendacoes;

static int proximoIdArea = 1;
static int proximoIdProfessor = 1;
static int totalAreas = 0;
static int totalProfessores = 0;
static int totalVinculos = 0;

/* Controles e fontes da janela. */
static HWND hCombo = NULL;
static HWND hListaInteresses = NULL;
static HWND hListaResultados = NULL;
static HWND hRotuloInteresses = NULL;
static HWND hMensagem = NULL;
static HWND hTitulo = NULL;
static HFONT hFonteTexto = NULL;
static HFONT hFontePequena = NULL;
static HFONT hFonteNegrito = NULL;
static HFONT hFonteGrande = NULL;
static HFONT hFonteTitulo = NULL;

/* 1 = mensagem de aviso (vermelha), 0 = sucesso (verde). */
static int mensagemErro = 0;

/* Dados já prontos para desenhar cada cartão do ranking. */
typedef struct {
    int posicao;
    float compatibilidade;
    wchar_t nome[128];
    wchar_t percentual[16];
    wchar_t areas[900];
} ItemRanking;

static ItemRanking *itensRanking = NULL;

/*
 * Reúne os dados necessários para processar as recomendações.
 * Os callbacks do módulo de recomendação não recebem contexto,
 * por isso usamos um ponteiro global temporário (como no main.c).
 */
typedef struct {
    const ListaInteresses *interesses;
    const ListaVinculos *vinculos;
    ListaRecomendacoes *resultados;
    int totalInteresses;
    int erro;
} ContextoRecomendacao;

static ContextoRecomendacao *contextoAtual = NULL;

/* Texto com os nomes das áreas em comum de um professor. */
static wchar_t bufferAreas[800];
static int bufferAreasTemItem = 0;

/* Monta o caminho de um arquivo a partir da pasta do .exe. */
static int montar_caminho(const char *relativo, char *destino, size_t tamanho) {
    char base[MAX_PATH];
    DWORD n = GetModuleFileNameA(NULL, base, MAX_PATH);

    if (n == 0 || n >= MAX_PATH) {
        return 0;
    }

    char *barra = strrchr(base, '\\');
    if (barra == NULL) {
        return 0;
    }
    *(barra + 1) = '\0';

    if (strlen(base) + strlen(relativo) + 1 > tamanho) {
        return 0;
    }

    strcpy(destino, base);
    strcat(destino, relativo);
    return 1;
}

/* Carrega os três catálogos. Retorna 1 em sucesso e 0 em erro. */
static int carregar_dados(void) {
    char caminho[MAX_PATH + 64];

    if (!montar_caminho("data\\areas_catalogo.txt", caminho, sizeof(caminho))) {
        return 0;
    }
    totalAreas = areas_carregar_catalogo(caminho, &hashAreas, &proximoIdArea);
    if (totalAreas < 0) {
        return 0;
    }

    if (!montar_caminho("data\\professores_catalogo.txt", caminho, sizeof(caminho))) {
        return 0;
    }
    totalProfessores = professores_carregar_catalogo(
        caminho, &hashProfessores, &proximoIdProfessor);
    if (totalProfessores < 0) {
        return 0;
    }

    if (!montar_caminho("data\\vinculos_catalogo.txt", caminho, sizeof(caminho))) {
        return 0;
    }
    totalVinculos = vinculos_carregar_catalogo(
        caminho, &hashProfessores, &hashAreas, &vinculos);
    if (totalVinculos < 0) {
        return 0;
    }

    return 1;
}

static void liberar_dados(void) {
    free(itensRanking);
    itensRanking = NULL;
    recomendacao_lista_liberar(&recomendacoes);
    lista_vinculos_liberar(&vinculos);
    hash_professor_liberar(&hashProfessores);
    lista_interesses_liberar(&interesses);
    hash_area_liberar(&hashAreas);
}

/* Preenche o ComboBox com as áreas, na ordem do catálogo (IDs 1, 2, 3...). */
static void preencher_combo_areas(void) {
    for (int id = 1; id < proximoIdArea; id++) {
        Area *area = hash_area_buscar(&hashAreas, id);
        if (area == NULL) {
            continue;
        }

        wchar_t nomeWide[256];
        if (MultiByteToWideChar(CP_UTF8, 0, area->nome, -1, nomeWide, 256) == 0) {
            continue;
        }

        LRESULT indice = SendMessageW(hCombo, CB_ADDSTRING, 0, (LPARAM) nomeWide);
        if (indice != CB_ERR) {
            SendMessageW(hCombo, CB_SETITEMDATA, (WPARAM) indice, (LPARAM) area->id);
        }
    }
}

static void mostrar_mensagem(const wchar_t *texto, int erro) {
    mensagemErro = erro;
    SetWindowTextW(hMensagem, texto);
}

/* Esvazia o ranking exibido e libera a lista de recomendações. */
static void limpar_resultados(void) {
    if (hListaResultados != NULL) {
        SendMessageW(hListaResultados, LB_RESETCONTENT, 0, 0);
    }

    free(itensRanking);
    itensRanking = NULL;

    recomendacao_lista_liberar(&recomendacoes);
    recomendacao_lista_inicializar(&recomendacoes);
}

/*
 * Redesenha a lista de interesses a partir da lista encadeada
 * ListaInteresses e atualiza o contador.
 */
static void atualizar_lista_interesses(void) {
    SendMessageW(hListaInteresses, LB_RESETCONTENT, 0, 0);

    const Interesse *atual = interesses.inicio;

    while (atual != NULL) {
        Area *area = hash_area_buscar(&hashAreas, atual->idArea);

        if (area != NULL) {
            wchar_t nomeWide[256];

            if (MultiByteToWideChar(CP_UTF8, 0, area->nome, -1, nomeWide, 256) != 0) {
                LRESULT indice = SendMessageW(hListaInteresses, LB_ADDSTRING,
                                              0, (LPARAM) nomeWide);
                if (indice != LB_ERR) {
                    SendMessageW(hListaInteresses, LB_SETITEMDATA,
                                 (WPARAM) indice, (LPARAM) area->id);
                }
            }
        }

        atual = atual->prox;
    }

    wchar_t rotulo[80];
    wsprintfW(rotulo, L"Interesses selecionados: %d/%d",
              interesses.quantidade, MAX_INTERESSES);
    SetWindowTextW(hRotuloInteresses, rotulo);
}

static void acao_adicionar(void) {
    LRESULT indice = SendMessageW(hCombo, CB_GETCURSEL, 0, 0);

    if (indice == CB_ERR) {
        mostrar_mensagem(L"Selecione uma área na lista antes de adicionar.", 1);
        return;
    }

    int idArea = (int) SendMessageW(hCombo, CB_GETITEMDATA, (WPARAM) indice, 0);

    if (interesse_buscar(&interesses, idArea) == 1) {
        mostrar_mensagem(L"Essa área já foi selecionada.", 1);
        return;
    }

    if (interesses.quantidade >= MAX_INTERESSES) {
        mostrar_mensagem(L"Limite de 4 interesses atingido. Remova um para adicionar outro.", 1);
        return;
    }

    int resultado = interesse_inserir(&interesses, idArea);

    if (resultado == 1) {
        mostrar_mensagem(L"Área adicionada.", 0);
        atualizar_lista_interesses();
        limpar_resultados();
    } else {
        mostrar_mensagem(L"Não foi possível adicionar a área.", 1);
    }
}

static void acao_remover(void) {
    LRESULT indice = SendMessageW(hListaInteresses, LB_GETCURSEL, 0, 0);

    if (indice == LB_ERR) {
        mostrar_mensagem(L"Selecione um interesse na lista para removê-lo.", 1);
        return;
    }

    int idArea = (int) SendMessageW(hListaInteresses, LB_GETITEMDATA,
                                    (WPARAM) indice, 0);

    int resultado = interesse_remover(&interesses, idArea);

    if (resultado == 1) {
        mostrar_mensagem(L"Interesse removido.", 0);
        atualizar_lista_interesses();
        limpar_resultados();
    } else {
        mostrar_mensagem(L"Não foi possível remover o interesse.", 1);
    }
}

/* Callback: ignora o ID, só interessa a contagem de áreas em comum. */
static void ignorar_area_comum(int idArea) {
    (void) idArea;
}

/* Callback chamado para cada professor da hash (mesma lógica do main.c). */
static void processar_professor_recomendacao(const Professor *professor) {
    if (contextoAtual == NULL || professor == NULL) {
        return;
    }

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

    float compatibilidade = recomendacao_calcular_compatibilidade(
        areasComuns,
        contextoAtual->totalInteresses
    );

    if (compatibilidade < 0.0f) {
        contextoAtual->erro = 1;
        return;
    }

    /* Somente professores com pelo menos uma área em comum. */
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

/* Callback: acrescenta o nome de uma área em comum ao texto do cartão. */
static void anexar_nome_area_comum(int idArea) {
    Area *area = hash_area_buscar(&hashAreas, idArea);
    if (area == NULL) {
        return;
    }

    wchar_t nomeWide[256];
    if (MultiByteToWideChar(CP_UTF8, 0, area->nome, -1, nomeWide, 256) == 0) {
        return;
    }

    size_t capacidade = sizeof(bufferAreas) / sizeof(bufferAreas[0]);
    size_t usado = wcslen(bufferAreas);
    size_t extra = wcslen(nomeWide) + (bufferAreasTemItem ? 2 : 0);

    if (usado + extra + 1 > capacidade) {
        return;
    }

    if (bufferAreasTemItem) {
        wcscat(bufferAreas, L", ");
    }
    wcscat(bufferAreas, nomeWide);
    bufferAreasTemItem = 1;
}

/* Converte 75.0 em "75%" e 33.33 em "33,3%". */
static void formatar_percentual(float compatibilidade, wchar_t *destino) {
    char texto[32];

    if (((int) (compatibilidade * 100.0f + 0.5f)) % 100 == 0) {
        snprintf(texto, sizeof(texto), "%.0f%%", compatibilidade);
    } else {
        snprintf(texto, sizeof(texto), "%.1f%%", compatibilidade);
    }

    for (char *p = texto; *p != '\0'; p++) {
        if (*p == '.') {
            *p = ',';
        }
    }

    MultiByteToWideChar(CP_UTF8, 0, texto, -1, destino, 16);
}

static COLORREF cor_compatibilidade(float compatibilidade) {
    if (compatibilidade >= 75.0f) {
        return RGB(30, 130, 60);
    }
    if (compatibilidade >= 50.0f) {
        return RGB(25, 100, 180);
    }
    return RGB(210, 125, 10);
}

static void acao_encontrar(void) {
    limpar_resultados();

    int totalInteresses = recomendacao_receber_interesses(&interesses);

    if (totalInteresses < 0) {
        mostrar_mensagem(L"Selecione pelo menos uma área de interesse antes de buscar.", 1);
        return;
    }

    ContextoRecomendacao contexto;
    contexto.interesses = &interesses;
    contexto.vinculos = &vinculos;
    contexto.resultados = &recomendacoes;
    contexto.totalInteresses = totalInteresses;
    contexto.erro = 0;

    contextoAtual = &contexto;
    int processados = recomendacao_percorrer_professores(
        &hashProfessores, processar_professor_recomendacao);
    contextoAtual = NULL;

    if (processados < 0 || contexto.erro != 0) {
        limpar_resultados();
        mostrar_mensagem(L"Erro ao gerar as recomendações.", 1);
        return;
    }

    if (recomendacao_lista_ordenar(&recomendacoes) < 0) {
        limpar_resultados();
        mostrar_mensagem(L"Erro ao ordenar as recomendações.", 1);
        return;
    }

    if (recomendacoes.quantidade == 0) {
        mostrar_mensagem(
            L"Nenhum professor com áreas em comum foi encontrado para esses interesses.", 1);
        return;
    }

    itensRanking = (ItemRanking *) calloc((size_t) recomendacoes.quantidade,
                                          sizeof(ItemRanking));
    if (itensRanking == NULL) {
        limpar_resultados();
        mostrar_mensagem(L"Memória insuficiente para exibir o ranking.", 1);
        return;
    }

    const ResultadoRecomendacao *no = recomendacoes.inicio;
    int pos = 0;

    while (no != NULL && pos < recomendacoes.quantidade) {
        ItemRanking *item = &itensRanking[pos];

        item->posicao = pos + 1;
        item->compatibilidade = no->compatibilidade;

        MultiByteToWideChar(CP_UTF8, 0, no->professor.nome, -1, item->nome, 128);
        formatar_percentual(no->compatibilidade, item->percentual);

        bufferAreas[0] = L'\0';
        bufferAreasTemItem = 0;
        recomendacao_identificar_areas_comuns(
            &interesses, &vinculos, no->professor.id, anexar_nome_area_comum);

        lstrcpyW(item->areas, L"Áreas em comum: ");
        if (bufferAreasTemItem) {
            lstrcatW(item->areas, bufferAreas);
        } else {
            lstrcatW(item->areas, L"nenhuma");
        }

        LRESULT indice = SendMessageW(hListaResultados, LB_ADDSTRING, 0, (LPARAM) L"");
        if (indice != LB_ERR) {
            SendMessageW(hListaResultados, LB_SETITEMDATA,
                         (WPARAM) indice, (LPARAM) item);
        }

        no = no->prox;
        pos++;
    }

    if (pos == 1) {
        mostrar_mensagem(L"1 professor encontrado.", 0);
    } else {
        wchar_t texto[64];
        wsprintfW(texto, L"%d professores encontrados.", pos);
        mostrar_mensagem(texto, 0);
    }
}

/* Desenha um cartão do ranking na lista de resultados. */
static void desenhar_resultado(const DRAWITEMSTRUCT *dis) {
    const ItemRanking *item = (const ItemRanking *) dis->itemData;
    if (item == NULL) {
        return;
    }

    HDC hdc = dis->hDC;
    RECT r = dis->rcItem;
    COLORREF cor = cor_compatibilidade(item->compatibilidade);

    HBRUSH pincel = CreateSolidBrush(RGB(255, 255, 255));
    FillRect(hdc, &r, pincel);
    DeleteObject(pincel);

    RECT faixa = {r.left, r.top + 6, r.left + 6, r.bottom - 6};
    pincel = CreateSolidBrush(cor);
    FillRect(hdc, &faixa, pincel);
    DeleteObject(pincel);

    RECT separador = {r.left + 16, r.bottom - 1, r.right - 16, r.bottom};
    pincel = CreateSolidBrush(RGB(225, 228, 233));
    FillRect(hdc, &separador, pincel);
    DeleteObject(pincel);

    SetBkMode(hdc, TRANSPARENT);
    HFONT fonteAntiga = (HFONT) SelectObject(hdc, hFonteNegrito);

    wchar_t posicao[16];
    wsprintfW(posicao, L"%dº", item->posicao);
    RECT rPosicao = {r.left + 18, r.top + 8, r.left + 66, r.top + 34};
    SetTextColor(hdc, cor);
    DrawTextW(hdc, posicao, -1, &rPosicao, DT_LEFT | DT_SINGLELINE | DT_NOPREFIX);

    RECT rNome = {r.left + 68, r.top + 8, r.right - 130, r.top + 34};
    SetTextColor(hdc, RGB(30, 30, 30));
    DrawTextW(hdc, item->nome, -1, &rNome,
              DT_LEFT | DT_SINGLELINE | DT_END_ELLIPSIS | DT_NOPREFIX);

    SelectObject(hdc, hFonteGrande);
    RECT rPercentual = {r.right - 124, r.top + 6, r.right - 16, r.top + 38};
    SetTextColor(hdc, cor);
    DrawTextW(hdc, item->percentual, -1, &rPercentual,
              DT_RIGHT | DT_SINGLELINE | DT_NOPREFIX);

    SelectObject(hdc, hFontePequena);
    RECT rLegenda = {r.right - 124, r.top + 40, r.right - 16, r.top + 60};
    SetTextColor(hdc, RGB(120, 125, 135));
    DrawTextW(hdc, L"compatibilidade", -1, &rLegenda,
              DT_RIGHT | DT_SINGLELINE | DT_NOPREFIX);

    RECT rAreas = {r.left + 18, r.top + 36, r.right - 130, r.bottom - 4};
    SetTextColor(hdc, RGB(70, 75, 85));
    DrawTextW(hdc, item->areas, -1, &rAreas,
              DT_LEFT | DT_WORDBREAK | DT_END_ELLIPSIS | DT_NOPREFIX);

    SelectObject(hdc, fonteAntiga);
}

static HWND criar_texto(HWND pai, const wchar_t *texto,
                        int x, int y, int w, int h, HFONT fonte) {
    HWND controle = CreateWindowExW(0, L"STATIC", texto, WS_CHILD | WS_VISIBLE,
                                    x, y, w, h, pai, NULL,
                                    GetModuleHandleW(NULL), NULL);
    SendMessageW(controle, WM_SETFONT, (WPARAM) fonte, TRUE);
    return controle;
}

static HWND criar_botao(HWND pai, const wchar_t *texto, int id,
                        int x, int y, int w, int h, HFONT fonte) {
    HWND botao = CreateWindowExW(0, L"BUTTON", texto,
                                 WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_PUSHBUTTON,
                                 x, y, w, h, pai, (HMENU) (INT_PTR) id,
                                 GetModuleHandleW(NULL), NULL);
    SendMessageW(botao, WM_SETFONT, (WPARAM) fonte, TRUE);
    return botao;
}

static HFONT criar_fonte(int altura, int peso) {
    return CreateFontW(altura, 0, 0, 0, peso, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
                       CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                       DEFAULT_PITCH | FF_DONTCARE, L"Segoe UI");
}

static LRESULT CALLBACK ProcJanela(HWND janela, UINT msg,
                                   WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        hFonteTexto = criar_fonte(-17, FW_NORMAL);
        hFontePequena = criar_fonte(-15, FW_NORMAL);
        hFonteNegrito = criar_fonte(-19, FW_BOLD);
        hFonteGrande = criar_fonte(-26, FW_BOLD);
        hFonteTitulo = criar_fonte(-32, FW_BOLD);

        hTitulo = criar_texto(janela, L"ConectaTCC", 24, 12, 752, 40, hFonteTitulo);
        criar_texto(janela,
                    L"Encontre professores da FACOMP/UFPA para orientar o seu TCC.",
                    24, 54, 752, 24, hFonteTexto);
        criar_texto(janela, L"Selecione uma área de interesse:",
                    24, 90, 752, 24, hFonteTexto);

        hCombo = CreateWindowExW(0, L"COMBOBOX", L"",
                                 WS_CHILD | WS_VISIBLE | WS_VSCROLL |
                                 WS_TABSTOP | CBS_DROPDOWNLIST,
                                 24, 116, 520, 300, janela,
                                 (HMENU) (INT_PTR) ID_COMBO_AREAS,
                                 GetModuleHandleW(NULL), NULL);
        SendMessageW(hCombo, WM_SETFONT, (WPARAM) hFonteTexto, TRUE);
        preencher_combo_areas();

        criar_botao(janela, L"Adicionar", ID_BTN_ADICIONAR,
                    560, 114, 216, 30, hFonteTexto);

        hMensagem = criar_texto(janela, L"", 24, 150, 752, 22, hFonteTexto);

        hRotuloInteresses = criar_texto(janela, L"", 24, 176, 752, 22, hFonteTexto);

        hListaInteresses = CreateWindowExW(WS_EX_CLIENTEDGE, L"LISTBOX", L"",
                                           WS_CHILD | WS_VISIBLE | WS_TABSTOP |
                                           LBS_NOTIFY | LBS_NOINTEGRALHEIGHT,
                                           24, 200, 520, 98, janela,
                                           (HMENU) (INT_PTR) ID_LISTA_INTERESSES,
                                           GetModuleHandleW(NULL), NULL);
        SendMessageW(hListaInteresses, WM_SETFONT, (WPARAM) hFonteTexto, TRUE);

        criar_botao(janela, L"Remover selecionado", ID_BTN_REMOVER,
                    560, 200, 216, 30, hFonteTexto);

        criar_botao(janela, L"Encontrar professores", ID_BTN_ENCONTRAR,
                    560, 256, 216, 42, hFonteTexto);

        criar_texto(janela, L"Professores recomendados:",
                    24, 308, 752, 22, hFonteTexto);

        hListaResultados = CreateWindowExW(WS_EX_CLIENTEDGE, L"LISTBOX", L"",
                                           WS_CHILD | WS_VISIBLE | WS_VSCROLL |
                                           LBS_OWNERDRAWFIXED | LBS_HASSTRINGS |
                                           LBS_NOSEL | LBS_NOINTEGRALHEIGHT,
                                           24, 332, 752, 304, janela,
                                           (HMENU) (INT_PTR) ID_LISTA_RESULTADOS,
                                           GetModuleHandleW(NULL), NULL);
        SendMessageW(hListaResultados, LB_SETITEMHEIGHT, 0, ALTURA_CARD);

        atualizar_lista_interesses();

        wchar_t status[160];
        wsprintfW(status,
                  L"Dados carregados: %d áreas, %d professores, %d vínculos.",
                  totalAreas, totalProfessores, totalVinculos);
        criar_texto(janela, status, 24, 646, 752, 22, hFontePequena);
        return 0;
    }

    case WM_COMMAND:
        if (HIWORD(wParam) == BN_CLICKED) {
            switch (LOWORD(wParam)) {
            case ID_BTN_ADICIONAR:
                acao_adicionar();
                return 0;
            case ID_BTN_REMOVER:
                acao_remover();
                return 0;
            case ID_BTN_ENCONTRAR:
                acao_encontrar();
                return 0;
            }
        }
        break;

    case WM_MEASUREITEM: {
        MEASUREITEMSTRUCT *medida = (MEASUREITEMSTRUCT *) lParam;
        if (medida->CtlID == ID_LISTA_RESULTADOS) {
            medida->itemHeight = ALTURA_CARD;
            return TRUE;
        }
        break;
    }

    case WM_DRAWITEM: {
        const DRAWITEMSTRUCT *dis = (const DRAWITEMSTRUCT *) lParam;
        if (dis->CtlID == ID_LISTA_RESULTADOS) {
            if (dis->itemID != (UINT) -1) {
                desenhar_resultado(dis);
            }
            return TRUE;
        }
        break;
    }

    case WM_CTLCOLORSTATIC: {
        HDC hdc = (HDC) wParam;
        SetBkColor(hdc, RGB(255, 255, 255));

        if ((HWND) lParam == hMensagem) {
            if (mensagemErro) {
                SetTextColor(hdc, RGB(176, 32, 32));
            } else {
                SetTextColor(hdc, RGB(30, 110, 50));
            }
        } else if ((HWND) lParam == hTitulo) {
            SetTextColor(hdc, RGB(25, 90, 160));
        }

        return (LRESULT) GetStockObject(WHITE_BRUSH);
    }

    case WM_DESTROY:
        if (hFonteTexto != NULL) DeleteObject(hFonteTexto);
        if (hFontePequena != NULL) DeleteObject(hFontePequena);
        if (hFonteNegrito != NULL) DeleteObject(hFonteNegrito);
        if (hFonteGrande != NULL) DeleteObject(hFonteGrande);
        if (hFonteTitulo != NULL) DeleteObject(hFonteTitulo);
        PostQuitMessage(0);
        return 0;
    }

    return DefWindowProcW(janela, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE instancia, HINSTANCE anterior,
                   LPSTR linhaComando, int mostrar) {
    (void) anterior;
    (void) linhaComando;

    hash_area_inicializar(&hashAreas);
    lista_interesses_inicializar(&interesses);
    hash_professor_inicializar(&hashProfessores);
    lista_vinculos_inicializar(&vinculos);
    recomendacao_lista_inicializar(&recomendacoes);

    if (!carregar_dados()) {
        MessageBoxW(NULL,
                    L"Não foi possível carregar os catálogos.\n\n"
                    L"Verifique se a pasta \"data\" está ao lado do executável.",
                    L"ConectaTCC", MB_OK | MB_ICONERROR);
        liberar_dados();
        return 1;
    }

    WNDCLASSEXW classe;
    memset(&classe, 0, sizeof(classe));
    classe.cbSize = sizeof(classe);
    classe.lpfnWndProc = ProcJanela;
    classe.hInstance = instancia;
    classe.hCursor = LoadCursorW(NULL, IDC_ARROW);
    classe.hbrBackground = (HBRUSH) GetStockObject(WHITE_BRUSH);
    classe.lpszClassName = L"ConectaTCCJanela";

    if (!RegisterClassExW(&classe)) {
        liberar_dados();
        return 1;
    }

    DWORD estilo = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT area = {0, 0, 800, 676};
    AdjustWindowRect(&area, estilo, FALSE);
    int largura = area.right - area.left;
    int altura = area.bottom - area.top;
    int x = (GetSystemMetrics(SM_CXSCREEN) - largura) / 2;
    int y = (GetSystemMetrics(SM_CYSCREEN) - altura) / 2;
    if (x < 0) {
        x = 0;
    }
    if (y < 0) {
        y = 0;
    }

    HWND janela = CreateWindowExW(0, L"ConectaTCCJanela", L"ConectaTCC",
                                  estilo, x, y, largura, altura,
                                  NULL, NULL, instancia, NULL);
    if (janela == NULL) {
        liberar_dados();
        return 1;
    }

    ShowWindow(janela, mostrar);
    UpdateWindow(janela);

    MSG mensagem;
    while (GetMessageW(&mensagem, NULL, 0, 0) > 0) {
        TranslateMessage(&mensagem);
        DispatchMessageW(&mensagem);
    }

    liberar_dados();
    return (int) mensagem.wParam;
}