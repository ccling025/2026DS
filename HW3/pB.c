// disjoint sets
#include <stdio.h>

int parent[200005];

int find(int i){
    if(i == parent[i]){
        return i;
    }
    else{
        parent[i] = find(parent[i]);
        return parent[i];
    }
}

int main(){
    int n, m;
    scanf("%d %d", &n, &m);

    for(int i = 1; i <= n; i++){
        parent[i] = i;
    }

    for(int i = 0; i < m; i++){
        int c;
        scanf("%d", &c);

        int pos = find(c);

        printf("%d%c", pos, (i==(m-1)) ? '\n' : ' ');

        int next_pos = (pos % n) + 1;
        parent[pos] = find(next_pos);
    }
}