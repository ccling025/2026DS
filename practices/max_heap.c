#include <stdio.h>
#include <stdlib.h>

typedef struct MaxHeap{
    int capacity;
    int size;
    int* array;
}MaxHeap;

MaxHeap* createHeap(int capacity){
    MaxHeap* heap = malloc(sizeof(MaxHeap));
    heap->capacity = capacity;
    heap->size = 0;
    // Index 0 is unused; heap elements occupy indices 1 through capacity.
    heap->array = malloc((capacity + 1) * sizeof(int));
    return heap;
}

void insertNode(MaxHeap* heap, int val){
    heap->size++;
    int i = heap->size;

    while(i > 1 && val > heap->array[i/2]){
        heap->array[i] = heap->array[i/2];
        i = i/2;
    }

    heap->array[i] = val;
}

int extractRoot(MaxHeap* heap){
    int max_val = heap->array[1];
    int cur = 1, child = 2*cur;
    int last_val = heap->array[heap->size--];

    // run until no children, let cur be the last node
    while(child <= heap->size){
        if(child + 1 <= heap->size && heap->array[child] < heap->array[child + 1]){
            child++;
        }
        // early exit: when the last node is bigger than the cur(hole)'s both children, let it become their parent
        if(last_val >= heap->array[child]){
            break;
        }
        heap->array[cur] = heap->array[child];
        cur = child;
        child = child*2;
    }
    heap->array[cur] = last_val;
    return max_val;
}