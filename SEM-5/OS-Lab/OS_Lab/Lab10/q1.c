#include <stdio.h>
#include <stdlib.h>

typedef struct mab {
    int offset;
    int size;
    int allocated;
    struct mab *next;
    struct mab *prev;
} Mab;

typedef Mab* MabPtr;

MabPtr createBlock(int offset, int size) {
    MabPtr newBlock = (MabPtr)malloc(sizeof(Mab));
    newBlock->offset = offset;
    newBlock->size = size;
    newBlock->allocated = 0;
    newBlock->next = newBlock->prev = NULL;
    return newBlock;
}

// Merge adjacent free blocks
MabPtr memMerge(MabPtr head) {
    MabPtr temp = head;
    while (temp && temp->next) {
        if (!temp->allocated && !temp->next->allocated) {
            temp->size += temp->next->size;
            MabPtr del = temp->next;
            temp->next = del->next;
            if (del->next) del->next->prev = temp;
            free(del);
        } else {
            temp = temp->next;
        }
    }
    return head;
}

// Split block if needed
MabPtr memSplit(MabPtr block, int size) {
    if (block->size > size) {
        MabPtr newBlock = createBlock(block->offset + size, block->size - size);
        newBlock->next = block->next;
        if (block->next) block->next->prev = newBlock;
        block->next = newBlock;
        newBlock->prev = block;
        block->size = size;
    }
    block->allocated = 1;
    return block;
}

// First Fit
MabPtr firstFit(MabPtr head, int size) {
    MabPtr temp = head;
    while (temp) {
        if (!temp->allocated && temp->size >= size)
            return memSplit(temp, size);
        temp = temp->next;
    }
    return NULL;
}

// Best Fit
MabPtr bestFit(MabPtr head, int size) {
    MabPtr temp = head, best = NULL;
    while (temp) {
        if (!temp->allocated && temp->size >= size)
            if (!best || temp->size < best->size)
                best = temp;
        temp = temp->next;
    }
    if (best) return memSplit(best, size);
    return NULL;
}

// Worst Fit
MabPtr worstFit(MabPtr head, int size) {
    MabPtr temp = head, worst = NULL;
    while (temp) {
        if (!temp->allocated && temp->size >= size)
            if (!worst || temp->size > worst->size)
                worst = temp;
        temp = temp->next;
    }
    if (worst) return memSplit(worst, size);
    return NULL;
}

void printMemory(MabPtr head) {
    MabPtr temp = head;
    printf("\nMemory Blocks:\nOffset\tSize\tAllocated\n");
    while (temp) {
        printf("%d\t%d\t%s\n", temp->offset, temp->size,
               temp->allocated ? "Yes" : "No");
        temp = temp->next;
    }
}

int main() {
    // Initial memory: 1000 units
    MabPtr head = createBlock(0, 1000);
    int choice, size;
    printf("1. First Fit\n2. Best Fit\n3. Worst Fit\nEnter your choice: ");
    scanf("%d", &choice);
    printf("Enter block size to allocate: ");
    scanf("%d", &size);

    MabPtr allocated = NULL;
    switch (choice) {
        case 1: allocated = firstFit(head, size); break;
        case 2: allocated = bestFit(head, size); break;
        case 3: allocated = worstFit(head, size); break;
        default: printf("Invalid choice\n"); return 0;
    }

    if (allocated)
        printf("Block allocated at offset %d, size %d\n", allocated->offset, allocated->size);
    else
        printf("No suitable block found!\n");

    printMemory(head);
    return 0;
}
