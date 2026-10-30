// Build Tree
#include <stdio.h>
#include <stdlib.h>

#define N_MAX 3001

int preorder[N_MAX];
int postorder[N_MAX];
int inorder[N_MAX];
int is_unique = 1;

typedef struct Node{
    int num;
    struct Node* left;
    struct Node* right;
} Node;

//
Node* create_node(int num){
    Node* root = malloc(sizeof(Node));
    root->num = num;
    root->left = NULL;
    root->right = NULL;
    return root;
}

Node* build_tree(int pre_start, int pre_end, int post_start, int post_end){
    Node* root = create_node(preorder[pre_start]);
    if(pre_start == pre_end) return root;
    
    int sub_root_value = preorder[pre_start+1];
    int idx = post_start;
    while(idx <= post_end && postorder[idx] !=sub_root_value){
        idx++;
    }
    
    int sub_size = idx - post_start + 1;
    if(sub_size == pre_end - pre_start){
        is_unique = 0;
        root->left = build_tree(pre_start+1, pre_end, post_start, post_end-1);
    }else{
        root->left = build_tree(pre_start+1, pre_start+sub_size, post_start, idx);
        root->right = build_tree(pre_start+sub_size+1, pre_end, idx+1, post_end-1);
    }
    return root;
}

void build_inorder(Node* root, int* idx){
    if(!root) return;
    build_inorder(root->left, idx);
    inorder[(*idx)++] = root->num;
    build_inorder(root->right, idx);
}

int main(){
    int n;
    scanf("%d", &n);

    for(int i = 0; i < n; i++){
        scanf("%d", &preorder[i]);
    }
    for(int i = 0; i < n; i++){
        scanf("%d", &postorder[i]);
    }

    Node* root = build_tree(0, n-1, 0, n-1);
    int idx = 0;
    build_inorder(root, &idx);

    for(int i = 0; i < n; i++){
        printf("%d%c", inorder[i], (i==n-1) ? '\n' : ' ');
    }
    printf("%s\n", is_unique ? "UNIQUE" : "NOT UNIQUE");
}