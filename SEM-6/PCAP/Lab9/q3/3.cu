#include <stdio.h>
#include <stdlib.h>
#include <cuda_runtime.h>

__global__ void processMatrix(int *A, int *B, int M, int N) {
    int row = blockIdx.y * blockDim.y + threadIdx.y;
    int col = blockIdx.x * blockDim.x + threadIdx.x;

    if (row < M && col < N) {
        int index = row * N + col;

        // Border elements remain same
        if (row == 0 || row == M - 1 || col == 0 || col == N - 1) {
            B[index] = A[index];
        } 
        // Non-border → 1's complement
        else {
            B[index] = ~A[index];
        }
    }
}

// Print full 32-bit binary
void printBinary(int num) {
    for (int i = 31; i >= 0; i--) {
        printf("%d", (num >> i) & 1);
    }
}

int main() {
    int M, N;

    printf("Enter M and N: ");
    scanf("%d %d", &M, &N);

    int size = M * N * sizeof(int);

    int *h_A = (int *)malloc(size);
    int *h_B = (int *)malloc(size);

    printf("Enter matrix elements:\n");
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            scanf("%d", &h_A[i * N + j]);
        }
    }

    int *d_A, *d_B;
    cudaMalloc((void **)&d_A, size);
    cudaMalloc((void **)&d_B, size);

    cudaMemcpy(d_A, h_A, size, cudaMemcpyHostToDevice);

    // Configure grid properly
    dim3 threadsPerBlock(16, 16);
    dim3 numBlocks((N + 15) / 16, (M + 15) / 16);

    processMatrix<<<numBlocks, threadsPerBlock>>>(d_A, d_B, M, N);

    cudaMemcpy(h_B, d_B, size, cudaMemcpyDeviceToHost);

    printf("\nResult:\n");
    for (int i = 0; i < M; i++) {
        for (int j = 0; j < N; j++) {
            int val = h_B[i * N + j];

            // Print border normally, inner in binary
            if (i == 0 || i == M - 1 || j == 0 || j == N - 1) {
                printf("%d ", val);
            } else {
                printBinary(val);
                printf(" ");
            }
        }
        printf("\n");
    }

    // Free memory
    free(h_A);
    free(h_B);
    cudaFree(d_A);
    cudaFree(d_B);

    return 0;
}