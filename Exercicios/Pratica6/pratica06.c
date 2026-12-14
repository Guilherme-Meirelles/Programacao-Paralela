/*
Simula o Problema do Produtor-Consumidor Multithreaded Sem Sincronizacao
Versao 07/06/2026

Este programa NAO pode ser usado, da forma original ou modificada, completa
ou parcial, para finalidade comercial ou lucrativa, sem a previa autorizacao
dos seus desenvolvedores, os quais detem os direitos autorais.

Este programa PODE ser livremente e gratuitamente usado, da forma original ou
modificada, completa ou parcial, como apoio ao processo de ensino-aprendizagem,
nao comercial e nao lucrativo, por qualquer pessoa, desde que os resultados
obtidos ou os produtos/subprodutos gerados tambem possam ser usados com a mesma
liberdade e gratuidade.

Todos os desenvolvedores responsaveis pelo codigo original e futuras modificacoes
devem ser informados na lista a seguir, apos o ultimo, antes a distribuicao do
codigo modificado, informando quais foram as modificacoes realizadas.

Lista de Desenvolvedores:

Desenvolvedor Original: Ronaldo Augusto de Lara Gon�alves
Data da ultima modificacao: 07/06/2026
eMail: ralgonca@gmail.com
Whatsapp: 55(44)99159-2310
Modificacoes realizadas: desenvolvimento do codigo original, composto pelos modulos: deposita(), retira(), mostraBuffer(), trabalha(), produtor(), consumidor() e main().

================================

Aplicacao que simula o problema do produtor consumidor usando um buffer compartilhado (fila circular). O usuario pode definir o tamanho util do buffer, o numero de threads produtoras, o numero de threads consumidoras e o numero de producoes (dados a serem produzidos), que sera igual ao numero de consumos (dados a serem consumidos). Nenhum
controle eh feito com relacao a sincronizacao de variaveis compartilhadas.

Em diferentes situacoes, com poucas ou muitas threadas, com poucas ou muitas producoes, erros aparecem. Os erros podem ser observados quando o programa termina e o buffer ainda informa ter elementos.

Digite o codigo em C a seguir em um editor de texto e salve o arquivo com o
seguinte nome:

prodcons.c

Depois, compile o programa em linha de comando da seguinte forma:

cc -lpthread prodcons.c -o prodcons  {ou use -pthread ao inves de -lpthread}

Corrija os erros de compilacao. Quando a compilacao for bem sucedida, o arquivo
executavel "prodcons" serah criado.


E por fim execute da seguinte forma:

./prodcons

*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define maxBuffer 10000
#define maxNumero 10000
#define maxThread 300

typedef struct {
  int buffer[maxBuffer]; // local de armazenamento circular
  int   in,     // posicao de insercao
        out,    // posicao de retirada
        count,  // quantidade de elementos no buffer
        tam;    // tamanho util do buffer
  pthread_mutex_t mutex;
} tBuffer;

tBuffer buffer;

pthread_mutex_t mutex_produtor;
pthread_mutex_t mutex_consumidor;


int nProd, // quantidade de dados a serem fabricados (producoes)
    nCons, // quantidade de dados a serem consumidos (consumos),
           // que nesta implementacao eh igual ao numero de producoes
    ntp,   // numero de threads produtoras
    ntc;   // numero de threads consumidoras

// inicializa a estrutura do buffer
void criaBuffer(int tam)
{
    buffer.in=-1;
    buffer.out=-1;
    buffer.count=0;
    buffer.tam=tam;
    pthread_mutex_init(&buffer.mutex, NULL);
    pthread_mutex_init(&mutex_produtor, NULL);
    pthread_mutex_init(&mutex_consumidor, NULL);
}

// deposita o dado no buffer
int deposita(int dado)
{
  pthread_mutex_lock(&buffer.mutex);
  if (buffer.count!=buffer.tam)
  {
    buffer.in=(buffer.in+1)%(buffer.tam);
    buffer.buffer[buffer.in]=dado;
    buffer.count++;
    pthread_mutex_unlock(&buffer.mutex);
    return (1);
  }
  else{
    pthread_mutex_unlock(&buffer.mutex);
    return (0);
  }
  
  
}

// retira o dado do buffer
int retira(int *dado)
{
  pthread_mutex_lock(&buffer.mutex);
  if (buffer.count!=0)
  {
    buffer.out=(buffer.out+1)%(buffer.tam);
    *dado=buffer.buffer[buffer.out];
    buffer.count--;
    pthread_mutex_unlock(&buffer.mutex);
    return (1);
  }
  else {
    pthread_mutex_unlock(&buffer.mutex);
    return (0);
  }
  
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
*/
  srand(time(NULL));
  n = 1000+(rand()%1000);
  m = 5000+(rand()%5000);
  soma = rand();
  for (i=0; i<n; i++)
    {   soma=((soma+(i*2)/2))*(rand()/soma);
        for (j=0; j<m; j++)
            soma=soma-rand()+soma;
    }
}

