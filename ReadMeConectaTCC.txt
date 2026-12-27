# ConectaTCC

Sistema de recomendação de possíveis orientadores de TCC com base nos interesses acadêmicos dos alunos da FACOMP/UFPA.

Projeto desenvolvido em linguagem C para a disciplina **Estrutura de Dados II**.

## 1. Sobre o projeto

O ConectaTCC auxilia alunos a identificar professores cujas áreas de pesquisa estejam relacionadas aos seus interesses acadêmicos.

O aluno seleciona até quatro áreas de interesse. O sistema compara essas áreas com os vínculos de pesquisa dos professores e apresenta recomendações ordenadas por compatibilidade.

O sistema é uma ferramenta de apoio à busca por possíveis orientadores. Ele não realiza atribuição oficial de orientadores.

## 2. Requisitos para executar

Para compilar e executar o projeto, é necessário:

- Computador com Windows;
- Visual Studio Code ou outro editor de código (opcional para execução);
- GCC instalado e disponível no terminal;
- PowerShell;
- Pasta completa do projeto ConectaTCC.

O projeto utiliza o GCC para compilação e não necessita de banco de dados externo.

## 3. Organização das pastas

A estrutura do projeto deve ser mantida:

text
ConectaTCC/
│
├── include/
│   └── arquivos de cabeçalho (.h)
│
├── src/
│   └── arquivos de implementação (.c)
│
├── data/
│   ├── professores_catalogo.txt
│   ├── areas_catalogo.txt
│   └── vinculos_catalogo.txt
│
├── Makefile
└── README.md


Os arquivos de código e os catálogos são necessários para o funcionamento do sistema.

**Importante:** não mova nem renomeie a pasta `data` ou os arquivos de catálogo.

## 4. Instalação do projeto

1. Baixe ou copie a pasta completa do ConectaTCC para o computador.
2. Extraia os arquivos, caso estejam compactados.
3. Escolha uma pasta de destino.

Por exemplo:

text
C:\Projetos\ConectaTCC


ou:

text
C:\Users\Aluno\Documents\ConectaTCC


O projeto pode ser instalado em outro diretório. Não é necessário utilizar o mesmo caminho dos desenvolvedores.

O importante é manter as pastas `include`, `src` e `data` dentro da pasta principal do projeto.

## 5. Verificar se o GCC está instalado

Abra o PowerShell ou o terminal do VS Code.

Digite:

powershell
gcc --version


Se o GCC estiver instalado corretamente, será exibida sua versão.

Caso apareça uma mensagem informando que `gcc` não é reconhecido, será necessário instalar um compilador GCC e configurá-lo no PATH do Windows.

## 6. Abrir o projeto no terminal

Entre na pasta principal do projeto.

Exemplo:

powershell
cd "C:\Projetos\ConectaTCC"


Substitua o caminho pelo diretório em que você salvou o projeto.

Para conferir se está na pasta correta, execute:

powershell
Get-ChildItem


Você deverá visualizar as pastas `include`, `src` e `data`.

**A compilação e a execução devem ser feitas a partir da pasta principal do ConectaTCC**, pois o programa utiliza os arquivos de catálogo armazenados na pasta `data`.

7. Compilação

O projeto utiliza um Makefile para facilitar a compilação dos módulos.

Compilar utilizando o Makefile

Na pasta principal do projeto, abra o PowerShell e execute:

C:/msys64/usr/bin/make.exe

Esse comando utiliza o Makefile para compilar os arquivos-fonte necessários e gerar o executável ConectaTCC.exe.

Caso seja necessário remover o executável anterior antes de compilar novamente, execute:

C:/msys64/usr/bin/make.exe clean

Em seguida, compile o projeto:

C:/msys64/usr/bin/make.exe

Se a compilação terminar sem erros, o executável será criado na pasta principal do projeto.

Observação: o caminho acima considera uma instalação do MSYS2 em C:\msys64. Se o MSYS2 estiver instalado em outro diretório, ajuste o caminho do make.exe.


## 8. Execução

Depois de compilar, execute:

powershell
.\ConectaTCC.exe


O programa deverá iniciar no terminal e carregar os catálogos de professores, áreas e vínculos.

A partir daí, siga as instruções apresentadas na tela para selecionar seus interesses e visualizar as recomendações.

## 9. Como testar o sistema

Durante os testes, verifique os seguintes comportamentos:

### Carregamento dos dados

- O sistema carrega os professores cadastrados;
- O sistema carrega as áreas de pesquisa;
- O sistema carrega os vínculos entre professores e áreas.

### Seleção de interesses

- É possível selecionar uma área;
- É possível selecionar até quatro áreas;
- O sistema impede a seleção de uma área repetida;
- O sistema não permite ultrapassar o limite de interesses;
- A seleção é apresentada corretamente.

### Recomendações

- O sistema apresenta professores compatíveis com os interesses selecionados;
- A quantidade de áreas em comum é exibida;
- O percentual de compatibilidade é calculado corretamente;
- Os professores são apresentados em ordem de compatibilidade.

## 10. Problemas comuns

### O comando gcc não é reconhecido

O GCC não está instalado ou não está configurado no PATH do Windows.

Verifique a instalação do compilador.

### O programa não encontra os arquivos de catálogo

Verifique se:

- Você está na pasta principal do projeto;
- A pasta `data` está presente;
- Os arquivos de catálogo estão dentro de `data`;
- Os nomes dos arquivos não foram alterados.

Execute o programa a partir da raiz do projeto.

### O executável não existe

É necessário compilar o projeto antes de executá-lo.

Execute novamente o comando de compilação e verifique se não houve erros.

### Os caracteres acentuados aparecem incorretamente

A exibição de caracteres acentuados pode depender da codificação do terminal.

No PowerShell, antes de executar o programa, tente:

powershell
chcp 65001


Depois execute novamente:


.\ConectaTCC.exe


### O programa apresenta resultados diferentes

Confira se todos estão utilizando os mesmos arquivos de catálogo e a mesma versão do código.

Os resultados podem variar se os arquivos de dados forem modificados.

## 11. Observações

- O ConectaTCC é um projeto acadêmico da disciplina Estrutura de Dados II.
- O sistema utiliza estruturas de dados implementadas em C.
- Os catálogos são carregados de arquivos de texto.
- Não é necessário cadastrar professores ou alunos para utilizar o sistema.
- O sistema não realiza atribuição oficial de orientadores.
- O executável é gerado localmente durante a compilação.

## 12. Equipe

Projeto desenvolvido por Camila Evangelista, Erick Rodrigues e Vanessa dos Santos para a disciplina Estrutura de Dados II.

Orientação: Professor Lidio Campos

