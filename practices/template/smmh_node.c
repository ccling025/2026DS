#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct Node {
    int val;
    struct Node *left;
    struct Node *right;
    struct Node *parent;
} Node;

typedef struct SMMH {
    Node *root; // Empty dummy root (index 1)
    int last;   // Index of the last node (1 means empty)
} SMMH;

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

Node* createNode(int val, Node *parent) {
    Node *node = malloc(sizeof(Node));
    node->val = val;
    node->left = NULL;
    node->right = NULL;
    node->parent = parent;
    return node;
}

// Navigate from root (index 1) to any 1-based index in O(log n)
Node* findNode(Node *root, int idx) {
    int mask = 1;
    while (mask <= idx / 2) {
        mask <<= 1;
    }
    mask >>= 1;

    Node *cur = root;
    while (mask > 0) {
        cur = (idx & mask) ? cur->right : cur->left;
        mask >>= 1;
    }
    return cur;
}

SMMH* createSMMH(void) {
    SMMH *h = malloc(sizeof(SMMH));
    h->root = createNode(0, NULL);
    h->last = 1;
    return h;
}

int getMin(SMMH *h) {
    return h->root->left->val;
}

int getMax(SMMH *h) {
    return (h->last == 2) ? h->root->left->val : h->root->right->val;
}

void insert(SMMH *h, int val) {
    int newIdx = ++h->last;
    Node *parent = findNode(h->root, newIdx / 2);
    Node *cur = createNode(val, parent);

    if (newIdx % 2 == 0) {
        parent->left = cur;
    } else {
        parent->right = cur;
    }

    while (cur->parent != NULL) {
        // Check sibling
        if (cur == cur->parent->right) {
            if (cur->val < cur->parent->left->val) {
                swap(&cur->val, &cur->parent->left->val);
                cur = cur->parent->left;
            }
        } else if (cur->parent->right && cur->val > cur->parent->right->val) {
            swap(&cur->val, &cur->parent->right->val);
            cur = cur->parent->right;
        }

        // Check grandparent's children
        Node *gp = cur->parent->parent;
        if (!gp) break;

        if (cur->val < gp->left->val) {
            swap(&cur->val, &gp->left->val);
            cur = gp->left;
        } else if (cur->val > gp->right->val) {
            swap(&cur->val, &gp->right->val);
            cur = gp->right;
        } else {
            break;
        }
    }
}

int popLast(SMMH *h) {
    Node *lastNode = findNode(h->root, h->last--);
    int val = lastNode->val;

    if (lastNode == lastNode->parent->left) {
        lastNode->parent->left = NULL;
    } else {
        lastNode->parent->right = NULL;
    }

    free(lastNode);
    return val;
}

int deleteMin(SMMH *h) {
    int ans = h->root->left->val;
    int lastVal = popLast(h);
    if (h->last == 1) return ans;

    Node *cur = h->root->left;
    cur->val = lastVal;

    while (true) {
        Node *sib = cur->parent->right;
        if (sib && cur->val > sib->val) {
            swap(&cur->val, &sib->val);
        }

        Node *left1 = cur->left;
        Node *left2 = sib ? sib->left : NULL;
        if (!left1) break;

        Node *minChild = left1;
        if (left2 && left2->val < left1->val) {
            minChild = left2;
        }

        if (cur->val > minChild->val) {
            swap(&cur->val, &minChild->val);
            cur = minChild;
        } else {
            break;
        }
    }
    return ans;
}

int deleteMax(SMMH *h) {
    if (h->last == 2 || h->last == 3) {
        return popLast(h);
    }

    int ans = h->root->right->val;
    Node *cur = h->root->right;
    cur->val = popLast(h);

    while (true) {
        Node *sib = cur->parent->left;
        if (cur->val < sib->val) {
            swap(&cur->val, &sib->val);
        }

        Node *right1 = sib->right;
        Node *right2 = cur->right;
        if (!right1) break;

        Node *maxChild = right1;
        if (right2 && right2->val > right1->val) {
            maxChild = right2;
        }

        if (cur->val < maxChild->val) {
            swap(&cur->val, &maxChild->val);
            cur = maxChild;
        } else {
            break;
        }
    }
    return ans;
}