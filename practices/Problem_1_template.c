#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define EMPTY -1    // Marker for an empty slot
#define NO_EMPTY_SLOT 2    // Marker for no empty slot in the bucket
#define NOT_FOUND -1   // Marker for not finding the key in hashTable

int **hashTable;     // Dynamically allocated hash table with 2-slots buckets
int n;              // Number of buckets

int shiftFoldingHash(int key) {
    // Convert the key to a string for splitting
    char str[32];
    snprintf(str, sizeof(str), "%d", key);

    int S = 0;

/*--- TODO 1: Alternating-sum shift folding from MSD, 3-digit groups.
             Only the final group may have 1–2 digits.
             Compute S = P0 - P1 + P2 - P3 + ...  ---*/

    return ((S % n) + n) % n;
}

int bucket_first_empty (int b) {
    if (hashTable[b][0] == EMPTY) return 0;
    else if (hashTable[b][1] == EMPTY) return 1;
    else return NO_EMPTY_SLOT;
}

void insertKey(int key) {
    int h = shiftFoldingHash(key);
    int b = h;
    int s = bucket_first_empty(b);

/*--- TODO 2: insert the key to hashTable 
        If bucket h has an empty slot, insert there.
        Otherwise probe: +i^2 then -i^2 (i = 1,2,...) until found or the probing sequence is exhausted (up to 2 x n - 1 attempts).
        Index normalize with (x + n) % n, where x = (h(k) ± i^2) mod n ---*/

    return;
}


int searchKey(int key) {
    int h = shiftFoldingHash(key);
    int b = h;

/*--- TODO 3: search the key in hashTable and return its bucket index
             Check bucket h. If not found, probe in the same order as insert:
             +i^2 then -i^2. 
             Return the bucket index if found; otherwise return NOT_FOUND. ---*/

}


void deleteKey(int key) {
    int b = searchKey(key);
    if (b == NOT_FOUND) return;
    else if (hashTable[b][0] == key) hashTable[b][0] = EMPTY;
    else hashTable[b][1] = EMPTY;
    return;
}

int main() {

    scanf("bucket %d", &n);

    // Allocate the hash table, each bucket has 2 slots
    hashTable = (int **)malloc(sizeof(*hashTable) * n);
    for (int i = 0; i < n; i++){
        hashTable[i] = (int *)malloc(sizeof(int) * 2);
        // Initialize to empty
        hashTable[i][0] = EMPTY;
        hashTable[i][1] = EMPTY;
    }


    // Read commands
    while (1) {
        char cmd[16];
        if (scanf("%s", cmd) != 1) break;

        if (strcmp(cmd, "exit") == 0) {
            break;
        } else if (strcmp(cmd, "insert") == 0) {
            int key;
            scanf("%d", &key);
            insertKey(key);
        } else if (strcmp(cmd, "delete") == 0) {
            int key;
            scanf("%d", &key);
            deleteKey(key);
        } else if (strcmp(cmd, "search") == 0) {
            int key;
            scanf("%d", &key);
            int b = searchKey(key);
            if (b == NOT_FOUND) printf("-1\n");
            else printf("%d\n", b);
        }
    }

    for (int i = 0; i < n; i++) {
        free(hashTable[i]);
    }
    free(hashTable);
    return 0;
}