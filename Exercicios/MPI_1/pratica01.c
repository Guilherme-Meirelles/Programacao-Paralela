/*

MPI: Pratica 01: Testes iniciais com OPENMPI. Cria processos e passa a eles
os parametros da linha de comando. Os parametros que sao passados sao os mesmos
da funcao main, argc e argv: argv eh um vetor de strings e argc eh a quantidade
de elementos do vetor (strings), incluindo o nome do programa executavel que eh
a primeira string.

Cada processo imprime apenas uma string, desconsiderada a primeira, conforme o
seu numero de identificacao. A identificacao dos processos segue uma ordem
sequencial inteira a partir do 0 (zero). Desta forma, a quantidade de parametros
deve ser equivalente ao numero de processos.

Salve este arquivo com o nome exemplo01.c

Compile-o em um terminal pela linha de comando, da seguinte forma:

>mpicc pratica01.c -o pratica01 <enter>

Depois execute-o pela linha de comando, conforme o seguinte exemplo:

>mpirun -np 7 ./pratica01 AGUA LAMA SOL TERRA MAR CEU GRAMA

Nesse exemnplo, a execucao cria 7 processos e portanto o usuario passa 7
strings de parametros. Variando o numero de processos, o numero de parametros
tambem deve ser variado de forma compativel.

Atencao: talvez seja necessario utilizar a opcao --oversubscribe na
linha de comando do mpirun para permitir executar mais processos doque
o numero de cores/processadores.

Teste a execucao de outras formas, alterando o numero de processos e os
argumentos do executavel.

Analise o codigo e as execucoes.

Execute-o tambem em background.

Antes disso, libere o comando "while (1) {}" que esta como comentario, para o programa nao finalizar.

Entao, para executar em background, coloque um caracter '&' colado no final da linha de comando, por exemplo:

>mpirun -np 7 ./pratica01 AGUA LAMA SOL TERRA MAR CEU GRAMA& <enter> <enter>

Tecle duas vezes o <enter>. Observe que o prompt do terminal sera
liberado, mas os processos continuam em execucao.

Para ver os processos que estao em execucao, use o seguinte comando no
terminal:

>top <enter>

Para sair do comando top digite a letra 'q'.

Para matar os processos em execucao, use o seguinte comando no terminal:

>kill <numero do processo> <enter>

O numero do processo pode ser visualizado pelo comando top.

*/

#include <stdio.h>
#include <stdlib.h>
#include <mpi.h>

//int soma_final = 0;

int main(int argc, char *argv[]){
    int id, np;
    

    MPI_Init(&argc,&argv);
    MPI_Comm_rank(MPI_COMM_WORLD,&id); // id vai de 0 a np-1
    MPI_Comm_size(MPI_COMM_WORLD,&np);

    int N = argc - 1;
    
    int divisao = N / np;
    int resto = N % np;
    int soma_local = 0; 
    int inicio, final;


    if (id < resto){

        inicio = id * divisao + id;
        final = (id + 1) * divisao + +id + 1;
    }
    else {
        inicio = id * divisao + resto;
        final = (id + 1) * divisao + resto;
    }

    
    int quant_elementos = final - inicio;
    int elementos_processo[quant_elementos];
    int numero;
    for (int i = inicio; i < final; i++){
        numero = atoi(argv[i+1]);
        soma_local += numero;
        elementos_processo[i - inicio] = numero;
    }
    
    printf("\nProcesso: %d, Total de Processos: %d, Elementos do processo: ", id, quant_elementos);

    for (int i = 0; i < quant_elementos; i++){
        printf("%d, ", elementos_processo[i]);
    }
    printf("\n Soma dos elementos processados: %d \n", soma_local);
    /*
    fflush(stdout); //forca a saida da impressao antes de entrar em loop vazio
    while (1) {};
    */
    
    MPI_Finalize();

}

/*
Desafio: modifique o codigo para passar um vetor de inteiros pelos parametros da linha
de execucao. Cada processo deve imprimir a sua fatia proporcional de elementos e a
respectiva somatoria dos elementos. O tamanho do vetor nao precisa ser multiplo perfeito
do numero de processos.
*/
