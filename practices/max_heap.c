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
    heap->array = malloc(capacity * sizeof(int));
    return heap;
}

MaxHeap* insertNode(MaxHeap* heap, int val){
    heap->size++;
    int i = heap->size;

    while(i > 1 && val < heap->array[i]){
        heap->array[i] = heap->array[i/2];
        i = i/2;
    }

    heap->array[i] = val;
    return heap;
}