# Keyboard Settings
Ctrl + Shift + P \
Open Keyboard Shortcuts \
cursorUp (游標向上) \
cursorDown (游標向下) \
cursorLeft (游標向左) \
cursorRight (游標向右) 
# Template
## Array
```c
// dynamically declare an array in C
#include <stdio.h>
#include <stdlib.h>

int main(){
    // 2D array
    int row = 4, col = 3;
    int **arr2D = malloc(row * sizeof(int*));
    for(int i = 0; i < row; i++){
        arr2D[i] = malloc(col * sizeof(int));
    }
    // access 
    arr2D[1][2] = 3;
    
    // flatten
    int *arrFlat = malloc(row * col * sizeof(int));
    arrFlat[row*1 + 2] = 3;
}
```

## Queue
```c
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
```
## Stack
```c
// create a stack
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Stack{
    int capacity;
    int top_ptr;
    int* array;
} Stack;

Stack* createStack(int capacity){
    Stack* stack = malloc(sizeof(Stack));
    stack->capacity = capacity;
    stack->top_ptr = -1;
    stack->array = malloc(capacity * sizeof(int));
    return stack;
}

int isFull(Stack* stack){
    return stack->top_ptr == stack->capacity-1;
}

int isEmpty(Stack* stack){
    return stack->top_ptr == -1;
}

void push(Stack* stack, int item){
    if(isFull(stack)) return;
    stack->top_ptr++;
    stack->array[stack->top_ptr] = item;
}

int pop(Stack* stack){
    if(isEmpty(stack)) return -1;
    int item = stack->array[stack->top_ptr];
    stack->top_ptr--;
    return item;
}

int top(Stack* stack){
    return stack->array[stack->top_ptr];
}

// helpers
int isPair(char a, char b){
    if(a=='{' && b=='}' || a=='[' && b==']' || a=='(' && b==')') return 1;
    else return 0;
}


int isMatch(char* exp){
    int length = strlen(exp);
    Stack* stack = createStack(length);
    for(int i = 0; i < length; i++){
        if(exp[i] == '{' || exp[i] == '[' || exp[i] == '('){
            push(stack, exp[i]);
        }
        else if(exp[i] == '}' || exp[i] == ']' || exp[i] == ')'){
            if(isEmpty(stack)) return 0;
            char c = pop(stack);
            if(!isPair(c, exp[i])) return 0;
        }
    }

    return isEmpty(stack);
}

//implement a bracket match
int main(){
    char* exp = "{[(a+b)*c+d-e]/(f+g)-(h+j)*k-l)}/(m-n)";
    if(isMatch(exp)) printf("Matched.\n");
    else printf("Unmatched.\n");
}
```
## Linked list
```c
// old school method, directly change (need double pointer)
#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node* next;
} Node;

Node *createNode(int data){
    Node* node = malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;
    return node;
}

void insertAtFront(Node** head, int data){
    Node* node = createNode(data);
    node->next = *head;
    *head = node;
}

void insertAtRear(Node** head, int data){
    Node* node = createNode(data);
    if(*head == NULL){
        *head = node;
        return;
    }

    Node* ptr = *head;
    while(ptr->next != NULL){
        ptr = ptr->next;
    }
    ptr->next = node;
}

void deleteNode(Node** head, int data){
    Node* prev = NULL;
    Node* ptr = *head;

    // case 1: delete the first node
    if(ptr != NULL && ptr->data == data){
        *head = ptr->next;
        return;
    }

    // case 2: normal case
    while(ptr != NULL && ptr->data != data){
        prev = ptr;
        ptr = ptr->next;
    }

    if(ptr == NULL) return;

    prev->next = ptr->next;
}

void displayList(Node** head){
    Node* ptr = *head;
    while(ptr != NULL){
        printf("%d -> ", ptr->data);
        ptr = ptr->next;
    }
    printf("NULL\n");
}

int main(){
    Node* head = NULL;
    int data = 8;

    insertAtFront(&head, data); // & is important like int a = 1, b = 2, swap(&a, &b);
    displayList(&head);
    return 0;
}
```

## Tree
```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNode(int data){
    Node* node = malloc(sizeof(Node));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// traversal

void inorderTraversal(Node* root) {
    if (root != NULL) {
        inorderTraversal(root->left);   
        printf("%d ", root->data);       
        inorderTraversal(root->right);   
    }
}

int search(int array[], int start, int end, int val){
    for(int i = start; i <= end; i++){
        if(array[i] == val) return i;
    }
    return -1;
}

//build tree from sequences

Node* buildTreePre(int in[], int pre[], int in_start, int in_end, int* pre_index){
    if(in_start > in_end){
        return NULL;
    }

    int val = pre[*pre_index];
    (*pre_index)++;
    Node* root = createNode(val);

    if(in_start == in_end){
        return root;
    }

    int target_index = search(in, in_start, in_end, root->data);

    //left tree
    root->left = buildTreePre(in, pre, in_start, target_index - 1, pre_index);
    //right tree
    root->right = buildTreePre(in, pre, target_index + 1, in_end, pre_index);

    return root;
}

Node* buildTreePost(int in[], int post[], int in_start, int in_end, int* post_index){
    if(in_start > in_end){
        return NULL;
    }

    int val = post[*post_index];
    (*post_index)--;
    Node* root = createNode(val);

    int target_index = search(in, in_start, in_end, root->data);

    //build right tree first since it is the reverse of preorder
    root->right = buildTreePost(in, post, target_index + 1, in_end, post_index);
    //left tree
    root->left = buildTreePost(in, post, in_start, target_index - 1, post_index);

    return root;
}
```

