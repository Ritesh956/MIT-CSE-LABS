#include <stdio.h>
#include <cuda.h>

__global__ void selectionSortKernel(int *arr, int n)
{
    for(int i = 0; i < n-1; i++)
    {
        int min_idx = i;

        for(int j = i+1; j < n; j++)
        {
            if(arr[j] < arr[min_idx])
                min_idx = j;
        }

        if(min_idx != i)
        {
            int temp = arr[i];
            arr[i] = arr[min_idx];
            arr[min_idx] = temp;
        }
        __syncthreads();
    }
}

int main()
{
    int n;

    printf("Enter number of elements: ");
    scanf("%d",&n);

    int h_arr[n];

    printf("Enter elements:\n");
    for(int i=0;i<n;i++)
        scanf("%d",&h_arr[i]);

    int *d_arr;

    cudaMalloc(&d_arr, n*sizeof(int));
    cudaMemcpy(d_arr, h_arr, n*sizeof(int), cudaMemcpyHostToDevice);

    selectionSortKernel<<<1,1>>>(d_arr,n);

    cudaMemcpy(h_arr,d_arr,n*sizeof(int),cudaMemcpyDeviceToHost);

    printf("Sorted array:\n");
    for(int i=0;i<n;i++)
        printf("%d ",h_arr[i]);
    printf("\n");

    cudaFree(d_arr);

    return 0;
}
