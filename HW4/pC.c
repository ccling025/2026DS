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