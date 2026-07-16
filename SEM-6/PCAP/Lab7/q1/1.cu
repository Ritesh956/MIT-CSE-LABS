#include <stdio.h>
#include <string.h>
#include <cuda.h>

__global__ void countWord(char *sentence, char *word, int *count, int slen, int wlen)
{
    int idx = blockIdx.x * blockDim.x + threadIdx.x;

    if (idx <= slen - wlen)
    {
        int i;
        for (i = 0; i < wlen; i++)
        {
            if (sentence[idx + i] != word[i])
                break;
        }

        if (i == wlen)
        {
            atomicAdd(count, 1);
        }
    }
}

int main()
{
    char h_sentence[200], h_word[50];
    char *d_sentence, *d_word;
    int *d_count;
    int h_count = 0;

    printf("Enter sentence: ");
    fgets(h_sentence, sizeof(h_sentence), stdin);

    printf("Enter word to search: ");
    scanf("%s", h_word);

    int slen = strlen(h_sentence);
    int wlen = strlen(h_word);

    cudaMalloc((void**)&d_sentence, slen);
    cudaMalloc((void**)&d_word, wlen);
    cudaMalloc((void**)&d_count, sizeof(int));

    cudaMemcpy(d_sentence, h_sentence, slen, cudaMemcpyHostToDevice);
    cudaMemcpy(d_word, h_word, wlen, cudaMemcpyHostToDevice);
    cudaMemcpy(d_count, &h_count, sizeof(int), cudaMemcpyHostToDevice);

    int threads = 256;
    int blocks = (slen + threads - 1) / threads;

    countWord<<<blocks, threads>>>(d_sentence, d_word, d_count, slen, wlen);

    cudaMemcpy(&h_count, d_count, sizeof(int), cudaMemcpyDeviceToHost);

    printf("Word repeated %d times\n", h_count);

    cudaFree(d_sentence);
    cudaFree(d_word);
    cudaFree(d_count);

    return 0;
}