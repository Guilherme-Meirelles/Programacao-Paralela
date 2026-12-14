/*

MPI: Pratica 06: Solucao da pratica 05: Calculo da mutiplicacao matricial distribuida. A
ideia desta aplicacao eh calcular o produto matricial A(mxn)*B(n,p)=C(m,p). Sabe-se
que a multiplicacao matricial eh realizada multiplicando cada linha da matriz A por
todas as colunas da matriz B. A multiplicacao linha x coluna eh conhecida como produto
escalar, pois ela gera um numero. Nesse produto escalar, multiplica-se cada elemento
da linha em questao pelo elemento de posicao correspondente da coluna em questao,
gerando um subproduto. Entao, soma-se todos os subprodutos para gerar o produto escalar.
Trata-se de uma somatoria de produtos. A multiplicacao da linha i de A pela coluna j de
B resulta no elemento C[i,j].

Na presente implementacao, cada processo (incluindo o 0) se responsabiliza pela
multiplicacao de uma ou mais linhas de A por todas as colunas de B. O processo 0 faz
a gera��o aleatoria das matrizes A e B, de acordo com as dimensoes fornecidas pelo
usuario. Depois, divide igualmente as linhas de A entre os processos cooperantes,
enviando cada linha ao respectivo processo responsavel, por meio de mensagens. O
processo 0 tambem envia a matriz B para todos os processos cooperantes. O processo 0
tambem se responsabiliza pela multiplicacao de linhaxcolunas. Ao final, o processo 0
recebe mensagens dos processos cooperantes com os resultados dos produtos escalares,
monta a matriz resultante e mostra o resultado final.

A restricao do problema eh que o numero de linhas de A deve ser multiplo do numero
de processos. Cada processo deve gerar o seu espaco de memoria com malloc.

Salve este arquivo com o nome pratica06.c

Compile-o em um terminal pela linha de comando, da seguinte forma:

>mpicc pratica06.c -o pratica06 <enter>

Depois execute-o pela linha de comando, da seguinte forma:

>mpirun -np 8 ./pratica06 <enter>

Aten��o: talvez seja necessario utilizar a op��o --oversubscribe na
linha de comando do mpirun para permitir executar mais processos doque
o numero de cores/processadores.

Analise o codigo e a execucao. Teste diferentes numeros de processos.

*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>

typedef int **tipoMatriz;

tipoMatriz A, B, C, SEQ;

int nLinA, nColA, nLinB, nColB, nLinC, nColC;

tipoMatriz alocaMatriz(char *nome, int nl, int nc)
{
    int i, j, pos;
    tipoMatriz M;

    printf("\nAlocando a Matriz %s ...\n", nome);

    M = malloc(nl * sizeof(int *));

    for (i = 0; i < nl; i++)
    {
        M[i] = malloc(nc * sizeof(int));

        // zerando para evitar confusoes visuais na mostragem
        for (j = 0; j < nc; j++)
            M[i][j] = 0;
    }

    return M;
}

tipoMatriz geraMatriz(char *nome, int nl, int nc)
{
    int i, j, pos;
    tipoMatriz M;

    printf("\nGerando a Matriz %s ...\n", nome);

    M = alocaMatriz(nome, nl, nc);

    srand(time(NULL));

    for (i = 0; i < nl; i++)
        for (j = 0; j < nc; j++)
            M[i][j] = rand() % 10;

    return M;
}

void mostraMatriz(tipoMatriz M, char *nome, int nl, int nc)
{
    int i, j;

    printf("\nMatriz %s:\n", nome);
    for (i = 0; i < nl; i++)
    {
        for (j = 0; j < nc; j++)
        {
            printf("%d\t", M[i][j]);
        }
        printf("\n");
    }
}

int main(int argc, char *argv[])
{
    int i, j, k, id, np, tag = 1, ini, dest, cotaL, quantL, restoL, nLinA, nColA, dif;
    // double somaT=0.0, somaP=0.0, media=0.0;

    MPI_Status st;
    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &id);
    MPI_Comm_size(MPI_COMM_WORLD, &np);

    // setvbuf(stdout, NULL, _IONBF, 0); //desativa buffer de saida

    if (id == 0) // processo gerente
    {
        printf("\n\nCalculadora de Multiplicacao Matricial A*B=C\n");

        printf("\nID do Gerente: %d, Total de Processos: %d\n", id, np);

        nLinA = atoi(argv[1]);
        printf("\nCaptura o numero de linhas de A: %d \n", nLinA);

        nColA = atoi(argv[2]);
        printf("\nCaptura o numero de colunas de A / linhas de B: %d \n", nColA);

        nLinB = nColA;

        nColB = atoi(argv[3]);
        printf("\nCaptura o numero de colunas de B: %d \n", nColB);

        nLinC = nLinA;
        nColC = nColB;

        A = geraMatriz("A", nLinA, nColA);
        mostraMatriz(A, "A", nLinA, nColA);

        fflush(stdout);

        B = geraMatriz("B", nLinB, nColB);
        mostraMatriz(B, "B", nLinB, nColB);

        fflush(stdout);

        cotaL = nLinA / np;
        restoL = nLinA % np;

        printf("\nCotaL = %d  RestoL = %d\n", cotaL, restoL);

        ini = 0;

        MPI_Barrier(MPI_COMM_WORLD);

        for (dest = 1; dest < np; dest++)
        {
            printf("\nGerente: Enviando a Matriz B para o Operario %d\n", dest);
            printf("\nnLinB = %d\n", nLinB);
            printf("\nnColB = %d\n", nColB);
            MPI_Send(&nLinB, 1, MPI_INT, dest, tag, MPI_COMM_WORLD); // quantL de linhas
            MPI_Send(&nColB, 1, MPI_INT, dest, tag, MPI_COMM_WORLD); // nro de colunas
            for (i = 0; i < nLinB; i++)
            {
                printf("\nLinha na Origem: \n");
                for (j = 0; j < nColB; j++)
                    printf("%d ", B[i][j]);

                // MPI_Send(&B[i][0],nColB,MPI_INT,dest,tag, MPI_COMM_WORLD);
                MPI_Send(B[i], nColB, MPI_INT, dest, tag, MPI_COMM_WORLD);
            }

            quantL = cotaL;
            if (restoL > 0)
            {
                quantL++;
                restoL--;
            }

            printf("\nGerente: Enviando Parte da Matriz A para o Operario %d\n", dest);
            printf("\nquantL = %d\n", quantL);
            printf("\nini = %d\n", ini);
            MPI_Send(&quantL, 1, MPI_INT, dest, tag, MPI_COMM_WORLD); // quantL de linhas
            MPI_Send(&nColA, 1, MPI_INT, dest, tag, MPI_COMM_WORLD);  // nro de colunas
            for (i = ini; i < ini + quantL; i++)
            {
                printf("\nLinha na Origem: \n");
                for (j = 0; j < nColA; j++)
                    printf("%d ", A[i][j]);

                MPI_Send(&A[i][0], nColA, MPI_INT, dest, tag, MPI_COMM_WORLD);
                // MPI_Send(A[i],nColA,MPI_INT,dest,tag, MPI_COMM_WORLD);
            }

            ini = ini + quantL;

            fflush(stdout);
        }
        quantL = cotaL; // para a ultima distribuicao, nao tem mais resto

        printf("\nProcesso 0 agora:\n");
        printf("\nquantL = %d\n", quantL);
        printf("\nini = %d\n", ini);

        C = alocaMatriz("C", nLinC, nColC);

        printf("\nGerente Efetua a sua Multiplicacao Parcial ...\n");
        for (i = ini; i < nLinA; i++)
            for (j = 0; j < nColB; j++)
            {
                C[i][j] = 0;
                for (k = 0; k < nColA; k++)
                    C[i][j] = C[i][j] + A[i][k] * B[k][j];
            }
        mostraMatriz(C, "C Parcial do Gerente", nLinC, nColC);
        fflush(stdout);

        cotaL = nLinC / np;
        restoL = nLinC % np;

        ini = 0;

        for (dest = 1; dest < np; dest++)
        {
            quantL = cotaL;
            if (restoL > 0)
            {
                quantL++;
                restoL--;
            }
            printf("\n\nGerente: Recebendo a Multiplicacao Parcial do Operario %d\n", dest);

            for (i = ini; i < ini + quantL; i++)
                // MPI_Recv(&C[i][0],nColC,MPI_DOUBLE,dest,tag, MPI_COMM_WORLD,&st);
                MPI_Recv(C[i], nColC, MPI_DOUBLE, dest, tag, MPI_COMM_WORLD, &st);

            ini = ini + quantL;

            fflush(stdout);
        }

        mostraMatriz(C, "C Final", nLinC, nColC);

        // Verifica veracidade

        printf("\nGerente Efetua a Multiplicacao Sequencial para Validacao...\n");

        SEQ = alocaMatriz("seqMx", nLinC, nColC);

        dif = 0;
        for (i = 0; i < nLinA; i++)
            for (j = 0; j < nColB; j++)
            {
                SEQ[i][j] = 0;
                for (k = 0; k < nColA; k++)
                    SEQ[i][j] = SEQ[i][j] + A[i][k] * B[k][j];

                if (SEQ[i][j] != C[i][j])
                    dif++;
            }

        mostraMatriz(SEQ, "Matriz Sequencial", nLinC, nColC);

        if (!dif)
            printf("\nMatrizes Iguais!!!\n");
        else
            printf("\nMatrizesDiferentes!!!\n");

        fflush(stdout);
    }
    else // processo operario
    {
        MPI_Barrier(MPI_COMM_WORLD);

        printf("\nOperario %d: Recebendo a Matriz B do Gerente\n", id);

        MPI_Recv(&nLinB, 1, MPI_INT, 0, tag, MPI_COMM_WORLD, &st); // quantL linhas
        printf("\nRecebido nLinB = %d\n", nLinB);

        MPI_Recv(&nColB, 1, MPI_INT, 0, tag, MPI_COMM_WORLD, &st);
        printf("\nRecebido nColB = %d\n", nColB);

        B = alocaMatriz("B", nLinB, nColB);

        for (i = 0; i < nLinB; i++)
            // MPI_Recv(&B[i][0],nColB,MPI_INT,0,tag, MPI_COMM_WORLD,&st);
            MPI_Recv(B[i], nColB, MPI_INT, 0, tag, MPI_COMM_WORLD, &st);

        mostraMatriz(B, "B Recebida", nLinB, nColB);
        fflush(stdout);

        printf("\nOperario %d: Recebendo Linhas da Matriz A do Gerente\n", id);
        MPI_Recv(&nLinA, 1, MPI_INT, 0, tag, MPI_COMM_WORLD, &st); // quantL linhas

        printf("\nRecebido nLinA = %d\n", nLinA);

        MPI_Recv(&nColA, 1, MPI_INT, 0, tag, MPI_COMM_WORLD, &st);

        printf("\nRecebido nColA = %d\n", nColA);

        A = alocaMatriz("A", nLinA, nColA);

        for (i = 0; i < nLinA; i++)
        {
            // MPI_Recv(&A[i][0],nColA,MPI_INT,0,tag, MPI_COMM_WORLD,&st);
            MPI_Recv(A[i], nColA, MPI_INT, 0, tag, MPI_COMM_WORLD, &st);

            printf("\nLinha no Destino %d: \n", id);
            for (j = 0; j < nColA; j++)
                printf("%d ", A[i][j]);
        }

        mostraMatriz(A, "A Recebida", nLinA, nColA);
        fflush(stdout);

        nLinC = nLinA;
        nColC = nColB;

        C = alocaMatriz("C", nLinC, nColC);

        printf("\nOperario %d Efetua a sua Multiplicacao Parcial ...\n", id);
        for (i = 0; i < nLinA; i++)
            for (j = 0; j < nColB; j++)
            {
                C[i][j] = 0;
                for (k = 0; k < nColA; k++)
                    C[i][j] = C[i][j] + A[i][k] * B[k][j];
            }

        printf("\nOperario %d: Enviando Matriz Parcial ao Gerente\n", id);
        for (i = 0; i < nLinC; i++)
            // MPI_Send(&C[i][0],nColC,MPI_DOUBLE,0,tag, MPI_COMM_WORLD);
            MPI_Send(C[i], nColC, MPI_DOUBLE, 0, tag, MPI_COMM_WORLD);

        fflush(stdout);
    }

    MPI_Finalize();
}