## Binary Search Tree
```c
#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNode(int data){
    Node* node = malloc(sizeof(Node));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

Node* insertNode(Node* root, int data){
    Node* node = createNode(data);
    if(root == NULL) return node;

    if(data < root->data){
        root->left = insertNode(root->left, data);
    }else if(data > root->data){
        root->right = insertNode(root->right, data);
    }
    return root;
}

Node* findMin(Node* root){
    Node* ptr = root;
    while(ptr->left != NULL){
        ptr = ptr->left;
    }
    return ptr;
}

Node* deleteNode(Node* root, int data){
    Node* cur = root;
    Node* prev = NULL;

    //traverse
    while(cur != NULL){
        if(data < cur->data){
            prev = cur;
            cur = cur->left;
        }else if(data > cur->data){
            prev = cur;
            cur = cur->right;
        }else break;
    }// not found
    if(cur == NULL) return root;

    // case A:solve the hardest first (2 children)
    if(cur->left != NULL && cur->right != NULL){
        Node* right_min = findMin(cur->right);
        cur->data = right_min->data;
        // replace the right subtree with the one after deletion // can't cur = delete(cur, data) cuz it deletes itself
        cur->right = deleteNode(cur->right, right_min->data); 
        return root;
    }// case B: leaf or 1 child
    Node* next = (cur->left != NULL) ? cur->left : cur->right;
    if(prev == NULL) return next; // deleting leaf or 1 child's root
    if(prev->left == cur){
        prev->left = next;
    }else if(prev->right == cur){
        prev->right = next;
    }
    return root;
}

void inorder(Node* root){
    if(root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

int main(){
    Node* root = NULL;

    root = insertNode(root, 50);
    root = insertNode(root, 30);
    root = insertNode(root, 70);
    root = insertNode(root, 20);
    root = insertNode(root, 40);

    printf("Before deletion: ");
    inorder(root);

    root = deleteNode(root, 30);

    printf("\nAfter deleting 30: ");
    inorder(root);
    printf("\n");

    return 0;
}
```

## Heap
```c
#include <stdio.h>
#include <stdlib.h>

// Max Heap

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

// Min Heap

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
```

## Leftist Tree
```c
#include <stdio.h>
#include <stdlib.h>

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


// return the tree, save the value in *max_output
Node* extractMax(Node* root, int* max_output){
    *max_output = root->val;

    Node* left_subtree = root->left;
    Node* right_subtree = root->right;

    return meld(left_subtree, right_subtree);
}

int main(){
    Node* root = NULL;

    root = insertNode(root, 10);
    root = insertNode(root, 30);
    root = insertNode(root, 20);
    root = insertNode(root, 40);

    printf("Extracted values (maximum first):\n");
    while(root != NULL){
        int max;
        root = extractMax(root, &max);
        printf("%d\n", max);
    }

    return 0;
}

#include "queue.c"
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
```

## Disjoint Sets
```c
#include <stdio.h>
#include <stdlib.h>

// 1-base
typedef struct DisjointSets{
    int n;
    int *parent;
    int *size;
} DisjointSets;

DisjointSets* createSets(int n){
    DisjointSets *ds = malloc(sizeof(DisjointSets));
    ds->n = n;
    ds->parent = malloc((n+1) * sizeof(int));
    ds->size = malloc((n+1) * sizeof(int));
    for(int i = 1; i <= n; i++){
        ds->parent[i] = i;
        ds->size[i] = 1;
    }

    return ds;
}

int findRoot(DisjointSets* ds, int val){
    if(ds->parent[val] == val) return val;

    ds->parent[val] = findRoot(ds, ds->parent[val]);

    return ds->parent[val];
}

void unionSets(DisjointSets* ds, int i, int j){
    int root_i = findRoot(ds, i);
    int root_j = findRoot(ds, j);

    if(root_i != root_j){
        if(ds->size[root_i] < ds->size[root_j]){
            ds->parent[root_i] = root_j;
            ds->size[root_j] += ds->size[root_i];
        }else{
            ds->parent[root_j] = root_i;
            ds->size[root_i] += ds->size[root_j];
        }
    }
}
```

