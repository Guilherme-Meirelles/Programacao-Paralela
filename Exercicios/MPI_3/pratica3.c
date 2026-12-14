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
#include <unistd.h> //para usar sleep
#include <mpi.h>
//#include <windows.h> //para usar Sleep

void tempo(int n){
int i,j,k;

  for (i=0; i<n; i++)
    for (j=0;j<n; j++)
      for (k=0;k<n; k++);
}

int main(int argc, char *argv[])
{ int id, np,i, valor_env, valor_rec, tag=1,rodada;

  MPI_Status st;
  MPI_Init(&argc,&argv);
  MPI_Comm_rank(MPI_COMM_WORLD,&id);
  MPI_Comm_size(MPI_COMM_WORLD,&np);

  if (id==0)
    printf("\nNumero de Processos = %d\n",np);

  rodada=0;
  if(id==0)
  {
    do
    {
      rodada++;
      printf("\nProcesso = %d Rodada = %d\n", id, rodada);
      valor_env=100;
      MPI_Send(&valor_env,1,MPI_INT,1,tag, MPI_COMM_WORLD);
      MPI_Recv(&valor_rec,1,MPI_INT,np-1,tag, MPI_COMM_WORLD,&st);
      printf("Processo %d enviou %d e recebeu %d\n",id,valor_env,valor_rec);

      fflush(stdout);
      sleep(1); //no Linux, 1 por segundo, usando <unistd.h>
      //Sleep(1000); //no Windows, 1000 por segundo, usando <windows.h>
      //tempo(200);
    } while (1);
  }
  else
  {
    do
    {
      rodada++;
      printf("\nProcesso = %d Rodada = %d\n", id, rodada);
      valor_env=100*(id+1);
      MPI_Recv(&valor_rec,1,MPI_INT,id-1,tag,MPI_COMM_WORLD,&st);
      MPI_Send(&valor_env,1,MPI_INT,((id+1)%np),tag, MPI_COMM_WORLD);
      printf("Processo %d recebeu %d e enviou %d\n",id,valor_rec,valor_env);

      fflush(stdout);
      sleep(1); //no Linux, 1 por segundo, usando <unistd.h>
      //Sleep(1000); //no Windows, 1000 por segundo, usando <windows.h>
      //tempo(200);
    } while (1);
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
