#include <stdio.h>
#include <cuda.h>

#define N 3

// (a) Row-wise kernel
__global__ void mulRow(int A[N][N], int B[N][N], int C[N][N]) {
    int row = threadIdx.x;
    if (row < N) {
        for (int j = 0; j < N; j++) {
            C[row][j] = 0;
            for (int k = 0; k < N; k++)
                C[row][j] += A[row][k] * B[k][j];
        }
    }
}

// (b) Column-wise kernel
__global__ void mulCol(int A[N][N], int B[N][N], int C[N][N]) {
    int col = threadIdx.x;
    if (col < N) {
        for (int i = 0; i < N; i++) {
            C[i][col] = 0;
            for (int k = 0; k < N; k++)
                C[i][col] += A[i][k] * B[k][col];
        }
    }
}

// (c) Element-wise kernel
__global__ void mulElem(int A[N][N], int B[N][N], int C[N][N]) {
    int i = threadIdx.x;
    int j = threadIdx.y;
    if (i < N && j < N) {
        C[i][j] = 0;
        for (int k = 0; k < N; k++)
            C[i][j] += A[i][k] * B[k][j];
    }
}

void printMatrix(int M[N][N]) {
    for(int i=0;i<N;i++){
        for(int j=0;j<N;j++)
            printf("%d ", M[i][j]);
        printf("\n");
    }
}

int main() {
    int A[N][N], B[N][N], C[N][N];

    printf("Enter Matrix A:\n");
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            scanf("%d",&A[i][j]);

    printf("Enter Matrix B:\n");
    for(int i=0;i<N;i++)
        for(int j=0;j<N;j++)
            scanf("%d",&B[i][j]);

    int (*dA)[N], (*dB)[N], (*dC)[N];

    cudaMalloc(&dA, sizeof(A));
    cudaMalloc(&dB, sizeof(B));
    cudaMalloc(&dC, sizeof(C));

    cudaMemcpy(dA, A, sizeof(A), cudaMemcpyHostToDevice);
    cudaMemcpy(dB, B, sizeof(B), cudaMemcpyHostToDevice);

    // Choose kernel
    mulElem<<<1, dim3(N,N)>>>(dA, dB, dC);
    // mulRow<<<1,N>>>(dA,dB,dC);
    // mulCol<<<1,N>>>(dA,dB,dC);

    cudaMemcpy(C, dC, sizeof(C), cudaMemcpyDeviceToHost);

    printf("Result Matrix:\n");
    printMatrix(C);

    cudaFree(dA); cudaFree(dB); cudaFree(dC);
    return 0;
}