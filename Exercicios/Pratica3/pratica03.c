/*
Pratica 03a: resolve desafio 01 da pratica 02: soma vetor com 2 threads

===========
Experimento
===========

Digite o codigo em C a seguir em um editor de texto e salve o arquivo com o seguinte nome:

pratica03a.c

Depois, compile o programa em linha de comando do Linux, da seguinte forma:

cc -lpthread pratica03a.c -o pratica03a

ATENCAO: dependendo da distribuicao Linux, eh possivel que a biblioteca de threads tenha outra forma de chamada, como por exemplo, pthread, sem o 'l' de library. Nesse caso, use apenas -pthread ao inves de  -lpthread.

Corrija os erros de compilacao. Quando a compilacao for bem sucedida, o arquivo executavel "pratica03a" serah criado.

Entao, execute no Linux com a seguinte linha de comando:

./pratica03a

*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define maxVet 5000
#define maxNum 100

int vetor[maxVet];

typedef struct tipoPack {
    int tid,
	      ini,
	      fim,
        soma;
} tipoPack;

void *somaVetor(void *ptr);

void geraVetor(int *v, int tam)
{   int i;

    for (i=0; i<tam;i++){
        v[i]=rand()%maxNum;
    }
}

void mostraVetor(int *v, int tam)
{   int i;

    printf("\nVetor Gerado:\n");
    for (i=0; i<tam-1;i++)
        printf("%d, ",v[i]);
    printf("%d\n",v[tam-1]);

}

void main(void)
{
    pthread_t thread1, thread2;
    int  retSt1, retSt2, n, somaTotalPar=0, i;
    tipoPack pack1, pack2;

    srand(time(NULL));

    printf("\nSomador Vetorial Dual Paralelo\n");

    printf("\nDigite o tamanho do vetor => ");
    scanf("%d",&n);

    geraVetor(vetor, n);
    mostraVetor(vetor, n);

    pack1.tid=1;
    pack1.soma=0;
    pack1.ini=0;
    pack1.fim=n/2-1;
    retSt1 = pthread_create(&thread1, NULL, somaVetor, (void*) &pack1);

    pack2.tid=2;
    pack2.soma=0;
    pack2.ini=n/2;
    pack2.fim=n-1;
    retSt2 = pthread_create(&thread2, NULL, somaVetor, (void*) &pack2);

    pthread_join(thread1, NULL);
    somaTotalPar=somaTotalPar+pack1.soma;

    pthread_join(thread2, NULL);
    somaTotalPar=somaTotalPar+pack2.soma;

    printf("\nAs duas threads ja finalizaram e a somatoria esta pronta!\n");

    printf("\nSoma Total Paralela = %d\n",somaTotalPar);
}

void *somaVetor(void *ptr )
{
     tipoPack *pack;
     int pos;

     pack = (tipoPack *) ptr;
     printf("\nThread %d: Vou somar a minha parte do vetor, de %d a %d\n", pack->tid, pack->ini, pack->fim);

     for (pos=pack->ini; pos<=pack->fim;pos++)
        pack->soma=pack->soma+vetor[pos];

     printf("\nThread %d: soma parcial = %d\n", pack->tid,pack->soma);
}


