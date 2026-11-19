#include <stdio.h>
#include <stdlib.h>

// Node //

typedef struct Node{
    int val;
    int npl;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNode(int val){
    Node* node = malloc(sizeof(Node));
    node->val = val;
    node->npl = 0;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void swapNode(Node** h1, Node** h2){
    Node* temp = *h1;
    *h1 = *h2;
    *h2 = temp;
}

Node* meld(Node* h1, Node* h2){
    if(h1 == NULL) return h2;
    if(h2 == NULL) return h1;

    if(h1->val < h2->val){
        Node* temp = h1;
        h1 = h2;
        h2 = temp;
    }

    h1->right = meld(h1->right, h2);

    int leftnpl = (h1->left != NULL) ? h1->left->npl : -1;
    int rightnpl = (h1->right != NULL) ? h1->right->npl : -1;
    if(leftnpl < rightnpl){
        swapNode(&h1->left, &h1->right);
    }

    h1->npl = (h1->right != NULL) ? h1->right->npl + 1 : 0;

    return h1;
}

Node* insertNode(Node* root, int val){
    Node* node = createNode(val);
    return meld(root, node);
}

Node* extractMax(Node* root, int* max_output){
    *max_output = root->val;

    Node* left_subtree = root->left;
    Node* right_subtree = root->right;

    return meld(left_subtree, right_subtree);
}

// Queue

typedef struct Queue{
    int capacity;
    int size;
    int front;
    int rear;
    Node** array;
} Queue;

Queue* createQueue(int capacity){
    Queue* queue = malloc(sizeof(Queue));
    queue->capacity = capacity;
    queue->size = 0;
    queue->front = 0;
    queue->rear = capacity - 1; // set to 1 before front, since the first insert need to plus 1
    queue->array = malloc(capacity * sizeof(Node*));

    return queue;
}

void push(Queue* queue, Node* item){
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->array[queue->rear] = item;
    queue->size++;
}

Node* pop(Queue* queue){
    Node* item = queue->array[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->size--;
    return item;
}

// initialization
// return a tree
Node* initialize(int a[], int n){
    Queue* q = createQueue(n);

    for(int i = 0; i < n; i++){
        Node* node = createNode(a[i]);
        push(q, node);
    }

    while(q->size > 1){
        Node* node1 = pop(q);
        Node* node2 = pop(q);

        Node* node3 = meld(node1, node2);
        push(q, node3);
    }

    Node* node4 = pop(q);

    return node4;
}