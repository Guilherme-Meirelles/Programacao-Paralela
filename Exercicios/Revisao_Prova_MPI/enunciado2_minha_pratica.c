#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int **A;
int **B;

int** gerar_matriz(int linhas, int colunas, int intervalo_valores)
{
    int** matriz;
    int valor_gerado;
    matriz = (int **)malloc(sizeof(int *) * linhas);
    for (int i = 0; i < linhas; i++)
    {
        matriz[i] = (int *)malloc(sizeof(int) * colunas);
        for (int j = 0; j < colunas; j++)
        {

            valor_gerado = rand() % intervalo_valores;
            printf("%d ", valor_gerado);
            matriz[i][j] = valor_gerado;
        }
        printf("\n");
    }
    return matriz;
}

int *multiplicacao_linhaA_matrizB(int *linha, int linhas_b, int colunas_b)
{

    int *nova_linha = (int *)calloc( colunas_b, sizeof(int));
    for (int i = 0; i < colunas_b; i++)
    {
        for (int j = 0; j < linhas_b; j++)
        {
            nova_linha[i] += linha[j] * B[j][i];
        }
    }
    return nova_linha;
}

int main(int argc, char *argv[])
{

    int id, np;
    int tag = 1;
    MPI_Status st;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &id);
    MPI_Comm_size(MPI_COMM_WORLD, &np);

    int n_linhaA = atoi(argv[1]);
    int n_colunaA_linhaB = atoi(argv[2]);
    int n_colunaB = atoi(argv[3]);

    if (id == 0)
    {
        printf("\nGerando matriz A: \n");
        A = gerar_matriz(n_linhaA, n_colunaA_linhaB, 20);
        printf("\nGerando matriz A: \n");
        B = gerar_matriz(n_colunaA_linhaB, n_colunaB, 20);

        int divisao_por_processo = n_linhaA / np;
        int resto = n_linhaA % np;
        int inicio;
        int fim;
        for (int i = 1; i < np; i++)
        {

            for (int j = 0; j < n_colunaA_linhaB; j++)
            {

                MPI_Send(B[j], n_colunaB, MPI_INT, i, tag, MPI_COMM_WORLD);
            }

            if (i < resto)
            {
                inicio = i * divisao_por_processo + i;
                fim = (i + 1) * divisao_por_processo + i + 1;
            }
            else
            {
                inicio = i * divisao_por_processo + resto;
                fim = (i + 1) * divisao_por_processo + resto;
            }
            for (int j = inicio; j < fim; j++)
            {
                MPI_Send(A[j], n_colunaA_linhaB, MPI_INT, i, tag, MPI_COMM_WORLD);
            }
        }
        int **C = (int **)malloc(sizeof(int *) * n_linhaA);
        

        inicio = 0;
        fim = divisao_por_processo;

        if (id < resto)
        {
            fim++;
        }
        for (int i = 0; i < fim; i++)
        {
            C[i] = multiplicacao_linhaA_matrizB(A[i], n_colunaA_linhaB, n_colunaB);
        }

        for (int i = 1; i < np; i++){
            if (i < resto)
            {
                inicio = i * divisao_por_processo + i;
                fim = (i + 1) * divisao_por_processo + i + 1;
            }
            else
            {
                
                inicio = i * divisao_por_processo + resto;
                fim = (i + 1) * divisao_por_processo + resto;
            }
            for (int j = inicio; j < fim; j++){
                
                C[j] = (int*) malloc(sizeof(int) * n_colunaB);
                MPI_Recv(C[j], n_colunaB, MPI_INT, i, tag, MPI_COMM_WORLD, &st);
            }
        }
        printf("\n Matriz final: \n");
        for (int i = 0; i < n_linhaA; i++){
            for (int j = 0; j < n_colunaB; j++){
                printf("%d ", C[i][j]);
            }
            printf("\n");
        }
    }
    else
    {
        B = (int**) malloc(sizeof(int*) * n_colunaA_linhaB);
        for (int i = 0; i < n_colunaA_linhaB; i++)
        {
            B[i] = (int *) malloc(sizeof(int) * n_colunaB);
            MPI_Recv(B[i], n_colunaB, MPI_INT, 0, tag, MPI_COMM_WORLD, &st);
        }

        int fim = n_linhaA / np;
        int resto = n_linhaA % np;
        int* linha_A = (int*) malloc(sizeof(int) * n_colunaA_linhaB);
        
        if (id < resto){
            fim ++;
        }
        for (int i = 0; i < fim; i++){

            MPI_Recv(linha_A, n_colunaA_linhaB, MPI_INT, 0, tag, MPI_COMM_WORLD, &st);

            int* linha_C = multiplicacao_linhaA_matrizB(linha_A, n_colunaA_linhaB, n_colunaB);

            MPI_Send(linha_C, n_colunaB, MPI_INT, 0, tag, MPI_COMM_WORLD);
        }
    }
    MPI_Finalize();
    return 0;
}