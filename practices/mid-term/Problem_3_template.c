#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#define MAXN 100000
typedef struct Node {
    int x;
    struct Node *lc, *rc;
} Node;
int n;
int pre[MAXN + 1], in[MAXN + 1], post[MAXN + 1]; // 1-indexed
bool preFlag = false, inFlag = false, postFlag = false;

int in_pos[MAXN + 1];

Node* preinToTree(int* pre_index, int in_l, int in_r) {
    if(in_l > in_r) return NULL;

    Node *cur = (Node*)malloc(sizeof(Node));
    cur->x = pre[(*pre_index)++];
    cur->lc = NULL;
    cur->rc = NULL;

    if(in_l == in_r) return cur;

    int target = in_pos[cur->x];
    cur->lc = preinToTree(pre_index, in_l, target-1);
    cur->rc = preinToTree(pre_index, target+1, in_r);

    return cur;
}

Node* postinToTree(int* post_index, int in_l, int in_r) {
    if(in_l > in_r) return NULL;

    Node *cur = (Node*)malloc(sizeof(Node));
    cur->x = post[(*post_index)--];
    cur->lc = NULL;
    cur->rc = NULL;

    if(in_l == in_r) return cur;

    int target = in_pos[cur->x];
    cur->rc = postinToTree(post_index, target+1, in_r);
    cur->lc = postinToTree(post_index, in_l, target-1);

    return cur;
}

Node *queue[MAXN + 1];
void printLevelOrder(Node *root) {
    if (root == NULL) return;
    int front = 0, rear = 0;
    queue[rear++] = root;
    while (front < rear) {
        Node *cur = queue[front++];
        printf("%d ", cur->x);
        if (cur->lc != NULL) queue[rear++] = cur->lc;
        if (cur->rc != NULL) queue[rear++] = cur->rc;
    }
    printf("\n");
}

char type[666];
void getInput() {
    scanf("%d", &n);
    for (int T = 0; T < 2; T++) {
        scanf("%s", type);
        if (strcmp(type, "preorder") == 0) {
            preFlag = true;
            for (int i = 1; i <= n; i++)
                scanf("%d", &pre[i]);
        } else if (strcmp(type, "inorder") == 0) {
            inFlag = true;
            for (int i = 1; i <= n; i++){
                scanf("%d", &in[i]);
                in_pos[in[i]] = i;
            }
        } else if (strcmp(type, "postorder") == 0) {
            postFlag = true;
            for (int i = 1; i <= n; i++)
                scanf("%d", &post[i]);
        }
    }
}

int main() {
    getInput();
    Node *root = NULL;
    if (preFlag && inFlag){
        int x = 1;
        root = preinToTree(&x, 1, n);
    }else if (postFlag && inFlag){
        int y = n;
        root = postinToTree(&y, 1, n);
    }
    printLevelOrder(root);
    return 0;
}