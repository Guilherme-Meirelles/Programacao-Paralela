/*

MPI: Pratica 03: Testes com envio de mensagem (numero inteiro)
entre processos no OPENMPI.

Salve este arquivo com o nome exemplo04.c

Compile-o em um terminal pela linha de comando, da seguinte forma:

>mpicc exemplo03.c -o exemplo03 <enter>

Depois execute-o pela linha de comando, da seguinte forma:

>mpirun -np 5 ./exemplo03 <enter>

Atenção: talvez seja necessario utilizar a opção --oversubscribe na
linha de comando do mpirun para permitir executar mais processos doque
o numero de cores/processadores.

Analise o codigo e a execucao. Teste diferentes numeros de processos.

*/

#include <stdio.h>
#include <mpi.h>
#include <unistd.h>

int main(int argc, char *argv[]){ 
    
    int id, np,i, valor, valor_env, valor_rec, tag=1, rodada = 0;

    MPI_Status st;
    MPI_Init(&argc,&argv);
    MPI_Comm_rank(MPI_COMM_WORLD,&id);
    MPI_Comm_size(MPI_COMM_WORLD,&np);

    valor = 100;
    
    do {
    rodada ++;
    valor_env = 100 * id;
    MPI_Send(&valor_env,1,MPI_INT,(id+1)%np,tag, MPI_COMM_WORLD);
    MPI_Recv(&valor_rec, 1,MPI_INT,(id-1)%np,tag, MPI_COMM_WORLD,&st);

    
    printf("\nProcesso %d, rodada %d: enviou %d e recebeu %d\n", id, rodada, valor_env, valor_rec);
    fflush(stdout);
    sleep(3);
    } while (1);

    MPI_Finalize();

    return 0;
}

/*
Desafio: Altere o codigo para o seguinte: n processos sao executados e devem se
comunicar em anel. Sao identificados de 0 a n-1. O processo i envia 100*i para o
processo (i+1), com i começando em 0. O processo n-1 envia 100*(n-1) para o processo
0. Esse ciclo deve ser repetido continuamente (para sempre).

*/
