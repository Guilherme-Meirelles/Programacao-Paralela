/*

Pratica 04: Resolve o desafio da pr�tica 03b - fatorial com k threads.

===========
Experimento
===========

Digite o codigo em C a seguir em um editor de texto e salve o arquivo com o seguinte
nome:

pratica04.c

Depois, compile o programa em linha de comando do Linux, da seguinte forma:

cc -lpthread pratica04.c -o pratica04  {ou use -pthread ao inves de -lpthread}

Corrija os erros de compilacao. Quando a compilacao for bem sucedida, o arquivo
executavel "pratica04" serah criado.

Entao, execute o programa no Linux, com a seguinte linha de comando:

./pratica04

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>



#define maxThreads 20

void *calculaFatorial(void *ptr);

struct tipoPack {
   int tid, ini, fim;
};

pthread_barrier_t barreira;
double fatParcial[maxThreads];
int terminar = 1;

typedef struct tipoPack tipoPack;

/* Considere o main() como sendo a thread 0. Assim, as k threads sao enumeradas de
1 a k. Entretanto, as estruturas vetoriais associadas �s k threads sao indexadas de
0 a k-1 */
void main(void)
{
   pthread_t thread[maxThreads];
   
   

   int  i, retSt[maxThreads], kThreads;
   int ini, fim, faixa, restante, n;
   double fatParTotal = 1.0, fatSeq=1.0;
   
   
   tipoPack pack[maxThreads];

   printf("Programa Multithread para Calculo de Fatorial\n");

   printf("\nEntre com n para o calculo da fatorial => ");
   scanf("%d", &n);

   printf("\nEntre com o numero de threads => ");
   scanf("%d", &kThreads);

   pthread_barrier_init(&barreira, NULL, kThreads + 1);

   for (i = 0; i < kThreads; i++){
      pthread_create(&thread[i], NULL, calculaFatorial, &pack[i]);
   }
   
   int verificador = 1;

   while (verificador){

      fatParTotal = 1.0;

      //Calculo da fatorial sequencial para checagem de corretude
      fatSeq = 1;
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

         /*
         ou
         if (i<restante)
            fim++;

         ou
         fim+=(i<restante);
         */

         pack[i].tid=i+1;
         pack[i].ini = ini;
         pack[i].fim = fim;

         ini=fim+1;
         fim=ini+faixa-1;

         //retSt[i] = pthread_create(&(thread[i]), NULL, calculaFatorial, (void*) &(pack[i]));
      }

      pthread_barrier_wait(&barreira);        

    

      pthread_barrier_wait(&barreira);        

      for (i = 0; i < kThreads; i++){
         printf("\nThread %d: Fatorial Parcial = %.10E\n", i+1,(fatParcial[i]));
         fatParTotal *= fatParcial[i];
      }
   
    

      // a thread principal calcula a sua parte (ultima faixa)
      printf("\nThread main: vou calcular a fatorial de %d a %d\n",ini,fim);
      for (i=ini; i<=fim; i++)
         fatParTotal=fatParTotal*i;
      
      printf("\nThread Main: \nFatorial Paralela Total = %.10E \nFatorial Sequencial     = %.10E\n", fatParTotal, fatSeq);
      
      
      printf("\nDigite 1 para continuar e 0 para parar: ");
      scanf("%d", &verificador);
      

      if (verificador){

         printf("\n\nEntre com n para o calculo da fatorial => ");
         scanf("%d", &n);
         printf("\n");
      }
         
   }      
   terminar = 0;
   pthread_barrier_wait(&barreira);            

   for (i = 0; i < kThreads; i++)
      pthread_join(thread[i], NULL);

   pthread_barrier_destroy(&barreira);
}
     


void *calculaFatorial(void *ptr)
{    

   tipoPack *pack;
   pack = (tipoPack *) ptr;

   while (terminar) {
      pthread_barrier_wait(&barreira);
         
      if(!terminar){
      break;
      }

      double parcial = 1.0;
      printf("Calculo da thread parcial %d de %d a %d\n", pack->tid, pack->ini, pack->fim);
      for (int i = pack->ini; i <= pack->fim; i++)
         parcial *= i;

      fatParcial[pack->tid - 1] = parcial;

      pthread_barrier_wait(&barreira);   
   }
   return NULL;
   /*
   pack= (tipoPack *) ptr;

   printf("\nThread %d: vou calcular a fatorial de %d a %d\n", pack->tid, pack->ini, pack->fim);

   fatParcial=malloc(sizeof(double));
   *fatParcial=1.0;

   for (i=pack->ini; i<=(pack->fim); i++)
      (*fatParcial) = (*fatParcial)*i;

   return (void*)fatParcial;
*/
}

/*

Desafio: modifique o programa para permitir a reexecucao do mesmo, caso seja de interesse do usuario. O usuario deve ser perguntado se deseja ou nao nova execucao. Entretanto, a reexecucao deve utilizar as mesmas threads ja criadas, sem precisar cria-las novamente ou alterar a sua quantidade. 
Na reexecucao, modifique apenas o tamanho da fatorial (n). O codigo das threads tambem deve ser alterado para ficar em loop e assim atender as necessidades da reexecucao. Para isso, utilize barreiras. As barreiras permitem que as threads cheguem juntas em determinados momentos da execucao, permitindo sincronizar as threads a cada giro de reexecucao. Consulte na internet o funcionamento e fata uso das primitivas de barreiras elencadas a seguir:

pthread_barrier_t         => tipo barreira
pthread_barrier_init()    => para iniciar uma barreira
pthread_barrier_destroy() => para destruir uma barreira
pthread_barrier_wait      => para esperar em uma barreira

*/
