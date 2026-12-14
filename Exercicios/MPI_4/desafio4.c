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
// #include <windows.h> //para usar Sleep

int *matriz_A;
int *matriz_B;
int *matriz_C;
int a, b, c, d;
int n = 1;

int *gerar_vetor(int n)
{

  int *vetor_aleatorio = (int *)malloc(sizeof(int) * n);
  printf("\nVetor formado: ");
  int a;
  for (int i = 0; i < n; i++)
  {
    a = rand() % 1000;
    printf(" %d ", a);
    vetor_aleatorio[i] = a;
  }
  printf("\n");
  return vetor_aleatorio;
}

int *gerar_matriz(int m, int n)
{

  int *matriz = (int *)malloc(sizeof(int) * m * n);
  int a;
  for (int i = 0; i < m; i++)
  {

    for (int j = 0; j < n; j++)
    {
      a = rand() % 10;
      printf(" %d ", a);
      matriz[i * n + j] = a;
    }
    printf("\n");
  }
  return matriz;
}

int *multiplicacao_matriz_parcial(int *parcela_matriz_A, int *matriz_B, int m)
{

  int *parcela_matriz_final = (int *)malloc(m * d * sizeof(int));

  for (int i = 0; i < m; i++)
  {

    for (int j = 0; j < d; j++)
    {
      parcela_matriz_final[i * d + j] = 0;

      for (int k = 0; k < b; k++)
      {
        parcela_matriz_final[i * d + j] += parcela_matriz_A[i * b + k] * matriz_B[d * k + j];
      }
      printf(" %d ", parcela_matriz_final[i * d + j]);
    }
    printf("\n");
  }
  return parcela_matriz_final;
}

int main(int argc, char *argv[])
{

  int id, np, inicio, final, valor_rec, valor_env, tag = 1, soma_global = 0, soma_local = 0;
  float media_global;

  srand(time(NULL));
  a = atoi(argv[1]);
  b = atoi(argv[2]);
  c = atoi(argv[3]);
  d = atoi(argv[4]);

  

 
  MPI_Status st;
  MPI_Init(&argc, &argv);
  MPI_Comm_rank(MPI_COMM_WORLD, &id);
  MPI_Comm_size(MPI_COMM_WORLD, &np);
  int divisao = a / np;
  int resto = a % np;
  while (n == 1){

  
  


  if (id == 0)
  {

    printf("\n Matriz A sendo gerada: \n");
    matriz_A = gerar_matriz(a, b);
    printf("\nMatriz B sendo gerada: \n");
    matriz_B = gerar_matriz(c, d);

    matriz_C = (int *) malloc(sizeof(int) * a * d);

    for (int i = 1; i < np; i++)
    {
      if (i < resto)
      {

        inicio = i * divisao + i;
        final = (i + 1) * divisao + i + 1;
      }
      else
      {
        inicio = i * divisao + resto;
        final = (i + 1) * divisao + resto;
      }

      int diferenca = final - inicio;
      int *matriz_recv = (int*) malloc(sizeof(int) * diferenca * d);
      MPI_Send(&matriz_A[inicio * b], diferenca * b, MPI_INT, i, tag, MPI_COMM_WORLD);
      MPI_Send(matriz_B, c * d, MPI_INT, i, tag, MPI_COMM_WORLD);
      MPI_Recv(matriz_recv, diferenca * d, MPI_INT, i, tag, MPI_COMM_WORLD, &st);

      for (int j = 0; j < diferenca; j++)
      {
        for (int k = 0; k < d; k++)
        {
          matriz_C[inicio * d + (j * d + k)] = matriz_recv[j * d + k];
        }
      }
      free(matriz_recv);
    }

    int quant_linha = divisao;
    if (resto > 0)
    {
      quant_linha++;
    }

    printf("\nProcesso 0 gerando matriz parcial:\n");
    int *matriz_auxiliar = multiplicacao_matriz_parcial(matriz_A, matriz_B, quant_linha);
    
    for (int i = 0; i < quant_linha; i++)
      for (int j = 0; j < d; j++){
    {

      matriz_C[i*d + j] = matriz_auxiliar[i*d + j];
      
    }
   
  }

    printf("\nMatriz final gerada pela multiplicacao de A e B: \n");
    for (int i = 0; i < a; i++)
    {
      for (int j = 0; j < d; j++)
      {
        printf(" %d ", matriz_C[i * d + j]);
      }
      printf("\n");
    }

  free(matriz_A);
  free(matriz_B);
  free(matriz_C);
  free(matriz_auxiliar);

  
  printf("\nDigite 1 se deseja executar de novo com outros valores de matriz: ");
  fflush(stdout);
  
  scanf("%d", &n);
  
  printf("\n");
  }

  else
  {

    if (id < resto)
    {

      inicio = id * divisao + id;
      final = (id + 1) * divisao + id + 1;
    }
    else
    {
      inicio = id * divisao + resto;
      final = (id + 1) * divisao + resto;
    }
    int diferenca = final - inicio;
    int *matriz_recv = (int *) malloc(sizeof(int) * diferenca * b);
    int *matriz_B = (int *) malloc(sizeof(int) * c * d);
    MPI_Recv(matriz_recv, diferenca * b, MPI_INT, 0, tag, MPI_COMM_WORLD, &st);
    MPI_Recv(matriz_B, c * d, MPI_INT, 0, tag, MPI_COMM_WORLD, &st);

    printf("\nProcesso %d gerando matriz parcial: \n", id);
    int *matriz_auxiliar = multiplicacao_matriz_parcial(matriz_recv, matriz_B, diferenca);

    MPI_Send(matriz_auxiliar, diferenca * d, MPI_INT, 0, tag, MPI_COMM_WORLD);
    fflush(stdout);
    free(matriz_recv);
    free(matriz_B);
    free(matriz_auxiliar);
  }
  
  
  
  MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
  
  
}

  MPI_Finalize();
  return 0;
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
