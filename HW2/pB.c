#include <stdio.h>

#define N_MAX 3001

int preorder[N_MAX];
int postorder[N_MAX];

int main(){
    int n;
    scanf("%d", &n);

    for(int i = 0; i < n; i++){
        scanf("%d", &preorder[i]);
    }
    for(int i = 0; i < n; i++){
        scanf("%d", &postorder[i]);
    }

    
}