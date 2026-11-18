// Heap
#include <stdio.h>
#include <stdlib.h>

typedef struct Assignment{
    long long time;
    long long deadline;
} Assignment;

int compare(const void *a, const void *b){
    Assignment* A = (Assignment*)a;
    Assignment* B = (Assignment*)b;
    if(A->deadline < B->deadline) return -1;
    else if (A->deadline > B->deadline) return 1;
    else return 0;
}

long long heap[15005];
int heap_size = 0;

void push(long long val){
    heap_size++;
    int i = heap_size;
    while(i > 1 && heap[i/2] < val){
        heap[i] = heap[i/2];
        i /= 2;
    }
    heap[i] = val;
}

long long pop(){
    long long max_heap = heap[1];
    long long last_val = heap[heap_size];
    heap_size--;
    int i = 1; int child;
    while(i*2 <= heap_size){
        child = i*2;
        if(child != heap_size && heap[child] < heap[child+1]){
            child++;
        }

        if(last_val >= heap[child]) break;

        heap[i] = heap[child];
        i = child;
    }

    heap[i] = last_val;
    return max_heap;
}

int main(){
    int n;
    scanf("%d", &n);
    Assignment* arr = malloc(n*sizeof(Assignment));
    for(int i = 0; i < n; i++){
        scanf("%lld %lld", &arr[i].time, &arr[i].deadline);
    }

    qsort(arr, n, sizeof(Assignment), compare);

    long long current_time = 0;
    for(int i = 0; i < n; i++){
        current_time += arr[i].time;
        push(arr[i].time);

        if(current_time > arr[i].deadline){
            long long max_time = pop();
            current_time -= max_time;
        }
    }

    printf("%d\n", heap_size);
    return 0;
}