## DFS
```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node{
    int vertex;
    struct Node* next;
} Node;

typedef struct Graph{
    int n;
    Node** adj_lists;
    bool* visited;
} Graph;

Node* createNode(int val){
    Node* node = malloc(sizeof(Node));
    node->vertex = val;
    node->next = NULL;
    return node;
}

Graph* createGraph(int n){
    Graph* g = malloc(sizeof(Graph));
    g->n = n;
    g->adj_lists = malloc(n * sizeof(Node*));
    g->visited = malloc(n * sizeof(bool));
    for(int i = 0; i < n; i++){
        g->adj_lists[i] = NULL;
        g->visited[i] = false;
    }
    return g;
}

void dfs(Graph* g, int start){
    g->visited[start] = true;

    Node* temp = g->adj_lists[start];
    while(temp != NULL){
        if(!g->visited[temp->vertex]){
            dfs(g, temp->vertex);
        }
        temp = temp->next;
    }
}
```

## BFS
```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Adjacency Matrix

#define MAX_VERTICES 100

int adj_mat[MAX_VERTICES][MAX_VERTICES] = {0};
bool visited[MAX_VERTICES] = {false};
int n = 0; // nums of vertices

int queue[MAX_VERTICES];
int front = 0;
int rear = -1;

void push(int val){
    rear++;
    queue[rear] = val;
}

int pop(){
    return queue[front++];
}

bool isEmpty(){
    return front > rear;
}

void bfsMatrix(int start){
    visited[start] = true;
    push(start);

    while(!isEmpty()){
        int val = pop();
        printf("%d ", val);
        for(int i = 0; i < n; i++){
            if(adj_mat[val][i] == 1 && !visited[i]){
                visited[i] = true;
                push(i);
            }
        }
    }
    printf("\n");
}

// Adjacent List 

typedef struct Node{
    int vertex;
    struct Node* next;
} Node;

typedef struct Graph{
    int n;
    Node** adj_lists;
    bool* visited;
} Graph;

Node* createNode(int val){
    Node* node = malloc(sizeof(Node));
    node->vertex = val;
    node->next = NULL;
    return node;
}

Graph* createGraph(int n){
    Graph* g = malloc(sizeof(Graph));
    g->n = n;
    g->adj_lists = malloc(n * sizeof(Node*));
    g->visited = malloc(n * sizeof(bool));
    for(int i = 0; i < n; i++){
        g->adj_lists[i] = NULL;
        g->visited[i] = false;
    }
    return g;
}

// add to head to perform O(1) insert
void addEdge(Graph* g, int src, int dest){
    // do both ways for undirected graph src->dest
    Node* node = createNode(dest);
    node->next = g->adj_lists[src];
    g->adj_lists[src] = node;

    Node* node2 = createNode(src);
    node2->next = g->adj_lists[dest];
    g->adj_lists[dest] = node2;
}

void bfsList(Graph* g, int start){
    g->visited[start] = true;
    push(start);

    while(!isEmpty()){
        int val = pop();
        Node* temp = g->adj_lists[val];
        while(temp != NULL){
            if(!g->visited[temp->vertex]){
                g->visited[temp->vertex] = true;
                push(temp->vertex);
            }
            temp = temp->next;
        }
    }
    printf("\n");
}

// to check whether a graph is connect, iterate through visited array to see if there is any false
bool isConnectedMat(){
    bfsMatrix(0);
    for(int i = 0; i < n; i++){
        if(!visited[i]) return false;
    }
    return true;
}

bool isConnectedList(Graph* g){
    bfsList(g, 0);
    for(int i = 0; i < g->n; i++){
        if(!g->visited[i]) return false;
    }
    return true;
}
```

