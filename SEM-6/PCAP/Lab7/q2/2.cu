#include <stdio.h>
#include <string.h>
#include <cuda.h>

__global__ void generateRS(char *S, char *RS, int n)
{
    int tid = threadIdx.x;

    if (tid < n)
    {
        for (int i = 0; i < n - tid; i++)
        {
            RS[tid * n + i] = S[i];
        }
    }
}

int main()
{
    char h_S[100];
    char *d_S, *d_RS;
    int n;

    printf("Enter string S: ");
    scanf("%s", h_S);

    n = strlen(h_S);

    int size_RS = n * n;

    char h_RS[size_RS];

    cudaMalloc((void**)&d_S, n);
    cudaMalloc((void**)&d_RS, size_RS);

    cudaMemcpy(d_S, h_S, n, cudaMemcpyHostToDevice);

    generateRS<<<1, n>>>(d_S, d_RS, n);

    cudaMemcpy(h_RS, d_RS, size_RS, cudaMemcpyDeviceToHost);

    printf("Output RS: ");
    for (int i = 0; i < size_RS; i++)
    {
        if (h_RS[i] != '\0')
            printf("%c", h_RS[i]);
    }

    printf("\n");

    cudaFree(d_S);
    cudaFree(d_RS);

    return 0;
}