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

Node* insertNode(Node* root, int data){
    Node* node = createNode(data);
    if(root == NULL) return node;

    if(data < root->data){
        root->left = insertNode(root->left, data);
    }else if(data > root->data){
        root->right = insertNode(root->right, data);
    }
    return root;
}

Node* findMin(Node* root){
    Node* ptr = root;
    while(ptr->left != NULL){
        ptr = ptr->left;
    }
    return ptr;
}

Node* deleteNode(Node* root, int data){
    Node* cur = root;
    Node* prev = NULL;

    //traverse
    while(cur != NULL){
        if(data < cur->data){
            prev = cur;
            cur = cur->left;
        }else if(data > cur->data){
            prev = cur;
            cur = cur->right;
        }else break;
    }// not found
    if(cur == NULL) return root;

    // case A:solve the hardest first (2 children)
    if(cur->left != NULL && cur->right != NULL){
        Node* right_min = findMin(cur->right);
        cur->data = right_min->data;
        // replace the right subtree with the one after deletion // can't cur = delete(cur, data) cuz it deletes itself
        cur->right = deleteNode(cur->right, right_min->data); 
        return root;
    }// case B: leaf or 1 child
    Node* next = (cur->left != NULL) ? cur->left : cur->right;
    if(prev == NULL) return next; // deleting leaf or 1 child's root
    if(prev->left == cur){
        prev->left = next;
    }else if(prev->right == cur){
        prev->right = next;
    }
    return root;
}

void inorder(Node* root){
    if(root == NULL) return;
    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

int main(){
    Node* root = NULL;

    root = insertNode(root, 50);
    root = insertNode(root, 30);
    root = insertNode(root, 70);
    root = insertNode(root, 20);
    root = insertNode(root, 40);

    printf("Before deletion: ");
    inorder(root);

    root = deleteNode(root, 30);

    printf("\nAfter deleting 30: ");
    inorder(root);
    printf("\n");

    return 0;
}