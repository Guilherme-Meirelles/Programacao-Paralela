/*

Aplicacao de Base: Implementa o metodo de ordenacao Quick Sort recursivo
na modalidade sequencial. Nesse metodo, o vetor a ser ordenado eh
dividido em duas partes, a parte da esquerda e a parte da direita,
ambas separadas por um valor divisor. A parte da esquerda contem
elementos menores que o divisor, e a parte da direita contem
elementos maiores que o divisor.

Digite o codigo em C a seguir em um editor de texto e salve o arquivo com o
seguinte nome:

quickSortSeq.c

Depois, compile o programa em linha de comando da seguinte forma:

cc quickSortSeq.c -o quickSortSeq

E por fim execute da seguinte forma:

./quickSortSeq

*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define maxVet 10000
#define maxNumero 10000

typedef int tipoVetor[maxVet];

tipoVetor A;

typedef struct
{
    int inicio;
    int final;
} Estrutura_thread;

int tamA;

/* efetua a leitura do tamanho, considerando as restricoes
para valores negativos ou acima do limite maximo, e retorna
no nome da funcao */

int leTam(void)
{
    int tam;

    do
    {
        printf("\nDigite o tamanho do Vetor = ");
        scanf("%d", &tam);
    } while ((tam < 1) || (tam > maxVet));

    return tam;
}

/* gera o vetor aleatoriamente, de acordo com o tamanho passado
   como parametro. O valores gerados podem ser positivos ou negativos
   e estao limitados a maxNumero. */

void geraVetor(tipoVetor V, int tam)
{
    int i, sinal;

    srand(time(NULL));

    printf("\nGeracao Aleatoria do Vetor\n");

    for (i = 0; i < tam; i++)
    {
        V[i] = rand() % maxNumero;
        sinal = (rand() % 2) * 2 - 1; /* se rand%2==0, sinal=-1;
                                         se rand%2==1, sinal=+1 */

        V[i] = sinal * V[i]; /* impoe o sinal no numero */
    }
}

/* mostra o vetor no video como uma sequencia de elementos
   separados por virgula */

void mostraVetor(char *id, tipoVetor V, int tam)
{
    int i;

    printf("\nElementos do Vetor %s:\n", id);
    printf("%d", V[0]);
    for (i = 1; i < tam; i++)
    {
        printf(", %d", V[i]);
    }
    printf("\n");
}

int particiona(tipoVetor V, int ini, int fim)
{
    int posDivisor, divisor, aux, i, meio;

    meio = (ini + fim) / 2;

    aux = V[fim];
    V[fim] = V[meio];
    V[meio] = aux;

    divisor = V[fim];

    posDivisor = ini;
    for (i = ini; i < fim; i++)
    {
        if (V[i] < divisor)
        {
            aux = V[i];
            V[i] = V[posDivisor];
            V[posDivisor] = aux;

            posDivisor++;
        }
    }

    aux = V[posDivisor];
    V[posDivisor] = V[fim];
    V[fim] = aux;

    return (posDivisor);
}



void quickSort(tipoVetor V, int ini, int fim)
{
    int posDivisor;

    if (fim > ini)
    {
        posDivisor = particiona(V, ini, fim);
        quickSort(V, ini, posDivisor - 1);
        quickSort(V, posDivisor + 1, fim);
    }
}

void quickSort_paralelo(int ini, int fim);


int particiona_paralelo(int ini, int fim)
{
    int posDivisor, divisor, aux, i, meio;

    meio = (ini + fim) / 2;

    aux = A[fim];
    A[fim] = A[meio];
    A[meio] = aux;

    divisor = A[fim];

    posDivisor = ini;
    for (i = ini; i < fim; i++)
    {
        if (A[i] < divisor)
        {
            aux = A[i];
            A[i] = A[posDivisor];
            A[posDivisor] = aux;

            posDivisor++;
        }
    }

    aux = A[posDivisor];
    A[posDivisor] = A[fim];
    A[fim] = aux;

    return (posDivisor);
}

void *quickSort_thread(void *ptr)
{

    Estrutura_thread *ini_fim;
    ini_fim = (Estrutura_thread *)ptr;

    int ini = ini_fim->inicio;
    int fim = ini_fim->final;
    int posDivisor;

    pthread_t thread;

    if (fim > ini)
    {
        posDivisor = particiona_paralelo(ini, fim);
        Estrutura_thread estrutura = {posDivisor+1, fim};
        pthread_create(&thread, NULL, quickSort_thread, &estrutura);
        quickSort_paralelo(ini, posDivisor - 1);
        pthread_join(thread, NULL);
    }
    return NULL;
}

void quickSort_paralelo(int ini, int fim)
{

    pthread_t thread;
    int posDivisor;

    if (fim > ini)
    {
        
        posDivisor = particiona_paralelo(ini, fim);
        Estrutura_thread estrutura = {posDivisor+1, fim};
        pthread_create(&thread, NULL, quickSort_thread, &estrutura);
        quickSort_paralelo(ini, posDivisor - 1);
        pthread_join(thread, NULL);
        

    }
}



void main(void)
{
    int resp;

    do
    {

        tamA = leTam();

        geraVetor(A, tamA);

        mostraVetor("A Original", A, tamA);

        printf("\nOrdenando A por Quick Sort ...\n");

        quickSort_paralelo(0, tamA - 1);

        mostraVetor("A Ordenado", A, tamA);

        printf("\nDeseja Nova Execucao, <1>Sim <2>Nao? => ");
        scanf("%d", &resp);

    } while (resp == 1);
}

/*

Desafio 1: Ajuste a implementacao para fazer a funcao QuickSort ser
executada por varias threads em conjunto, de acordo as chamadas
recursivas, ou seja, para cada chamada recursiva uma thread deve ser
disparada. Entretanto, uma restricao deve ser imposta para evitar
threads atuando em um segmento/intervalo muito pequeno do vetor. Peca para
o usuario o intervalo minimo para que uma thread seja disparada.
Durante a recursividade do Quick Sort, quando o intervalo de
elementos atingir um valor menor do que este limite, a thread deve
seguir sozinha com sua recursividade, sem criar novas threads. O vetor
a ser ordenado pode ficar de fora do pacote da thread.

Desafio 2: Modifique a aplicação do desafio 1, combinando a solução quicksort
multithread com a solução de ordenação por mergesort com seleção direta. Nessa
combinação, quando chegar o primeiro limite do intervalo de elementos no
quicksort, as threads deverão executar a ordenação por mergesort multithread e
quando chegar a um segundo limite do intervalo de elementos no mergesort as
threads finalizarão o seu segmento do vetor usando seleção direta com duas
threads.

*/
