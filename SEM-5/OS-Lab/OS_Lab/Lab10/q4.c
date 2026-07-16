#include <stdio.h>

typedef struct {
    int page;
    int ref_bit;
} Frame;

int main() {
    int framesCount, pagesCount;
    printf("Enter number of frames: ");
    scanf("%d", &framesCount);

    Frame frames[framesCount];
    for (int i = 0; i < framesCount; i++) {
        frames[i].page = -1;
        frames[i].ref_bit = 0;
    }

    printf("Enter number of pages: ");
    scanf("%d", &pagesCount);
    int pages[pagesCount];
    printf("Enter page reference string:\n");
    for (int i = 0; i < pagesCount; i++) scanf("%d", &pages[i]);

    int pointer = 0, pageFaults = 0, hits = 0;

    for (int i = 0; i < pagesCount; i++) {
        int page = pages[i];
        int found = 0;

        for (int j = 0; j < framesCount; j++) {
            if (frames[j].page == page) {
                frames[j].ref_bit = 1;
                found = 1;
                hits++;
                break;
            }
        }

        if (!found) {
            while (frames[pointer].ref_bit == 1) {
                frames[pointer].ref_bit = 0;
                pointer = (pointer + 1) % framesCount;
            }
            frames[pointer].page = page;
            frames[pointer].ref_bit = 1;
            pointer = (pointer + 1) % framesCount;
            pageFaults++;
        }

        printf("Frame state after page %d: ", page);
        for (int k = 0; k < framesCount; k++)
            if (frames[k].page != -1)
                printf("[%d|%d] ", frames[k].page, frames[k].ref_bit);
        printf("\n");
    }

    printf("\nTotal Page Faults = %d\n", pageFaults);
    printf("Hit Ratio = %.2f\n", (float)hits / pagesCount);

    return 0;
}
