#include <stdio.h>
#include <stdlib.h>
#include "matriz.h"
#include "entrada.h"

//ler um numero entre 1 e max_dim e o valida
    

int ler_tamanho(Matriz *mat) {
    return ler_dimensao("Linhas: ", &mat->qnt_linha) &&
           ler_dimensao("Colunas: ", &mat->qnt_coluna);
}


void liberar_matriz(Matriz *mat) {
    if (mat == NULL) return;

    if (mat->p_valores != NULL) {
        for (int i = 0; i < mat->qnt_linha; i++) {
            free(mat->p_valores[i]);
        }
        free(mat->p_valores);
    }
    free(mat);
}

Matriz *criar_matriz(void){
    
    Matriz *p_mat = malloc(sizeof(Matriz));
    //verifica se teve memoria para a alocacao
    if (p_mat == NULL){
        return NULL;   
    }
    
    //verifica se os tamanhos são validos
    if (ler_tamanho(p_mat) == 0){
        free(p_mat);
        return NULL ;
    }

    //alocao de memoria do vetor de ponteiros (linhas):
    p_mat -> p_valores = calloc(p_mat -> qnt_linha , sizeof(*p_mat->p_valores));
    if (p_mat -> p_valores == NULL){
        free(p_mat);
        return NULL;
    }
    //alocacao de memoria dos ponteiros/vetores  (colunas):
    for (int i=0 ; i < p_mat ->qnt_linha ; i++){
        p_mat->p_valores[i] = calloc(p_mat ->qnt_coluna , sizeof(*p_mat->p_valores[i]));
        if( p_mat->p_valores[i] == NULL){
            p_mat->qnt_linha = i; // Ajusta para liberar apenas as linhas ja alocadas
            liberar_matriz(p_mat);
            return NULL;
        }
    }
    
    return p_mat ;
}

int verificar_calculo(Matriz *mat_1 , Matriz *mat_2 ){
    int num_coluna = mat_1 ->qnt_coluna;
    int num_linha = mat_2 ->qnt_linha ;
    if (num_coluna != num_linha){
        return 0;
    }
    return 1;

}




void ler_elementos(Matriz *mat){
    for(int i=0 ; i < mat->qnt_linha ; i++){
        for(int j=0 ; j < mat ->qnt_coluna ; j++){
            //mat  -> p_valores eh o endereco que comeca o vetor dos ponteiros (as linhas)
            //mat  -> p_valores + i eh o endereco mais i pulos na memoria
            //*(mat  -> p_valores + i) eh o conteúdo dessa posição(ponteiro interno)
            //*(mat  -> p_valores + i) + j eh a memoria do ponteiro interno mais J pulos 
            //*(*(mat  -> p_valores + i) + j) eh o conteudo do ponteiro interno na posicao J

            printf("digite o conteudo da matriz na posicao [%d][%d]\n" , i+1 , j+1);
           *(*(mat ->p_valores + i) + j) = ler_double();
        }
    }
}

void imprimir_matriz(Matriz *mat) {
    printf("-------------------------------------------------\n");
    if (mat == NULL || mat->p_valores == NULL) {
        printf("Erro: matriz invalida ou nao alocada.\n");
        return;
    }

    for (int i = 0; i < mat->qnt_linha; i++) {
        for (int j = 0; j < mat->qnt_coluna; j++) {
            printf("%8.2f ", *(*(mat->p_valores + i) + j));
        }
        printf("\n"); // Quebra de linha ao final de cada linha da matriz
    }
}

