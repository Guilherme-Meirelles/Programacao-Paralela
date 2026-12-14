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

/*
Calculo de determinante de matriz por ordem de Laplace.
A lógica deste código com MPI é semelhante ao de threads.
Vamos chamar o processo de id = 0 de master, ele será o responsável por:
    - criar a matriz com valores aleatórios;
    - enviar a matriz gerada para os outros processos;
    - somar o resultante de todos os processos, gerando o determinante final;
    - imprimir mensagens para o usuário;
    - controlar a reexecução (while);
    - além de também calcular cofatores de primeira ordem da matriz.

Neste sentido, o master envia a matriz gerada para os outros processos,
cada processo calcula uma quantia de cofatores que estão na coluna 0 e em um conjunto de linhas da matriz.
A parelização ocorre apenas nos cofatores de primeira ordem, depois cada processo calcula sequencialmente os cofatores de próximas ordem.
O master no fim soma o resultado de todos os processos e dá resultado final.
Além disso o master pergunta se o usuário quer reexecutar o programa, alternando-se apenas os elementos da matriz, para continuar deve-se digitar 1.

Para executar o código, deve-se digitar dois comandos:

- mpicc determinante_MPI.c -o determinante_MPI
- mpirun -np <numero de processos> ./determinante_MPI <ordem_da_matriz> <valor de n para os elementos da matriz de 0 a n> <semente para função de randomização>.

Um exemplo real para o segundo comando pode ser:
- mpirun -np 3 ./determinante_MPI 5 10 42
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>

int ordem_matriz; // quantidade de colunas e linhas da matriz

// Função para preencher uma matriz com valores aleaórios a partir do intervalo de elementos definidos.
void preencher_matriz(int matriz[ordem_matriz][ordem_matriz], int intervalo_de_elementos)
{

    printf("\nPreenchendo matriz %dx%d com valores aleatorios de 0 a %d:\n", ordem_matriz, ordem_matriz, intervalo_de_elementos);
    int numero_sorteado;
    for (int i = 0; i < ordem_matriz; i++)
    {
        for (int j = 0; j < ordem_matriz; j++)
        {
            int numero_sorteado = rand() % intervalo_de_elementos;
            printf("%d ", numero_sorteado);
            matriz[i][j] = numero_sorteado;
        }
        printf("\n");
    }
}

// Função não utilizada, ela gera um vetor com todos os cofatores da matriz mãe.
// Utilizada apenas em implementaçãoes antigas.
int *gerar_vetor_de_cofatores(int matriz[ordem_matriz][ordem_matriz])
{

    int ordem_cofatores = ordem_matriz - 1;
    int quant_elementos_cofatores = ordem_cofatores * ordem_cofatores;
    int *vetor_de_cofatores = (int *)malloc(sizeof(int) * ordem_matriz * quant_elementos_cofatores);

    for (int i = 0; i < ordem_matriz; i++)
    {
        int cont = 0;
        for (int j = 0; j < ordem_matriz; j++)
        {
            if (i != j)
            {
                for (int k = 0; k < ordem_cofatores; k++)
                {
                    vetor_de_cofatores[(i * quant_elementos_cofatores) + cont * ordem_cofatores + k] = matriz[j][k + 1];
                }
                cont++;
            }
        }
    }
    return vetor_de_cofatores;
}

// A partir daqui repete-se as funções do paralelismo com threads.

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

// Função sequncial de determinante da matriz por regra de laplace, para matrizes de tamanho maior que 3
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

// Função executada pelos processos MPI.
// Cada processo calcula um ou mais cofatorew da matriz original, o cofator calculado pertence a primeira coluna e a linha do parâmetro i.
// Se a matriz do cofator for maior que 3, a thread executa sequencialmente as matrizes menores geradas pelo cofator
long long calcula_cofatores_paralelos(int matriz[ordem_matriz][ordem_matriz], int i)
{

    int novo_tamanho = ordem_matriz - 1;
    int nova_matriz[novo_tamanho][novo_tamanho];

    int cont = 0;
    for (int i2 = 0; i2 < ordem_matriz; i2++)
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

// Compara o determinante paralelo com o recalculado sequencialmente
// Somente o rank 0 chama, reaproveita determinante_matriz_ordem_n
// Lê a matriz e imprime OK ou DIVERGENTE com os respectivos valores
// Limitação de comparação em casos de overflow do tipo long long
// Se o determinantes estourarem o tipo, a verificação não detecta
void verificar_resultado(long long determinante_final, int matriz[ordem_matriz][ordem_matriz])
{
    long long determinante_sequencial_final = determinante_matriz_ordem_n(ordem_matriz, matriz);
    if (determinante_final == determinante_sequencial_final)
    {
        printf("\nVerificacao: OK. Paralelo = %lld, sequencial = %lld.\n", determinante_final, determinante_sequencial_final);
    }
    else
    {
        printf("\nVerificacao: DIVERGENTE! Paralelo = %lld, sequencial = %lld.\n", determinante_final, determinante_sequencial_final);
    }
}

// Função principal
int main(int argc, char *argv[])
{
    // Parâmetros utilizados no MPI e na verificação de argumentos.
    int id, numero_processos, verificador_de_argumentos = 1;

    MPI_Status st;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &id);
    MPI_Comm_size(MPI_COMM_WORLD, &numero_processos);

    if (id == 0)
    {
        if (argc != 4)
        {
            printf("\nErro! Quantidade incorreta de argumentos!");
            printf("\nDeve-se passar o seguinte comando para executar o programa:");
            printf("\n> mpirun -np <numero de processos> %s <ordem_da_matriz> <valor de n para os elementos da matriz de 0 a n> <semente (0 usa o relogio)>", argv[0]);
            printf("\nLembrando que a ordem da matriz deve ser maior que 3 e n maior que 0, ambos inteiros.\n");

            verificador_de_argumentos = 0;
        }
        else if (atoi(argv[1]) < 4 || atoi(argv[2]) < 1 || atoi(argv[3]) < 0)
        {
            printf("\nErro! Valores incorretos de argumento!");
            printf("\nDeve-se passar o seguinte comando para executar o programa:");
            printf("\n> mpirun -np <numero de processos> %s <ordem_da_matriz> <valor de n para os elementos da matriz de 0 a n> <semente (0 usa o relogio)>", argv[0]);
            printf("\nLembrando que a ordem da matriz deve ser maior que 3, n maior que 0 e a semente não negativa, ambos inteiros.\n");

            verificador_de_argumentos = 0;
        }
    }

    // Função que manda o valor do parâmetro de um processo para todos os outros (neste caso do processo 0).
    MPI_Bcast(&verificador_de_argumentos, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (verificador_de_argumentos != 1)
    {
        MPI_Finalize();
        return 0;
    }

    // parâmetros do MPI
    int tag = 1;
    // parâmetro de condicional do laço
    int n = 1;
    // intervalo dos elementos sorteados para a matriz.
    int intervalo_de_elementos;
    // parâmetros auxiliares para a gestão do cálculo dos cofatores pelos processos.
    int ordem_cofatores, quant_elementos_cofator, inicio_cofatores, final_cofatores;

    ordem_matriz = atoi(argv[1]);
    intervalo_de_elementos = atoi(argv[2]);

    unsigned int semente = (unsigned int)atoi(argv[3]);
    if (id == 0)
    {
        if (semente == 0)
        {
            semente = (unsigned int)time(NULL);
        }
        printf("Semente utilizada: %u\n", semente);
        srand(semente);
    }

    ordem_cofatores = ordem_matriz - 1;
    quant_elementos_cofator = ordem_cofatores * ordem_cofatores;

    // Matriz principal.
    int matriz[ordem_matriz][ordem_matriz];
    // Quantos cofatores cada processo executará.
    int cofatores_por_processo = ordem_matriz / numero_processos;
    // Se houver resto, adiciona mais um cofator nos processos de id menor.
    int resto = ordem_matriz % numero_processos;

    while (n == 1)
    {
        if (id == 0)
        {
            preencher_matriz(matriz, intervalo_de_elementos);
            printf("\n");
        }
        // Envia a matriz gerada para todos os processos.
        MPI_Bcast(matriz, ordem_matriz * ordem_matriz, MPI_INT, 0, MPI_COMM_WORLD);

        // Calcula a quantidade de cofatores que devem ser calculados por processo.
        if (id < resto)
        {

            inicio_cofatores = id * cofatores_por_processo + id;
            final_cofatores = (id + 1) * cofatores_por_processo + id + 1;
        }
        else
        {
            inicio_cofatores = id * cofatores_por_processo + resto;
            final_cofatores = (id + 1) * cofatores_por_processo + resto;
        }

        // Dica: Recomendável manter os printfs apenas no processo 0, utilizar em outros processo acaba dessincronizando a ordem de aparição no terminal.

        // Sincroniza todos os processos antes de iniciar a contagem do tempo,
        // assim a medição não inclui o atraso de processos que chegaram tarde.
        MPI_Barrier(MPI_COMM_WORLD);

        struct timespec inicio, fim;
        if (id == 0)
        {
            timespec_get(&inicio, TIME_UTC);
        }

        // Cada processo calcula os cofatores das linhas [inicio_cofatores, final_cofatores)
        // e acumula a soma parcial (cofator * elemento da coluna 0).
        // Se houver mais processos que linhas, o intervalo fica vazio e o resultado parcial é 0.
        long long resultado_processo = 0;
        for (int i = inicio_cofatores; i < final_cofatores; i++)
        {
            resultado_processo += calcula_cofatores_paralelos(matriz, i);
        }

        if (id != 0)
        {
            // Os processos diferentes de 0 retornam o resultado parcial para o processo 0.
            MPI_Send(&resultado_processo, 1, MPI_LONG_LONG, 0, tag, MPI_COMM_WORLD);
        }
        else
        {
            // O processo 0 já começa com o seu próprio resultado parcial
            // e soma o de todos os outros processos para encontrar o determinante_final.
            long long determinante_final = resultado_processo;
            long long resultado_recebido;

            for (int i = 1; i < numero_processos; i++)
            {
                MPI_Recv(&resultado_recebido, 1, MPI_LONG_LONG, i, tag, MPI_COMM_WORLD, &st);
                determinante_final += resultado_recebido;
            }

            // O tempo é medido depois de receber tudo, ou seja, só termina quando o último processo acaba.
            timespec_get(&fim, TIME_UTC);

            long long nanosegundos = fim.tv_nsec - inicio.tv_nsec;
            long long segundos = fim.tv_sec - inicio.tv_sec;
            long long tempo_ns = segundos * 1000000000 + nanosegundos;

            double tempo_micro_s = tempo_ns / 1000.0;
            double tempo_mili_s = tempo_ns / 1000000.0;
            double tempo_s_f = tempo_ns / 1000000000.0;

            printf("\nResultado do determinante da matriz final: %lld\n", determinante_final);

            printf("\nTempo de execucao do algoritmo da matriz em nanossegundos: %lld", tempo_ns);
            printf("\nTempo de execucao do algoritmo da matriz em microssegundos: %.3f", tempo_micro_s);
            printf("\nTempo de execucao do algoritmo da matriz em milissegundos: %.6f", tempo_mili_s);
            printf("\nTempo de execucao do algoritmo da matriz em segundos: %.9f \n", tempo_s_f);

            printf("\nDigite 1 se deseja verificar o resultado da execução com MPI com a de um algoritmo sequencial:\n");
            fflush(stdout);
            int verificador = 0;
            scanf("%d", &verificador);
            if (verificador == 1){
                verificar_resultado(determinante_final, matriz);
            }

            

            printf("\nDigite 1 se deseja reexecutar o programa com o mesmo numero de processos e ordem de matriz,\nmas com uma nova matriz de valores aleatórios:\n ");
            fflush(stdout);
            scanf(" %d", &n);
            printf("\n");
        }

        // Envia o valor digitado pelo usuário para os outros processos.
        MPI_Bcast(&n, 1, MPI_INT, 0, MPI_COMM_WORLD);
    }
    MPI_Finalize();
    return 0;
}