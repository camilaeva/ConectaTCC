# ConectaTCC

**Sistema de recomendação de possíveis orientadores de Trabalho de Conclusão de Curso (TCC) da FACOMP/UFPA.**

O ConectaTCC é uma aplicação desenvolvida em linguagem C que auxilia estudantes na identificação de possíveis orientadores, considerando a compatibilidade entre seus interesses acadêmicos e as áreas de pesquisa dos professores.

Desenvolvido para a disciplina **Estrutura de Dados II**, o projeto aplica estruturas de dados e algoritmos de busca e recomendação em um problema do contexto acadêmico.

O sistema possui duas versões: uma aplicação de terminal e uma interface gráfica nativa para Windows. Ambas utilizam o mesmo motor de recomendação.

---

## Demonstração

### Interface gráfica

A versão gráfica permite selecionar áreas de interesse, consultar professores recomendados e visualizar o percentual de compatibilidade de cada resultado.

![Interface gráfica do ConectaTCC](docs/conectatcc-interface.png)

---

## Funcionalidades

- Consulta ao catálogo de áreas de pesquisa.
- Seleção de até quatro interesses acadêmicos.
- Impedimento de seleção duplicada de áreas.
- Identificação de professores com áreas de pesquisa em comum.
- Cálculo do percentual de compatibilidade.
- Classificação dos professores por compatibilidade.
- Exibição das áreas compartilhadas entre aluno e professor.

O sistema apresenta recomendações como apoio à escolha de possíveis orientadores. **Não realiza atribuição oficial de orientação de TCC.**

## Versões disponíveis

### 1. Versão de terminal

Aplicação executada pelo terminal, com interação textual.

Documentação: [ReadMeConectaTCC.txt](ReadMeConectaTCC.txt)

### 2. Versão gráfica

Aplicação com interface nativa do Windows, desenvolvida utilizando a Win32 API.

Documentação: [ReadMeConectaTCC_GUI.txt](ReadMeConectaTCC_GUI.txt)

As duas versões compartilham os módulos responsáveis pelo processamento dos dados e pela lógica de recomendação.

---

## Estruturas de dados e conceitos aplicados

O projeto utiliza estruturas de dados implementadas em C:

- **Tabelas hash:** organização e busca de professores e áreas.
- **Listas simplesmente encadeadas:** armazenamento e gerenciamento de interesses e vínculos entre professores e áreas.
- **Lista de recomendações:** organização dos resultados apresentados ao estudante.
- **Algoritmos de busca e ordenação:** identificação e classificação de professores compatíveis.

### Cálculo de compatibilidade

O percentual de compatibilidade é calculado pela seguinte fórmula:

\[
\text{Compatibilidade} =
\frac{\text{Áreas em comum}}{\text{Interesses selecionados}}
\times 100
\]

Somente professores com compatibilidade superior a zero são apresentados nas recomendações.

---

## Dados utilizados

Os catálogos são armazenados em arquivos de texto na pasta `data`.

Atualmente, o projeto utiliza:

| Informação | Quantidade |
|---|---:|
| Áreas de pesquisa | 86 |
| Professores | 34 |
| Vínculos entre professores e áreas | 172 |

Os dados são carregados localmente durante a execução. O sistema não utiliza banco de dados externo, autenticação ou cadastro de usuários.

---

## Tecnologias e ferramentas

- Linguagem C
- GCC
- Win32 API (interface gráfica)
- Makefile
- Git e GitHub

---

## Organização do projeto

```text
ConectaTCC/
├── .vscode/
├── data/
│   ├── areas_catalogo.txt
│   ├── professores_catalogo.txt
│   └── vinculos_catalogo.txt
├── docs/
│   └── conectatcc-interface.png
├── include/
├── src/
├── .gitignore
├── Makefile
├── README.md
├── ReadMeConectaTCC.txt
└── ReadMeConectaTCC_GUI.txt
```

---

## Requisitos

- Windows
- GCC (MSYS2 UCRT64)
- Make
- Pasta completa do projeto, incluindo os catálogos de dados.

## Compilação e execução

O projeto disponibiliza um `Makefile` para facilitar a compilação.

Na pasta principal do projeto, utilize:

```powershell
C:/msys64/usr/bin/make.exe
```

Para remover os executáveis gerados:

```powershell
C:/msys64/usr/bin/make.exe clean
```

Para obter instruções específicas de compilação e execução de cada versão, consulte os respectivos manuais:

- [Manual da versão de terminal](ReadMeConectaTCC.txt)
- [Manual da versão gráfica](ReadMeConectaTCC_GUI.txt)

---

## Dados Acadêmicos

Projeto desenvolvido por:

- Camila Evangelista

**Disciplina:** Estrutura de Dados II  
**Instituição:** Faculdade de Computação — Universidade Federal do Pará (FACOMP/UFPA)  
**Professor orientador:** Lidio Campos

---

*Projeto acadêmico desenvolvido com o objetivo de aplicar conceitos de estruturas de dados na construção de uma solução computacional para o contexto universitário.*



## Interface do sistema

A interface gráfica permite selecionar áreas de interesse acadêmico,
visualizar os professores recomendados e consultar o percentual
de compatibilidade entre os interesses selecionados e as áreas
de atuação dos docentes.

![Interface gráfica do ConectaTCC](docs/conectatcc-interface.png)
