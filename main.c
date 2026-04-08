#include <stdio.h>
#include <stdlib.h>
#include "TMatriz.h"

int main(void){
    TMatriz A, B, C;

        //MATRIZ A
        printf ("Leitura matriz A: \n");
            LeMatriz(&A);
        printf ("\nMatriz A: \n");
            ImprimeMatriz(&A);

        //MATRIZ B
        printf ("\nLeitura matriz B: \n");
            LeMatriz(&B);
        printf ("\nMatriz B: \n");
            ImprimeMatriz(&B);

            //SOMA
            C = SomaMatriz(&A, &B);
            printf ("Matriz C: soma A + B: \n");
            ImprimeMatriz(&C);

                ApagaMatriz(&B);
                ApagaMatriz(&C);

        printf ("\nLeitura matriz B: \n");
            LeMatriz(&B);
        printf ("\nMatriz A: \n");
            ImprimeMatriz(&A);
        printf ("\nMatriz B: \n");
            ImprimeMatriz(&B);

            C = SomaMatriz(&A, &B);
            printf ("\nMatriz C: soma A + B: \n");
            ImprimeMatriz(&C);

            ApagaMatriz(&C);

            //MULTIPLICAÇÃO
            C = MultiplicaMatriz(&A, &B);
            printf ("\nMatriz C: multiplicacao A * B: \n");
            ImprimeMatriz(&C);

            ApagaMatriz(&C);

            C = MultiplicaMatriz(&B, &B);
            printf ("\nMatriz C: multiplicacao B * B: \n");
            ImprimeMatriz(&C);

                printf ("\nMatriz A: \n");
                ImprimeMatriz(&A);

                printf ("\nMatriz B: \n");
                ImprimeMatriz(&B);

                printf ("\nMatriz C: \n");
                ImprimeMatriz(&C);

                    ApagaMatriz(&A);
                    ApagaMatriz(&B);
                    ApagaMatriz(&C);

    return 0;
}
