/*
Desafio: Ajuste a pratica 06 (localiza Maior/Menor em Vetor, com Reexecucao e Barreiras)
para usar semaforos no controle das threads que poderao entrar em execucao na solucao da
rodada. A cada rodada, um novo tamanho de vetor e um novo numero de threads devem ser
solicitados ao usuario. Se o numero de threads for maior do que o numero j� criado, apenas
as threads excedentes deverao ser criadas; se o numero de threads for menor que o numero
ja criado, as excedentes ficarao bloqueadas no semaforo. O semaforo permitira, a cada rodada,
que apenas o numero atual de threads seja executado.
*/

/*

Pratica 06: Desafio solicitado na Pratica 05 - Localizar menor e maior em vetor com k threads.
Permitir reexecucao (rodadas) com aproveitamento de threads e barreiras para sincronizacao
entre reexecucoes. Permitir aumento ou reducao do numero de threads na reexecucao.

As threads localizam o maior e o menor dentro da sua faixa de atuacao e a thread principal
faz a comparacoes entre os resultados parciais e encontra o maior e menor elementos.

O tamanho do vetor e o numero de threads eh informado pelo usuario a cada rodada.

Aqui usamos duas barreiras: barreiraResultados e barreiraRedistribuicao, em substituicao as barreiras 1 e 2 da pratica 05. A diferenca principal eh que aqui nesta
aplicacao, as barreiras precisarao ser reajustadas (destruidas e reiniciadas) para
refletirem a nova quantidade de threads, a cada nova rodada.

Em uma nova rodada, quando o numero de threads aumenta com relacao a rodada anterior,
threads adicionais devem ser criadas e quando o numero de threads diminui, as threads excedentes devem ser retiradas da execucao, e as barreiras devem ser reajustadas antes do seu uso.

A maneira usada aqui para retirar uma thread da execucao eh incluir uma flag no pacote das threads, denominada "continua", que eh inicializa com 1 na criacao da thread e qua eh modificada para 0 quando a thread nao for mais necessaria. O loop interno da thread tambem eh ajustado para para quando essa flag estiver com 0, a thread finaliza a sua execucao antes de reiniciar a proxima rodada.

Um cuidado deve ser tomado para destruir as barreiras somente quanto nao existir possibilidade de haver threads paradas nela ou que venha a parar logo apos a sua destruicao. Para reajustar as barreiras, a maneira mais segura eh reajustar a barreira de resultados quando as threads estiverem paradas na barreira de redistribuicao e ajustar a barreira de redistribuicao quando as threads estiverem paradas na barreira de resultados. Assim eh feito aqui.

Assim, quando as threads estiverem paradas na barreira de redistribuicao, a thread main avanca para a proxima rodada, faz a leitura do novo tamanho do vetor e no novo numero de threads, prepara os pacotes para distribuicao, reajusta a barreira de resultados, cria as threads adicionais quando o numero de threads aumenta ou seta a flag "continua" para 0 das threads que precisam ser retiradas de execucao quando o numero de threads diminui. Nesse momento, as existentes atuais devem estar bloqueadas na barreira de redistribuicao, antes do fim do loop da proxima rodada.

Como a thread main tambem precisa passar pelas barreiras, para que todas as threads sejam liberadas, a thread main tem condicoes de fazer o que precisa ser feito antes de liberar cada barreira.

Digite o codigo em C a seguir em um editor de texto e salve o arquivo com o seguinte
nome:

pratica06.c

Depois, compile o programa em linha de comando do Linux, da seguinte forma:

cc -lpthread pratica06.c -o pratica06  {ou use -pthread ao inves de -lpthread}

Corrija os erros de compilacao. Quando a compilacao for bem sucedida, o arquivo
executavel "pratica06" serah criado.

Entao, execute o programa no Linux, com a seguinte linha de comando:

./pratica06

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <time.h>
#include <semaphore.h>

#define maxThreads 100
#define maxElem 10000
#define maxRodadas 10

void *buscaMaiorMenor(void *ptr);

void geraVetor(int n);

int vet[maxElem];

struct tipoPack {
   int tid, ini, fim, posMaior, posMenor;
};

int rodada, resp;

/*
a seguir a declaracao das barreiras utilizadas.

A barreira de resultados serve para agrupar as threads ate que todas tenham resolvido a sua fatia do trabalho e  ate que a thread main tenha feito ajustes na barreira de redistribuicao. A barreira de resultados eh acessada primeramente pelas threads novas/adicionais e em um segundo momento pelas threads antigas (da rodada anterior) que estavam paradas na barreira de redistribuicao, e por ultimo, pela thread main, apos ter realizado todos os ajustes necessarios.

A barreira de redistribuicao serve para agrupar as threads que ja calcularam sua fatia e entregaram seus resultados na barreira de resultados, para que elas aguardem a thread main obter os novos dados (tamanho do vetor e numero de threads) e realizar ajustes nas fatias, na barreira de resultados, na criacao das threads adicionais ou na configuracao das threads a serem retiradas. Quando a thread main acabar os ajustes ela se junta a barreira de redistribuicao para liberar todas as threads. As threads liberadas nesta barreira irao realizar o loop para a proxima rodada de trabalho, exceto aquelas com "continua" valendo 0.

*/
sem_t semaforos[maxThreads];
pthread_barrier_t barreiraResultados,
                  barreiraRedistribuicao;





