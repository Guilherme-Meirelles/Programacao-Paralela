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

char mensagem[3][16] = {"\nSou a thread 1","\nSou a thread 2","\nSou a thread 3"};

int* vetor;

void *funcaoImprimeMensagem( void *ptr );

void preencher_vetor(int n);

void *somar_vetor( void *ptr);

typedef struct {
    int id;
    int n;
    int soma_final;
}estrutura;

void main(void)
{
    srand(time(NULL));
    pthread_t thread1, thread2;
    int  iret1, iret2;

    int n;
    
    printf("\nDigite o tamanho do vetor: ");
    scanf("%d",&n);
    printf("\n");
    preencher_vetor(n);
    
    for (int i = 0; i < n; i++){
        printf("%d ", vetor[i]);
    }
    
    estrutura id1 = {1, n, 0};
    estrutura id2 = {2, n, 0};

    /*
    Cria 3 threads independentes e ambas executarao a mesma funcao
       com argumentos diferentes 
    */
    
    iret1 = pthread_create(&thread1, NULL, somar_vetor, (void*) &id1);

    iret2 = pthread_create(&thread2, NULL, somar_vetor, (void*) &id2);

    
    printf("\nCriacao da thread 1 retornou: %d\n",iret1);
    printf("\nCriacao da thread 2 retornou: %d\n",iret2);
    
    /*
     Espera as threads completarem para entao continuar, para nao
       correr o risco de terminar o programa principal antes das
       threads terminarem. O termino do processo causa forcadamente
       o termino de suas tarefas 
    */
    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    

    printf("\nAmbas as threads 1 e 2 ja finalizaram e o vetor esta pronto\n");

    printf("\nResultado da soma da primeira thread: %d\n",id1.soma_final);
    printf("\nResultado da soma da segunda thread: %d\n",id2.soma_final);

    exit(0);
}

void *funcaoImprimeMensagem(void *ptr )
{
    
}

void preencher_vetor(int n){

    vetor = (int *) malloc(n * sizeof(int));
    int valor_aleatorio;

    for (int i = 0; i < n; i++){
        valor_aleatorio = rand() % 10; // Valores entre 0 a 10

        vetor[i] = valor_aleatorio;
    }
}

void *somar_vetor(void *ptr){

    estrutura *id_thread;
    id_thread = (estrutura *)ptr;
    int inicio = id_thread->n - (id_thread->n / id_thread->id);
    int fim = id_thread->n / (3 - id_thread->id);
    if (id_thread->n % 2 == 1)
        fim++;
    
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