// include/matriz.h
#ifndef MATRIZ_H
#define MATRIZ_H

typedef struct {
    int qnt_linha;
    int qnt_coluna;
    double **p_valores;
} Matriz;

void liberar_matriz(Matriz *mat);
Matriz *criar_matriz(void);
int verificar_calculo(Matriz *mat_1, Matriz *mat_2);
void imprimir_matriz(Matriz *mat);

#endif