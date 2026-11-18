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

int main(){

}