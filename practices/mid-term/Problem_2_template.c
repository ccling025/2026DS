#include <stdio.h>
#include <stdlib.h>

#define MAXN 100005

typedef struct Node {
    int v;
    struct Node *next;
} Node;

Node *adj[MAXN];
int dist[MAXN];
int visited[MAXN];
int queue[MAXN];
int front = 0, rear = -1; 

void add_edge(int u, int v) {
    Node *p = (Node*)malloc(sizeof(Node));
    p->v = v; p->next = adj[u]; adj[u] = p;
}

int isEmpty(){
    return front > rear;
}

void push(int vertex){
    queue[++rear] = vertex;
}

int pop(){
    return queue[front++];
}

void reset(){
    front = 0;
    rear = -1;
}

void bfs_distance(int s, int n) {
    reset();
    for (int i = 0; i < n; i++) dist[i] = -1;
    dist[s] = 0;
    push(s);
    visited[s] = 1;

    //TODO:finish bfs_distance function
    while(!isEmpty()){
        int val = pop();
        Node* temp = adj[val];
        while(temp != NULL){
            if(!visited[temp->v]){
                visited[temp->v] = 1;
                push(temp->v);
                dist[temp->v] = dist[val] + 1;
            }
            temp = temp->next;
        }
    }
}

void bfs_component(int s) {
    reset();
    push(s);
    visited[s] = 1;

    //TODO:finish bfs_component function
    while(!isEmpty()){
        int val = pop();
        Node* temp = adj[val];
        while(temp != NULL){
            if(!visited[temp->v]){
                visited[temp->v] = 1;
                push(temp->v);
            }
            temp = temp->next;
        }
    }
}

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    for (int i = 0; i < M; i++) {
        int u, v;
        scanf("%d %d", &u, &v);
        add_edge(u, v);
        add_edge(v, u);
    }
    int S;
    scanf("%d", &S);


    bfs_distance(S, N);


    int components = 0;
    for (int i = 0; i < N; i++) visited[i] = 0;
    for (int i = 0; i < N; i++) {
        if (!visited[i]) {
            components++;
            bfs_component(i);
        }
    }


    for (int i = 0; i < N; i++) {
        if (i) printf(" ");
        printf("%d", dist[i]);
    }
    printf("\n%d", components);

    return 0;
}