## Minimum Cost Spanning Tree
```c
#include <stdio.h>
#include <stdlib.h>

#include "disjoint_sets.c"

int compare(const void* a, const void* b){
    const Edge* edgeA = (const Edge*)a;
    const Edge* edgeB = (const Edge*)b;
    if(edgeA->weight < edgeB->weight) return -1;
    else if(edgeA->weight == edgeB->weight) return 0;
    else return 1;
    // === return a->weight - b->weight;
}

// Kruskal's Algorithm

int minCost(Edge edges[], DisjointSets* ds, int n_edges){
    int n_vertices = ds->n;
    // int n_edges = sizeof(edges) / sizeof(Edge); !! must calculate outside since edges decay to a pointer instead of an array !!

    qsort(edges, n_edges, sizeof(Edge), compare);

    int total_cost = 0;
    int total_edges = 0;
    for(int i = 0; i < n_edges; i++){
        int u = edges[i].src;
        int v = edges[i].dest;

        if(!(findRoot(ds, u) == findRoot(ds, v))){
            unionSets(ds, u, v);
            total_cost += edges[i].weight;
            total_edges++;
        }
        if(total_edges == n_vertices-1){
            return total_cost;
        }
    }

    return -1;
}

// Prim's algorithm

int minCostPrim(int** graph, int n){
    int* key = malloc(n * sizeof(int));
    int* in_mst = malloc(n * sizeof(int));

    for(int i = 0; i < n; i++){
        key[i] = 2147483647;
        in_mst[i] = 0;
    }

    key[0] = 0;
    int total_cost = 0;

    for(int count = 0; count < n; count++){
        int u = -1;

        for(int i = 0; i < n; i++){
            if(!in_mst[i] && (u == -1 || key[i] < key[u])){
                u = i;
            }
        }

        if(u == -1 || key[u] == 2147483647){
            return -1;
        }

        in_mst[u] = 1;
        total_cost += key[u];

        for(int v = 0; v < n; v++){
            if(graph[u][v] != 0 && !in_mst[v] && graph[u][v] < key[v]){
                key[v] = graph[u][v];
            }
        }
    }

    return total_cost;
}

int main(){
    // Example graph: 0-1(2), 0-2(4), 1-2(1), 1-3(7), 2-3(3)

    // Kruskal's algorithm
    int n = 4;
    Edge edges[] = {
        {0, 1, 2},
        {0, 2, 4},
        {1, 2, 1},
        {1, 3, 7},
        {2, 3, 3}
    };

    DisjointSets* sets = createSets(n);
    int kruskalCost = minCost(edges, sets, 5);
    printf("Kruskal MST cost: %d\n", kruskalCost);
    
    // Prim's algorithm (0 means no edge)
    int primGraph[][4] = {
        {0, 2, 4, 0},
        {2, 0, 1, 7},
        {4, 1, 0, 3},
        {0, 7, 3, 0}
    };

    int* graph[4];
    for(int i = 0; i < n; i++){
        graph[i] = primGraph[i];
    }

    int primCost = minCostPrim(graph, n);
    printf("Prim MST cost: %d\n", primCost);

    return 0;
}
```

