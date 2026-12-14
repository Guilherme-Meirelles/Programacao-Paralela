/*

Pratica 10: Desafio solicitado na Pratica 09 - Localizar menor e maior em vetor com k threads, usando barreira e semáforo para controlar a reexecução e o numero de threads a cada rodada.
,

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

//>>> insere #include <semaphore.h>

#include <time.h>

#define maxThreads 100
#define maxElem 10000
#define maxRodadas 10

void *buscaMaiorMenor(void *ptr);

void geraVetor(int n);

int vet[maxElem];

struct tipoPack {
   int tid, ini, fim, posMaior, posMenor; //>>> retira continua;
   //>>> insere sem_t semRodada;
};

int rodada, resp;

pthread_barrier_t barreiraResultados;
                  // >>> retira barreiraRedistribuicao;

typedef struct tipoPack tipoPack;


void main(void)
{
     pthread_t thread[maxThreads];

     int  i, iret[maxThreads], kThreads; // >>> retira kThreadsAnt insere threadsJaCriadas;
     int ini, fim, faixa, restante, nElem, posMaior, posMenor, posMaior2, posMenor2;

     tipoPack pack[maxThreads];

     srand(time(NULL));

     rodada=0;
     resp=1;
     // >>> retira kThreadsAnt=0 insere threadsJaCriadas=0;
     pthread_barrier_init(&barreiraResultados, NULL, 1);
     pthread_barrier_init(&barreiraRedistribuicao, NULL, 1);
     while (resp==1)
     {
        printf("Programa Multithread para Buscar Maior e Menor Elementos\n");

        rodada++;
        printf("RODADA %d\n\n",rodada);

        nElem=0;
        while (nElem<1) {
            printf("\nEntre com numero de elementos do vetor (nao nulo) => ");
            scanf("%d", &nElem);
        }

        geraVetor(nElem);

        kThreads=0;
        while ((kThreads<1)||(kThreads>nElem)) {
            printf("\n> O numero de threads nao pode ser nulo, nem maior que o numero de elementos.");
            printf("\nEntre com o numero de threads => ");
            scanf("%d", &kThreads);
        }

        //preparando os pacotes para as threads trabalhadoras

        faixa = nElem/kThreads;
        restante = nElem % kThreads;

        ini = 0;
        fim = faixa-1;

        if (restante>0)
        {
            fim++;
            restante--;
        }

        for (i=0; i<kThreads; i++)
        {
            pack[i].tid=i+1;
            pack[i].ini = ini;
            pack[i].fim = fim;
            pack[i].posMaior=ini;
            pack[i].posMenor=ini;
            pack[i].continua=1;

            ini=fim+1;
            fim=ini+faixa-1;

            if (restante>0)
            {
                fim++;
                restante--;
            }
        }

printf("\nGerei Pacotes...\n");

        pthread_barrier_destroy(&barreiraResultados);
        pthread_barrier_init(&barreiraResultados, NULL, kThreads+1);

printf("\nAtualizei Barreira de Resultados...\n");

        //criando as threads, se for o caso (iniciais ou adicionais)

        for (i=kThreadsAnt; i<kThreads; i++) //adiciona threads
                iret[i]=pthread_create(&(thread[i]),NULL,buscaMaiorMenor,(void*)&pack[i]);

        /* substitui por:
        for (i=threadsJaCriadas; i<kThreads; i++) //adiciona threads
        {   sem_init(&pack[i].semRodada,0,0);
            iret[i]=pthread_create(&(thread[i]),NULL,buscaMaiorMenor,(void*)&pack[i]);
        }
        */

printf("\nCriei %d Threads Adicionais...\n",kThreads-kThreadsAnt);

        //setando a reducao de threads, se for o caso
        for (i=kThreads; i<kThreadsAnt; i++) //reduz threads
            pack[i].continua=0;

        /* substitui por:
        if (kThreads>threadsJaCriadas)
            for (i=0; i<threadsJaCriadas;i++)
                sem_post(&pack[i].semRodada);
        else for (i=0; i<kThreads; i++)
                sem_post(&pack[i].semRodada)
        */

printf("\nSetei a reducao de %d Threads das Existentes ...\n",kThreadsAnt-kThreads);

        /* remove a seguir:

        pthread_barrier_wait(&barreiraRedistribuicao);
        pthread_barrier_destroy(&barreiraRedistribuicao);
        pthread_barrier_init(&barreiraRedistribuicao, NULL, kThreads+1);

printf("\nAtualizei Barreira de Redistribuicao...\n");

        */

        //thread main espera as kthreads pelo termino dos calculos parciais
        pthread_barrier_wait(&barreiraResultados);

