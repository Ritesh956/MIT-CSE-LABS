#include <stdio.h>
#include <cuda_runtime.h>


#define WIDTH 16
#define MASK_WIDTH 5
#define TILE_SIZE 4  


__global__ void tiledConvolution1D(int *N, int *M, int *P, int width) {
  
   __shared__ int Ns[TILE_SIZE + MASK_WIDTH - 1]; 


   int tx = threadIdx.x;
   int start = blockIdx.x * TILE_SIZE;


   int half = MASK_WIDTH / 2;


   int index = start + tx - half;


   if (index >= 0 && index < width)
       Ns[tx] = N[index];
   else
       Ns[tx] = 0;


   if (tx < MASK_WIDTH - 1) {
       int haloIndex = start + TILE_SIZE + tx - half;
       if (haloIndex >= 0 && haloIndex < width)
           Ns[tx + TILE_SIZE] = N[haloIndex];
       else
           Ns[tx + TILE_SIZE] = 0;
   }


   __syncthreads();


   int sum = 0;
   for (int j = 0; j < MASK_WIDTH; j++) {
       sum += Ns[tx + j] * M[j];
   }


   int outputIndex = start + tx;
   if (outputIndex < width) {
       P[outputIndex] = sum;
   }
}


int main() {
   int h_N[WIDTH], h_M[MASK_WIDTH], h_P[WIDTH];
   int *d_N, *d_M, *d_P;


   printf("Enter %d elements of input array:\n", WIDTH);
   for (int i = 0; i < WIDTH; i++) {
       scanf("%d", &h_N[i]);
   }


   printf("Enter %d elements of mask:\n", MASK_WIDTH);
   for (int i = 0; i < MASK_WIDTH; i++) {
       scanf("%d", &h_M[i]);
   }


   cudaMalloc((void**)&d_N, WIDTH * sizeof(int));
   cudaMalloc((void**)&d_M, MASK_WIDTH * sizeof(int));
   cudaMalloc((void**)&d_P, WIDTH * sizeof(int));


   cudaMemcpy(d_N, h_N, WIDTH * sizeof(int), cudaMemcpyHostToDevice);
   cudaMemcpy(d_M, h_M, MASK_WIDTH * sizeof(int), cudaMemcpyHostToDevice);


   int blockSize = TILE_SIZE;
   int gridSize = (WIDTH + TILE_SIZE - 1) / TILE_SIZE;


   tiledConvolution1D<<<gridSize, blockSize>>>(d_N, d_M, d_P, WIDTH);


   cudaMemcpy(h_P, d_P, WIDTH * sizeof(int), cudaMemcpyDeviceToHost);


   printf("\nOutput array:\n");
   for (int i = 0; i < WIDTH; i++) {
       printf("%d ", h_P[i]);
   }
   printf("\n");


   cudaFree(d_N);
   cudaFree(d_M);
   cudaFree(d_P);


   return 0;
}
