
#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#define MAX_DIM 10000

typedef struct 
{
    int qnt_linha ;
    int qnt_coluna;
    double **p_valores ;
}Matriz;


//ler um numero entre 1 e max_dim e o valida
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
// Descarta caracteres residuais no stdin até '\n' ou EOF (evita loop infinito)
void limpar_buffer(void) {
    int c; // int (não char) para detectar EOF corretamente
    while ((c = getchar()) != '\n' && c != EOF); // Corpo vazio: apenas consome e descarta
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