#include <stdio.h>
#include <stdlib.h>
#include <time.h>



#define MAXCOEFF 100

int countDet(int**, unsigned int);
void printMatrix(int**, unsigned int);
void deallocMatrix(int **, unsigned int);

int main(){
    unsigned int N = 0;
    char st = 0;
    puts("Enter N:");
    scanf("%u", &N);
    int * B = (int *)malloc(sizeof(int) * N);
    int ** A = (int **)malloc(sizeof(int *) * N);
    for(int i = 0; i < N; i++) A[i] = (int *)malloc(sizeof(int) * N); 
    puts("Fill the matrix with random values?(Y/N):");
    scanf("%c", &st);
    scanf("%c", &st);
    switch(st){
        case 'Y':
        case 'y':
            srand(time(0));
            for(int i = 0; i < N; i++){
                for(int k = 0; k < N; k++){
                    A[i][k] = rand() % MAXCOEFF;
                    printf("%2d ", A[i][k]);
                }
                B[i] = rand() % MAXCOEFF;
                printf("| %2d", B[i]);
                puts("");
            }
        break;
        default:
            puts("Then enter the values by hand\n");
            for(int i = 0; i < N; i++){
                puts("Enter the coefficients (Ax0, Bx2...Nxn): ");
                for(int k = 0; k < N; k++){
                    scanf("%d",  &A[i][k]);
                }
                printf("Enter the right side of the equation (... = C): ");
                scanf("%d", &B[i]);
            }

    }

    puts("\nStarting calculation:");
    int detA = countDet(A, N);
    if(detA == 0){
        printf("No single solution (detA = 0)\n");
        return 0;
    }

    for(int i = 0; i < N; i++){
        for(int k = 0; k < N; k++){
            A[k][i] += B[k];
            B[k] = A[k][i] - B[k];
            A[k][i] -= B[k];
        }
        printf("x%d = %f\n", i, (float)countDet(A, N)/detA);
        for(int k = 0; k < N; k++){
            A[k][i] += B[k];
            B[k] = A[k][i] - B[k];
            A[k][i] -= B[k];
        }
    }
    deallocMatrix(A, N); free(B);
    return 0;
}

int countDet(int ** matrix, unsigned int N){
    int sum = 0;
    int ** minor = NULL;
    if(N > 2){
        minor = (int **)malloc(sizeof(int *) * (N-1));
        for(int j = 0; j < N-1; j++) minor[j] = (int *) malloc(sizeof(int) * (N-1));
        for(int i = 0; i < N; i++){
            for(int j = 0; j < N-1; j++){
                unsigned char tj = j >= i ? j + 1: j;
                for(int k = 0; k < N-1; k++)
                    minor[j][k] = matrix[tj][k+1];
            }

            //printf("\nMinor %d:\n", i);
            //printMatrix(minor, N-1);
            sum += matrix[i][0] * (countDet(minor, N-1) * (i % 2 == 0?1:-1));
        }
        //return sum;
    } else
        sum = matrix[0][0] * matrix[1][1] - matrix[0][1] * matrix[1][0];
    //printf("det = %d\n", sum);
    if(minor)
        deallocMatrix(minor, N-1);
    return sum;
}


void deallocMatrix(int ** matrix, unsigned int N){
    //printf("deallocating %d with length %d\n", matrix, N);
    for(int i = 0; i < N; i++){
    //    printf("i: %d , %d , el: %d\n", i, matrix[i], matrix[i][0]);
        free(matrix[i]);
    }
    free(matrix);
}

void printMatrix(int ** matrix, unsigned int N){
    puts("");
    for(int i = 0 ; i < N; i++){
        for(int j = 0; j < N; j++)
            printf("%2d ", matrix[i][j]);
        puts("");
    }
    puts("\n");
}