typedef struct tipoPack tipoPack;

/* Considere o main() como sendo a thread 0, mas aqui ela apenas gerencia a execucao e
nao resolve parte do problema. Assim, as k threads trabalhadoras sao enumeradas de 1 a k.
Entretanto, as estruturas vetoriais associadas as k threads sao indexadas de 0 a k-1 */
void main(void)
{
     pthread_t thread[maxThreads];
     

     int  iret[maxThreads], kThreads, kThreadsCriadas = 0;
     int ini, fim, faixa, restante, nElem, posMaior, posMenor, posMaior2, posMenor2;

     tipoPack pack[maxThreads];

     srand(time(NULL));

     rodada=0;
     resp=1;
    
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

        for (int i=0; i<kThreads; i++)
        {
            pack[i].tid=i+1;
            pack[i].ini = ini;
            pack[i].fim = fim;
            pack[i].posMaior=ini;
            pack[i].posMenor=ini;
            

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
        for (int i=kThreadsCriadas; i<kThreads; i++){
            sem_init(&semaforos[i],0,0);
            iret[i]=pthread_create(&(thread[i]),NULL,buscaMaiorMenor,(void*)&pack[i]);
        } //adiciona threads
        
        if (kThreads > kThreadsCriadas){
            kThreadsCriadas = kThreads;
            printf("\nCriei %d Threads Adicionais...\n",kThreads-kThreadsCriadas);



        }



        pthread_barrier_wait(&barreiraRedistribuicao);
        pthread_barrier_destroy(&barreiraRedistribuicao);
        pthread_barrier_init(&barreiraRedistribuicao, NULL, kThreads+1);


        printf("\nAtualizei Barreira de Redistribuicao...\n");

        
        for (int j=0; j<kThreads; j++){
            sem_post(&semaforos[j]);
        }
        printf("\nPassou daqui\n");
        //thread main espera as kthreads pelo termino dos calculos parciais
        pthread_barrier_wait(&barreiraResultados);

        printf("\nPassei Barreira Espera de Resultados...\n");

        //mostra os resultados individuais
        for (int i=0; i<kThreads; i++){
            printf("\nThread %d: achou Maior = %d e Menor = %d\n", i+1, vet[pack[i].posMaior], vet[pack[i].posMenor]);
        }

        //compara resultados individuais e encontra o maior e menor entre todos
        posMaior=pack[0].posMaior;
        posMenor=pack[0].posMenor;

        for (int i=1; i<kThreads; i++)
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
        for (int i=1; i<nElem; i++)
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

        
     }

printf("\nMain aguarda Barreira de Redistribuicao e a destroi");

     pthread_barrier_wait(&barreiraRedistribuicao);
     pthread_barrier_destroy(&barreiraRedistribuicao);

printf("\nBarreira de Redistribuicao liberada e destruida");

pthread_barrier_destroy(&barreiraResultados);

printf("\nBarreira de Resultados destruida");

printf("\nMain aguarda join das threads");

for (int i=0; i < kThreads;i++){
    sem_post(&semaforos[i]);
}

     //aguarda a finalizacao das demais threads
     for (int i=0;i<kThreadsCriadas; i++){
        pthread_join(thread[i],NULL);
        sem_destroy(&semaforos[i]);
     }


printf("\nThreads finalizadas. Fim!");

     exit(0);
}

void *buscaMaiorMenor(void *ptr)
{    int i;

     tipoPack *pack;

     pack= (tipoPack *) ptr;

     while (1){
        
        sem_wait(&semaforos[pack->tid-1]);
        if (resp != 1) break;
        printf("Thread %d - RODADA %d: vou procurar o Maior e o Menor de %d a %d\n", pack->tid, rodada, pack->ini, pack->fim);

        for (int i=pack->ini+1; i<=(pack->fim); i++){
            if (vet[pack->posMaior]<vet[i])
                pack->posMaior=i;
            else if (vet[pack->posMenor]>vet[i])
                pack->posMenor=i;
        }
            

        //espera as demais threads pelo termino dos calculos parciais
        pthread_barrier_wait(&barreiraResultados);

        //espera as demais threads pela inicializacao da proxima rodada
        pthread_barrier_wait(&barreiraRedistribuicao);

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
