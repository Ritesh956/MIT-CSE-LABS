#include <stdio.h>
#include <math.h>
#include <cuda_runtime.h>

__global__ void computeSine(float *angles, float *result, int N)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < N)
        result[i] = sinf(angles[i]);   // single precision sine
}

int main()
{
    int N;
    printf("Enter number of angles: ");
    scanf("%d", &N);

    int size = N * sizeof(float);

    float *h_angles = (float*)malloc(size);
    float *h_result = (float*)malloc(size);

    printf("Enter angles in radians:\n");
    for (int i = 0; i < N; i++)
        scanf("%f", &h_angles[i]);

    float *d_angles, *d_result;
    cudaMalloc(&d_angles, size);
    cudaMalloc(&d_result, size);

    cudaMemcpy(d_angles, h_angles, size, cudaMemcpyHostToDevice);

    int threads = 256;
    int blocks = (N + threads - 1) / threads;

    computeSine<<<blocks, threads>>>(d_angles, d_result, N);

    cudaMemcpy(h_result, d_result, size, cudaMemcpyDeviceToHost);

    printf("Sine values:\n");
    for (int i = 0; i < N; i++)
        printf("%f ", h_result[i]);
    printf("\n");

    cudaFree(d_angles);
    cudaFree(d_result);
    free(h_angles);
    free(h_result);

    return 0;
}
