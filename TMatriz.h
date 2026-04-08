#ifndef TMATRIZ_H
#define TMATRIZ_H

typedef struct TCelula{
    struct TCelula *direita, *abaixo;
    int linha, coluna;
    double valor;
}TCelula;

typedef struct{
    TCelula* cabecaLinhas;
    TCelula* cabecaColunas;
    int nLinhas, nColunas;
}TMatriz;


    void inicializaMatriz (TMatriz* A, int nLinhas, int nColunas);

    int insere(TMatriz* A, int i, int j, double v);

    int retira (TMatriz*A ,int i, int j);

    void LeMatriz(TMatriz* A);

    TMatriz SomaMatriz(TMatriz* A, TMatriz* B);

    TMatriz MultiplicaMatriz(TMatriz* A, TMatriz* B);

    void ApagaMatriz(TMatriz* A);

    void ImprimeMatriz(TMatriz* A);

#endif
