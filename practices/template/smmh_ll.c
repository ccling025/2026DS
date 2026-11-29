#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    struct Node *parent;
    struct Node *left;
    struct Node *right;
    int value;
} Node;

typedef struct SMMH {
    struct Node *root;
    int heap_size;
} SMMH;

static Node *create_node(int value) {
    Node *node = (Node *)malloc(sizeof(Node));
    node->value = value;
    node->parent = NULL;
    node->left = NULL;
    node->right = NULL;
    return node;
}

static void swap_values(Node *a, Node *b) {
    int tmp = a->value;
    a->value = b->value;
    b->value = tmp;
}

static Node *get_node_by_index(const SMMH *h, int index) {
    // 1-indexed complete binary tree (root is 1)
    if (h == NULL || index < 1) return NULL;
    if (index == 1) return h->root;

    Node *parent = get_node_by_index(h, index >> 1);
    if (parent == NULL) return NULL;
    return (index & 1) ? parent->right : parent->left;
}

static void append_to_end(SMMH *h, Node *node) {
    h->heap_size++;
    int idx = h->heap_size + 1;
    Node *parent = get_node_by_index(h, idx >> 1);
    if (idx & 1) // odd -> 1, even -> 0
        parent->right = node;
    else
        parent->left = node;
    node->parent = parent;
}

static int remove_from_end(SMMH *h) {
    int idx = h->heap_size + 1;
    Node *last = get_node_by_index(h, idx);
    int val = last->value;

    if (idx & 1)
        last->parent->right = NULL;
    else
        last->parent->left = NULL;

    free(last);
    h->heap_size--;
    return val;
}

void smmh_init(SMMH *h) {
    h->root = create_node(-1);
    h->heap_size = 0;
}

static void free_subtree(Node *node) {
    if (node == NULL) return;
    free_subtree(node->left);
    free_subtree(node->right);
    free(node);
}

void smmh_destroy(SMMH *h) {
    if (h == NULL) return;
    free_subtree(h->root);
    h->root = NULL;
    h->heap_size = 0;
}

bool smmh_empty(const SMMH *h) {
    return h->heap_size == 0;
}

int smmh_size(const SMMH *h) {
    return h->heap_size;
}

bool smmh_getMin(const SMMH *h, int *out) {
    if (h->heap_size == 0) return false;
    *out = h->root->left->value;
    return true;
}

bool smmh_getMax(const SMMH *h, int *out) {
    if (h->heap_size == 0) return false;
    *out = (h->heap_size == 1) ? h->root->left->value : h->root->right->value;
    return true;
}

void smmh_insert(SMMH *h, int val) {
    Node *cur = create_node(val);
    append_to_end(h, cur);

    // Step 1 (P1): If cur is a right child smaller than its left sibling, swap and move left
    if (cur == cur->parent->right && cur->value < cur->parent->left->value) {
        swap_values(cur, cur->parent->left);
        cur = cur->parent->left;
    }

    // Step 2 (P2 & P3): Sift up against grandparent's left and right children
    while (cur->parent->parent != NULL) {
        Node *gp = cur->parent->parent;
        if (cur->value < gp->left->value) {
            swap_values(cur, gp->left);
            cur = gp->left;
        } else if (cur->value > gp->right->value) {
            swap_values(cur, gp->right);
            cur = gp->right;
        } else {
            break;
        }
    }
}

bool smmh_deleteMin(SMMH *h, int *out) {
    if (h->heap_size == 0) return false;
    if (out) *out = h->root->left->value;

    int x = remove_from_end(h);
    if (h->heap_size == 0) return true; // Removed the only element

    Node *cur = h->root->left; // Invariant: cur is always a left child
    cur->value = x;

    while (1) {
        // Enforce P1 with right sibling if it exists
        Node *right_sib = cur->parent->right;
        if (right_sib != NULL && cur->value > right_sib->value) {
            swap_values(cur, right_sib);
        }

        // Compare with left children of cur and its right sibling
        if (cur->left == NULL) break;

        Node *min_child = cur->left;
        if (right_sib != NULL && right_sib->left != NULL &&
            right_sib->left->value < min_child->value) {
            min_child = right_sib->left;
        }

        if (cur->value > min_child->value) {
            swap_values(cur, min_child);
            cur = min_child;
        } else {
            break;
        }
    }
    return true;
}

bool smmh_deleteMax(SMMH *h, int *out) {
    if (h->heap_size == 0) return false;
    if (h->heap_size == 1) {
        if (out) *out = h->root->left->value;
        remove_from_end(h);
        return true;
    }

    if (out) *out = h->root->right->value;
    int x = remove_from_end(h);
    if (h->heap_size == 1) return true; // Removed root->right; only root->left remains

    Node *cur = h->root->right; // Invariant: cur is always a right child
    cur->value = x;

    while (1) {
        // Enforce P1 with left sibling (always exists since cur is a right child)
        Node *left_sib = cur->parent->left;
        if (cur->value < left_sib->value) {
            swap_values(cur, left_sib);
        }

        // Right children of left_sib and cur, falling back to a lone left child at the bottom
        Node *c1 = left_sib->right ? left_sib->right : left_sib->left;
        if (c1 == NULL) break;

        Node *c2 = cur->right ? cur->right : cur->left;
        Node *max_child = c1;
        if (c2 != NULL && c2->value > max_child->value) {
            max_child = c2;
        }

        if (max_child->value > cur->value) {
            swap_values(cur, max_child);
            // If we swapped into a lone left child (a leaf), no further sift-down is needed
            if (max_child == max_child->parent->left) break;
            cur = max_child;
        } else {
            break;
        }
    }
    return true;
}

int main(void) {
    SMMH h;
    smmh_init(&h);

    int vals[] = {40, 10, 80, 2, 60, 4, 30, 12, 6, 8};
    int n = (int)(sizeof(vals) / sizeof(vals[0]));
    for (int i = 0; i < n; i++) {
        smmh_insert(&h, vals[i]);
    }

    int v;
    smmh_getMin(&h, &v); printf("Min: %d\n", v); // 2
    smmh_getMax(&h, &v); printf("Max: %d\n", v); // 80

    printf("Alternating deleteMin / deleteMax:\n");
    bool popMin = true;
    while (!smmh_empty(&h)) {
        if (popMin) {
            smmh_deleteMin(&h, &v);
            printf("deleteMin -> %d\n", v);
        } else {
            smmh_deleteMax(&h, &v);
            printf("deleteMax -> %d\n", v);
        }
        popMin = !popMin;
    }

    smmh_destroy(&h);
    return 0;
}