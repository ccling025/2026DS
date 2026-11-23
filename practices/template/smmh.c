#include <stdio.h>
#include <stdbool.h>

#define MAXN 100000

typedef struct {
    int heap[MAXN + 2]; // 1-indexed; index 1 is always empty, data lives in [2..last]
    int last;           // index of the last element (1 means empty)
} SMMH;

static void swap(int *a, int *b) {
    int tmp = *a;
    *a = *b;
    *b = tmp;
}

void smmh_init(SMMH *h) {
    h->last = 1;
}

bool smmh_empty(const SMMH *h) {
    return h->last < 2;
}

int smmh_size(const SMMH *h) {
    return h->last - 1;
}

bool smmh_getMin(const SMMH *h, int *out) {
    if (h->last < 2) return false;
    *out = h->heap[2];
    return true;
}

bool smmh_getMax(const SMMH *h, int *out) {
    if (h->last < 2) return false;
    *out = (h->last == 2) ? h->heap[2] : h->heap[3];
    return true;
}

bool smmh_insert(SMMH *h, int val) {
    if (h->last >= MAXN + 1) return false; // heap is full

    int cur = ++h->last;
    h->heap[cur] = val;

    // Step 1: Enforce P1 if cur is a right child (odd index >= 3)
    if (cur % 2 == 1 && h->heap[cur] < h->heap[cur - 1]) {
        swap(&h->heap[cur], &h->heap[cur - 1]);
        cur--;
    }

    // Step 2: Sift up to enforce P2 (grandparent's left child) and P3 (grandparent's right child)
    while (cur >= 4) {
        int gp = cur / 4;
        int gl = 2 * gp;     // left child of grandparent
        int gr = 2 * gp + 1; // right child of grandparent

        if (h->heap[cur] < h->heap[gl]) {
            swap(&h->heap[cur], &h->heap[gl]);
            cur = gl;
        } else if (h->heap[cur] > h->heap[gr]) {
            swap(&h->heap[cur], &h->heap[gr]);
            cur = gr;
        } else {
            break;
        }
    }
    return true;
}

bool smmh_deleteMin(SMMH *h, int *out) {
    if (h->last < 2) return false;
    if (out) *out = h->heap[2];

    int x = h->heap[h->last--];
    if (h->last < 2) return true; // heap is now empty

    int cur = 2; // always an even index (left child)
    h->heap[cur] = x;

    while (1) {
        // Enforce P1 with right sibling if it exists
        if (cur + 1 <= h->last && h->heap[cur] > h->heap[cur + 1]) {
            swap(&h->heap[cur], &h->heap[cur + 1]);
        }

        int lc = 2 * cur;     // left child of cur
        int rc = 2 * cur + 2; // left child of cur's right sibling
        if (lc > h->last) break;

        int minChild = lc;
        if (rc <= h->last && h->heap[rc] < h->heap[lc]) {
            minChild = rc;
        }

        if (h->heap[cur] > h->heap[minChild]) {
            swap(&h->heap[cur], &h->heap[minChild]);
            cur = minChild;
        } else {
            break;
        }
    }
    return true;
}

bool smmh_deleteMax(SMMH *h, int *out) {
    if (h->last < 2) return false;
    if (h->last == 2) {
        if (out) *out = h->heap[2];
        h->last--;
        return true;
    }

    if (out) *out = h->heap[3];
    int x = h->heap[h->last--];
    if (h->last == 2) return true; // only index 2 remains

    int cur = 3; // always an odd index (right child)
    h->heap[cur] = x;

    while (1) {
        // Enforce P1 with left sibling (always exists since cur >= 3)
        if (h->heap[cur] < h->heap[cur - 1]) {
            swap(&h->heap[cur], &h->heap[cur - 1]);
        }

        int c1 = 2 * cur - 1; // right child of left sibling (cur - 1)
        int c2 = 2 * cur + 1; // right child of cur

        if (c1 > h->last) {
            // Left sibling may still have a lone left child at c1 - 1
            if (c1 - 1 == h->last && h->heap[c1 - 1] > h->heap[cur]) {
                swap(&h->heap[cur], &h->heap[c1 - 1]);
            }
            break;
        }

        int maxChild = c1;
        if (c2 <= h->last) {
            if (h->heap[c2] > h->heap[maxChild]) maxChild = c2;
        } else if (c2 - 1 == h->last) {
            if (h->heap[c2 - 1] > h->heap[maxChild]) maxChild = c2 - 1;
        }

        if (h->heap[maxChild] > h->heap[cur]) {
            swap(&h->heap[cur], &h->heap[maxChild]);
            if (maxChild % 2 == 0) break; // swapped with a lone left child (leaf)
            cur = maxChild;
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
    return 0;
}