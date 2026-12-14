#include <stdio.h>
#include <mpi.h>
#include <stdlib.h>
#include <time.h>

int *vetor;

void preencher_vetor(int tamanho_vetor, int maior_elemento, int vetor[tamanho_vetor])
{

    for (int i = 0; i < tamanho_vetor; i++)
    {

        vetor[i] = rand() % maior_elemento;
    }
}

void merge_sort(int inicio_vetor, int final_vetor)
{

    if ((final_vetor - inicio_vetor) > 1)
    {

        int meio = (inicio_vetor + final_vetor) / 2;
        merge_sort(inicio_vetor, meio);
        merge_sort(meio, final_vetor);

        int posicao_subvetor_1 = inicio_vetor;
        int posicao_subvetor_2 = meio;

        int tamanho_subvetor = final_vetor - inicio_vetor;
        int subvetor_ordenado[tamanho_subvetor];
        int posicao_subvetor = 0;

        while ((posicao_subvetor_1 < meio) && (posicao_subvetor_2 < final_vetor))
        {

            if (vetor[posicao_subvetor_1] < vetor[posicao_subvetor_2])
            {
                subvetor_ordenado[posicao_subvetor] = vetor[posicao_subvetor_1];
                posicao_subvetor_1++;
                posicao_subvetor++;
            }
            else
            {
                subvetor_ordenado[posicao_subvetor] = vetor[posicao_subvetor_2];
                posicao_subvetor_2++;
                posicao_subvetor++;
            }
        }
        if (posicao_subvetor_1 < meio)
        {
            for (int i = posicao_subvetor; i < tamanho_subvetor; i++)
            {
                subvetor_ordenado[i] = vetor[posicao_subvetor_1];
                posicao_subvetor_1++;
            }
        }
        else
        {
            for (int i = posicao_subvetor; i < tamanho_subvetor; i++)
            {
                subvetor_ordenado[i] = vetor[posicao_subvetor_2];
                posicao_subvetor_2++;
            }
        }
        for (int i = 0; i < tamanho_subvetor; i++)
        {
            vetor[i + inicio_vetor] = subvetor_ordenado[i];
        }
    }
}