## SMMH
```c
#include <stdio.h>
#include <stdbool.h>

// array

#define MAXN 100000

typedef struct {
    int heap[MAXN + 2]; // 1-indexed; index 1 is always empty, data lives in [2..last]
    int last;           // index of the last element (1 means empty)
} SMMH;

static void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void smmh_init(SMMH *h) {
    h->last = 1;
}

bool smmh_empty(const SMMH *h) {
    return h->last < 2;
}

int smmh_size(const SMMH *h) {
    return h->last - 1;
}

bool smmh_getMin(const SMMH *h, int *out) {
    if (h->last < 2) return false;
    *out = h->heap[2];
    return true;
}

bool smmh_getMax(const SMMH *h, int *out) {
    if (h->last < 2) return false;
    *out = (h->last == 2) ? h->heap[2] : h->heap[3];
    return true;
}

bool smmh_insert(SMMH *h, int val) {
    if (h->last >= MAXN + 1) return false; // heap is full

    int cur = ++h->last;
    h->heap[cur] = val;

    // Step 1: Enforce P1 if cur is a right child (odd index >= 3)
    if (cur % 2 == 1 && h->heap[cur] < h->heap[cur - 1]) {
        swap(&h->heap[cur], &h->heap[cur - 1]);
        cur--;
    }

    // Step 2: Sift up to enforce P2 (grandparent's left child) and P3 (grandparent's right child)
    while (cur >= 4) {
        int gp = cur / 4;
        int gl = 2 * gp;     // left child of grandparent
        int gr = 2 * gp + 1; // right child of grandparent

        if (h->heap[cur] < h->heap[gl]) {
            swap(&h->heap[cur], &h->heap[gl]);
            cur = gl;
        } else if (h->heap[cur] > h->heap[gr]) {
            swap(&h->heap[cur], &h->heap[gr]);
            cur = gr;
        } else {
            break;
        }
    }
    return true;
}

bool smmh_deleteMin(SMMH *h, int *out) {
    if (h->last < 2) return false;
    if (out) *out = h->heap[2];

    int x = h->heap[h->last--];
    if (h->last < 2) return true; // heap is now empty

    int cur = 2; // always an even index (left child)
    h->heap[cur] = x;

    while (1) {
        // Enforce P1 with right sibling if it exists
        if (cur + 1 <= h->last && h->heap[cur] > h->heap[cur + 1]) {
            swap(&h->heap[cur], &h->heap[cur + 1]);
        }

        int lc = 2 * cur;     // left child of cur
        int rc = 2 * cur + 2; // left child of cur's right sibling
        if (lc > h->last) break;

        int minChild = lc;
        if (rc <= h->last && h->heap[rc] < h->heap[lc]) {
            minChild = rc;
        }

        if (h->heap[cur] > h->heap[minChild]) {
            swap(&h->heap[cur], &h->heap[minChild]);
            cur = minChild;
        } else {
            break;
        }
    }
    return true;
}

bool smmh_deleteMax(SMMH *h, int *out) {
    if (h->last < 2) return false;
    if (h->last == 2) {
        if (out) *out = h->heap[2];
        h->last--;
        return true;
    }

    if (out) *out = h->heap[3];
    int x = h->heap[h->last--];
    if (h->last == 2) return true; // only index 2 remains

    int cur = 3; // always an odd index (right child)
    h->heap[cur] = x;

    while (1) {
        // Enforce P1 with left sibling (always exists since cur >= 3)
        if (h->heap[cur] < h->heap[cur - 1]) {
            swap(&h->heap[cur], &h->heap[cur - 1]);
        }

        int c1 = 2 * cur - 1; // right child of left sibling (cur - 1)
        int c2 = 2 * cur + 1; // right child of cur

        if (c1 > h->last) {
            // Left sibling may still have a lone left child at c1 - 1
            if (c1 - 1 == h->last && h->heap[c1 - 1] > h->heap[cur]) {
                swap(&h->heap[cur], &h->heap[c1 - 1]);
            }
            break;
        }

        int maxChild = c1;
        if (c2 <= h->last) {
            if (h->heap[c2] > h->heap[maxChild]) maxChild = c2;
        } else if (c2 - 1 == h->last) {
            if (h->heap[c2 - 1] > h->heap[maxChild]) maxChild = c2 - 1;
        }

        if (h->heap[maxChild] > h->heap[cur]) {
            swap(&h->heap[cur], &h->heap[maxChild]);
            if (maxChild % 2 == 0) break; // swapped with a lone left child (leaf)
            cur = maxChild;
        } else {
            break;
        }
    }
    return true;
}

int main(void) {
    SMMH h;
    smmh_init(&h);

    int vals[] = {40, 10, 80, 2, 60, 4, 30, 12, 6, 8};
    int n = (int)(sizeof(vals) / sizeof(vals[0]));
    for (int i = 0; i < n; i++) {
        smmh_insert(&h, vals[i]);
    }

    int v;
    smmh_getMin(&h, &v); printf("Min: %d\n", v); // 2
    smmh_getMax(&h, &v); printf("Max: %d\n", v); // 80

    printf("Alternating deleteMin / deleteMax:\n");
    bool popMin = true;
    while (!smmh_empty(&h)) {
        if (popMin) {
            smmh_deleteMin(&h, &v);
            printf("deleteMin -> %d\n", v);
        } else {
            smmh_deleteMax(&h, &v);
            printf("deleteMax -> %d\n", v);
        }
        popMin = !popMin;
    }
    return 0;
}

// linked list

typedef struct Node {
    struct Node *parent;
    struct Node *left;
    struct Node *right;
    int value;
} Node;

typedef struct SMMH {
    struct Node *root;
    int heap_size;
} SMMH;

static Node *create_node(int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->value = value;
    node->parent = NULL;
    node->left = NULL;
    node->right = NULL;
    return node;
}

static void swap_values(Node *a, Node *b) {
    int tmp = a->value;
    a->value = b->value;
    b->value = tmp;
}

static Node *get_node_by_index(const SMMH *h, int index) {
    // 1-indexed complete binary tree (root is 1)
    if (h == NULL || index < 1) return NULL;
    if (index == 1) return h->root;

    Node *parent = get_node_by_index(h, index >> 1);
    if (parent == NULL) return NULL;
    return (index & 1) ? parent->right : parent->left;
}

static void append_to_end(SMMH *h, Node *node) {
    h->heap_size++;
    int idx = h->heap_size + 1;
    Node *parent = get_node_by_index(h, idx >> 1);
    if (idx & 1) // odd -> 1, even -> 0
        parent->right = node;
    else
        parent->left = node;
    node->parent = parent;
}

static int remove_from_end(SMMH *h) {
    int idx = h->heap_size + 1;
    Node *last = get_node_by_index(h, idx);
    int val = last->value;

    if (idx & 1)
        last->parent->right = NULL;
    else
        last->parent->left = NULL;

    free(last);
    h->heap_size--;
    return val;
}

void smmh_init(SMMH *h) {
    h->root = create_node(-1);
    h->heap_size = 0;
}

static void free_subtree(Node *node) {
    if (node == NULL) return;
    free_subtree(node->left);
    free_subtree(node->right);
    free(node);
}

void smmh_destroy(SMMH *h) {
    if (h == NULL) return;
    free_subtree(h->root);
    h->root = NULL;
    h->heap_size = 0;
}

bool smmh_empty(const SMMH *h) {
    return h->heap_size == 0;
}

int smmh_size(const SMMH *h) {
    return h->heap_size;
}

bool smmh_getMin(const SMMH *h, int *out) {
    if (h->heap_size == 0) return false;
    *out = h->root->left->value;
    return true;
}

bool smmh_getMax(const SMMH *h, int *out) {
    if (h->heap_size == 0) return false;
    *out = (h->heap_size == 1) ? h->root->left->value : h->root->right->value;
    return true;
}

void smmh_insert(SMMH *h, int val) {
    Node *cur = create_node(val);
    append_to_end(h, cur);

    // Step 1 (P1): If cur is a right child smaller than its left sibling, swap and move left
    if (cur == cur->parent->right && cur->value < cur->parent->left->value) {
        swap_values(cur, cur->parent->left);
        cur = cur->parent->left;
    }

    // Step 2 (P2 & P3): Sift up against grandparent's left and right children
    while (cur->parent->parent != NULL) {
        Node *gp = cur->parent->parent;
        if (cur->value < gp->left->value) {
            swap_values(cur, gp->left);
            cur = gp->left;
        } else if (cur->value > gp->right->value) {
            swap_values(cur, gp->right);
            cur = gp->right;
        } else {
            break;
        }
    }
}

bool smmh_deleteMin(SMMH *h, int *out) {
    if (h->heap_size == 0) return false;
    if (out) *out = h->root->left->value;

    int x = remove_from_end(h);
    if (h->heap_size == 0) return true; // Removed the only element

    Node *cur = h->root->left; // Invariant: cur is always a left child
    cur->value = x;

    while (1) {
        // Enforce P1 with right sibling if it exists
        Node *right_sib = cur->parent->right;
        if (right_sib != NULL && cur->value > right_sib->value) {
            swap_values(cur, right_sib);
        }

        // Compare with left children of cur and its right sibling
        if (cur->left == NULL) break;

        Node *min_child = cur->left;
        if (right_sib != NULL && right_sib->left != NULL &&
            right_sib->left->value < min_child->value) {
            min_child = right_sib->left;
        }

        if (cur->value > min_child->value) {
            swap_values(cur, min_child);
            cur = min_child;
        } else {
            break;
        }
    }
    return true;
}

bool smmh_deleteMax(SMMH *h, int *out) {
    if (h->heap_size == 0) return false;
    if (h->heap_size == 1) {
        if (out) *out = h->root->left->value;
        remove_from_end(h);
        return true;
    }

    if (out) *out = h->root->right->value;
    int x = remove_from_end(h);
    if (h->heap_size == 1) return true; // Removed root->right; only root->left remains

    Node *cur = h->root->right; // Invariant: cur is always a right child
    cur->value = x;

    while (1) {
        // Enforce P1 with left sibling (always exists since cur is a right child)
        Node *left_sib = cur->parent->left;
        if (cur->value < left_sib->value) {
            swap_values(cur, left_sib);
        }

        // Right children of left_sib and cur, falling back to a lone left child at the bottom
        Node *c1 = left_sib->right ? left_sib->right : left_sib->left;
        if (c1 == NULL) break;

        Node *c2 = cur->right ? cur->right : cur->left;
        Node *max_child = c1;
        if (c2 != NULL && c2->value > max_child->value) {
            max_child = c2;
        }

        if (max_child->value > cur->value) {
            swap_values(cur, max_child);
            // If we swapped into a lone left child (a leaf), no further sift-down is needed
            if (max_child == max_child->parent->left) break;
            cur = max_child;
        } else {
            break;
        }
    }
    return true;
}

int main(void) {
    SMMH h;
    smmh_init(&h);

    int vals[] = {40, 10, 80, 2, 60, 4, 30, 12, 6, 8};
    int n = (int)(sizeof(vals) / sizeof(vals[0]));
    for (int i = 0; i < n; i++) {
        smmh_insert(&h, vals[i]);
    }

    int v;
    smmh_getMin(&h, &v); printf("Min: %d\n", v); // 2
    smmh_getMax(&h, &v); printf("Max: %d\n", v); // 80

    printf("Alternating deleteMin / deleteMax:\n");
    bool popMin = true;
    while (!smmh_empty(&h)) {
        if (popMin) {
            smmh_deleteMin(&h, &v);
            printf("deleteMin -> %d\n", v);
        } else {
            smmh_deleteMax(&h, &v);
            printf("deleteMax -> %d\n", v);
        }
        popMin = !popMin;
    }

    smmh_destroy(&h);
    return 0;
}
``` 

