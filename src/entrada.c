#include <stdio.h>
#include <string.h>
#include "entrada.h"
#define MAX_DIM 10000

int ler_dimensao(const char *mensagem , int *destino){
    char linha[64] ;//um vetor de caracteres (string) com ate 63 possiveis char + \n
    int valor ;
    char extra ;

    while(1){
        printf(mensagem);

        if (fgets(linha , sizeof(linha) , stdin) == NULL){
            //faz a leitura da entrada de forma segura , retorna null em casa de Ctrl Z ou Ctrl D por exemplo
            //sua estrutura é fgets(ponteiro para string , numero maximo de caracteres que podem ser lidos , de onde ler)
            return 0;
        }
        if (strchr(linha, '\n') == NULL){ //encontra a primeira ocorrencia do caractere , nesse caso  o \n
            int c, sobrou = 0;
            while ((c = getchar()) != '\n' && c != EOF) //percorre a string char a char procurando o \n 
                sobrou = 1; //faz o tratamento caso não ache
            if (sobrou) {
                printf("Entrada longa demais!\n");
                continue;
            }
        }
        if (sscanf(linha, "%d %c", &valor, &extra) == 1 && //sscanf = string scanf -> serve para ler textos que já estao na memoria
            valor >= 1 && valor <= MAX_DIM) {
            *destino = valor;
            return 1;
        }
        printf("Valor invalido! Use de 1 a %d.\n", MAX_DIM);
    }
}   

double ler_double(){
    double valor ;
    char extra ;
    while(1){
        if (scanf("%lf%c" , &valor , &extra) == 2 && extra == '\n'){
            return valor;
        }
        else{
            printf("Entrada invalida! Digite apenas numeros inteiros ou double: ");
            limpar_buffer();
        }
    }
}

// Descarta caracteres residuais no stdin até '\n' ou EOF (evita loop infinito)
void limpar_buffer(void) {
    int c; // int (não char) para detectar EOF corretamente
    while ((c = getchar()) != '\n' && c != EOF); // Corpo vazio: apenas consome e descarta
}


int ler_tamanho(Matriz *mat) {
    return ler_dimensao("Linhas: ", &mat->qnt_linha) &&
           ler_dimensao("Colunas: ", &mat->qnt_coluna);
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