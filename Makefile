
CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -Iinclude

TARGET = ConectaTCC.exe
GUI_TARGET = ConectaTCC_GUI.exe

CORE_SOURCES = \
	src/area.c \
	src/hash_area.c \
	src/professor.c \
	src/hash_professor.c \
	src/interesse.c \
	src/vinculo.c \
	src/cadastro_vinculo.c \
	src/recomendacao.c

HEADERS = $(wildcard include/*.h)

SOURCES = src/main.c $(CORE_SOURCES)
GUI_SOURCES = src/gui_main.c $(CORE_SOURCES)

# Compila a versão de terminal.
$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET)

# Compila a versão gráfica para Windows.
.PHONY: gui
gui: $(GUI_TARGET)

$(GUI_TARGET): $(GUI_SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -mwindows $(GUI_SOURCES) -o $(GUI_TARGET) -lgdi32

# Compila e executa todos os testes.
.PHONY: test
test: teste_vinculo.exe teste_interesse.exe teste_hash.exe teste_area.exe teste_catalogo.exe teste_vinculo_catalogo.exe teste_recomendacao.exe
	./teste_vinculo.exe
	./teste_interesse.exe
	./teste_hash.exe
	./teste_area.exe
	./teste_catalogo.exe
	./teste_vinculo_catalogo.exe
	./teste_recomendacao.exe

teste_vinculo.exe: src/teste_vinculo.c src/vinculo.c $(HEADERS)
	$(CC) $(CFLAGS) src/teste_vinculo.c src/vinculo.c -o teste_vinculo.exe

teste_interesse.exe: src/teste_interesse.c src/interesse.c $(HEADERS)
	$(CC) $(CFLAGS) src/teste_interesse.c src/interesse.c -o teste_interesse.exe

teste_hash.exe: src/teste_hash.c src/hash_professor.c $(HEADERS)
	$(CC) $(CFLAGS) src/teste_hash.c src/hash_professor.c -o teste_hash.exe

teste_area.exe: src/teste_area.c src/area.c src/hash_area.c $(HEADERS)
	$(CC) $(CFLAGS) src/teste_area.c src/area.c src/hash_area.c -o teste_area.exe

teste_catalogo.exe: src/teste_catalogo.c src/professor.c src/hash_professor.c $(HEADERS)
	$(CC) $(CFLAGS) src/teste_catalogo.c src/professor.c src/hash_professor.c -o teste_catalogo.exe

teste_vinculo_catalogo.exe: src/teste_vinculo_catalogo.c src/vinculo.c src/cadastro_vinculo.c src/professor.c src/hash_professor.c src/area.c src/hash_area.c $(HEADERS)
	$(CC) $(CFLAGS) src/teste_vinculo_catalogo.c src/vinculo.c src/cadastro_vinculo.c src/professor.c src/hash_professor.c src/area.c src/hash_area.c -o teste_vinculo_catalogo.exe

teste_recomendacao.exe: src/teste_recomendacao.c src/recomendacao.c src/interesse.c src/vinculo.c src/hash_professor.c $(HEADERS)
	$(CC) $(CFLAGS) src/teste_recomendacao.c src/recomendacao.c src/interesse.c src/vinculo.c src/hash_professor.c -o teste_recomendacao.exe

# Remove os executáveis gerados pela compilação.
.PHONY: clean
clean:
	powershell.exe -NoProfile -Command "Remove-Item -Force -ErrorAction SilentlyContinue '$(TARGET)','$(GUI_TARGET)','teste_vinculo.exe','teste_interesse.exe','teste_hash.exe','teste_area.exe','teste_catalogo.exe','teste_vinculo_catalogo.exe','teste_recomendacao.exe'"