/*

Pratica 09: Implementacao do desafio de sincronizar o problema do
produtor-consumidor usando mutex e sem�foros.

*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>
#include <semaphore.h>

#define maxBuffer 10000
#define maxNumero 10000
#define maxThread 300

typedef struct {
  int buffer[maxBuffer]; // local de armazenamento circular
  int   in,     // posicao de insercao
        out,    // posicao de retirada
        tam;    // tamanho util do buffer
  sem_t semCheio, semVazio;
} tBuffer;

tBuffer buffer;

int nProd, // quantidade de dados a serem fabricados (producoes)
    nCons, // quantidade de dados a serem consumidos (consumos),
           // que nesta implementacao eh igual ao numero de producoes
    ntp,   // numero de threads produtoras
    ntc;   // numero de threads consumidoras

// mutexes

pthread_mutex_t mutexIn = PTHREAD_MUTEX_INITIALIZER,
                mutexOut = PTHREAD_MUTEX_INITIALIZER;

sem_t semProducoes, semConsumos;

// inicializa a estrutura do buffer
void criaBuffer(int tam)
{
    buffer.in=-1;
    buffer.out=-1;
    buffer.tam=tam;

    sem_init(&(buffer.semCheio), 0, 0);
    sem_init(&(buffer.semVazio), 0, tam);
}

// deposita o dado no buffer
void deposita(int dado)
{

    pthread_mutex_lock(&mutexIn);
        buffer.in=(buffer.in+1)%(buffer.tam);
        buffer.buffer[buffer.in]=dado;
    pthread_mutex_unlock(&mutexIn);

}


// retira o dado do buffer
void retira(int *dado)
{

    pthread_mutex_lock(&mutexOut);
        buffer.out=(buffer.out+1)%(buffer.tam);
        *dado=buffer.buffer[buffer.out];
    pthread_mutex_unlock(&mutexOut);

}

// lista os elementos do buffer
void mostraBuffer(void)
{ int i, in, out;

  in=buffer.in;
  out=buffer.out;

  printf("\nSituacao do Buffer:");
  printf("\nin=%d",in);
  printf("\nout=%d",out);

  printf("\nElementos Restantes no Buffer: ");

  while (in!=out)
  {
    printf("%d, ",buffer.buffer[out]);
    out=(out+1)%(buffer.tam);
  }
}


// simula trabalho da thread com tempo "aleatorio"
void trabalha(void)
{ int i, j, n, m;
  double soma;

/*
  trecho de codigo que simula o consumo de tempo
  de forma parcialmente aleatoria. Teste retirar
  o codigo do comentario(ativar o codigo).

  srand(time(NULL));
  n = 1000+(rand()%1000);
  m = 5000+(rand()%5000);
  soma = rand();
  for (i=0; i<n; i++)
    {   soma=((soma+(i*2)/2))*(rand()/soma);
        for (j=0; j<m; j++)
            soma=soma-rand()+soma;
    }
*/
}

// codigo da thread produtora
void *produtor(void *ptr)
{ int *id, dado, sinal;

  id=(int *)ptr;

  srand(time(NULL));

  while (sem_trywait(&semProducoes)==0)
  {

    trabalha();

    printf("\nProdutor %d: vai produzir um dado",*id);

    // produz um dado positivo ou negativo aleatoriamente
    dado=rand()%maxNumero;
    sinal=(rand()%2)*2-1;
    dado=sinal*dado;

    printf("\nProdutor %d: produziu o dado %d", *id, dado);

    sem_wait(&(buffer.semVazio));
        deposita(dado);
    sem_post(&(buffer.semCheio));

    printf("\nProdutor %d: depositou o dado %d", *id, dado);

  }

  printf("\nProdutor %d: Producoes Finalizadas!!!", *id);

}

// codigo da thread consumidora
void *consumidor(void *ptr)
{ int *id,i,dado;

  id=(int *)ptr;


  while (sem_trywait(&semConsumos)==0)
  {
    trabalha();

    printf("\nConsumidor %d: vai consumir um dado",*id);

    sem_wait(&(buffer.semCheio));
        retira(&dado);
    sem_post(&(buffer.semVazio));

    printf("\nConsumidor %d: consumiu o dado %d",*id,dado);

  }
  printf ("\nConsumidor %d: Consumos Finalizados!!!",*id);

}

// codigo da thread primaria, principal
int main()
{ pthread_t tProd[maxThread], tCons[maxThread];
  int iretProd[maxThread], iretCons[maxThread],
      tp[maxThread], tc[maxThread], resp,
      i, pindex, cindex, tam;

  do
  {
    printf("\nProblema do Produtor-Consumidor Multithreaded\n");

    do
    { printf("\nQual o tamanho util do buffer? (max = %d) => ",maxBuffer);
      scanf("%d",&(tam));
    } while ((tam<1)||(tam>maxBuffer));

    criaBuffer(tam);

    do
    { printf("\nQuantas threads produtoras? (max=%d) => ",maxThread-1);
      scanf("%d",&ntp);
    } while ((ntp<1)||(ntp>=maxThread));

    for (i=0; i<ntp; i++)
      tp[i]=i;

    do
    { printf("\nQuantas threads consumidoras? (max=%d) => ",maxThread-ntp);
      scanf("%d",&ntc);
    } while ((ntc<1)||(ntp+ntc>maxThread));

    for (i=0; i<ntc; i++)
      tc[i]=i;

    do
    { printf("\nQuantas producoes deseja? => ");
      scanf("%d",&nProd);
    } while (nProd<1);

    nCons=nProd;

    sem_init(&semProducoes, 0, nProd);
    sem_init(&semConsumos, 0, nCons);

    /* Cria threads produtoras e conumidoras de forma intercalada
       para balancear as atividades de producao e consumo */

    pindex=0;
    cindex=0;
    do
    {
      if (pindex<ntp)
      { iretProd[pindex]=pthread_create(&tProd[pindex], NULL, produtor, (void *) &tp[pindex]);
        pindex++;
      }

      if (cindex<ntc)
      { iretCons[cindex]=pthread_create(&tCons[cindex], NULL, consumidor, (void *) &tc[cindex]);
        cindex++;
      }
    } while ((pindex<ntp)||(cindex<ntc));

    trabalha();

    // espera todas as threads acabarem

    for (pindex=0; pindex<ntp; pindex++)
      pthread_join(tProd[pindex], NULL);
    for (cindex=0; cindex<ntc; cindex++)
      pthread_join(tCons[cindex], NULL);

    mostraBuffer();

    printf("\nDeseja Nova Execucao, <1>Sim <2>Nao? => ");
    scanf("%d",&resp);

  } while (resp==1);

  return 0;
}

/*
Desafio: Ajuste a pratica 06 (localiza Maior/Menor em Vetor, com Reexecucao e Barreiras)
para usar semaforos no controle das threads que poderao entrar em execucao na solucao da
rodada. A cada rodada, um novo tamanho de vetor e um novo numero de threads devem ser
solicitados ao usuario. Se o numero de threads for maior do que o numero j� criado, apenas
as threads excedentes deverao ser criadas; se o numero de threads for menor que o numero
ja criado, as excedentes ficarao bloqueadas no semaforo. O semaforo permitira, a cada rodada,
que apenas o numero atual de threads seja executado.
*/


