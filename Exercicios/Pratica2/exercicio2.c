/*
Pratica 02: resolve desafio da pratica 01: criar 3 threads e inicializa vetor

===========
Experimento
===========

Digite o codigo em C a seguir em um editor de texto e salve o arquivo com o seguinte nome:

pratica02.c

Depois, compile o programa em linha de comando do Linux, da seguinte forma:

cc -lpthread pratica02.c -o pratica02

ATENCAO: dependendo da distribuicao Linux, eh possivel que a biblioteca de threads tenha outra forma de chamada, como por exemplo, pthread, sem o 'l' de library. Nesse caso, use apenas -pthread ao inves de  -lpthread.

Corrija os erros de compilacao. Quando a compilacao for bem sucedida, o arquivo executavel "pratica02" serah criado.

Entao, execute no Linux com a seguinte linha de comando:

./pratica02

*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <time.h>

typedef struct {
    int id;
    int soma_final;
    
}estrutura;

int* vetor;
pthread_t* vetor_threads;
int* vetor_auxiliar_threads;
estrutura* vetor_de_estrutura;
int n;
int k;

void *funcaoImprimeMensagem( void *ptr );

void preencher_vetor(int n, int valor_limite);

void *somar_vetor( void *ptr);



void main(void)
{
    srand(time(NULL));
    
    int  iret1, iret2, tid1, tid2, i;

    printf("\nDigite a quantidade de threads desejada: ");
    scanf("%d", &k);

    vetor_threads = (pthread_t*) malloc(k * sizeof(pthread_t));
    vetor_auxiliar_threads = (int*) malloc(k * sizeof(int));
    vetor_de_estrutura = (estrutura*) malloc(k * sizeof(estrutura));

    for (int i = 0; i<k; i++){
        pthread_t thread;
        vetor_threads[i] = thread;
        estrutura id_thread = {i+1, 0};
        vetor_de_estrutura[i] = id_thread;

    }
    estrutura thread_main = {k+1, 0};


    int valor_limite;
    printf("\n\nDigite o tamanho do vetor: ");
    scanf("%d",&n);
    
    printf("\n\nDigite o valor máximo de limite de um elemento do vetor:");
    scanf("%d", &valor_limite);
    preencher_vetor(n, valor_limite);

    for (int i = 0; i < k; i++){
        vetor_auxiliar_threads[i] = pthread_create(&vetor_threads[i], NULL, somar_vetor, (void*) &vetor_de_estrutura[i]);
        printf("\nCriacao da thread %d retornou: %d\n",(i+1),vetor_auxiliar_threads[i]);
    }

    for (int i = 0; i < k; i++){
        pthread_join(vetor_threads[i], NULL);
    }
    
    printf("\nVetor originado:\n");
    for (int i = 0; i < n; i++){
        printf("%d ", vetor[i]);
    }
    
    int bloco_soma = n / (k+1);
    int acumulador_soma = 0;
    for (int i = n - bloco_soma; i < n; i++){
        acumulador_soma += vetor[i];
    }
    thread_main.soma_final = acumulador_soma;
    
    printf("\nResultado da soma das threads:\n");
    for (int i = 0; i < k; i++){
        printf("Thread ID: %d. Soma total da thread: %d\n", vetor_de_estrutura[i].id, vetor_de_estrutura[i].soma_final);
    }
    printf("Thread main ID: %d. Soma total da thread: %d\n", thread_main.id, thread_main.soma_final);
    

    exit(0);
}

void *funcaoImprimeMensagem(void *ptr )
{
    
}

void preencher_vetor(int n, int valor_limite){

    vetor = (int *) malloc(n * sizeof(int));
    int valor_aleatorio;

    for (int i = 0; i < n; i++){
        valor_aleatorio = rand() % valor_limite; // Valores entre 0 a 10

        vetor[i] = valor_aleatorio;
    }
}

void *somar_vetor(void *ptr){

    estrutura *id_thread;
    id_thread = (estrutura *)ptr;
    int bloco_de_soma = n / (k+1);
    int inicio = (id_thread->id - 1) * bloco_de_soma;
    int fim = (id_thread->id) * bloco_de_soma;

    int acumulador_soma = 0;
    for (int i = inicio; i < fim; i++){
        acumulador_soma += vetor[i];
    }
    id_thread->soma_final = acumulador_soma;
    

}

/*

========
Desafios 01 e 02: Faça o seguinte programa: O programa principal inicializa um vetor de n
elementos, aleatoriamente. O usuário fornece n. O vetor é mostrado na tela pela thread
principal. Então, main cria 2 threads para somar o vetor. Cada thread soma a metade. A
thread principal mostra o resultado final da somatoria.

Então, faça uma segunda versão: calcule a somatoria criando k threads, sendo k fornecido
pelo usuário. A thread principal também deverá calcular a somatoria de uma parte.
Considere k+1 como um divisor exato de n.


*/