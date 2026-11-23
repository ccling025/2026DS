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