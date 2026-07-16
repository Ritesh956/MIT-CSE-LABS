#include <stdio.h>
#include <cuda_runtime.h>


#define N 10             
#define MASK_WIDTH 5     


__constant__ int d_mask[MASK_WIDTH];


__global__ void convolution1D(int *input, int *output, int n) {
   int i = threadIdx.x + blockIdx.x * blockDim.x;
   int half = MASK_WIDTH / 2;


   if (i < n) {
       int sum = 0;


       for (int j = 0; j < MASK_WIDTH; j++) {
           int idx = i - half + j;


           if (idx >= 0 && idx < n) {
               sum += input[idx] * d_mask[j];
           }
       }


       output[i] = sum;
   }
}


int main() {
   int h_input[N], h_output[N], h_mask[MASK_WIDTH];
   int *d_input, *d_output;


   printf("Enter %d elements of input array:\n", N);
   for (int i = 0; i < N; i++) {
       scanf("%d", &h_input[i]);
   }


   printf("Enter %d elements of mask:\n", MASK_WIDTH);
   for (int i = 0; i < MASK_WIDTH; i++) {
       scanf("%d", &h_mask[i]);
   }


   cudaMalloc((void**)&d_input, N * sizeof(int));
   cudaMalloc((void**)&d_output, N * sizeof(int));


   cudaMemcpy(d_input, h_input, N * sizeof(int), cudaMemcpyHostToDevice);


   cudaMemcpyToSymbol(d_mask, h_mask, MASK_WIDTH * sizeof(int));


   int blockSize = 256;
   int gridSize = (N + blockSize - 1) / blockSize;


   convolution1D<<<gridSize, blockSize>>>(d_input, d_output, N);


   cudaMemcpy(h_output, d_output, N * sizeof(int), cudaMemcpyDeviceToHost);


   printf("\nOutput array:\n");
   for (int i = 0; i < N; i++) {
       printf("%d ", h_output[i]);
   }
   printf("\n");


   cudaFree(d_input);
   cudaFree(d_output);


   return 0;
}