int main(int arg, char *argv[])
{

    int id, np;
    int n = 1;
    int tag = 1;
    MPI_Status st;
    MPI_Init(&arg, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &id);
    MPI_Comm_size(MPI_COMM_WORLD, &np);

    if (id == 0)
    {
        if (arg != 3)
        {
            printf("\nQuantidade incorreta de argumentos! Comando correto:\n");
            printf("mpirun -np <numero de processos> %s <tamanho do vetor> <intervalo do valor de elementos do vetor>\n", argv[0]);
            n = 0;
        }
        else if (atoi(argv[1]) < 1 || atoi(argv[2]) < 1)
        {
            printf("\nValores incorretos de argumentos! Comando correto:\n");
            printf("O segundo e terceiro argumento devem ser numeros inteiros positivos\n");
            n = 0;
        }
    }
    MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (n != 1)
    {

        MPI_Finalize();
        return 0;
    }

    int tamanho_vetor = atoi(argv[1]);
    int maior_elemento = atoi(argv[2]);
    vetor = (int *)malloc(sizeof(int) * tamanho_vetor);
    int divisao_elementos_por_processo = tamanho_vetor / np;
    int resto_elementos_por_processo = tamanho_vetor % np;

    while (n == 1)
    {

        if (id == 0)
        {
            srand(time(NULL));
            preencher_vetor(tamanho_vetor, maior_elemento, vetor);
            printf("\nVetor gerado:\n");
            for (int i = 0; i < tamanho_vetor; i++)
            {
                printf("%d ", vetor[i]);
            }
            printf("\n");
        }

        MPI_Bcast(vetor, tamanho_vetor, MPI_INT, 0, MPI_COMM_WORLD);

        int posicao_inicial;
        int posicao_final;

        if (id < resto_elementos_por_processo)
        {
            posicao_inicial = divisao_elementos_por_processo * id + id;
            posicao_final = divisao_elementos_por_processo * (id + 1) + id + 1;
        }
        else
        {
            posicao_inicial = divisao_elementos_por_processo * id + resto_elementos_por_processo;
            posicao_final = divisao_elementos_por_processo * (id + 1) + resto_elementos_por_processo;
        }

        merge_sort(posicao_inicial, posicao_final);

        int divisao_merge_sort = 1;
        int tamanho = posicao_final - posicao_inicial;

        while (id % (divisao_merge_sort * 2) == 0 && divisao_merge_sort < np)
        {

            int inicio_segundo_vetor;
            int fim_segundo_vetor;
            int segundo_vetor[tamanho_vetor];
            MPI_Recv(&inicio_segundo_vetor, 1, MPI_INT, id + divisao_merge_sort, tag, MPI_COMM_WORLD, &st);
            MPI_Recv(&fim_segundo_vetor, 1, MPI_INT, id + divisao_merge_sort, tag, MPI_COMM_WORLD, &st);

            MPI_Recv(segundo_vetor, tamanho_vetor, MPI_INT, id + divisao_merge_sort, tag, MPI_COMM_WORLD, &st);
            printf("\nPassou aqui\n");
            fflush(stdout);

            int tamanho_segundo_vetor = fim_segundo_vetor - inicio_segundo_vetor;
            int tamanho_subvetor_ordenado = tamanho + tamanho_segundo_vetor;
            int subvetor_ordenado[tamanho_subvetor_ordenado];

            int indice_primeiro_vetor = posicao_inicial;
            int indice_segundo_vetor = inicio_segundo_vetor;
            int posicao_subvetor = 0;

            while ((indice_primeiro_vetor < posicao_final) && (indice_segundo_vetor < fim_segundo_vetor))
            {

                if (vetor[indice_primeiro_vetor] < segundo_vetor[indice_segundo_vetor])
                {
                    subvetor_ordenado[posicao_subvetor] = vetor[indice_primeiro_vetor];
                    indice_primeiro_vetor++;
                    posicao_subvetor++;
                }
                else
                {
                    subvetor_ordenado[posicao_subvetor] = segundo_vetor[indice_segundo_vetor];
                    indice_segundo_vetor++;
                    posicao_subvetor++;
                }
            }
            if (indice_primeiro_vetor < posicao_final)
            {
                for (int i = posicao_subvetor; i < tamanho_subvetor_ordenado; i++)
                {
                    subvetor_ordenado[i] = vetor[indice_primeiro_vetor];
                    indice_primeiro_vetor++;
                }
            }
            else
            {
                for (int i = posicao_subvetor; i < tamanho_subvetor_ordenado; i++)
                {
                    subvetor_ordenado[i] = segundo_vetor[indice_segundo_vetor];
                    indice_segundo_vetor++;
                }
            }
            for (int i = 0; i < tamanho_subvetor_ordenado; i++)
            {
                vetor[i + posicao_inicial] = subvetor_ordenado[i];
            }

            divisao_merge_sort = divisao_merge_sort * 2;
            posicao_final = posicao_inicial + tamanho_subvetor_ordenado;
            tamanho = posicao_final - posicao_inicial;
        }
        if (id != 0)
        {
            MPI_Send(&posicao_inicial, 1, MPI_INT, id - divisao_merge_sort, tag, MPI_COMM_WORLD);
            MPI_Send(&posicao_final, 1, MPI_INT, id - divisao_merge_sort, tag, MPI_COMM_WORLD);
            MPI_Send(vetor, tamanho_vetor, MPI_INT, id - divisao_merge_sort, tag, MPI_COMM_WORLD);
        }
        else
        {
            printf("\nVetor final ordenado por merge_sort:\n");
            for (int i = 0; i < tamanho_vetor; i++)
            {
                printf("%d ", vetor[i]);
            }
            printf("\n Digite 1 se gostaria de reexecutar o script:\n");
            scanf("%d", &n);
            fflush(stdout);
        }
        MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}