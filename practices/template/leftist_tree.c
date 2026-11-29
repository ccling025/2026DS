#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int val;
    int npl;
    struct Node* left;
    struct Node* right;
} Node;

Node* createNode(int val){
    Node* node = malloc(sizeof(Node));
    node->val = val;
    node->npl = 0;
    node->left = NULL;
    node->right = NULL;
    return node;
}

void swapNode(Node** h1, Node** h2){
    Node* temp = *h1;
    *h1 = *h2;
    *h2 = temp;
}

Node* meld(Node* h1, Node* h2){
    if(h1 == NULL) return h2;
    if(h2 == NULL) return h1;

    if(h1->val < h2->val){
        Node* temp = h1;
        h1 = h2;
        h2 = temp;
    }

    h1->right = meld(h1->right, h2);

    int leftnpl = (h1->left != NULL) ? h1->left->npl : -1;
    int rightnpl = (h1->right != NULL) ? h1->right->npl : -1;
    if(leftnpl < rightnpl){
        swapNode(&h1->left, &h1->right);
    }

    h1->npl = (h1->right != NULL) ? h1->right->npl + 1 : 0;

    return h1;
}

Node* insertNode(Node* root, int val){
    Node* node = createNode(val);
    return meld(root, node);
}


// return the tree, save the value in *max_output
Node* extractMax(Node* root, int* max_output){
    *max_output = root->val;

    Node* left_subtree = root->left;
    Node* right_subtree = root->right;

    return meld(left_subtree, right_subtree);
}

int main(){
    Node* root = NULL;

    root = insertNode(root, 10);
    root = insertNode(root, 30);
    root = insertNode(root, 20);
    root = insertNode(root, 40);

    printf("Extracted values (maximum first):\n");
    while(root != NULL){
        int max;
        root = extractMax(root, &max);
        printf("%d\n", max);
    }

    return 0;
}