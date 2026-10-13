#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define MAXN 100005
#define MAXF 100005

int free_head_idx = -1;
int free_tail_idx = -1;
long long free_cnt = 0;

int next_idx_of[MAXN];

int head_idx_of_file[MAXF];
int tail_idx_of_file[MAXF];
long long len_of_file[MAXF];
bool exists_file[MAXF];

void init(int n, int f){
    free_head_idx = 0;
    free_tail_idx = n-1;
    free_cnt = n;

    for(int i = 0; i < n-1; i++){
        next_idx_of[i] = i+1;
    }
    next_idx_of[n-1] = -1;

    for(int i = 1; i <= f; i++){
        exists_file[i] = false;
        head_idx_of_file[i] = -1;
        tail_idx_of_file[i] = -1;
        len_of_file[i] = 0;
    }
}

void alloc_blocks(long long k, int *alloc_head, int *alloc_tail){
    if (k <= 0) {
        *alloc_head = -1;
        *alloc_tail = -1;
        return;
    }

    // alloc
    *alloc_head = free_head_idx;
    int cur_idx = free_head_idx;
    for(long long i = 0; i < k-1; i++){
        cur_idx = next_idx_of[cur_idx];
    }
    *alloc_tail = cur_idx;

    // update free
    free_head_idx = next_idx_of[cur_idx]; 
    next_idx_of[cur_idx] = -1;
    free_cnt -= k;

    if(free_head_idx == -1){
        free_tail_idx = -1;
    }
}

void release_blocks(int seg_head_idx, int seg_tail_idx, long long count){
    if(count <= 0 || seg_head_idx == -1) return;

    next_idx_of[seg_tail_idx] = -1;
    if(free_cnt == 0){
        free_head_idx = seg_head_idx;
        free_tail_idx = seg_tail_idx;
    }else{
        next_idx_of[free_tail_idx] = seg_head_idx;
        free_tail_idx = seg_tail_idx;
    }
    free_cnt += count;
}

void create(int f, long long k){
    if(exists_file[f]){
        printf("EXIST\n");
    }else if(k > free_cnt){
        printf("NOSPACE\n");
    }else{
        exists_file[f] = true;
        head_idx_of_file[f] = -1;
        tail_idx_of_file[f] = -1;
        len_of_file[f] = 0;
        if(k > 0){
            int h, t;
            alloc_blocks(k, &h, &t);
            head_idx_of_file[f] = h;
            tail_idx_of_file[f] = t;
            len_of_file[f] = k;
        }
        printf("OK\n");
    }
}

void append(int f, long long k){
    if(!exists_file[f]){
        printf("NOFILE\n");
    }else if(free_cnt < k){
        printf("NOSPACE\n");
    }else{
        if(k > 0){
            int h, t;
            alloc_blocks(k, &h, &t);
            if(len_of_file[f] == 0){ // create
                head_idx_of_file[f] = h;
                tail_idx_of_file[f] = t;
                len_of_file[f] = k;
            }else{
                next_idx_of[tail_idx_of_file[f]] = h;
                tail_idx_of_file[f] = t;
                len_of_file[f] += k;
            }
        }
        printf("OK\n");
    }
}

void truncate(int f, long long k){
    if(!exists_file[f]){
        printf("NOFILE\n");
    }else{
        if(k >= len_of_file[f]){ // delete
            release_blocks(head_idx_of_file[f], tail_idx_of_file[f], len_of_file[f]);
            head_idx_of_file[f] = -1;
            tail_idx_of_file[f] = -1;
            len_of_file[f] = 0;
        }else{
            long long keep_len = len_of_file[f] - k;
            int cur_idx = head_idx_of_file[f];
            for(long long i = 0; i < keep_len -1; i++){
                cur_idx = next_idx_of[cur_idx];
            }
            int rel_h = next_idx_of[cur_idx];
            int rel_t = tail_idx_of_file[f];
            int new_tail = cur_idx;

            tail_idx_of_file[f] = new_tail;
            next_idx_of[new_tail] = -1;
            len_of_file[f] = keep_len;

            release_blocks(rel_h, rel_t, k);
        }

        printf("OK\n");
    }
}

void delete(int f){
    if(!exists_file[f]){
        printf("NOFILE\n");
    }else{
        release_blocks(head_idx_of_file[f], tail_idx_of_file[f], len_of_file[f]);
        head_idx_of_file[f] = -1;
        tail_idx_of_file[f] = -1;
        len_of_file[f] = 0;
        exists_file[f] = false;
        printf("OK\n");
    }

}

void read(int f){
    if(!exists_file[f]){
        printf("NOFILE\n");
    }else if(len_of_file[f] == 0){
        printf("EMPTY\n");
    }else{
        int cur_idx = head_idx_of_file[f];
        while(cur_idx != -1){
            printf("%d%c", cur_idx, next_idx_of[cur_idx] != -1 ? ' ' : '\n');
            cur_idx = next_idx_of[cur_idx];
        }
    }
}

void frag(int f){
    if(!exists_file[f]){
        printf("NOFILE\n");
    }else if(len_of_file[f] == 0){
        printf("0\n");
    }else{
        int extents = 1;
        int cur_idx = head_idx_of_file[f];
        while(next_idx_of[cur_idx] != -1){
            if(next_idx_of[cur_idx] != cur_idx + 1){
                extents++;
            }
            cur_idx = next_idx_of[cur_idx];
        }
        printf("%d\n", extents);
    }
}

void free_all(){
    printf("%lld\n", free_cnt);
}

int main(){
    int N, F, Q;
    scanf("%d %d %d", &N, &F, &Q);

    init(N, F);
    char op[10];
    for(int i = 0; i < Q; i++){
        scanf("%s", op);
        if(strcmp(op, "CREATE") == 0){
            int f; long long k;
            scanf("%d %lld", &f, &k);
            create(f, k);
        }else if(strcmp(op, "APPEND") == 0){
            int f; long long k;
            scanf("%d %lld", &f, &k);
            append(f, k);
        }else if(strcmp(op, "TRUNCATE") == 0){
            int f; long long k;
            scanf("%d %lld", &f, &k);
            truncate(f, k);
        }else if(strcmp(op, "DELETE") == 0){
            int f;
            scanf("%d", &f);
            delete(f);
        }else if(strcmp(op, "READ") == 0){
            int f;
            scanf("%d", &f);
            read(f);
        }else if(strcmp(op, "FRAG") == 0){
            int f;
            scanf("%d", &f);
            frag(f);
        }else if(strcmp(op, "FREE") == 0){
            free_all();
        }
    }

}