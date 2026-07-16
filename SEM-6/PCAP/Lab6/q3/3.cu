#include <stdio.h>
#include <cuda.h>

__global__ void oddEvenSort(int *arr, int n)
{
    int tid = threadIdx.x;

    for(int i=0;i<n;i++)
    {
        if(i%2==0)
        {
            if(tid%2==0 && tid+1<n && arr[tid] > arr[tid+1])
            {
                int temp = arr[tid];
                arr[tid] = arr[tid+1];
                arr[tid+1] = temp;
            }
        }
        else
        {
            if(tid%2==1 && tid+1<n && arr[tid] > arr[tid+1])
            {
                int temp = arr[tid];
                arr[tid] = arr[tid+1];
                arr[tid+1] = temp;
            }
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

    cudaMalloc(&d_arr,n*sizeof(int));
    cudaMemcpy(d_arr,h_arr,n*sizeof(int),cudaMemcpyHostToDevice);

    oddEvenSort<<<1,n>>>(d_arr,n);

    cudaMemcpy(h_arr,d_arr,n*sizeof(int),cudaMemcpyDeviceToHost);

    printf("Sorted array:\n");
    for(int i=0;i<n;i++)
        printf("%d ",h_arr[i]);
    printf("\n");

    cudaFree(d_arr);

    return 0;
}
