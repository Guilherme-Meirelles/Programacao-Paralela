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
#define maxTamanhoVetor 500

void *calculaFatorial(void *ptr);
void *calculaMaiorEMenor(void *ptr);

struct tipoPack {
   int tid, ini, fim;
   int menor, maior;
};

typedef struct tipoPack tipoPack;

int rodada, resp;
pthread_barrier_t barreira1, barreira2;

int vetor[maxTamanhoVetor];

/* Considere o main() como sendo a thread 0. Assim, as k threads sao enumeradas de
1 a k. Entretanto, as estruturas vetoriais associadas �s k threads sao indexadas de
0 a k-1 */
void main(void)
{   
    srand(time(NULL));
    

    int  i, retSt[maxThreads], kThreads;
    int ini, fim, faixa, restante, n;
    int maior_global, menor_global;
    int amplitude;
    

    

    printf("Programa para encontrar o maior e menor valor de um vetor\n");
    printf("\nEntre com o numero de threads (max: 20)=> ");
    scanf("%d", &kThreads);

    printf("\nEntre com n para o tamanho do vetor (max: 500)=> ");
    scanf("%d", &n);

    pthread_barrier_init(&barreira1, NULL, kThreads+1);
    pthread_barrier_init(&barreira2, NULL, kThreads+1);

    rodada=0;
    resp=1;
    while (resp==1){

        rodada++;
        printf("\n*** RODADA %d ***\n\n",rodada);
        
        printf("\nInsira a amplitude do vetor de 0 a: ");
        scanf("%d", &amplitude);
        
        printf("\nElementos do vetor sorteado:\n");
        for (int i = 0; i < n; i++){
            vetor[i] = rand() % amplitude;
            printf("%d ", vetor[i]);

        }
        
        pthread_t *thread = malloc(kThreads * sizeof(pthread_t));
        tipoPack *pack = malloc((kThreads + 1) * sizeof(tipoPack));

        pthread_barrier_init(&barreira1, NULL, kThreads + 1);
        pthread_barrier_init(&barreira2, NULL, kThreads + 1);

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
            
            ini=fim+1;
            fim=ini+faixa-1;

            
             retSt[i] = pthread_create(&(thread[i]), NULL, calculaMaiorEMenor, (void*) &(pack[i]));
        }

        //ap�s inicializa��o, libera as demais threads para o pr�ximo c�lculo
        
        //pthread_barrier_wait(&barreira2);

        // a thread principal calcula a sua parte (ultima faixa
        //fatParTotal = 1.0;
        
        printf("\nThread main - RODADA %d: vou calcular o maior e menor de %d a %d\n",rodada,ini,fim);
        pack[kThreads].menor = vetor[ini - 1];
        pack[kThreads].maior = vetor[ini - 1];
        

        for (i=ini; i < fim; i++){
            if (pack[kThreads].menor > vetor[i]){
                pack[kThreads].menor = vetor[i];
            }
            else if(pack[kThreads].maior < vetor[i]){
                pack[kThreads].maior = vetor[i];
            }
        }
        printf("\nMaior e menor encontrado pela main entre %d a %d: M: %d e m: %d\n",ini,fim,pack[kThreads].maior, pack[kThreads].menor);
        

        //thread main espera as kthreads pelo t�rmino dos calculos parciais
        pthread_barrier_wait(&barreira1);

        // thread principal junta os calculos parciais das k threads
        menor_global = pack[0].menor;
        maior_global = pack[0].maior;
        for (i=1; i<=kThreads; i++){
            if (maior_global < pack[i].maior){
                maior_global = pack[i].maior;
            }
            else if (menor_global > pack[i].menor){
                menor_global = pack[i].menor;
            }
        }

        printf("\nThread Main: \nMaior encontrado = %d \nMenor encontrado = %d;\n", maior_global, menor_global);

        printf("\nDeseja reexecutar, <1>Sim ou <2>Nao? => ");
        scanf("%d",&resp); //resp � vari�vel global, vista pelas threads
        int kThreads_antigas = kThreads;
        if (resp == 1){
            
            printf("\nEntre com o novo numero de threads (max: 20): ");
            scanf("%d", &kThreads);
        }
        // Libera as threads para finalizarem a execução da rodada
        pthread_barrier_wait(&barreira2);
        //pthread_barrier_wait(&barreira2);
        //printf("\nPassou aqui\n");
        // Finaliza as threads e destroi as barreiras da rodada atual
        for (i = 0; i < kThreads_antigas; i++) {
            pthread_join(thread[i], NULL);
        }

        pthread_barrier_destroy(&barreira1);
        pthread_barrier_destroy(&barreira2);
        ;
        free(thread);
        free(pack);

    }
    
}
/*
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
*/
void *calculaMaiorEMenor(void *ptr)
{   int i;

    tipoPack *pack;

    pack= (tipoPack *) ptr;

    

        pack->menor = vetor[pack->ini-1];
        pack->maior = vetor[pack->ini-1];
        printf("\nThread %d - RODADA %d: vou calcular o maior e menor da posicao %d a %d do vetor\n", pack->tid, rodada, pack->ini, pack->fim);

        for (i=pack->ini; i<(pack->fim); i++)
            if (pack->menor > vetor[i]){
                pack->menor = vetor[i];
            }
            else if(pack -> maior < vetor[i]){
                pack->maior = vetor[i];
            }
        

        printf("\nThread %d - maior: %d - menor: %d\n", pack->tid, pack->maior, pack->menor);
        //espera as demais threads pelo t�rmino dos calculos parciais
        pthread_barrier_wait(&barreira1);

        //espera as demais threads pela inicializa��o da proxima rodada
        pthread_barrier_wait(&barreira2);
    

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
