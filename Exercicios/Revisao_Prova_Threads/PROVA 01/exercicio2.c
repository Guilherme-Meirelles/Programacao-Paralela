#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define max_vet 1000
#define max_threads 20

int vetor[max_vet];
int subvetor[max_vet];
pthread_t vetor_threads[max_threads];


typedef struct{
    int inicio;
    int fim;
}indices;

int m;
int n;
int kThreads;

void preenche_vetor_e_mostra(int tamanho_vetor){

    for (int i = 0; i < tamanho_vetor; i++){

        vetor[i] = rand() % 10;
        printf("%d ", vetor[i]);
    }

}

int procurar_subvetor_em_vetor(int inicio, int fim){

    int i = inicio;
    int verificador = 1;
    while (verificador && (i < fim)){

        if (vetor[i] == subvetor[0]){
            int j = 1;
            while (j < n && vetor[i+j] == subvetor[j]){
                j++;

            }
            if (j == n){
                verificador = 0;
            }
            i = i + j;
        }
        i++;
    }
    if (verificador == 0){

        int posicao = i - n;
        //printf("\nSubvetor digitado encontrado, iniciando-se na posicao %d do vetor\n", posicao);
        return posicao;
    }
    else {
       
        return -1;
    }
}

void* procurar_subvetor_em_vetor_paralelo(void* ptr){

    indices *indice;
    indice = (indices *) ptr;

    int verificador = 1;
    int i = indice->inicio;
    
    while (verificador && (i < indice->fim)){

        if (vetor[i] == subvetor[0]){
            int j = 1;
            while (j < m && vetor[i+j] == subvetor[j]){
                j++;

            }
            if (j == n){
                verificador = 0;
            }
            
        }
        i++;
    }
    
    int* posicao_ponteiro = (int*) malloc(sizeof(int));
    
    if (verificador == 0){

        *posicao_ponteiro = i;
        
        
        //printf("\nSubvetor digitado encontrado, iniciando-se na posicao %d do vetor\n", posicao);
        return posicao_ponteiro;
    }
    else {
        
        *posicao_ponteiro = -1;
        return posicao_ponteiro;
    }

    
}

int main(){

    int kThreads;
    printf("\nDigite o tamanho do vetor desejado:" );
    scanf("%d", &m);
    
    srand(time(NULL));
    

    printf("\nVetor gerado:\n");
    preenche_vetor_e_mostra(m);

    printf("\nDigite o tamanho do subvetor de busca: ");
    scanf("%d", &n);

    

    printf("\nDigite cada um dos %d elementos do subvetor: \n", n);
    for (int i = 0; i < n; i++){
        int elemento;
        printf("%d. : ", (i+1));
        scanf("%d", &elemento);
        subvetor[i] = elemento;
        
    }

    printf("\nDigite o numero de threads: ");
    scanf("%d", &kThreads);

    int quantidade_processos = kThreads + 1;
    int divisao_por_thread = m / (quantidade_processos);
    int resto = m % (quantidade_processos);
    int inicio, fim;

    indices vetor_indice[kThreads];
    for (int i = 0; i < kThreads; i++){

        if (i < resto){
            inicio = i * divisao_por_thread + i;
            fim = (i + 1) * divisao_por_thread + i + 1;
        }
        else {
            inicio = i * divisao_por_thread + resto;
            fim = (i + 1) * divisao_por_thread + resto;
        }

        vetor_indice[i].inicio = inicio;
        vetor_indice[i].fim = fim;

        
        pthread_create(&vetor_threads[i], NULL, procurar_subvetor_em_vetor_paralelo, &vetor_indice[i]);


    }

    int resultados[quantidade_processos];

    resultados[kThreads] = procurar_subvetor_em_vetor(n-divisao_por_thread, n);
    
    void* resultado_individual;
    for (int i = 0; i < kThreads; i++){
        pthread_join(vetor_threads[i], &resultado_individual);
        resultados[i] = *((int*) resultado_individual);
    }

    int verificador = 1;
    int total_resultados = kThreads + 1;
    
    for (int i = 0; i < total_resultados; i++){

        if (resultados[i] != -1){
            printf("\nSubvetor encontrado na posicao %d do vetor\n", resultados[i]);
            verificador = 0;
        }
    }


    if (verificador == 1){
        printf("\nSubvetor nao foi encontrado no vetor\n");
    }
    


    

    //procurar_subvetor_em_vetor(m, n);




}


    
        
        
    

    



    
