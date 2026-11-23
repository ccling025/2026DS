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

extern SMMH *smmh;

Node *create_node(int value);
void append_to_end(Node *node);
void print_level_order();

void insert_element(int value);
