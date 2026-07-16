#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int pid, burst, priority, remaining;
} Process;

void roundRobin(Process p[], int n, int quantum) {
    int time = 0;
    printf("\n-- Round Robin Queue (Q1) --\n");
    while (1) {
        int done = 1;
        for (int i = 0; i < n; i++) {
            if (p[i].remaining > 0) {
                done = 0;
                if (p[i].remaining > quantum) {
                    time += quantum;
                    p[i].remaining -= quantum;
                    printf("P%d -> ", p[i].pid);
                } else {
                    time += p[i].remaining;
                    p[i].remaining = 0;
                    printf("P%d(F) ", p[i].pid);
                }
            }
        }
        if (done) break;
    }
    printf("\nTotal Time: %d\n", time);
}

void priorityScheduling(Process p[], int n) {
    printf("\n-- Priority Queue (Q2) --\n");
    for (int i = 0; i < n-1; i++)
        for (int j = i+1; j < n; j++)
            if (p[i].priority > p[j].priority)
                { Process t=p[i]; p[i]=p[j]; p[j]=t; }
    for (int i = 0; i < n; i++)
        printf("P%d(pri=%d) -> ", p[i].pid, p[i].priority);
    printf("\n");
}

void fcfs(Process p[], int n) {
    printf("\n-- FCFS Queue (Q3) --\n");
    for (int i = 0; i < n; i++)
        printf("P%d -> ", p[i].pid);
    printf("\n");
}

int main() {
    Process q1[3] = {{1,10,1,10},{2,6,2,6},{3,8,3,8}};
    Process q2[3] = {{4,5,3,5},{5,7,1,7},{6,4,2,4}};
    Process q3[3] = {{7,3,0,3},{8,6,0,6},{9,5,0,5}};

    roundRobin(q1,3,4);
    priorityScheduling(q2,3);
    fcfs(q3,3);

    return 0;
}
