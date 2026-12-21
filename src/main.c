#include <stdio.h>
#include <stdlib.h>
#include "matriz.h"
#include "entrada.h"
int main(){

    Matriz *p_matriz = criar_matriz();
    // Matriz *p_matriz_2 = criar_matriz() ;

    if (p_matriz == NULL || p_matriz == NULL){
        printf("erro ao criar a matriz!\n");
        exit(1);
        liberar_matriz(p_matriz);
    }

    // int resposta = verificar_calculo(p_matriz , p_matriz_2);
    // if (resposta == 1){
    //     printf("operacao permitida\n");
    // }
    // else{ 
    //     printf("operacao negada\n");
    // }


    // printf("qnt de linhas: %d | qnt de colunas: %d\n" , p_matriz -> qnt_linha , p_matriz -> qnt_coluna);
    // printf("qnt de linhas: %d | qnt de colunas: %d\n" , p_matriz_2 -> qnt_linha , p_matriz -> qnt_coluna);
    ler_elementos(p_matriz);
    imprimir_matriz(p_matriz);


}