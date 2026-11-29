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

typedef struct MinHeap{
    int capacity;
    int size;
    int* array;
}MinHeap;

MinHeap* createMinHeap(int capacity){
    if(capacity <= 0){
        return NULL;
    }

    MinHeap* heap = malloc(sizeof(MinHeap));
    if(heap == NULL){
        return NULL;
    }

    // Index 0 is unused; heap elements occupy indices 1 through capacity.
    heap->array = malloc((capacity + 1) * sizeof(int));
    if(heap->array == NULL){
        free(heap);
        return NULL;
    }

    heap->capacity = capacity;
    heap->size = 0;
    return heap;
}

int insertMinNode(MinHeap* heap, int val){
    if(heap == NULL || heap->size >= heap->capacity){
        return 0;
    }

    int i = ++heap->size;
    while(i > 1 && val < heap->array[i / 2]){
        heap->array[i] = heap->array[i / 2];
        i /= 2;
    }

    heap->array[i] = val;
    return 1;
}

int extractMinRoot(MinHeap* heap, int* minValue){
    if(heap == NULL || minValue == NULL || heap->size == 0){
        return 0;
    }

    *minValue = heap->array[1];
    int lastValue = heap->array[heap->size--];
    int current = 1;
    int child = 2;

    while(child <= heap->size){
        if(child + 1 <= heap->size && heap->array[child + 1] < heap->array[child]){
            child++;
        }
        if(lastValue <= heap->array[child]){
            break;
        }

        heap->array[current] = heap->array[child];
        current = child;
        child *= 2;
    }

    if(heap->size > 0){
        heap->array[current] = lastValue;
    }
    return 1;
}

int main(){
    /* Example 1: Maximum-heap operations */
    MaxHeap* maxHeap = createHeap(10);

    insertNode(maxHeap, 30);
    insertNode(maxHeap, 10);
    insertNode(maxHeap, 50);
    insertNode(maxHeap, 20);

    printf("Max heap: ");
    while(maxHeap->size > 0){
        printf("%d ", extractRoot(maxHeap));
    }
    printf("\n");

    /* Example 2: Minimum-heap operations */
    MinHeap* minHeap = createMinHeap(10);

    insertMinNode(minHeap, 30);
    insertMinNode(minHeap, 10);
    insertMinNode(minHeap, 50);
    insertMinNode(minHeap, 20);

    printf("Min heap: ");
    int minValue;
    while(extractMinRoot(minHeap, &minValue)){
        printf("%d ", minValue);
    }
    printf("\n");
    
    return 0;
}
