/*
 * Universidade Estadual de Maringá (UEM)
 * Curso: Ciência da Computação
 * Disciplina: Programação Paralela
 * Trabalho: Determinante de matriz por Laplace
 *
 * Integrantes:
 *   - ARTHUR GUSTAVO TOYOTANI CAMPAGNA - RA108176
 *   - GUILHERME JOSÉ MONTEIRO MEIRELLES - RA133994
 *   - JEAN MASSUMI TAMURA AOYAGUI - RA135847
 */
 
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int tamanho;

// Determinante por regra de Sarrus, quando o tamanho da matriz é 3
long long determinante_ordem_3(int matriz[3][3])
{

    long long diagonal_1 = (long long)matriz[0][0] * matriz[1][1] * matriz[2][2];
    long long diagonal_2 = (long long)matriz[0][1] * matriz[1][2] * matriz[2][0];
    long long diagonal_3 = (long long)matriz[0][2] * matriz[1][0] * matriz[2][1];
    long long diagonal_4 = (long long)matriz[0][2] * matriz[1][1] * matriz[2][0];
    long long diagonal_5 = (long long)matriz[0][1] * matriz[1][0] * matriz[2][2];
    long long diagonal_6 = (long long)matriz[0][0] * matriz[1][2] * matriz[2][1];

    return (diagonal_1 + diagonal_2 + diagonal_3) - (diagonal_4 + diagonal_5 + diagonal_6);
}

// Determinante da matriz por regra de laplace, para matrizes de tamanho maior que 3
// Nesta função é possível aplicar paralelismo, em vez de utilizar o laço, utiliza-se threads
long long determinante_matriz_ordem_n(int tamanho_matriz, int matriz[tamanho_matriz][tamanho_matriz])
{

    long long vetor_cofatores[tamanho_matriz];
    int novo_tamanho = tamanho_matriz - 1;

    for (int i = 0; i < tamanho_matriz; i++)
    {

        int nova_matriz[novo_tamanho][novo_tamanho];

        int cont = 0;
        for (int i2 = 0; i2 < tamanho_matriz; i2++)
        {

            if (i != i2)
            {
                for (int j = 0; j < novo_tamanho; j++)
                {
                    nova_matriz[cont][j] = matriz[i2][j + 1];
                }
                cont++;
            }
        }
        if (novo_tamanho == 3)
        {
            if (i % 2 == 0)
            {
                vetor_cofatores[i] = determinante_ordem_3(nova_matriz);
            }
            else
            {
                vetor_cofatores[i] = -determinante_ordem_3(nova_matriz);
            }
        }
        else
        { // Recursao para matrizes maior que 3
            if (i % 2 == 0)
            {
                vetor_cofatores[i] = determinante_matriz_ordem_n(novo_tamanho, nova_matriz);
            }
            else
            {
                vetor_cofatores[i] = -determinante_matriz_ordem_n(novo_tamanho, nova_matriz);
            }
        }
    }

    long long determinante_final = 0;
    for (int i = 0; i < tamanho_matriz; i++)
    {

        // printf("Resultante do cofator(%d, 1): %d \n", i + 1, vetor_cofatores[i]);
        determinante_final += matriz[i][0] * vetor_cofatores[i];
    }
    return determinante_final;
}

// Interface para o usuario, pode-se manter identica na implementacao paralela
int main()
{
    printf("\n--- CALCULO DE DETERMINANTE DE MATRIZ ---\n\n");

    printf("Digite o tamanho da matriz quadrada desejada, deve ser maior que 3: ");
    scanf("%d", &tamanho);

    if (tamanho < 4)
    {
        printf("Tamanho da matriz incorreto, deve ser maior que 3\n");
        return 0;
    }

    int matriz[tamanho][tamanho];

    int marcador;
    printf("\nDigite 0 para ser gerado uma matriz de elementos aleatória, digite 1 para inserir sequencialmente os elementos da matriz: ");
    scanf("%d", &marcador);

    if (marcador == 0)
    {

        int n = 1;
        printf("\nDigite o valor n da faixa de valores dos elementos da matriz aleatoria de 0 a n: ");
        scanf("%d", &n);

        if (n < 1)
        {
            printf("Faixa invalida\n");
            return 0;
        }

        int semente_digitada;
        printf("\nDigite a semente do gerador (inteiro positivo; 0 usa o relogio): ");
        scanf("%d", &semente_digitada);

        if (semente_digitada < 0)
        {
            printf("Semente invalida\n");
            return 0;
        }

        unsigned int semente_utilizada =
            (semente_digitada == 0) ? (unsigned int)time(NULL) : (unsigned int)semente_digitada;
        printf("Semente utilizada: %u\n", semente_utilizada);
        srand(semente_utilizada);

        for (int i = 0; i < tamanho; i++)
        {
            for (int j = 0; j < tamanho; j++)
            {
                matriz[i][j] = rand() % n;
            }
        }
    }

    else
    {
        int n;
        printf("\n Digite o valor de cada elemento da matriz: \n");
        for (int i = 0; i < tamanho; i++)
        {
            for (int j = 0; j < tamanho; j++)
            {
                printf("(%d, %d) = ", i + 1, j + 1);
                scanf("%d", &n);
                matriz[i][j] = n;
            }
        }
    }

    printf("\n Matriz completa: \n\n");
    for (int i = 0; i < tamanho; i++)
    {
        printf("[ ");
        for (int j = 0; j < tamanho; j++)
        {
            printf("%d, ", matriz[i][j]);
        }
        printf("]\n");
    }

    printf("\nDigite 1 para executar o algoritmo de determinante de matriz, outro valor encerra o programa: ");
    scanf("%d", &marcador);
    if (marcador == 1)
    {
        printf("\n--- CALCULANDO-SE DETERMINANTE ---\n");

        struct timespec inicio, fim;
        timespec_get(&inicio, TIME_UTC);

        long long determinante_final = determinante_matriz_ordem_n(tamanho, matriz);

        timespec_get(&fim, TIME_UTC);

        long long nanosegundos = fim.tv_nsec - inicio.tv_nsec;
        long long segundos = fim.tv_sec - inicio.tv_sec;

        long long tempo_ns = segundos * 1000000000 + nanosegundos;

        double tempo_micro_s = tempo_ns / 1000.0;
        double tempo_mili_s = tempo_ns / 1000000.0;
        double tempo_s_f = tempo_ns / 1000000000.0;

        printf("\nResultado do determinante final da matriz deste programa: %lld \n", determinante_final);

        printf("\nTempo de execucao do algoritmo da matriz em nanossegundos: %lld", tempo_ns);
        printf("\nTempo de execucao do algoritmo da matriz em microssegundos: %.3f", tempo_micro_s);
        printf("\nTempo de execucao do algoritmo da matriz em milissegundos: %.6f", tempo_mili_s);

        printf("\nTempo de execucao do algoritmo da matriz em segundos: %.9f \n", tempo_s_f);
    }

    return 0;
}