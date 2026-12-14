/*

MPI: Pratica 05: Solucao do desafio da pratica 04. Calculo da media de um vetor de inteiros,
distribuido entre os processos remotos. O processo 0 (gerente) gera um vetor
aleatoriamente, de tamanho aleatorio, nao necessariamente multiplo do numero de processos,
e envia as partes proporcionais para os processos servidores remotos (operarios). Cada
processo operario calcula a soma dos respectivos elementos e a retorna para o processo gerente
que junta e calcula as soma e media final. O processo gerente eh o coordenador e os demais
sao servidores. O processo gerente tambem calcula a soma de uma parte do vetor. O resultado
paralelo eh comprarado com o resulçtado sequencial calculado pelo processo gerente.

Salve este arquivo com o nome pratica05.c

Compile-o em um terminal pela linha de comando, da seguinte forma:

>mpicc pratica05.c -o pratica05 <enter>

Depois execute-o pela linha de comando, da seguinte forma:

>mpirun -np 8 ./pratica05 <enter>

Atenção: talvez seja necessario utilizar a opção --oversubscribe na
linha de comando do mpirun para permitir executar mais processos doque
o numero de cores/processadores.

Analise o codigo e a execucao. Teste diferentes numeros de processos.

*/

#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include <mpi.h>

typedef int *tipoVetor;
double medSeq=0.0;

tipoVetor A;

tipoVetor geraVetor(int tam)
{ int i;
  tipoVetor A;

  A=malloc(tam*sizeof(int));

  srand(time(NULL));

  printf("\nGerando o vetor ...\n");

  for (i=0; i<tam; i++)
  {
    A[i]=rand()%10;
    printf("%d, ", A[i]);
    medSeq=medSeq+A[i];
  }

  medSeq=medSeq/tam;

  return A;

}

void main(int argc, char *argv[])
{ int id, np, i, tag=1, ini, dest, fatia, quant, sobra, tamVet;
  double somaT=0.0, somaP=0.0, media=0.0;

  MPI_Status st;
  MPI_Init(&argc,&argv);
  MPI_Comm_rank(MPI_COMM_WORLD,&id);
  MPI_Comm_size(MPI_COMM_WORLD,&np);


  if(id==0) //processo gerente
  {
    printf("\nProcesso Gerente: %d\n", id);

    printf("\nAplicacao de Calculo da Media Vetorial Distribuida\n\n");
    printf("\nNumero de Processos: %d\n",np);
    printf("\nDigite o tamanho do vetor => ");
    fflush(stdout); //para descarregar os printfs parados na fila de impressao


    scanf("%d", &tamVet);

    A=geraVetor(tamVet);

    printf("\nMedia Sequencial para Conferencia = %.2f\n", medSeq);
    fflush(stdout); //para descarregar os printfs parados na fila de impressao

    MPI_Barrier(MPI_COMM_WORLD);

    fatia=tamVet/np;
    sobra=tamVet%np;
    ini = 0;

    for (dest=1; dest<np; dest++)
    {
       quant=fatia;
       if (sobra>0)
       {
         quant++;
         sobra--;
       }

       printf("\nGerente: Enviando parte do vetor para o processo %d\n",dest);
       fflush(stdout); //para descarregar os printfs parados na fila de impressao

       MPI_Send(&quant,1,MPI_INT,dest,tag, MPI_COMM_WORLD);
       MPI_Send(&A[ini],quant,MPI_INT,dest,tag, MPI_COMM_WORLD);

       ini=ini+quant;

    }

    for (i=ini; i<tamVet; i++)
      somaT=somaT+A[i];

    for (dest=1; dest<np; dest++)
    {
      printf("\nGerente: Recebendo soma parcial do processo %d\n",dest);
      fflush(stdout); //para descarregar os printfs parados na fila de impressao

      MPI_Recv(&somaP,1,MPI_DOUBLE,dest,tag, MPI_COMM_WORLD,&st);
      somaT=somaT+somaP;
    }

    media=somaT/tamVet;

    printf("\nMEDIA PARALELA = %.2f\n\n",media);
    fflush(stdout); //para descarregar os printfs parados na fila de impressao

  }
  else //processo operario
  {
      MPI_Barrier(MPI_COMM_WORLD);

      printf("\nOperario %d: recebendo parte do vetor do processo gerente\n", id);
      fflush(stdout); //para descarregar os printfs parados na fila de impressao

      MPI_Recv(&quant,1,MPI_INT,0,tag, MPI_COMM_WORLD,&st);

      A=malloc(quant*sizeof(int));

      MPI_Recv(A,quant,MPI_INT,0,tag, MPI_COMM_WORLD,&st);

      for (i=0; i<quant; i++)
        somaP=somaP+A[i];

     // printf("\nServidor %d: enviando soma parcial ao processo gerente", id);
      MPI_Send(&somaP,1,MPI_DOUBLE,0,tag, MPI_COMM_WORLD);

  }

  MPI_Finalize();

}

/* Desafio: Calcular o produto matricial A(mxn)*B(n,p)=C(m,p). Sabe-se que a multiplicacao
matricial eh realizada multiplicando cada linha da matriz A por todas as colunas da matriz B.

Cada processo (incluindo o 0) se responsabiliza pela multiplicacao de uma ou mais linhas de
A por  todas as colunas de B, gerando linhas da matriz C. O processo 0 faz a geração
aleatoria das matrizes A e B, de  acordo com as dimensoes fornecidas pelo usuario na linha
de comando. Depois, divide igualmente as linhas de A entre os processos cooperantes,
enviando cada linha ao respectivo processo responsavel. O processo 0 tambem envia a matriz
B para todos os processos cooperantes. O processo 0 tambem se responsabiliza pela
multiplicacao da sua parte.

Ao final, o processo 0 recebe dos processos cooperantes os resultados das linhas geradas
da matriz C, monta a matriz resultante e mostra o resultado final.

As dimensoes das matrizes A e B (numero de linhas, numero de colunas) devem ser informadas
na linha de comando (argc, argv).

O programa deve permitir a reexecucao do codigo para o mesmo numero de processos e dimensoes.

*/
