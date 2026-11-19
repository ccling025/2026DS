#include <stdio.h>
#include <stdlib.h>

// Kruskal's Algorithm

typedef struct Edge{
    int src;
    int dest;
    int weight;
} Edge;

typedef struct DisjointSets{
    int n;
    int* parent;
    int* size;
} DisjointSets;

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

int findRoot(DisjointSets* ds, int i){
    if(ds->parent[i] == i) return i;
    return ds->parent[i] = findRoot(ds, ds->parent[i]);
}

void unionSets(DisjointSets* ds, int i, int j){
    int leftroot = findRoot(ds, i);
    int rightroot = findRoot(ds, j);

    if(ds->size[leftroot] < ds->size[rightroot]){
        ds->parent[leftroot] = rightroot;
        ds->size[rightroot] += ds->size[leftroot];
    }else{
        ds->parent[rightroot] = leftroot;
        ds->size[leftroot] += ds->size[rightroot];
    }
}

int compare(const void* a, const void* b){
    const Edge* edgeA = (const Edge*)a;
    const Edge* edgeB = (const Edge*)b;
    if(edgeA->weight < edgeB->weight) return -1;
    else if(edgeA->weight == edgeB->weight) return 0;
    else return 1;
    // === return a->weight - b->weight;
}

int minCost(Edge edges[], DisjointSets* ds, int n_edges){
    int n_vertices = ds->n;
    // int n_edges = sizeof(edges) / sizeof(Edge); !! must calculate outside since edges deacy to a pointer instead of an array !!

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

int main(){

}