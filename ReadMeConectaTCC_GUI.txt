# ConectaTCC - Versão gráfica (Windows)

Aplicação gráfica do ConectaTCC, sistema de recomendação de possíveis orientadores de TCC com base nos interesses acadêmicos dos alunos da FACOMP/UFPA.

Projeto acadêmico desenvolvido em linguagem C para a disciplina Estrutura de Dados II.

Esta versão usa a interface nativa do Windows (Win32 API) e reaproveita o mesmo motor de recomendação da versão de terminal. A versão de terminal continua disponível (veja ReadMeConectaTCC.txt).

## 1. Como usar

1. Dê dois cliques em ConectaTCC_GUI.exe.
2. Abra a lista "Selecione uma área de interesse" e escolha uma área.
3. Clique em "Adicionar". Repita para até 4 áreas.
4. Para retirar uma área, selecione-a na lista "Interesses selecionados" e clique em "Remover selecionado".
5. Clique em "Encontrar professores".
6. Os professores recomendados aparecem na parte de baixo, do mais compatível para o menos compatível.

Cada cartão do ranking mostra:

- a posição no ranking;
- o nome do professor;
- o percentual de compatibilidade;
- os nomes das áreas em comum com os interesses escolhidos.

A cor do percentual indica a faixa de compatibilidade: verde (75% ou mais), azul (de 50% a menos de 75%) e laranja (abaixo de 50%).

Ao adicionar ou remover um interesse, o ranking anterior é apagado e a busca deve ser feita novamente.

## 2. Regras do sistema

- O aluno pode selecionar no máximo 4 áreas.
- A mesma área não pode ser selecionada duas vezes.
- Compatibilidade = (áreas em comum / interesses selecionados) x 100.
- Somente professores com compatibilidade maior que 0% aparecem no ranking.
- Professores com a mesma compatibilidade permanecem no ranking.
- Se nenhuma área for selecionada, o programa orienta o aluno a escolher pelo menos uma.
- Se nenhum professor tiver áreas em comum, o programa informa isso.

## 3. Organização dos arquivos

O executável procura os catálogos na pasta "data", que deve estar ao lado dele:

ConectaTCC/
├── ConectaTCC_GUI.exe
├── data/
│   ├── areas_catalogo.txt
│   ├── professores_catalogo.txt
│   └── vinculos_catalogo.txt
├── include/
├── src/
├── Makefile
└── (arquivos README)

Para entregar apenas o programa a outra pessoa, copie o ConectaTCC_GUI.exe junto com a pasta "data" completa. Não é necessário abrir o programa a partir do terminal nem do VS Code, e a pasta de origem pode ter qualquer nome ou local.

Importante: não renomeie os catálogos e mantenha os arquivos em UTF-8, para que os acentos apareçam corretamente.

## 4. Compilação

Requisitos: Windows, GCC (MSYS2 UCRT64) e a pasta completa do projeto.

Na pasta principal do projeto, no PowerShell, execute:

gcc -Wall -Wextra -std=c11 -mwindows -Iinclude src/gui_main.c src/area.c src/hash_area.c src/professor.c src/hash_professor.c src/interesse.c src/vinculo.c src/cadastro_vinculo.c src/recomendacao.c -o ConectaTCC_GUI.exe -lgdi32

Se o Makefile tiver o alvo "gui", também é possível usar:

C:/msys64/usr/bin/make.exe gui

O executável ConectaTCC_GUI.exe é criado na pasta principal.

## 5. Problemas comuns

### Aparece "Não foi possível carregar os catálogos"
A pasta "data" não está ao lado do executável, ou algum catálogo foi renomeado ou alterado. Confira a pasta e os nomes dos arquivos.

### A compilação falha com "Permission denied" ao gravar o .exe
O programa ainda está aberto (a janela pode estar escondida). Feche-o e compile de novo.

### Os acentos aparecem incorretos
Confirme que os catálogos estão salvos em UTF-8.

### O Windows exibe um aviso ao abrir o programa em outro computador
O executável não possui assinatura digital. Use "Mais informações" e "Executar assim mesmo", se a origem do arquivo for confiável.

### O programa não abre em outro computador
Em geral não são necessárias bibliotecas adicionais. Se faltar alguma DLL, recompile acrescentando -static ao comando de compilação.

## 6. Observações

- O ConectaTCC é um projeto acadêmico da disciplina Estrutura de Dados II.
- O sistema utiliza estruturas de dados implementadas em C: listas simplesmente encadeadas, tabelas hash e lista encadeada de recomendações.
- A interface gráfica apenas apresenta os dados; a lógica de recomendação continua nos módulos originais.
- Não há login, cadastro de usuários ou banco de dados.
- O sistema é uma ferramenta de apoio e não realiza atribuição oficial de orientadores.
- Os números de áreas, professores e vínculos dependem dos catálogos (atualmente 86 áreas, 34 professores e 172 vínculos).

## 7. Equipe

Projeto desenvolvido por Camila Evangelista, Erick Rodrigues e Vanessa dos Santos para a disciplina Estrutura de Dados II.

Orientação: Professor Lidio Campos