// codigo da thread produtora
void *produtor(void *ptr)
{ int *id, dado, sinal;
  int nProd_aux;
  id=(int *)ptr;

  

  while (1){
    pthread_mutex_lock(&mutex_produtor);
    if (nProd <= 0){
      pthread_mutex_unlock(&mutex_produtor);
      break;
    }
    else {
      nProd--;
      nProd_aux = nProd;
      pthread_mutex_unlock(&mutex_produtor);
      printf("\nProdutor %d: vai produzir um dado",*id);
      trabalha();

      

      // produz um dado positivo ou negativo aleatoriamente
      dado=rand()%maxNumero;
      sinal=(rand()%2)*2-1;
      dado=sinal*dado;

      printf("\nProdutor %d: produziu o dado %d", *id, dado);

      
      if (deposita(dado))
      {
        printf("\nProdutor %d: depositou o dado %d", *id, dado);
        
        if (nProd_aux == 0)
          printf("\nProdutor %d: Producoes Finalizadas!!!", *id);
      }
      else {
        pthread_mutex_lock(&mutex_produtor);
        nProd ++;
        nProd_aux = nProd;
        pthread_mutex_unlock(&mutex_produtor);
        printf("\nProdutor %d: Nao depositou!", *id);
      }
      printf("\nProdutor %d: numero de producoes = %d", *id, nProd_aux);
    }
  }
  

}

// codigo da thread consumidora
void *consumidor(void *ptr)
{ int *id,i,dado;
  int nCons_aux;
  id=(int *)ptr;

  while(1){

    pthread_mutex_lock(&mutex_consumidor);
    if (nCons <= 0){
      pthread_mutex_unlock(&mutex_consumidor);
      break;
    }
    else
    {
      nCons--;
      nCons_aux = nCons;
      pthread_mutex_unlock(&mutex_consumidor);
      printf("\nConsumidor %d: vai consumir um dado",*id);
      trabalha();

      

      
      if (retira(&dado))
      {
        printf("\nConsumidor %d: consumiu o dado %d",*id,dado);
        
        if (nCons_aux == 0)
          printf ("\nConsumidor %d: Consumos Finalizados!!!",*id);
      }
      else {
        pthread_mutex_lock(&mutex_consumidor);
        nCons++;
        nCons_aux = nCons;
        pthread_mutex_unlock(&mutex_consumidor);
        printf ("\nConsumidor %d: Nao consumiu!",*id);
      }
      printf("\nConsumidor %d: numero de consumos = %d", *id, nCons_aux);
    }
  }
}

// codigo da thread primaria, principal
int main()
{ pthread_t tProd[maxThread], tCons[maxThread];
  int iretProd[maxThread], iretCons[maxThread],
      tp[maxThread], tc[maxThread], resp,
      i, pindex, cindex, tam;
  srand(time(NULL));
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
    pthread_mutex_destroy(&buffer.mutex);
    pthread_mutex_destroy(&mutex_produtor);
    pthread_mutex_destroy(&mutex_consumidor);
    printf("\nDeseja Nova Execucao, <1>Sim <2>Nao? => ");
    scanf("%d",&resp);

  } while (resp==1);

  return 0;
}

/*

Desafio: remover as inconsistencias no buffer e nos contadores
usando mutex. Descubra quais sao as variaveis compartilhadas e
quais sao as regioes criticas. Declare e use mutex para resolver
este compartilhamento e assim remover os problemas.

Observe os seguintes tipos e funcoes que podem ser usados:

    pthread_mutex_t
    = PTHREAD_MUTEX_INITIALIZER
    pthread_mutex_init(&)
    pthread_mutex_lock(&)
    pthread_mutex_unlock(&)
*/
