CC = gcc
CFLAGS = -Wall -Wextra -pedantic -Iinclude
SRC = src/main.c src/matriz.c src/entrada.c

ifeq ($(OS),Windows_NT)
    BIN = multiplicacao_matrizes.exe
else
    BIN = multiplicacao_matrizes
endif

$(BIN): $(SRC) include/matriz.h include/entrada.h
	$(CC) $(CFLAGS) $(SRC) -o $(BIN)