//////////////////////////////////////
// Programa que implementa um grafo //
//////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

/////////////////////////////
// Definição de constantes //
/////////////////////////////

#define QTD_VERTICES 1447
// Max vertices Linux 1446
// Max vertices MacOs 1447

/////////////////////////////////
// Função que constroi o grafo //
/////////////////////////////////

void construirGrafo(int matrizAdjacencias[QTD_VERTICES][QTD_VERTICES], int aleatorio) {
    int adjacencia = 0; // Tem conexão ou não
    int i = 0;
    int j = 0;
    char *leitor = (char *) malloc(1024 * sizeof(char));
    for (i = 0; i < (QTD_VERTICES - 1); i++){ // Só até o penúltimo, pois o último já foi comparado
        for (j = i + 1; j < (QTD_VERTICES); j++) { // Sempre começando com o próximo para comparar com o i
            if (aleatorio) {
                adjacencia = (rand() % 2);
            } else {
                printf("Digite <s> se %d for adjacente ao %d: ", i, j);
                scanf("%s", leitor);
                adjacencia = strcmp(leitor, "s") == 0;
            }
            matrizAdjacencias[i][j] = adjacencia;
            matrizAdjacencias[j][i] = adjacencia;
        }
    }
    free(leitor);
}

////////////////////////////////////////
// Função que imprime o grafo na tela //
////////////////////////////////////////

void imprimir (int matrizAdjacencia[QTD_VERTICES][QTD_VERTICES]) {
    int i = 0;
    int j = 0;
    printf("Vértice \t Vizinhança \n");
    for (i = 0; i < QTD_VERTICES; i++) {
        printf("%d \t\t", i);
        for (j = 0; j < QTD_VERTICES; j++) {
            if (matrizAdjacencia[i][j]){
                printf("%d, ", j);
            }
        }
        printf("\n");
    }
}

/////////////////////////////////////////////////
// Função que procura o vértice com maior grau //
/////////////////////////////////////////////////

void procurarMaiorGrau (int matrizAdjacencia[QTD_VERTICES][QTD_VERTICES]) {
    int i = 0;
    int j = 0;
    int contador = 0;
    int maiorGrau = 0;
    int vertice = 0;

    for (i = 0; i < QTD_VERTICES; i++) {
        contador = 0;

        for (j = 0; j < QTD_VERTICES; j++) {
            if (matrizAdjacencia[i][j]) {
                contador++;
            }
            if (contador > maiorGrau) {
                vertice = i;
                maiorGrau = contador;
            }
        }
    }

    printf("O vertice mais popular eh %d com grau %d\n", vertice, maiorGrau);
}

//////////////////////////////////////////////
// Função principal de execução do programa //
//////////////////////////////////////////////

int main(){

    // Declaração de variáveis
    int grafo[QTD_VERTICES][QTD_VERTICES];
    int i = 0;
    int j = 0;

    // Inicialização da aleatoriedade
    time_t t;
    srand(time(&t));

    // Limpeza do grafo
    for (i = 0; i < QTD_VERTICES; i++){
        for (j = 0; j < QTD_VERTICES; j++) {
            grafo[i][j] = 0;
        }
    }

    // Construção
    construirGrafo(grafo, 1);

    imprimir(grafo);
    
    procurarMaiorGrau(grafo);

    return 0;
}