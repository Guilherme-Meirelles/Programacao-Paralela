/*

MPI: Pratica 04: Solução do desafio da pratica 03: Circulando inteiros em anel entre n processos.

Salve este arquivo com o nome pratica04.c

Compile-o em um terminal pela linha de comando, da seguinte forma:

>mpicc pratica04.c -o pratica04 <enter>

Depois execute-o pela linha de comando, da seguinte forma:

>mpirun -np 5 ./pratica04 <enter>

Atenção: talvez seja necessario utilizar a opção --oversubscribe na
linha de comando do mpirun para permitir executar mais processos doque
o numero de cores/processadores.

Analise o codigo e a execucao. Teste diferentes numeros de processos.

*/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> //para usar sleep
#include <time.h>

#include <mpi.h>
//#include <windows.h> //para usar Sleep

int* gerar_vetor(int n){

    int* vetor_aleatorio = (int *) malloc(sizeof(int) * n);
    printf("\nVetor formado: ");
    int a;
    for (int i = 0; i < n; i++){
        a = rand() % 1000;
        printf(" %d ", a);
        vetor_aleatorio[i] = a;
    }
    printf("\n");
    return vetor_aleatorio;
}

int main(int argc, char *argv[]){

  int* vetor;
   int id, np, inicio, final,  valor_rec,valor_env, tag=1, soma_global = 0, soma_local = 0;
   float media_global;
    
    MPI_Status st;
    MPI_Init(&argc,&argv);
    MPI_Comm_rank(MPI_COMM_WORLD,&id);
    MPI_Comm_size(MPI_COMM_WORLD,&np);

    srand(time(NULL));
    int quant = atoi(argv[1]);
    int divisao = quant/np;
      
    int resto = quant % np;
    
    if (id == 0){
      
      vetor = gerar_vetor(quant);
      
      for (int i = 1; i < np; i++){
        if (i < resto){

          inicio = i * divisao + i;
          final = (i + 1) * divisao + 1;
        }
        else {
          inicio = i * divisao + resto;
          final = (i + 1) * divisao + resto;
        }
        
        int diferenca = final - inicio;
        int vetor_envio[diferenca];
        for (int j = 0; j < diferenca; j++){
          vetor_envio[j] = vetor[inicio+j];
        }
      MPI_Send(&vetor_envio, diferenca, MPI_INT, i, tag, MPI_COMM_WORLD);
      MPI_Recv(&valor_rec, 1, MPI_INT, i, tag, MPI_COMM_WORLD, &st);
      soma_global += valor_rec;
      }

      int elem_local = divisao;
      if (resto > 0){
        elem_local++;
      }
      
      for (int i = 0; i < elem_local; i++){
        soma_local += vetor[i];
      }
      printf("\nSoma local processo 0: %d\n", soma_local);
      soma_global += soma_local;
      media_global = (float) soma_global / quant;
      printf("\nSoma global do vetor: %d. Media global do vetor: %f\n", soma_global, media_global);
    }

    else{
      
        if (id < resto){

          inicio = id * divisao + id;
          final = (id + 1) * divisao + id + 1;
        }
        else {
          inicio = id * divisao + resto;
          final = (id + 1) * divisao + resto;
        }
        int diferenca = final - inicio;
        int vetor_recv[diferenca];
        MPI_Recv(&vetor_recv,diferenca,MPI_INT,0,tag,MPI_COMM_WORLD,&st);
        
        for (int j = 0; j < diferenca; j++){
          soma_local += vetor_recv[j];
        }
      printf("\nSoma local do processo %d: %d\n", id, soma_local);
      MPI_Send(&soma_local,1,MPI_INT,0,tag, MPI_COMM_WORLD);
    }
  

    MPI_Finalize();

    return 0;

}


/*

Desafio: calcular a media dos elementos de um vetor de inteiros da seguinte
forma: o processo 0 gera aleatoriamente os elementos de um vetor, de acordo com
o tamanho fornecido pelo usuário, e envia segmentos deste vetor para os demais
processos, ficando com um segmento pra si tambem; cada processo calcula a soma
dos elementos da sua parte e envia o resultado para o processo 0, que calcula a
soma total e a media, mostrando na tela. Considere que o tamanho do vetor pode
nao ser multiplo do numero de processos.

*/
