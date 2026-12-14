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
#include <pthread.h>

char mensagem[3][16] = {"\nSou a thread 1","\nSou a thread 2","\nSou a thread 3"};

int vetor[3000];

void *funcaoImprimeMensagem( void *ptr );

void main(void)
{
    pthread_t thread1, thread2, thread3;
    int  iret1, iret2, iret3, tid1, tid2, tid3, i;

    /* Cria 3 threads independentes e ambas executarao a mesma funcao
       com argumentos diferentes */

    tid1=1;
    iret1 = pthread_create(&thread1, NULL, funcaoImprimeMensagem, (void*) &tid1);

    tid2=2;
    iret2 = pthread_create(&thread2, NULL, funcaoImprimeMensagem, (void*) &tid2);

    tid3=3;
    iret3 = pthread_create(&thread3, NULL, funcaoImprimeMensagem, (void*) &tid3);

    printf("\nCriacao da thread 1 retornou: %d\n",iret1);
    printf("\nCriacao da thread 2 retornou: %d\n",iret2);
    printf("\nCriacao da thread 3 retornou: %d\n",iret3);

    /* Espera as threads completarem para entao continuar, para nao
       correr o risco de terminar o programa principal antes das
       threads terminarem. O termino do processo causa forcadamente
       o termino de suas tarefas */

    pthread_join(thread1, NULL);
    pthread_join(thread2, NULL);
    pthread_join(thread3, NULL);

    printf("\nAmbas as threads 1, 2 e 3 ja finalizaram e o vetor esta pronto\n");

    printf("\nVetor Inicializado: ");
    for (i=0; i<3000; i++)
        printf("%d, ",vetor[i]);
    exit(0);
}

void *funcaoImprimeMensagem(void *ptr )
{
     int *tid, pos;
     tid = (int *) ptr;
     printf("\n%s\n",mensagem[*tid-1]);

     for (pos=(*tid-1)*1000; pos<(*tid)*1000;pos++)
        vetor[pos]=*tid;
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