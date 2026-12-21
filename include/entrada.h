// include/entrada.h
#ifndef ENTRADA_H
#define ENTRADA_H

#include "matriz.h"

void limpar_buffer(void);
int ler_dimensao(const char *mensagem, int *destino);
double ler_double(void);

int ler_tamanho(Matriz *mat);
void ler_elementos(Matriz *mat);

#endif