printf("\nPassei Barreira Espera de Resultados...\n");

        //mostra os resultados individuais
        for (i=0; i<kThreads; i++){
            printf("\nThread %d: achou Maior = %d e Menor = %d\n", i+1, vet[pack[i].posMaior], vet[pack[i].posMenor]);
        }

        //compara resultados individuais e encontra o maior e menor entre todos
        posMaior=pack[0].posMaior;
        posMenor=pack[0].posMenor;

        for (i=1; i<kThreads; i++)
        {
            //atencao: os ifs a seguir nao podem ser aninhados
            if (vet[posMaior] < vet[pack[i].posMaior])
                posMaior=pack[i].posMaior;

            if (vet[posMenor] > vet[pack[i].posMenor])
                posMenor=pack[i].posMenor;
        }

        printf("\nThread Main: Maior de Todos = %d e Menor de Todos = %d\n", vet[posMaior], vet[posMenor]);

        printf("\nValidacao de Corretude:");

        /*para validar, o algoritmo sequencial eh executado sobre o vetor completo
          e os resultados sao comparados com os da execucao paralela*/
        posMaior2=0;
        posMenor2=0;
        for (i=1; i<nElem; i++)
            if (vet[posMaior2]<vet[i])
                posMaior2=i;
            else if (vet[posMenor2]>vet[i])
                posMenor2=i;
        if ((vet[posMaior]==vet[posMaior2])&&(vet[posMenor]==vet[posMenor2]))
            printf("\nValores Conferem!");
        else printf("\nERRO: Valores Diferem!!!");

        if ((posMaior==posMaior2)&&(posMenor==posMenor2))
            printf("\nPosicoes Conferem!\n");
        else printf("\nAlerta: Posicoes Diferem!!!\n");

        printf("\nDeseja Reexecutar: <1>Sim ou <2>Nao? => ");
        scanf("%d",&resp); //resp e variavel global, vista pelas threads

        kThreadsAnt=kThreads;
        /* substitui por:
        if (kThreads>threadsJaCriadas)
            threadsJaCriadas=kThreads;
        */
     }

printf("\nMain aguarda Barreira de Redistribuicao e a destroi");

     pthread_barrier_wait(&barreiraRedistribuicao);
     pthread_barrier_destroy(&barreiraRedistribuicao);

printf("\nBarreira de Redistribuicao liberada e destruida");

     pthread_barrier_destroy(&barreiraResultados);

printf("\nBarreira de Resultados destruida");

printf("\nMain aguarda join das threads");

     //aguarda a finalizacao das demais threads
     for (i=0;i<kThreads; i++)
        pthread_join(thread[i],NULL);

printf("\nThreads finalizadas. Fim!");

     exit(0);
}

void *buscaMaiorMenor(void *ptr)
{    int i;

     tipoPack *pack;

     pack= (tipoPack *) ptr;

     while ((resp==1)&&(pack->continua==1)){ //>>> remove &&(pack->continua==1)

        printf("Thread %d - RODADA %d: vou procurar o Maior e o Menor de %d a %d\n", pack->tid, rodada, pack->ini, pack->fim);

        for (i=pack->ini+1; i<=(pack->fim); i++)
            if (vet[pack->posMaior]<vet[i])
                pack->posMaior=i;
            else if (vet[pack->posMenor]>vet[i])
                pack->posMenor=i;

        //espera as demais threads pelo termino dos calculos parciais
        pthread_barrier_wait(&barreiraResultados);

        //espera as demais threads pela inicializacao da proxima rodada
        pthread_barrier_wait(&barreiraRedistribuicao);
        //>>> substitui por sem_wait(&pack->semRodada);

     };

     printf("Thread %d - RODADA %d: Finalizei!\n", pack->tid, rodada);

}

void geraVetor(int n){
int i;

  printf("\nGeracao do Vetor:\n");

  for (i=0; i<n-1; i++){
      vet[i]=rand()%10000;
      printf("%d, ",vet[i]);
  }
  vet[i]=rand()%1000;
  printf("%d\n",vet[i]);
}

/*
sem_init(endereço do semaforo, escopo da thread, valor de inicialização);
*/
