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