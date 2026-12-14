#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define max_vet 1000
#define max_threads 20

typedef struct
{
    int id;
    int inicio;
    int fim;
} indices;

int vetor[max_vet];
int subvetor[max_vet];
pthread_t vetor_threads[max_threads];
int resultados[max_threads + 1];
indices vetor_indice[max_threads];

int m;
int n;
int kThreads;
pthread_barrier_t barreira_inicio;
pthread_barrier_t barreira_fim;


int loop = 1;



void preenche_vetor_e_mostra(int tamanho_vetor)
{

    for (int i = 0; i < tamanho_vetor; i++)
    {

        vetor[i] = rand() % 10;
        printf("%d ", vetor[i]);
    }
}

int procurar_subvetor_em_vetor(int inicio, int fim)
{

    int i = inicio;
    int verificador = 1;
    while (verificador && (i < fim))
    {

        if (vetor[i] == subvetor[0])
        {
            int j = 1;
            while (j < n && vetor[i + j] == subvetor[j])
            {
                j++;
            }
            if (j == n)
            {
                verificador = 0;
            }
            i = i + j;
        }
        i++;
    }
    if (verificador == 0)
    {

        int posicao = i - n;
        // printf("\nSubvetor digitado encontrado, iniciando-se na posicao %d do vetor\n", posicao);
        return posicao;
    }
    else
    {

        return -1;
    }
}

void *procurar_subvetor_em_vetor_paralelo(void *ptr)
{
    indices *indice;
    indice = (indices *)ptr;
    while (loop == 1)
    {
        pthread_barrier_wait(&barreira_inicio);
        int verificador = 1;
        int i = indice->inicio;

        while (verificador && (i < indice->fim))
        {

            if (vetor[i] == subvetor[0])
            {
                int j = 1;
                while (((i + j) < m )&& j < n && vetor[i + j] == subvetor[j])
                {
                    j++;
                }
                if (j == n)
                {
                    verificador = 0;
                }
            }
            i++;
        }
        int a = indice->id;
        if (verificador == 0){
            resultados[a] = i;
        }
        else{
            resultados[a] = -1;
        }

    
        pthread_barrier_wait(&barreira_fim);
    }
    return NULL;
}

int main()
{
    int kThreads_antiga = 0;
    
    while (loop == 1)
    {

        int kThreads;
        printf("\nDigite o tamanho do vetor desejado:");
        scanf("%d", &m);

        srand(time(NULL));

        printf("\nVetor gerado:\n");
        preenche_vetor_e_mostra(m);

        printf("\nDigite o tamanho do subvetor de busca: ");
        scanf("%d", &n);

        printf("\nDigite cada um dos %d elementos do subvetor: \n", n);
        for (int i = 0; i < n; i++)
        {
            int elemento;
            printf("%d. : ", (i + 1));
            scanf("%d", &elemento);
            subvetor[i] = elemento;
        }

        printf("\nDigite o numero de threads: ");
        scanf("%d", &kThreads);

        int quantidade_processos = kThreads + 1;
        int divisao_por_thread = m / (quantidade_processos);
        int resto = m % (quantidade_processos);
        int inicio, fim;

        if (kThreads_antiga != 0 && kThreads_antiga < kThreads)
        {
            pthread_barrier_destroy(&barreira_inicio);
            

            pthread_barrier_init(&barreira_inicio, NULL, quantidade_processos);

            pthread_barrier_wait(&barreira_fim);
            pthread_barrier_destroy(&barreira_fim);

            pthread_barrier_init(&barreira_fim, NULL, quantidade_processos);

        }
        else if (kThreads_antiga == 0)
        {
            pthread_barrier_init(&barreira_inicio, NULL, quantidade_processos);
            pthread_barrier_init(&barreira_fim, NULL, quantidade_processos);
        }
        else{
            pthread_barrier_wait(&barreira_fim);
        }

        for (int i = 0; i < kThreads; i++)
        {

            if (i < resto)
            {
                inicio = i * divisao_por_thread + i;
                fim = (i + 1) * divisao_por_thread + i + 1;
            }
            else
            {
                inicio = i * divisao_por_thread + resto;
                fim = (i + 1) * divisao_por_thread + resto;
            }
            vetor_indice[i].id = i;
            vetor_indice[i].inicio = inicio;
            vetor_indice[i].fim = fim;

           
        }
        for (int i = kThreads_antiga; i < kThreads; i++){
            pthread_create(&vetor_threads[i], NULL, procurar_subvetor_em_vetor_paralelo, &vetor_indice[i]);
        }

        pthread_barrier_wait(&barreira_inicio);
         

        resultados[kThreads] = procurar_subvetor_em_vetor(m - divisao_por_thread, m);

        

        int verificador = 1;


        for (int i = 0; i < quantidade_processos; i++)
        {

            if (resultados[i] != -1)
            {
                printf("\nSubvetor encontrado na posicao %d do vetor\n", resultados[i]);
                verificador = 0;
            }
        }

        if (verificador == 1)
        {
            printf("\nSubvetor nao foi encontrado no vetor\n");
        }

        printf("\nDigite 1 para fazer a reexecucao: ");
        scanf("%d", &loop);
        kThreads_antiga = kThreads;
    }

    pthread_barrier_wait(&barreira_fim);
    
    for (int i = 0; i < kThreads_antiga; i++){
        pthread_join(vetor_threads[i], NULL);
    }

    pthread_barrier_destroy(&barreira_inicio);
    pthread_barrier_destroy(&barreira_fim);
    return 0;

    // procurar_subvetor_em_vetor(m, n);
}
