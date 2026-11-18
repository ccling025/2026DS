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