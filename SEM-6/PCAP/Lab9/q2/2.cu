#include <stdio.h>#include <cuda_runtime.h>
#include <math.h>
__global__ void transform_matrix(int *A, int rows, int cols)
{
int row = threadIdx.y;
int col = threadIdx.x;
if (row < rows && col < cols)
{
int index = row * cols + col;
int power = row + 1;
int value = A[index];
int result = 1;
for (int i = 0; i < power; i++)
{
result *= value;
}
A[index] = result;
}
}
int main()
{
int rows, cols;
printf("Enter number of rows and columns: ");
scanf("%d %d", &rows, &cols);
int size = rows * cols;
int h_A[100];
printf("Enter matrix elements:\n");
for (int i = 0; i < size; i++)
{scanf("%d", &h_A[i]);
}
int *d_A;
cudaMalloc((void**)&d_A, size * sizeof(int));
cudaMemcpy(d_A, h_A, size * sizeof(int), cudaMemcpyHostToDevice);
dim3 threads(cols, rows);
transform_matrix<<<1, threads>>>(d_A, rows, cols);
cudaMemcpy(h_A, d_A, size * sizeof(int), cudaMemcpyDeviceToHost);
printf("\nTransformed Matrix:\n");
for (int i = 0; i < rows; i++)
{
for (int j = 0; j < cols; j++)
{
printf("%d ", h_A[i * cols + j]);
}
printf("\n");
}
cudaFree(d_A);
return 0;
}