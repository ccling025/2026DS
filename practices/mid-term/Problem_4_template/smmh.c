#include "smmh.h"
#include <stdio.h>
#include <stdlib.h>

SMMH *smmh = NULL;

Node *create_node(int value) {
    Node *new_node = (Node *)malloc(sizeof(Node));
    new_node->value = value;
    new_node->parent = NULL;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

Node *get_node_by_index(int index) {
    // Root is 1
    if (index < 1)
        return NULL;
    if (index == 1)
        return smmh->root;

    Node *current = get_node_by_index(index >> 1);
    if (current == NULL)
        return NULL;
    return (index & 1) ? current->right : current->left;
}

void append_to_end(Node *node) {
    if (smmh == NULL) {
        smmh = (SMMH *)malloc(sizeof(SMMH));
        smmh->root = create_node(-1);
        smmh->heap_size = 0;
    } else if (smmh->root == NULL) {
        smmh->root = create_node(-1);
        smmh->heap_size = 0;
    }

    smmh->heap_size++;
    Node *parent = get_node_by_index((smmh->heap_size + 1) >> 1);
    if ((smmh->heap_size + 1) & 1) {
        parent->right = node;
    } else {
        parent->left = node;
    }
    node->parent = parent;
}

void print_level_order() {
    Node **queue = malloc(sizeof(Node *) * (smmh->heap_size + 1));
    int head = 0, tail = 0;
    if (smmh == NULL || smmh->root == NULL) {
        return;
    }

    queue[tail++] = smmh->root;
    while (head < tail) {
        Node *current = queue[head++];
        printf("%d ", current->value);

        if (current->left)
            queue[tail++] = current->left;
        if (current->right)
            queue[tail++] = current->right;
    }
    printf("\n");
}
