/*

Pratica 10: Desafio solicitado na Pratica 09 - altere a pratica 06 para usar semaforos
para controlar a quantidade de threads em execucao. Quando, de uma rodada para outra,
o numero de threads diminui, as threads excedentes nao devem ser mortas, mas bloqueadas
no semaforo.

Digite o codigo em C a seguir em um editor de texto e salve o arquivo com o seguinte
nome:

pratica10.c

Depois, compile o programa em linha de comando do Linux, da seguinte forma:

cc -lpthread pratica10.c -o pratica10  {ou use -pthread ao inves de -lpthread}

Corrija os erros de compilacao. Quando a compilacao for bem sucedida, o arquivo
executavel "pratica10" serah criado.

Entao, execute o programa no Linux, com a seguinte linha de comando:

./pratica10

*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <time.h>

#define maxThreads 50
#define maxElem 10000
#define maxRodadas 10

void *buscaMaiorMenor(void *ptr);

void geraVetor(int n);

int vet[maxElem];

struct tipoPack
{
    int tid, ini, fim, posMaior, posMenor;
    sem_t semRodada;
};

int rodada, resp;

pthread_barrier_t barreiraResultados; // sincroniza as respostas parciais das threads

typedef struct tipoPack tipoPack;

/* Considere o main() como sendo a thread 0, mas aqui ela apenas gerencia a execucao e
nao resolve parte do problema. Assim, as k threads trabalhadoras sao enumeradas de 1 a k.
Entretanto, as estruturas vetoriais associadas �s k threads sao indexadas de 0 a k-1 */
void main(void)
{
    pthread_t thread[maxThreads];

    int i, iret[maxThreads], kThreads, threadsJaCriadas;
    int ini, fim, faixa, restante, nElem, posMaior, posMenor, posMaior2, posMenor2;

    tipoPack pack[maxThreads];

    srand(time(NULL));

    rodada = 0;
    resp = 1;
    threadsJaCriadas = 0;
    pthread_barrier_init(&barreiraResultados, NULL, 1); // inicializacao simbolica

    while (resp == 1)
    {
        printf("Programa Multithread para Buscar Maior e Menor Elementos\n");

        rodada++;
        printf("RODADA %d\n\n", rodada);

        nElem = 0;
        while (nElem < 1)
        {
            printf("\nEntre com numero de elementos do vetor (nao nulo) => ");
            scanf("%d", &nElem);
        }

        geraVetor(nElem);

        kThreads = 0;
        while ((kThreads < 1) || (kThreads > nElem))
        {
            printf("\n> O numero de threads nao pode ser nulo, nem maior que o numero de elementos.");
            printf("\nEntre com o numero de threads => ");
            scanf("%d", &kThreads);
        }

        // preparando os pacotes para as threads trabalhadoras

        faixa = nElem / kThreads;
        restante = nElem % kThreads;

        ini = 0;
        fim = faixa - 1;

        if (restante > 0)
        {
            fim++;
            restante--;
        }

        for (i = 0; i < kThreads; i++)
        {
            pack[i].tid = i + 1;
            pack[i].ini = ini;
            pack[i].fim = fim;
            pack[i].posMaior = ini;
            pack[i].posMenor = ini;

            ini = fim + 1;
            fim = ini + faixa - 1;

            if (restante > 0)
            {
                fim++;
                restante--;
            }
        }

        printf("\nGerei Pacotes...\n");

        pthread_barrier_destroy(&barreiraResultados);
        pthread_barrier_init(&barreiraResultados, NULL, kThreads + 1);

        printf("\nAtualizei Barreira de Resultados...\n");

        // criando as threads, se for o caso (iniciais ou novas)
        for (i = threadsJaCriadas; i < kThreads; i++)
        { // inicia semaforo e adiciona threads
            sem_init(&pack[i].semRodada, 0, 0);
            iret[i] = pthread_create(&(thread[i]), NULL, buscaMaiorMenor, (void *)&pack[i]);
        }

        if (kThreads > threadsJaCriadas)
            printf("\nCriei %d Threads Novas...\n", kThreads - threadsJaCriadas);
        else
            printf("\nDe %d Threads ja Criadas, %d Threads permanecerao bloqueadas no semaforo...\n", threadsJaCriadas, threadsJaCriadas - kThreads);

        // libera threads bloqueadas
        if (kThreads > threadsJaCriadas)
            for (i = 0; i < threadsJaCriadas; i++)
                sem_post(&pack[i].semRodada);
        else
            for (i = 0; i < kThreads; i++)
                sem_post(&pack[i].semRodada);

        // thread main espera as kthreads pelo termino dos calculos parciais
        pthread_barrier_wait(&barreiraResultados);

        printf("\nPassei Barreira Espera de Resultados...\n");

        // mostra os resultados individuais
        for (i = 0; i < kThreads; i++)
        {
            printf("\nThread %d: achou Maior = %d e Menor = %d\n", i + 1, vet[pack[i].posMaior], vet[pack[i].posMenor]);
        }

        // comparar resultados individuais e encontrar o maior e menor entre todos
        posMaior = pack[0].posMaior;
        posMenor = pack[0].posMenor;

        for (i = 1; i < kThreads; i++)
        {
            // atencao: os ifs a seguir nao podem ser aninhados
            if (vet[posMaior] < vet[pack[i].posMaior])
                posMaior = pack[i].posMaior;

            if (vet[posMenor] > vet[pack[i].posMenor])
                posMenor = pack[i].posMenor;
        }

        printf("\nThread Main: Maior de Todos = %d e Menor de Todos = %d\n", vet[posMaior], vet[posMenor]);

        printf("\nValidacao de Corretude:");

        /*para validar, o algoritmo sequencial eh executado sobre o vetor completo
          e os resultados sao comparados com os da execucao paralela*/
        posMaior2 = 0;
        posMenor2 = 0;
        for (i = 1; i < nElem; i++)
            if (vet[posMaior2] < vet[i])
                posMaior2 = i;
            else if (vet[posMenor2] > vet[i])
                posMenor2 = i;
        if ((vet[posMaior] == vet[posMaior2]) && (vet[posMenor] == vet[posMenor2]))
            printf("\nValores Conferem!");
        else
            printf("\nERRO: Valores Diferem!!!");

        if ((posMaior == posMaior2) && (posMenor == posMenor2))
            printf("\nPosicoes Conferem!\n");
        else
            printf("\nAlerta: Posicoes Diferem!!!\n");

        printf("\nDeseja Reexecutar: <1>Sim ou <2>Nao? => ");
        scanf("%d", &resp); // resp e variavel global, vista pelas threads

        if (kThreads > threadsJaCriadas)
            threadsJaCriadas = kThreads;
    }

    printf("\nLibera as threads bloqueadas no sem�foro para que possam finalizar a execu��o");
    for (i = 0; i < threadsJaCriadas; i++)
        sem_post(&pack[i].semRodada);

    printf("\nMain aguarda join de todas as threads criadas ");

    // aguarda a finalizacao das demais threads
    for (i = 0; i < threadsJaCriadas; i++)
        pthread_join(thread[i], NULL);

    printf("\nThreads finalizadas. Fim!");

    exit(0);
}

void *buscaMaiorMenor(void *ptr)
{
    int i;

    tipoPack *pack;

    pack = (tipoPack *)ptr;

    while (resp == 1)
    {

        printf("\nThread %d - RODADA %d: vou procurar o Maior e o Menor de %d a %d\n", pack->tid, rodada, pack->ini, pack->fim);

        for (i = pack->ini + 1; i <= (pack->fim); i++)
            if (vet[pack->posMaior] < vet[i])
                pack->posMaior = i;
            else if (vet[pack->posMenor] > vet[i])
                pack->posMenor = i;

        // espera as demais threads pelo termino dos calculos parciais
        pthread_barrier_wait(&barreiraResultados);

        sem_wait(&pack->semRodada);
    };

    printf("Thread %d - RODADA %d: Finalizei!\n", pack->tid, rodada);
}

void geraVetor(int n)
{
    int i;

    printf("\nGeracao do Vetor:\n");

    for (i = 0; i < n - 1; i++)
    {
        vet[i] = rand() % 1000;
        printf("%d, ", vet[i]);
    }
    vet[i] = rand() % 1000;
    printf("%d\n", vet[i]);
}
