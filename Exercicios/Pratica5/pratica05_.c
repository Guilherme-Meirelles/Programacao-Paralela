/*

Pratica 5: Resolve o desafio da pr�tica 4 - fatorial com k threads, usando barreiras

===========
Experimento
===========

Digite o codigo em C a seguir em um editor de texto e salve o arquivo com o seguinte
nome:

pratica05.c

Depois, compile o programa em linha de comando do Linux, da seguinte forma:

cc -lpthread pratica05.c -o pratica05  {ou use -pthread ao inves de -lpthread}

Corrija os erros de compilacao. Quando a compilacao for bem sucedida, o arquivo
executavel "pratica05" serah criado.

Entao, execute o programa no Linux, com a seguinte linha de comando:

./pratica05

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>


#define maxThreads 20

void *calculaFatorial(void *ptr);

struct tipoPack {
   int tid, ini, fim;
   double fatp;
};

typedef struct tipoPack tipoPack;

int rodada, resp;

pthread_barrier_t barreira1, //aguarda os calculos das fatoriais parciais
                  barreira2; //aguarda a nova inicializa��o dos pacotes

/* Considere o main() como sendo a thread 0. Assim, as k threads sao enumeradas de
1 a k. Entretanto, as estruturas vetoriais associadas �s k threads sao indexadas de
0 a k-1 */
void main(void)
{
    pthread_t thread[maxThreads];

    int  i, retSt[maxThreads], kThreads;
    int ini, fim, faixa, restante, n;
    double fatParTotal, fatSeq;

    tipoPack pack[maxThreads];

    printf("Programa Multithread para Calculo de Fatorial\n");
    printf("\nEntre com o numero de threads => ");
    scanf("%d", &kThreads);

    pthread_barrier_init(&barreira1, NULL, kThreads+1);
    pthread_barrier_init(&barreira2, NULL, kThreads+1);

    rodada=0;
    resp=1;
    while (resp==1){

        rodada++;
        printf("\n*** RODADA %d ***\n\n",rodada);
        printf("\nEntre com n para o calculo da fatorial => ");
        scanf("%d", &n);

        //Calculo da fatorial sequencial para checagem de corretude
        fatSeq=1.0;
        for (i=2; i<=n; i++)
            fatSeq=fatSeq*i;

        faixa = n/(kThreads+1); //a thread principal tambem calcula
        restante = n % (kThreads+1);

        ini = 1;
        fim = ini+faixa-1;

        for (i=0; i<kThreads; i++)
        {
            if (restante>0)
            {
              fim++;
              restante--;
            }

            pack[i].tid=i+1;
            pack[i].ini = ini;
            pack[i].fim = fim;
            pack[i].fatp = 1.0;
            ini=fim+1;
            fim=ini+faixa-1;

            if (rodada==1)
                retSt[i] = pthread_create(&(thread[i]), NULL, calculaFatorial, (void*) &(pack[i]));
        }

        //ap�s inicializa��o, libera as demais threads para o pr�ximo c�lculo
        if (rodada>1)
            pthread_barrier_wait(&barreira2);

        // a thread principal calcula a sua parte (ultima faixa
        fatParTotal = 1.0;
        printf("\nThread main - RODADA %d: vou calcular a fatorial de %d a %d\n",rodada,ini,fim);
        for (i=ini; i<=fim; i++)
            fatParTotal=fatParTotal*i;

        printf("\nThread main: Fatorial Parcial = %.10E\n", fatParTotal);

        //thread main espera as kthreads pelo t�rmino dos calculos parciais
        pthread_barrier_wait(&barreira1);

        // thread principal junta os calculos parciais das k threads
        for (i=0; i<kThreads; i++){
            printf("\nThread %d: Fatorial Parcial = %.10E\n", i+1, pack[i].fatp);
            fatParTotal=fatParTotal*pack[i].fatp;
        }

        printf("\nThread Main: \nFatorial Paralela Total = %.10E \nFatorial Sequencial     = %.10E\n", fatParTotal, fatSeq);

        printf("\nDeseja Reexecutar com o mesmo numero de threads, <1>Sim ou <2>Nao? => ");
        scanf("%d",&resp); //resp � vari�vel global, vista pelas threads

    }
    //negada a reexecu��o, libera a threads para finalizarem
    pthread_barrier_wait(&barreira2);

    //aguarda a finaliza��o das demais threads
    for (i=0; i<kThreads; i++)
        pthread_join(thread[i],NULL);

    exit(0);
}

void *calculaFatorial(void *ptr)
{   int i;

    tipoPack *pack;

    pack= (tipoPack *) ptr;

    while (resp==1){

        printf("\nThread %d - RODADA %d: vou calcular a fatorial de %d a %d\n", pack->tid, rodada, pack->ini, pack->fim);

        for (i=pack->ini; i<=(pack->fim); i++)
                pack->fatp = pack->fatp*i;

        //espera as demais threads pelo t�rmino dos calculos parciais
        pthread_barrier_wait(&barreira1);

        //espera as demais threads pela inicializa��o da proxima rodada
        pthread_barrier_wait(&barreira2);
    }

}

/* Desafio: localize o menor e o maior elementos dentro de um vetor gerado aleatoriamente pela thread principal. 
Mostre o vetor. O numero de elementos e de threads s�o fornecidos pelo usu�rio. 
O espa�o vetorial deve ser distribuido equilibradamente entre k threads e a thread principal. 
Cada thread (incluindo a main) localiza o menor e o maior elementos dentro da sua faixa de atua��o, mas avan�a
os limites da sua faixa para fazer as compara��es. 
A thread principal decide quem s�o o menor e maior elementos efetivamente entre os valores retornados pelas threads. 
Faca o c�digo a partir de ajustes no c�digo de c�lculo de fatorial. 
Mantenha a reexecu��o usando barreiras, mas tente permitir apenas o aumento do n�mero de threads.

*/
