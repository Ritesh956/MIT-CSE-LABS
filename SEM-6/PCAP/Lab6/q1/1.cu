#include <stdio.h>
#include <cuda.h>

__global__ void convolution1D(int *N, int *M, int *P, int width, int mask_width)
{
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if(i < width)
    {
        int sum = 0;
        int start = i - mask_width/2;

        for(int j = 0; j < mask_width; j++)
        {
            if(start + j >= 0 && start + j < width)
                sum += N[start + j] * M[j];
        }

        P[i] = sum;
    }
}

int main()
{
    int width, mask_width;

    printf("Enter size of input array: ");
    scanf("%d", &width);

    printf("Enter size of mask array (odd number): ");
    scanf("%d", &mask_width);

    int h_N[width], h_M[mask_width], h_P[width];

    printf("Enter elements of input array:\n");
    for(int i=0;i<width;i++)
        scanf("%d",&h_N[i]);

    printf("Enter elements of mask array:\n");
    for(int i=0;i<mask_width;i++)
        scanf("%d",&h_M[i]);

    int *d_N, *d_M, *d_P;

    cudaMalloc(&d_N, width*sizeof(int));
    cudaMalloc(&d_M, mask_width*sizeof(int));
    cudaMalloc(&d_P, width*sizeof(int));

    cudaMemcpy(d_N, h_N, width*sizeof(int), cudaMemcpyHostToDevice);
    cudaMemcpy(d_M, h_M, mask_width*sizeof(int), cudaMemcpyHostToDevice);

    int blockSize = 256;
    int gridSize = (width + blockSize - 1)/blockSize;

    convolution1D<<<gridSize, blockSize>>>(d_N, d_M, d_P, width, mask_width);

    cudaMemcpy(h_P, d_P, width*sizeof(int), cudaMemcpyDeviceToHost);

    printf("Convolution Result:\n");
    for(int i=0;i<width;i++)
        printf("%d ",h_P[i]);
    printf("\n");

    cudaFree(d_N);
    cudaFree(d_M);
    cudaFree(d_P);

    return 0;
}
