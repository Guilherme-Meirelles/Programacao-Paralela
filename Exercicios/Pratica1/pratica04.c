#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct{
        int id;
        int *vetor;
    }estrutura;

void *funcaoImprimeMensagem( void *ptr );

void *identificador_thread( void *ptr );

void main(void)
{
    pthread_t thread1, thread2, thread3;
    
    /*
    char mensagem1[16] = "\nSou a thread 1";
    char mensagem2[16] = "\nSou a thread 2";
    char mensagem3[16] = "\nSou a thread 3";
    */
    int id1 = 1;
    int id2 = 2;
    int id3 = 3;

    /*
    Para passar o valor do id da thread e vetor, criou-se uma estrutura que engloba os dois atributos. 
    Utilizou-se uma estrutura para cada thread, com cada estrutura contendo o id da thread e vetor passado por referência
    */
    int vetor[3000];
    estrutura id1_thread ={1, vetor};
    estrutura id2_thread = {2, vetor};
    estrutura id3_thread = {3, vetor};

    int  iret1, iret2, iret3;

    /* Cria 3 threads independentes e ambas executarao a mesma funcao
       com argumentos diferentes */
    
    iret1 = pthread_create(&thread1, NULL, identificador_thread, (void*) &id1_thread);
    //printf("\nEndereco da thread : %d\n", pthread_self());

    iret2 = pthread_create(&thread2, NULL, identificador_thread, (void*) &id2_thread);
    
    iret3 = pthread_create(&thread3, NULL, identificador_thread, (void*) &id3_thread);
    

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

    printf("\nAmbas as threads 1, 2 e 3 ja finalizaram e agora eu (o main) finalizarei...\n");
    print("\n Resultado do vetor com valores adicionados pelas threads: \n");
    for (int i = 0; i < 3000; i++){
    
        printf("%d ", vetor[i]);
    }
    exit(0);
}

void *funcaoImprimeMensagem(void *ptr )
{
     char *mensagem;
  int identificador;   mensagem = (char *) ptr;
     printf("%s \n", mensagem);
}

void *identificador_thread(void *ptr){

    estrutura *id_vetor = (estrutura *) ptr; // indica a estrutura por trás do ponteiro a fim de edita-la
    int id = id_vetor->id;
    for (int i = (id - 1) * 1000; i < (id * 1000); i++){
        id_vetor->vetor[i] = id;
    }
    
    printf("Id da thread executada: %d \n", id_vetor->id); // Indica que a função executada por devida thread foi finalizada.
    
}