#include <stdio.h>
#include <stdlib.h>

typedef struct SMMH {
    int *data;    // 0 unused, 1 is the empty root, elements at 2..last
    int last;     // index of the last value (1 means empty)
    int capacity; // max number of elements
} SMMH;

SMMH* createSMMH(int size) {
    SMMH *h = malloc(sizeof(SMMH));

    h->data = calloc(size + 2, sizeof(int));
    h->last = 1;
    h->capacity = size;
    return h;
}

int getMin(const SMMH *h) {
    return h->data[2];
}

int getMax(const SMMH *h) {
    return (h->last == 2) ? h->data[2] : h->data[3];
}

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void insert(SMMH *h, int val) {
    h->last++;
    int cur = h->last;
    h->data[cur] = val;

    while (cur >= 2) {
        // Check sibling
        if (cur % 2 == 1) {
            if (h->data[cur] < h->data[cur - 1]) {
                swap(&h->data[cur], &h->data[cur - 1]);
                cur = cur - 1;
            }
        } else if (cur < h->last && h->data[cur] > h->data[cur + 1]) {
            swap(&h->data[cur], &h->data[cur + 1]);
            cur = cur + 1;
        }

        // Check grandparent's children
        if (cur < 4) break;

        int gp = cur / 4;
        int gpl = gp * 2;
        int gpr = gp * 2 + 1;

        if (h->data[cur] < h->data[gpl]) {
            swap(&h->data[cur], &h->data[gpl]);
            cur = gpl;
        } else if (h->data[cur] > h->data[gpr]) {
            swap(&h->data[cur], &h->data[gpr]);
            cur = gpr;
        } else {
            break;
        }
    }
}

int deleteMin(SMMH *h) {
    int ans = h->data[2];
    h->data[2] = h->data[h->last--];
    if (h->last == 1) return ans;

    int cur = 2;
    while (true) {
        if (cur < h->last && h->data[cur] > h->data[cur + 1]) {
            swap(&h->data[cur], &h->data[cur + 1]);
        }

        int left1 = 2 * cur;
        int left2 = 2 * (cur + 1);
        if (left1 > h->last) break;

        int min = left1;
        if (left2 <= h->last && h->data[left2] < h->data[min]) {
            min = left2;
        }

        if (h->data[cur] > h->data[min]) {
            swap(&h->data[cur], &h->data[min]);
            cur = min;
        } else {
            break;
        }
    }
    return ans;
}

int deleteMax(SMMH *h) {
    if (h->last == 2 || h->last == 3) {
        return h->data[h->last--];
    }

    int ans = h->data[3];
    h->data[3] = h->data[h->last--];
    int cur = 3;

    while (true) {
        if (h->data[cur - 1] > h->data[cur]) {
            swap(&h->data[cur - 1], &h->data[cur]);
        }

        int right1 = 2 * (cur - 1) + 1;
        int right2 = 2 * cur + 1;
        if (right1 > h->last) break;

        int max = right1;
        if (right2 <= h->last && h->data[right2] > h->data[max]) {
            max = right2;
        }

        if (h->data[cur] < h->data[max]) {
            swap(&h->data[cur], &h->data[max]);
            cur = max;
        } else {
            break;
        }
    }
    return ans;
}
