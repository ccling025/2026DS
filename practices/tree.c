#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNode(int data){
    Node* node = malloc(sizeof(Node));
    node->data = data;
    node->left = NULL;
    node->right = NULL;
    return node;
}

// traversal

void inorderTraversal(Node* root) {
    if (root != NULL) {
        inorderTraversal(root->left);   
        printf("%d ", root->data);       
        inorderTraversal(root->right);   
    }
}

//build tree from sequences

Node* buildTreePre(int in[], int pre[], int in_start, int in_end, int* pre_index){
    if(in_start > in_end){
        return NULL;
    }

    int val = pre[*pre_index];
    (*pre_index)++;
    Node* root = create_node(val);

    if(in_start == in_end){
        return root;
    }

    int target_index = search(in, in_start, in_end, root->val);

    //left tree
    root->left = buildTreePre(in, pre, in_start, target_index - 1, pre_index);
    //right tree
    root->right = buildTreePre(in, pre, target_index + 1, in_end, pre_index);

    return root;
}

Node* buildTreePost(int in[], int post[], int in_start, int in_end, int* post_index){
    if(in_start > in_end){
        return NULL;
    }

    int val = post[*post_index];
    (*post_index)--;
    Node* root = createNode(val);

    int target_index = search(in, pre, in_start, in_end, root->data);

    //build right tree first since it is the reverse of preorder
    root->right = buildTreePost(in, post, target_index + 1, in_end, post_index);
    //left tree
    root->left = buildTreePost(in, post, in_start, target_index - 1, post_index);

    return root;
}

int search(int array[], int start, int end, int val){
    for(int i = start; i <= end; i++){
        if(array[i] == val) return i;
    }
    return -1;
}

int main(){

}