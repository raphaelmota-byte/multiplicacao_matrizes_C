
#include <stdio.h>
#include <stdlib.h>
#define MAX_DIM 10000

typedef struct 
{
    int qnt_linha ;
    int qnt_coluna;
    int **p_valores ;
}Matriz;

int ler_tamanho(Matriz *mat){
    //limites de dimensoes aceitas: 0 <-> MAX_DIM
    //o scanf se não receber um inteiro retorna 0

    printf("digite a quantidade de linhas da matriz: ");
    if (scanf("%d" , &(mat -> qnt_linha)) != 1 || mat ->qnt_linha <= 0 || mat ->qnt_linha >= MAX_DIM){
        return 0 ;
    }

    printf("digite a quantidade de colunas: ");
    if (scanf("%d" , &(mat -> qnt_coluna)) != 1 || mat -> qnt_coluna <= 0 || mat ->qnt_coluna >= MAX_DIM){
        return 0;
    }

    return 1 ;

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
    p_mat -> p_valores = calloc(p_mat -> qnt_linha , sizeof(int *));
    if (p_mat -> p_valores == NULL){
        free(p_mat);
        return NULL;
    }
    //alocacao de memoria dos ponteiros/vetores  (colunas):
    for (int i=0 ; i < p_mat ->qnt_linha ; i++){
        p_mat->p_valores[i] = calloc(p_mat ->qnt_coluna , sizeof(int));
        if( p_mat->p_valores[i] == NULL){
            p_mat->qnt_linha = i; // Ajusta para liberar apenas as linhas ja alocadas
            liberar_matriz(p_mat);
            return NULL;
        }
    }

    return p_mat ;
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

int verificar_calculo(Matriz *mat_1 , Matriz *mat_2 ){
    int num_coluna = mat_1 ->qnt_coluna;
    int num_linha = mat_2 ->qnt_linha ;
    if (num_coluna != num_linha){
        return 0;
    }
    return 1;

}
int main(){

    Matriz *p_matriz = criar_matriz();
    Matriz *p_matriz_2 = criar_matriz() ;

    if (p_matriz == NULL || p_matriz_2 == NULL){
        printf("erro ao criar a matriz!\n");
        exit(1);
    }

    int resposta = verificar_calculo(p_matriz , p_matriz_2);
    if (resposta == 1){
        printf("operacao permitida\n");
    }
    else{
        printf("operacao negada\n");
    }


    printf("qnt de linhas: %d | qnt de colunas: %d\n" , p_matriz -> qnt_linha , p_matriz -> qnt_coluna);
    printf("qnt de linhas: %d | qnt de colunas: %d\n" , p_matriz_2 -> qnt_linha , p_matriz -> qnt_coluna);
    liberar_matriz(p_matriz);


}