# practices

## Best Arrangement (Greedy + heap)
```c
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
```

## Map BFS
```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAXN 750005

char mat[505][505];
bool visited[505][505][3]; // no color, red, green
int dx[4] = {0, 0, -1, 1};
int dy[4] = {1, -1, 0, 0};

int M, N;

typedef struct Cell{
    int x;
    int y;
    int state; // 0, 1, 2
    int dist;
} Cell;


Cell q[MAXN];
int front = 0;
int rear = -1;


void push(Cell cell){
    rear++;
    q[rear] = cell;
}

Cell pop(){
    return q[front++];
}

bool isEmpty(){
    return front > rear;
}

int bfs(Cell start){
    visited[start.x][start.y][start.state] = true;
    push(start);

    while(!isEmpty()){
        Cell cell = pop();
        for(int i = 0; i < 4; i++){
            Cell temp = cell;
            temp.x += dx[i];
            temp.y += dy[i];

            if(temp.x < 0 || temp.y < 0 || temp.x >= M || temp.y >= N) continue;

            if(mat[temp.x][temp.y] == '#') continue;
            if(mat[temp.x][temp.y] == 'R' && temp.state != 1) continue;
            if(mat[temp.x][temp.y] == 'G' && temp.state != 2) continue;

            if(mat[temp.x][temp.y] == 'r') temp.state = 1;
            if(mat[temp.x][temp.y] == 'g') temp.state = 2;

            temp.dist++;

            if(mat[temp.x][temp.y] == 'R' && temp.state == 1) return temp.dist;
            if(mat[temp.x][temp.y] == 'G' && temp.state == 2) return temp.dist;

            if(!visited[temp.x][temp.y][temp.state]){
                visited[temp.x][temp.y][temp.state] = true;
                push(temp);
            }
        }
    }

    return -1;
}

int main(){
    char c;
    Cell start;
    scanf("%d %d", &M, &N);
    for(int i = 0; i < M; i++){
        for(int j = 0; j < N; j++){
            scanf(" %c", &c);
            mat[i][j] = c;
            if(c == 'S'){
                start.x = i;
                start.y = j;
                start.state = 0;
                start.dist = 0;
            }
        }
    }

    printf("%d\n", bfs(start));

}
```

