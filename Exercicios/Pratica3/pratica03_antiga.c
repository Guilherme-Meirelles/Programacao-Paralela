/*
Pratica 03b: resolve desafio 02 da pratica 02: soma vetor com k threads

===========
Experimento
===========

Digite o codigo em C a seguir em um editor de texto e salve o arquivo com o seguinte nome:

pratica03b.c

Depois, compile o programa em linha de comando do Linux, da seguinte forma:

cc -lpthread pratica03b.c -o pratica03b

ATENCAO: dependendo da distribuicao Linux, eh possivel que a biblioteca de threads tenha outra forma de chamada, como por exemplo, pthread, sem o 'l' de library. Nesse caso, use apenas -pthread ao inves de  -lpthread.

Corrija os erros de compilacao. Quando a compilacao for bem sucedida, o arquivo executavel "pratica03b" serah criado.

Entao, execute no Linux com a seguinte linha de comando:

./pratica03b

*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>





typedef struct tipoPack {
    int tid,
        ini,
        fim,
        
} tipoPack;

void *somaVetor(void *ptr);

int *fatorial_parcial(void *ptr);
/*
void geraVetor(int *v, int tam)
{   int i;

    somaSeq=0;
    for (i=0; i<tam;i++){
        v[i]=rand()%maxNum;
        somaSeq=somaSeq+v[i];
    }

}
*/
/*
void mostraVetor(int *v, int tam)
{   int i;

    printf("\nVetor Gerado:\n");
    for (i=0; i<tam-1;i++)
        printf("%d, ",v[i]);
    printf("%d\n",v[tam-1]);

}
*/
void main(void)
{
    pthread_t* threads;
    int  n, k, faixa, fatorial_final,ini, fim, i;
    int* retSt;
    tipoPack* pack;
    //ou int *somaParcial[maxThread];

    srand(time(NULL));

    printf("\nFATORIAL!\n");

    printf("\nDigite o número do fatorial a ser encontrado => ");
    scanf("%d",&n);

    printf("\nDigite o numero de threads auxiliares => ");
    scanf("%d",&k);

    threads = (pthread_t*) malloc(k * sizeof(pthread_t));
    retSt = (int*) malloc(k * sizeof(int));
    pack = (tipoPack*) malloc(k * sizeof(tipoPack));

    faixa=n/k;

    printf("\nFaixa = %d\n",faixa);

    //geraVetor(vetor, n);
    //mostraVetor(vetor, n);

    for (i=0; i< k; i++){
        pack[i].tid= i + 1;
        pack[i].ini=i*faixa + 1;
    }
    printf("\nThread main: Vou multiplicar os fatoriais parciais.");

    
    fatorial_final = 1;
    int* a[k];
    for (i=0; i<k; i++){
        pthread_join(threads[i], &a[i]);
        fatorial_final *= *a[i];
        printf("Resultado do retSt %d: %d\n", i+1, *a[i]);

        /*
        ou
        pack[i].fim=(i+1)*faixa;
        pack[i].resultado=1;
        retSt[i] = pthread_create(&threads[i], NULL, fatorial_parcial, (void*) &pack[i]);
    }

    printf("\nThread main: Vou multiplicar os fatoriais parciais.");

    
    fatorial_final = 1;
    int a = 0;
    for (i=0; i<k; i++){
        a = pthread_join(threads[i], NULL);
        fatorial_final *= pack[i].resultado;
        printf("Resultado do retSt %d: %d\n", i+1, retSt[i]);

        /*
        ou
        pthread_join(thread[i-1], (void*)&(somaParcial[i-1]));
        somaParesultado;rTotal=somaParTotal+(*somaParcial[i-1]);
        */
    }

    printf("\nTodas as threads ja finalizaram e o fatorial esta pronta!\n");

    printf("\nFatorial Total: Paralela = %d\n", fatorial_final);

}
/*
void *somaVetor(void *ptr)
{
     int pos;
     tipoPack *pack;

     pack = (tipoPack *) ptr;
     printf("\nThread %d: Vou somar a minha parte do vetor: de %d a %d\n", pack->tid, pack->ini, pack->fim);

     for (pos=pack->ini; pos<=pack->fim;pos++)
        pack->soma=pack->soma+vetor[pos];

     printf("\nThread %d: soma parcial = %d\n", pack->tid,pack->soma);

     //ou return (void*)&(pack->soma) ou pthread_exit((void*)&(pack->soma));
}
*/
int *fatorial_parcial(void *ptr){

    int pos;
    tipoPack *pack;
    pack = (tipoPack *) ptr;
    printf("\nThread %d: Vou multiplicar minha parte do fatorial: de %d a %d\n", pacreturn (void*)&(pack->soma)k->tid, pack->ini, pack->fim);
    
    for (pos=pack->ini; pos<=pack->fim; pos++){
        pack->resultado *= pos;
    }
    printf("\nThread %d: multiplicacao parcial = %d\n", pack->tid,pack->resultado);
    return (void*)&(pack->resultado);
    //pthread_exit((void*)&(pack->resultado));

}

/*

========
Desafio: Calcular fatorial usando k threads trabalhando em conjunto com a thread
principal,que tamb�m deve ajudar no c�lculo. Cada thread calcula o seu intervalo de fatorial e no final, a thread main() ira calcula a "fatorial" total por meio de uma multiplicacao de todas as fatoriais individuais.

Por exemplo, 10! (fatorial de 10) eh calculada da seguinte forma:

10!=10*9*8*7*6*5*4*3*2*1

ou ainda

 = (10*9*8*7)*(6*5*4)*(3*2*1)

assim, nesse exemplo, poderiamos dividir o calculo da fatorial entre 3 threads,
cada uma calculando uma parte diferente da fatorial total, por exemplo, a thread 1
calcula o produto 10*9*8*7, a threads 2 calcula 6*5*4 e a thread 3 calcula 3*2*1 e
ao final multiplicamos todos os valores parciais em um unico produto.

A thread principal tambem deve calcular uma parte.

O tamanho da fatorial pode n�o ser multiplo do n�mero de threads, mas a carga de
trabalho (faixa de atua��o) entre as threads n�o pode divergir em mais do que 1.
Isso significa que a sobra de trabalho deve ser ainda distribuida entre as threads.

O usu�rio fornece n e k e cada thread deve mostrar a faixa da fatorial que estiver calculando.

Aten��o: o retorno do calculo de cada thread deve ser via return, e cada thread deve
alocar memoria localmente (malloc) para armazenar esse calculo. As threads n�o devem
armazenar o resultado em vari�veis globais e nem dentro do pacote. N�o se esquece de liberar a mem�ria alocada.

*/