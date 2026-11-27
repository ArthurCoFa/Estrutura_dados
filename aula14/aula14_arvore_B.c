//////////////////////////////////////////////////////////////
// Programa Magnífico e Bonitão que Implementa uma Árvore B //
//////////////////////////////////////////////////////////////

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

//////////////////////////////
// Declaração de constantes //
//////////////////////////////

#define QUANTIDADE_CHAVES 5
#define QUANTIDADE_FILHOS QUANTIDADE_CHAVES + 1

///////////////////////////////
// Declaração das estruturas //
///////////////////////////////

struct no {
    int chaves[QUANTIDADE_CHAVES];
    struct no *filhos[QUANTIDADE_FILHOS];
    // Vetor de ponteiros, mistura de alocação estática com dinâmica
    int folha;
    int qtdChaves;
};

struct retornoRecursao {
    int chaveDoMeio;
    struct no *filhoDoMeio;    
};

///////////////////////////////////////
// Função que insere uma chave no nó //
///////////////////////////////////////

void inserirChaveNaFolha(struct no *raiz, int numero, struct no *filho) {
    int i = 0; // Variável contadora
    int encontrei = 0; // Booleano para saber se achei o lugar certo
    int lugarCerto = 0; // Índice correto da chave

    for (i = 0; i < raiz -> qtdChaves; i++) { // Esquerda para direita
        // Não preciso percorrer o vetor inteiro, pq ele pode não estar cheio
        if (raiz -> chaves[i] > numero) { // Achei a posição
            encontrei = 1;
            lugarCerto = i;
            break;
        }
    }

    if (!encontrei) {
        lugarCerto = raiz -> qtdChaves;
    }

    for (i = (raiz -> qtdChaves - 1); i >= lugarCerto; i--) { // Direita para esquerda
        raiz -> chaves[i + 1] = raiz -> chaves[i];
        raiz -> filhos[i + 2] = raiz -> filhos[i + 1];
    }

    raiz -> chaves[lugarCerto] = numero;
    raiz -> filhos[lugarCerto] = filho;

    raiz -> qtdChaves++;
}

/////////////////////////////////////////
// Função que imprimi a chave de um nó //
/////////////////////////////////////////

void imprimirChavesDoNo (struct no *raiz){
    int i = 0;

    for (i = 0; i < raiz -> qtdChaves; i++) {
        printf("%d, ", raiz -> chaves[i]);
    }
}


/////////////////////////////////////////////////////
// Função recursiva que insere uma chave na Árvore //
/////////////////////////////////////////////////////

struct retornoRecursao *inserirChaveNaArvoreRecursivo (struct no * raiz, int chave, struct no *filho) {
    int i = 0;

    // Cenário difícil, não é uma folha tem que procurar a folha correta
    if ((!raiz -> folha) && (filho == NULL)) {
        int indiceFilho = 0;
        int encontrei = 0;
        for (i = 0; i < raiz -> qtdChaves; i++) {
            if (raiz -> chaves[i] > chave) {
                indiceFilho = i;
                encontrei = 1;
                break;
            }
        }

        if (!encontrei) {
            indiceFilho = raiz -> qtdChaves;
        }

        struct retornoRecursao *retorno = inserirChaveNaArvoreRecursivo(raiz -> filhos[indiceFilho], chave, filho);

        if (retorno != NULL) {
            retorno = inserirChaveNaArvoreRecursivo(raiz, retorno -> chaveDoMeio, retorno -> filhoDoMeio);
        }

        return retorno;
    }

    // Cenário fácil, é folha e não está cheia
    if ((raiz -> qtdChaves < QUANTIDADE_CHAVES)) {
        inserirChaveNaFolha(raiz, chave, filho);
        return NULL;
    }

    // Cenário difícil, é folha e está cheio, 
    // Aqui devemos salvar o número central, mover a parte maior para um novo nó e deixar o resto no nó velho
    int indiceDoMeio = (raiz -> qtdChaves / 2);
    int chaveDoMeio = raiz -> chaves[indiceDoMeio];

    struct no *novoNo = (struct no *) malloc(sizeof(struct no));
    novoNo -> folha = raiz -> folha;
    int novoIndice = 0;
    for (i = (indiceDoMeio + 1); i < raiz -> qtdChaves; i++) {
        novoNo -> chaves[novoIndice] = raiz -> chaves[i];
        novoNo -> filhos[novoIndice] = raiz -> filhos[i];
        novoIndice++;
    }
    novoNo -> filhos[novoIndice] = raiz -> filhos[raiz -> qtdChaves];

    // Ajustar quantidades
    novoNo -> qtdChaves = indiceDoMeio - ((raiz -> qtdChaves % 2) == 0 ? 1 : 0);
    // Se for par a quantidade fica diferente, se for ímpar fica igual as quantidades
    raiz -> qtdChaves = indiceDoMeio;

    if (chave < chaveDoMeio) {
        inserirChaveNaFolha(raiz, chave, filho);
    } else {
        inserirChaveNaFolha(novoNo, chave, filho);
    }

    struct retornoRecursao *retorno = (struct retornoRecursao *) malloc(sizeof(struct retornoRecursao));
    retorno -> chaveDoMeio = chaveDoMeio;
    retorno -> filhoDoMeio = novoNo;

    return retorno;
}

/////////////////////////////////
// Função que imprime a Árvore //
/////////////////////////////////

void imprimir(struct no *raiz, char *indentacao) {
    if (raiz == NULL) return;

    printf("%s\n", indentacao);
    imprimirChavesDoNo(raiz);

    char *temp = (char *) malloc (1024 * sizeof(char));
    strcpy(temp, indentacao);
    strcat(temp, "___");

    int i = 0;
    for (i = 0; i < raiz -> qtdChaves; i++) {
        imprimir(raiz -> filhos[i], temp);
    }
}

/////////////////////////////////////////////////////////
// Função que insere uma chave na Árvore não Recursiva //
/////////////////////////////////////////////////////////

struct no *inserirChaveNaArvore (struct no *raiz, int chave) {
    struct retornoRecursao *retorno = inserirChaveNaArvoreRecursivo(raiz, chave, NULL);

    if (retorno == NULL) {
        return raiz;
    }
    struct no *novaRaiz = (struct no *) malloc(sizeof(struct no));
    novaRaiz -> folha = 0;
    novaRaiz -> qtdChaves = 1;
    novaRaiz -> chaves[0] = retorno -> chaveDoMeio;
    novaRaiz -> filhos[0] = raiz;
    novaRaiz -> filhos[1] = retorno -> filhoDoMeio;
    return novaRaiz;
}

//////////////////////////////////////////////
// Função principal de execução do programa //
//////////////////////////////////////////////

int main() {

    struct no *raiz = (struct no *) malloc(sizeof(struct no));
    raiz -> qtdChaves = 0;
    raiz -> folha = 1;
    // Inicialização da aleatoriedade
    time_t t;
    srand(time(&t));

    // Inserçãp de chaves
    int i = 0;
    int tamanho = 10;
    for (i = 0; i < 10; i++) {
        raiz = inserirChaveNaArvore(raiz, rand() % tamanho);
    }
    // Impressão
    imprimir(raiz, "");

    printf("\n");

    return 0;
}
