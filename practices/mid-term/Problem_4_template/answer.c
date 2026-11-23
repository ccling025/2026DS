#include <stdlib.h>
#include "smmh.h"

void swap(Node* a, Node* b){
    int temp = a->value;
    a->value = b->value;
    b->value = temp;
}

void insert_element(int val){
    Node* node = create_node(val);
    append_to_end(node);

    Node* cur = node;

    // P1
    if(node->parent->right == node && node->parent->left->value > node->value){
        swap(node->parent->left, node);
        cur = node->parent->left;
    }

    // P2 P3
    while(cur->parent->parent != NULL){
        Node* gp = cur->parent->parent;
        Node* gpl = gp->left;
        Node* gpr = gp->right;

        if(cur->value < gpl->value){
            swap(cur, gpl);
            cur = gpl;
        }else if(cur->value > gpr->value){
            swap(cur, gpr);
            cur = gpr;
        }else break;
    }
}