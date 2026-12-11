/////////////////////////////////////////////////////////
// Programa que implementa o percorrimento em um grafo //
/////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//////////////////////////////
// Declaração de constantes //
//////////////////////////////

#define QTD_VERTICES 1444

/////////////////////////////
// Função que cria o grafo //
/////////////////////////////

void construir (int matriz[QTD_VERTICES][QTD_VERTICES], int aleatorio) {
    int adjacencia = 0;
    int i = 0;
    int j = 0;

    for (i = 0; i < (QTD_VERTICES - 1); i++) {
        for (j = (i + 1); j < QTD_VERTICES; j++) {
            if (aleatorio) {
                adjacencia = ((rand() % 10) == 0);
            } else {
                printf("Digite <s> se %d for adjacente ao %d: ", i, j);
                char *leitor = (char *) malloc(1024 * sizeof(char));
                scanf("%s", leitor);
                adjacencia = strcmp(leitor, "s") == 0;
            }            
            matriz[i][j] = adjacencia;
            matriz[j][i] = adjacencia;
        }
    }
}

///////////////////////////////////////////////////////
// Função recursiva que procura uma caminho no grafo //
///////////////////////////////////////////////////////

int procurarPercursoRecursivo (int grafo[QTD_VERTICES][QTD_VERTICES], int visitado [QTD_VERTICES], int inicio, int fim) {
    int vizinho = 0;

    if (inicio == fim) {
        return 1;
    }

    visitado[inicio] = 1;
    for (vizinho = 0; vizinho < QTD_VERTICES; vizinho++) {
        if ((grafo[inicio][vizinho]) && (! visitado[vizinho])) {
            if(procurarPercursoRecursivo(grafo, visitado, vizinho, fim)) {
                printf("%d <- ", vizinho);
                return 1;
            }
        }
    }
    return 0;
}

/////////////////////////////////////////////
// Funlção que procura um caminho no grafo //
/////////////////////////////////////////////

void procurarPercurso (int grafo[QTD_VERTICES][QTD_VERTICES], int inicio, int fim) {
    int i = 0;
    int visitado[QTD_VERTICES];
    int encontrei = 0;

    for (i = 0; i < QTD_VERTICES; i++) {
        visitado[i] = 0;
    }

    if (procurarPercursoRecursivo(grafo, visitado, inicio, fim)) {
        printf("%d\n", inicio);
    } else {
        printf("Nao existe caminho entre %d e %d\n", inicio, fim);
    } 
}

//////////////////////////////////////////////
// Função principal de execução do Programa //
//////////////////////////////////////////////

int main () {

    int matriz[QTD_VERTICES][QTD_VERTICES];

    srand(time(NULL));

    construir(matriz, 1);

    procurarPercurso(matriz, 0, 499);

    return 0;
}