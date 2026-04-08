#include <stdio.h>
#include <stdlib.h>
#include "TMatriz.h"

    void inicializaMatriz (TMatriz* A, int m, int n){ //inicializa células CABEÇA
        A->nLinhas = m;
        A->nColunas = n;

            A->cabecaLinhas = (TCelula*)malloc (m * sizeof(TCelula));
            A->cabecaColunas = (TCelula*)malloc (n * sizeof(TCelula));

                //não trabalhando com a cabeça "mestre"
                for (int i = 0; i < m; i++){
                    A->cabecaLinhas[i].linha = -1; //ponto pois o colchete já fez do endereço algo palpável
                    A->cabecaLinhas[i].coluna = -1;

                    A->cabecaLinhas[i].direita = &A->cabecaLinhas[i];
                    A->cabecaLinhas[i].abaixo = NULL;
                }

                for (int i = 0; i < n; i++){
                    A->cabecaColunas[i].coluna = -1;
                    A->cabecaColunas[i].linha = -1;

                    A->cabecaColunas[i].abaixo = &A->cabecaColunas[i];
                    A->cabecaColunas[i].direita = NULL;
                }

    }

    int insere(TMatriz* A, int i, int j, double v){ //linha i, coluna j
        TCelula* pHorizontal = &A->cabecaLinhas[i]; //endereço da cabeça da posição desejada

            while(pHorizontal->direita->linha != -1 && pHorizontal->direita->coluna < j){ //a ordem aqui importa
                pHorizontal = pHorizontal->direita; //direita++ a grosso modo
            }

                //caso a célula já exista
                if (pHorizontal->direita->linha != -1 && pHorizontal->direita->coluna == j){
                    pHorizontal->direita->valor = v;
                    return 1;
                }

        TCelula* pVertical = &A->cabecaColunas[j];//ponteiros auxiliares

            while (pVertical->abaixo->coluna != -1 && pVertical->abaixo->linha < i){
                pVertical = pVertical->abaixo;
            }

                //inserção
                TCelula* pNovo = (TCelula*) malloc (sizeof(TCelula));

                    if (pNovo == NULL){
                        return 0;
                    }

                pNovo->linha = i;
                pNovo->coluna = j;
                pNovo->valor = v;

                //costura
                pNovo->direita = pHorizontal->direita; //se 4 é novo, 4 segura o 5 antes que o 3 o solte
                pHorizontal->direita = pNovo; //3 solta o 5 e aponta pro 4

                pNovo->abaixo = pVertical->abaixo;
                pVertical->abaixo = pNovo;

        return 1;
    }

    int retira (TMatriz* A, int i, int j){
        TCelula* pHorizontal = &A->cabecaLinhas[i];

            while (pHorizontal->direita->linha != -1 && pHorizontal->direita->coluna < j){
                pHorizontal = pHorizontal->direita;
            }
                //existe elemento na posição desejada?
                if (pHorizontal->direita->linha != -1 && pHorizontal->direita->coluna == j){
                    TCelula* pAlvo = pHorizontal->direita;

                        TCelula* pVertical = &A->cabecaColunas[j];

                            while (pVertical->abaixo->coluna != -1 && pVertical->abaixo != pAlvo){
                                pVertical = pVertical->abaixo;
                            }
                                pHorizontal->direita = pAlvo->direita;
                                pVertical->abaixo = pAlvo->abaixo;

                free(pAlvo);
                return 1;

                }else{
                    return 0;
                }

    }

    void LeMatriz(TMatriz* A){
        int m, n; //ordem
        scanf ("%d, %d", &m, &n);
        inicializaMatriz(A, m, n);

            int i, j;
            double v; //linha, coluna e valor
            while (scanf ("%d, %d, %lf", &i, &j, &v) == 3){
                if (i == 0){//pra PARAR A LEITURA de elementos, digitar "0, 0, 0"
                    break;
                }
                    if (i > 0 && j > 0 && i <= m && j <= n){
                    i--;
                    j--;

                        if (v != 0.0){
                        insere (A, i, j, v);
                        }
                    }
            }
    }

    TMatriz SomaMatriz(TMatriz* A, TMatriz* B){
        TMatriz C;

            if (A->nLinhas != B->nLinhas || A->nColunas != B->nColunas){
                C.nLinhas = 0;
                C.nColunas = 0;
                C.cabecaLinhas = NULL;
                C.cabecaColunas = NULL;
                return C;
            }

                inicializaMatriz(&C, A->nLinhas, A->nColunas);

                    for (int i = 0; i < A->nLinhas; i++){//loop linhas
                        TCelula* pA = A->cabecaLinhas[i].direita;
                        TCelula* pB = B->cabecaLinhas[i].direita;

                        while (pA->linha != -1 || pB->linha != -1){
                            if (pA->coluna == pB->coluna && pA->linha != -1 && pB->linha != -1){
                                double soma = pA->valor + pB->valor;
                                if(soma != 0.0){
                                insere(&C, i, pA->coluna, soma);
                                }
                                pA = pA->direita;
                                pB = pB->direita;
                            }else if (pA-> linha != -1 && (pB->linha == -1 || pA->coluna < pB->coluna)){
                                insere (&C, i, pA->coluna, pA->valor);
                                pA = pA->direita;
                            }else {
                                insere (&C, i, pB->coluna, pB->valor);
                                pB = pB->direita;
                            }
                        }
                    }
        return C;
    }

    TMatriz MultiplicaMatriz(TMatriz* A, TMatriz* B){
        TMatriz C;
            //propriedade: número de colunas de A DEVE ser igual ao número de linhas de B
            if (A->nColunas != B->nLinhas){
                C.nLinhas = 0;
                C.nColunas = 0;
                C.cabecaLinhas = NULL;
                C.cabecaColunas = NULL;
                return C;
            }

                //propriedade: ordem de C: número de linhas de A e número de colunas de B
                inicializaMatriz (&C, A->nLinhas, B->nColunas);

                    for (int i = 0; i < A->nLinhas; i++){
                        for (int j = 0; j < B->nColunas; j++){
                            TCelula* pA = A->cabecaLinhas[i].direita;
                            TCelula* pB = B->cabecaColunas[j].abaixo;

                            double soma = 0.0;

                                while (pA->coluna != -1 && pB->linha != -1){

                                    if (pA->coluna == pB->linha){
                                        soma += pA->valor * pB->valor;
                                        pA = pA->direita;
                                        pB = pB->abaixo;
                                    }else if (pA->coluna < pB->linha){
                                        pA = pA->direita;
                                    }else if (pA->coluna > pB->linha){
                                        pB = pB->abaixo;
                                    }
                                }
                                        if (soma != 0.0){
                                            insere(&C, i, j, soma);
                                        }

                        }
                    }
        return C;
    }

    void ApagaMatriz(TMatriz* A){

        //caso já esteja vazia
        if (A->cabecaLinhas == NULL || A->nLinhas == 0) {
        return;
    }
            for (int i = 0; i < A->nLinhas; i++){
                TCelula* p = A->cabecaLinhas[i].direita;

                    while (p->coluna != -1){
                        TCelula* pAux = p->direita;
                        free(p);
                        p = pAux;
                    }
            }

            free(A->cabecaLinhas);
            free(A->cabecaColunas);
            A->nLinhas = 0;
            A->nColunas = 0;

    }

    void ImprimeMatriz(TMatriz* A){

        if (A->nLinhas == 0) {
            printf("Invalida \n");
        return;
        }

                for (int i = 0; i < A->nLinhas; i++){
                    TCelula* pAux = A->cabecaLinhas[i].direita;
                        for (int j = 0; j < A->nColunas; j++){
                            if (pAux->linha != -1 && pAux->coluna == j){
                                printf ("%.1f\t", pAux->valor);
                                pAux = pAux->direita;
                            }else {
                                printf ("0\t");
                            }
                        }
                    printf ("\n");
                }
    }
