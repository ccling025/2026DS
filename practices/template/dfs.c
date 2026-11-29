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
    printf("%d ", start);

    Node* temp = g->adj_lists[start];
    while(temp != NULL){
        if(!g->visited[temp->vertex]){
            dfs(g, temp->vertex);
        }
        temp = temp->next;
    }
}

int main(){
    Graph* g = createGraph(5);

    // Undirected graph edges
    Node* node = createNode(1);
    node->next = g->adj_lists[0];
    g->adj_lists[0] = node;

    node = createNode(0);
    node->next = g->adj_lists[1];
    g->adj_lists[1] = node;

    node = createNode(2);
    node->next = g->adj_lists[1];
    g->adj_lists[1] = node;

    node = createNode(1);
    node->next = g->adj_lists[2];
    g->adj_lists[2] = node;

    node = createNode(3);
    node->next = g->adj_lists[2];
    g->adj_lists[2] = node;

    node = createNode(2);
    node->next = g->adj_lists[3];
    g->adj_lists[3] = node;

    node = createNode(4);
    node->next = g->adj_lists[3];
    g->adj_lists[3] = node;

    node = createNode(3);
    node->next = g->adj_lists[4];
    g->adj_lists[4] = node;

    printf("DFS from vertex 0: ");
    dfs(g, 0);
    printf("\n");

    return 0;
}