## Longest Distance (double BFS)
```c
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_N 100005

typedef struct Node{
    int vertex;
    struct Node* next;
} Node;

typedef struct Graph{
    int n;
    Node** adj_lists;
    bool* visited;
    int* dist;
} Graph;

int queue[MAX_N];
int front = 0;
int rear = -1;

void push(int val){
    rear++;
    queue[rear] = val;
}

int pop(){
    return queue[front++];
}

bool isEmpty(){
    return front > rear;
}

Node* createNode(int val){
    Node* node = malloc(sizeof(Node));
    node->vertex = val;
    node->next = NULL;
    return node;
}

Graph* createGraph(int n){
    Graph* g = malloc(sizeof(Graph));
    g->n = n;
    g->adj_lists = malloc((n+1) * sizeof(Node*));
    g->visited = malloc((n+1) * sizeof(bool));
    g->dist = malloc((n+1) * sizeof(int));
    for(int i = 1; i <= n; i++){
        g->adj_lists[i] = NULL;
        g->visited[i] = false;
        g->dist[i] = 0;
    }
    return g;
}

void resetGraph(Graph* g){
    for(int i = 1; i <= g->n; i++){
        g->dist[i] = 0;
        g->visited[i] = false;
    }
    front = 0;
    rear = -1;
}

void addEdge(Graph* g, int src, int dest){
    Node* n1 = createNode(dest);
    n1->next = g->adj_lists[src];
    g->adj_lists[src] = n1;

    Node* n2 = createNode(src);
    n2->next = g->adj_lists[dest];
    g->adj_lists[dest] = n2;
}

int bfs(Graph* g, int start){
    g->visited[start] = true;
    push(start);

    int val;
    while(!isEmpty()){
        val = pop();
        Node* temp = g->adj_lists[val];
        while(temp != NULL){
            if(!g->visited[temp->vertex]){
                g->visited[temp->vertex] = true;
                g->dist[temp->vertex] = g->dist[val] + 1;
                push(temp->vertex);
            }
            temp = temp->next;
        }
    }
    return val;
}

int main(){
    int n;
    scanf("%d", &n);
    Graph* g = createGraph(n);
    for(int i = 0; i < n-1; i++){
        int u, v;
        scanf("%d %d", &u, &v);
        addEdge(g, u, v);
    }
    int node1 = bfs(g, 1);
    resetGraph(g);
    int node2 = bfs(g, node1);
    printf("%d\n", g->dist[node2]);
}
```

