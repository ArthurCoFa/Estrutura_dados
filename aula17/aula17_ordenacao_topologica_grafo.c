//////////////////////////////////////////////////////////////////
// Programa que implementa a ordenação topológica de um dígrafo //
////////////////////////////////////////////////////////////////// 

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

//////////////////////////////
// Declaração de constantes //
//////////////////////////////

#define QTD_VERTICES 1441

///////////////////////////////
// Função que cria o dígrafo //
///////////////////////////////

void construir (int matriz[QTD_VERTICES][QTD_VERTICES], int aleatorio) {
    int adjacencia = 0;
    int i = 0;
    int j = 0;
    char *leitor = (char *) malloc(1024 * sizeof(char));

    // Tem que varrer a matriz inteira
    for (i = 0; i < (QTD_VERTICES); i++) {
        for (j = 0; j < QTD_VERTICES; j++) {
            if (aleatorio) {
                adjacencia = ((rand() % 10) == 0);
            } else {
                printf("Digite <s> se %d for adjacente ao %d: ", i, j);
                scanf("%s", leitor);
                adjacencia = strcmp(leitor, "s") == 0;
            }      
            // Não pode ser espelhada      
            matriz[i][j] = adjacencia;
        }
    }
}

////////////////////////////////////////////////////////////
// Função recursiva que ordena um dígrafo topologicamente //
////////////////////////////////////////////////////////////

void ordenarTopologicoRecursivo (int digrafo[QTD_VERTICES][QTD_VERTICES], int visitado[QTD_VERTICES], int vertice) {
    int i = 0;

    visitado[vertice] = 1;

    for (i = 0; i < QTD_VERTICES; i++) {
        if (digrafo[vertice][i]) {
            if (!visitado[i]){
                ordenarTopologicoRecursivo(digrafo, visitado, i);
            }
        }
    }

    printf("%d\t", vertice);
}

//////////////////////////////////////////////////////////////////////////
// Função recursiva que ordena um dígrafo topologicamente não recursiva //
//////////////////////////////////////////////////////////////////////////

void ordenarTopologico (int digrafo[QTD_VERTICES][QTD_VERTICES]) {
    int vertice = 0;
    int visitado[QTD_VERTICES];

    // Limpeza
    for (vertice = 0; vertice < QTD_VERTICES; vertice++) {
        visitado[vertice] = 0;
    }
    for (vertice = 0; vertice < QTD_VERTICES; vertice++) {
        if (!visitado[vertice]) { // Se não apareceu como pré-requisito de alguém
            ordenarTopologicoRecursivo(digrafo, visitado, vertice);
        }
    }

    printf("\n");
}

//////////////////////////////////////////////
// Função principal de execução do programa //
//////////////////////////////////////////////

int main () {

    int matriz[QTD_VERTICES][QTD_VERTICES];

    srand(time(NULL));

    construir(matriz, 1);

    ordenarTopologico(matriz);

    return 0;
}