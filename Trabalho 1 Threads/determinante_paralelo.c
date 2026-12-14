/*
 * Universidade Estadual de Maringá (UEM)
 * Curso: Ciência da Computação
 * Disciplina: Programação Paralela
 * Trabalho: Determinante de matriz por Laplace (versão paralela com mutex)
 *
 * Integrantes:
 *   - ARTHUR GUSTAVO TOYOTANI CAMPAGNA - RA108176
 *   - GUILHERME JOSÉ MONTEIRO MEIRELLES - RA133994
 *   - JEAN MASSUMI TAMURA AOYAGUI - RA135847
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

int tamanho_matriz;
int **matriz;

pthread_mutex_t mutex_indice;    // mutex do proximo_cofator
pthread_mutex_t mutex_resultado; // mutex do determinante_global

int proximo_cofator;           // Indice do cofator que a thread vai calcular
long long determinante_global; // Soma do resultado de todas as threads

int numero_threads;

// Determinante por regra de sarros, quando o tamanho da matriz é 3
// Função que finaliza a recursão do calculo de matriz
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
// Sempre calcula os cofatores em relação da primeira coluna
// A função faz recursões para diminuir o tamanho da matrizes de cofatores até chegar em uma matriz de ordem 3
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

// Função executada pelas threads
// Cada thread calcula um cofator da matriz original, o cofator calculado pertence a primeira coluna e a linha do parâmetro i.
// Se a matriz do cofator for maior que 3, a thread executa sequencialmente as matrizes menores geradas pelo cofator

long long calcula_cofatores_paralelos(int i)
{

    int novo_tamanho = tamanho_matriz - 1;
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

    long long cofator;

    if (novo_tamanho == 3)
    {
        if (i % 2 == 0)
        {
            cofator = determinante_ordem_3(nova_matriz);
        }
        else
        {
            cofator = -determinante_ordem_3(nova_matriz);
        }
    }
    else
    { // Recursao para matrizes maior que 3
        if (i % 2 == 0)
        {
            cofator = determinante_matriz_ordem_n(novo_tamanho, nova_matriz);
        }
        else
        {
            cofator = -determinante_matriz_ordem_n(novo_tamanho, nova_matriz);
        }
    }

    long long cofator_final;
    cofator_final = cofator * matriz[i][0];

    return cofator_final;
}

// Todas as threads executam esta função.
// Cada thread executa um cofator da matriz mãe por vez.
// Se uma thread termina a sua execução e ainda existem mais cofatores para serem calculados, ela executa mais um cofator
// Como existe concorrência entre as threads no uso das variáveis globais: proximo_cofator e determinante_global. Utiliza-se mutex para prevenir sobreescritas.
void *threads_em_execucao(void *ptr)
{

    long long soma_local = 0;

    while (1)
    {

        pthread_mutex_lock(&mutex_indice);
        int j = proximo_cofator;
        proximo_cofator++;
        pthread_mutex_unlock(&mutex_indice);

        if (j >= tamanho_matriz)
        {
            break;
        }
        soma_local += calcula_cofatores_paralelos(j);
    }
    pthread_mutex_lock(&mutex_resultado);
    determinante_global += soma_local;
    pthread_mutex_unlock(&mutex_resultado);

    return NULL;
}

// Função implementada para adotar o paralelismo de execução
// Cada thread encontra o resultado de um ou mais cofatores da matriz principal
// A thread principal(main) também calcula cofatores
void paralelismo_determinante_ordem_n()
{

    pthread_t vetor_de_threads[numero_threads + 1];
    pthread_mutex_init(&mutex_indice, NULL);
    pthread_mutex_init(&mutex_resultado, NULL);

    determinante_global = 0;
    proximo_cofator = 0;

    for (int i = 0; i < numero_threads; i++)
    {

        pthread_create(&(vetor_de_threads[i]), NULL, threads_em_execucao, NULL);
    }

    threads_em_execucao(NULL);

    for (int i = 0; i < numero_threads; i++)
    {
        pthread_join(vetor_de_threads[i], NULL);
    }
    pthread_mutex_destroy(&mutex_indice);
    pthread_mutex_destroy(&mutex_resultado);
}

// Verificacao de corretude: recalcula o determinante de forma sequencial (mesma matriz)
// e compara com determinante_global, o resultado calculado pelas threads.
void verificar_resultado()
{
    int copia_da_matriz[tamanho_matriz][tamanho_matriz];
    for (int i = 0; i < tamanho_matriz; i++)
    {
        for (int j = 0; j < tamanho_matriz; j++)
        {
            copia_da_matriz[i][j] = matriz[i][j];
        }
    }

    long long determinante_sequencial = determinante_matriz_ordem_n(tamanho_matriz, copia_da_matriz);

    if (determinante_sequencial == determinante_global)
    {
        printf("\nVerificacao: OK. Paralelo = %lld, sequencial = %lld.\n", determinante_global, determinante_sequencial);
    }
    else
    {
        printf("\nVerificacao: DIVERGENTE! Paralelo = %lld, sequencial = %lld.\n", determinante_global, determinante_sequencial);
    }
}

// Interface para o usuario, o usuario escolhe: o tamanho da matriz quadrada para ser calculada
// Se ele deseja gerar uma matriz aleatória, 0, ou inserir elemento por elemento, 1.
// O número de threads
// E se quer reexecutar a main novamente

// A main mostra o resultado do determinante da matriz gerada e o tempo de execução.
int main()
{
    int a = 1;
    while (a == 1)
    {

        printf("\n--- CALCULO DE DETERMINANTE DE MATRIZ ---\n\n");

        printf("Digite o tamanho da matriz quadrada desejada, deve ser maior que 3: ");
        scanf("%d", &tamanho_matriz);

        if (tamanho_matriz < 4)
        {
            printf("Tamanho da matriz incorreto, deve ser maior que 3\n");
            return 0;
        }

        matriz = malloc(tamanho_matriz * sizeof(int *));
        for (int i = 0; i < tamanho_matriz; i++)
        {
            matriz[i] = malloc(tamanho_matriz * sizeof(int));
        }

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

            for (int i = 0; i < tamanho_matriz; i++)
            {
                for (int j = 0; j < tamanho_matriz; j++)
                {
                    matriz[i][j] = rand() % n;
                }
            }
        }

        else
        {
            int n;
            printf("\n Digite o valor de cada elemento da matriz: \n");
            for (int i = 0; i < tamanho_matriz; i++)
            {
                for (int j = 0; j < tamanho_matriz; j++)
                {
                    printf("(%d, %d) = ", i + 1, j + 1);
                    scanf("%d", &n);
                    matriz[i][j] = n;
                }
            }
        }

        printf("\n Matriz completa: \n\n");
        for (int i = 0; i < tamanho_matriz; i++)
        {
            printf("[ ");
            for (int j = 0; j < tamanho_matriz; j++)
            {
                printf("%d, ", matriz[i][j]);
            }
            printf("]\n");
        }

        printf("\nDigite o numero de threads adicionais (inteiro maior ou igual a 0; 0 = apenas a thread principal): ");
        scanf("%d", &numero_threads); // se numero_threads = 0, execucao sequencial
                                      // se numero_threads = tamanho_matriz - 1, execucao complatamente paralela.

        if (numero_threads < 0)
        {
            printf("\n Quantidade incorretas de threads inseridas\n");
            return 0;
        }

        printf("\nDigite 1 para executar o algoritmo de determinante de matriz, outro valor encerra o programa: ");
        scanf("%d", &marcador);
        if (marcador == 1)
        {
            printf("\n--- CALCULANDO-SE DETERMINANTE ---\n");

            struct timespec inicio, fim;
            timespec_get(&inicio, TIME_UTC);

            paralelismo_determinante_ordem_n();

            timespec_get(&fim, TIME_UTC);

            long long nanosegundos = fim.tv_nsec - inicio.tv_nsec;
            long long segundos = fim.tv_sec - inicio.tv_sec;

            long long tempo_ns = segundos * 1000000000 + nanosegundos;

            double tempo_micro_s = tempo_ns / 1000.0;
            double tempo_mili_s = tempo_ns / 1000000.0;
            double tempo_s_f = tempo_ns / 1000000000.0;

            printf("\nResultado do determinante final da matriz deste programa: %lld \n", determinante_global);

            printf("\nTempo de execucao do algoritmo da matriz em nanossegundos: %lld", tempo_ns);
            printf("\nTempo de execucao do algoritmo da matriz em microssegundos: %.3f", tempo_micro_s);
            printf("\nTempo de execucao do algoritmo da matriz em milissegundos: %.6f", tempo_mili_s);

            printf("\nTempo de execucao do algoritmo da matriz em segundos: %.9f \n", tempo_s_f);

            printf("\nDigite 1 para verificar a corretude (comparar com o calculo sequencial), outro valor pula: ");
            scanf("%d", &marcador);
            if (marcador == 1)
            {
                verificar_resultado();
            }
        }

        for (int i = 0; i < tamanho_matriz; i++)
        {
            free(matriz[i]);
        }
        free(matriz);

        printf("\n Digite 1 caso deseje calcular paralelamente o determinante de outra matriz: ");
        scanf("%d", &a);
        printf("\n\n");
    }
    return 0;
}