## Transformed MST (Kruskal)
```c
#include <stdio.h>
#include <stdlib.h>

#define MAXN 600005

typedef struct Edge{
    int src;
    int dest;
    long long weight;
    int is_plant;
} Edge;

typedef struct DisjointSets{
    int n;
    int* parent;
    int* size;
} DisjointSets;

Edge edges[MAXN];
int rear = -1;

void push(Edge edge){
    edges[++rear] = edge;
}

int N, M;

DisjointSets* createSets(int n){
    DisjointSets* ds = malloc(sizeof(DisjointSets));
    ds->n = n;
    ds->parent = malloc(n * sizeof(int));
    ds->size = malloc(n * sizeof(int));
    for(int i = 0; i < n; i++){
        ds->parent[i] = i;
        ds->size[i] = 1;
    }
    return ds;
}

int findRoot(DisjointSets* ds, int root){
    if(ds->parent[root] == root) return root;
    return ds->parent[root] = findRoot(ds, ds->parent[root]);
}

void unionSets(DisjointSets* ds, int u, int v){
    int root_u = findRoot(ds, u);
    int root_v = findRoot(ds, v);

    if(ds->size[root_u] < ds->size[root_v]){
        ds->parent[root_u] = root_v;
        ds->size[root_v] += ds->size[root_u];
    }else{
        ds->parent[root_v] = root_u;
        ds->size[root_u] += ds->size[root_v];
    }
}

int compare(const void* a, const void* b){
    Edge* edge_A = (Edge*)a;
    Edge* edge_B = (Edge*)b;
    if(edge_A->weight < edge_B->weight) return -1;
    else if(edge_A->weight == edge_B->weight){
        if(edge_A->is_plant != edge_B->is_plant){
            if(edge_A->is_plant) return 1;
            else return -1;
        }
    }
    else return 1;
}

typedef struct Ans{
    long long min_cost;
    int n_plant;
} Ans;

Ans minCost(DisjointSets* ds){
    qsort(edges, M+N, sizeof(Edge), compare);

    Ans a;
    long long total_cost = 0;
    int total_edge = 0;
    int total_plant = 0;
    for(int i = 0; i < M+N; i++){
        int u = edges[i].src;
        int v = edges[i].dest;
        if(!(findRoot(ds, u) == findRoot(ds, v))){
            unionSets(ds, u, v);
            total_cost += edges[i].weight;
            total_edge++;
            if(edges[i].is_plant) total_plant++;
        }
        if(total_edge == N){ // stop condition
          a.min_cost = total_cost;
          a.n_plant = total_plant;
          return a;  
        }
        
    }
}

int main(){
    scanf("%d %d", &N, &M);
    long long cost;
    Edge edge;
    for(int i = 1; i <= N; i++){
        scanf("%lld", &cost);
        edge.src = 0;
        edge.dest = i;
        edge.weight = cost;
        edge.is_plant = 1;
        push(edge);
    }
    int u, v; long long weight;
    for(int i = 0; i < M; i++){
        scanf("%d %d %lld", &u, &v, &weight);
        edge.src = u;
        edge.dest = v;
        edge.weight = weight;
        edge.is_plant = 0;
        push(edge);
    }
    DisjointSets* ds = createSets(N+1);
    Ans a = minCost(ds);

    printf("%lld %d\n", a.min_cost, a.n_plant);
}
```

## Hashing (Folding + Linear/Quadratic probe)
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int isPrime(int n){
    if(n <= 1) return 0;
    if(n == 2 || n == 3) return 1;
    if(n % 2 == 0) return 0;
    for(int i = 3; i * i <= n; i+=2){
        if(n % i == 0) return 0;
    } 
    return 1;
} 

int main(){
    int n;
    char key[505][15];
    scanf("%d", &n);
    for(int i = 0; i < n; i++){
        scanf("%s", key[i]);
    }

    int M = (115*n) / 100 + 1;
    while(!isPrime(M)) M++;

    printf("%d\n", M);

    int* linear = malloc(M * sizeof(int));
    int* qudratic = malloc(M * sizeof(int));
    for(int i = 0; i < M; i++){
        linear[i] = 0;
        qudratic[i] = 0;
    }

    for(int i = 0; i < n; i++){
        // hash value
        int h = 1;
        int len = strlen(key[i]);
        for(int j = 0; j < len; j++){
            h = (h * key[i][j]) % M; 
        }

        //linear probe
        int l_pos = -1;
        int l_probe = M;
        for(int p = 0; p < M; p++){
            int pos = (h + p) % M;
            if(!linear[pos]){
                linear[pos] = 1;
                l_pos = pos;
                l_probe = p+1;
                break;
            }
        }

        //quadratic probe
        int q_pos = -1;
        int q_probe = M;
        for(int p = 0; p < M; p++){
            int pos = (h + p*p) % M;
            if(!qudratic[pos]){
                qudratic[pos] = 1;
                q_pos = pos;
                q_probe = p+1;
                break;
            }
        }

        printf("%d %d %d %d %d\n", h, l_pos, l_probe, q_pos, q_probe);
    }

}
```

## Most Frequent Number (Hashing)
```c
#include <stdio.h>
#define M 200003

typedef struct Slot{
    int key;
    int count;
} Slot;

Slot ht[M];

int main(){
    int n;
    scanf("%d", &n);

    int x, h;
    for(int i = 0; i < n; i++){
        scanf("%d", &x);
        h = ((x % M) + M) % M;
        int inserted = 0;
        while(ht[h].count != 0){
            if(ht[h].key == x){
                ht[h].count++;
                inserted = 1;
                break;
            }
            h++;
            if(h == M) h = 0;
        }

        if(inserted) continue;

        ht[h].key = x;
        ht[h].count = 1;
    }

    int best_count = 0; int min_key = 0;
    for(int i = 0; i < M; i++){
        if(ht[i].count == 0) continue;
        if(ht[i].count > best_count || ht[i].count == best_count && ht[i].key < min_key){
            best_count = ht[i].count;
            min_key = ht[i].key;
        }
    }

    printf("%d %d\n", min_key, best_count);
}
```