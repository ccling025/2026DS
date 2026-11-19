// implement a queue
#include <stdio.h>
#include <stdlib.h>

typedef struct Queue{
    int capacity; // max_array_size
    int size; // exact number of the digits
    int front;
    int rear;
    int *array;
} Queue;

Queue* createQueue(int capacity){
    Queue* queue = malloc(sizeof(Queue));
    queue->capacity = capacity;
    queue->size = 0;
    queue->front = 0;
    queue->rear = capacity - 1; // set to 1 before front, since the first insert need to plus 1
    queue->array = malloc(capacity * sizeof(int));

    return queue;
}

int isFull(Queue* queue){
    return queue->size == queue->capacity;
}

int isEmpty(Queue* queue){
    return queue->size == 0;
}

void push(Queue* queue, int item){
    if(isFull(queue)) return;
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->array[queue->rear] = item;
    queue->size++;
}

int pop(Queue* queue){
    if(isEmpty(queue)) return -1;
    int item = queue->array[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;
    return item;
}

int getFront(Queue* queue){
    if(isEmpty(queue)) return -1;
    return queue->array[queue->front];
}

int getRear(Queue* queue){
    if(isEmpty(queue)) return -1;
    return queue->array[queue->rear];
}

int main(){

}