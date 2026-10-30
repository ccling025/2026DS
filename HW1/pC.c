// doubly linked list
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

typedef struct Node{
    int id;
    char name[25];
    struct Node* prev_node;
    struct Node* next_node;
} Node;

Node *head = NULL;
Node *tail = NULL;
Node *curr = NULL;

Node* create_node(int id, char name[25]){
    Node* node = (Node*)malloc(sizeof(Node));
    strcpy(node->name, name);
    node->id = id;
    node->next_node = NULL;
    node->prev_node = NULL;
    return node;
}

void add(int id, char name[25]){
    Node *node = create_node(id, name);
    if(head == NULL){
        head = tail = curr = node;
    }else{
        tail->next_node = node;
        node->prev_node = tail;
        tail = node;
    }
}

void insert(int id, char name[25]){
    Node *node = create_node(id, name);
    if(head == NULL){
        head = tail = curr = node;
    }else{
        node->prev_node = curr;
        node->next_node = curr->next_node;
        if(curr->next_node != NULL){
            curr->next_node->prev_node = node;
        }else{
            tail = node;
        }
        curr->next_node = node;
    }
}

void delete(int id){
    Node *target = head;
    while(target->id != id){
        target = target->next_node;
        if(target == NULL) return;
    }
    if(target == curr){
        if(target->next_node != NULL){
            curr = target->next_node;
        }else if(target->prev_node != NULL){
            curr = target->prev_node;
        }else{
            curr = NULL;
        }
    }

    if(target != tail){
        target->next_node->prev_node = target->prev_node;
    }else{
        tail = target->prev_node;
    }

    if(target != head){
        target->prev_node->next_node = target->next_node;
    }else{
        head = target->next_node;
    }
    free(target);
}

void next(){
    if(curr != NULL && curr->next_node != NULL){
        curr = curr->next_node;
    }
}

void prev(){
    if(curr != NULL && curr->prev_node != NULL){
        curr = curr->prev_node;
    }
}

void print(){
    Node *p = head;

    if(p == NULL) {
        printf("EMPTY\n");
    }else{
        while(p != NULL){
            printf("%s%c", p->name, p->next_node ? ' ' : '\n');
            p = p->next_node;
        }
    }
}

void now(){
    if(curr != NULL){
        printf("%s\n", curr->name);
    }
}

int main(){
    int N, Q;
    scanf("%d %d", &N, &Q);

    char song[25];
    int current_id = 1;

    for(int i = 0; i < N; i++){
        scanf("%s", song);
        add(current_id++, song);
    }
    char op[10];
    for(int i = 0; i < Q; i++){
        scanf("%s", op);
        if(strcmp(op, "ADD") == 0){
            scanf("%s", song);
            add(current_id++, song);
        }else if(strcmp(op, "INSERT") == 0){
            scanf("%s", song);
            insert(current_id++, song);
        }else if(strcmp(op, "DEL") == 0){
            int deleted_id;
            scanf("%d", &deleted_id);
            delete(deleted_id);
        }else if(strcmp(op, "NEXT") == 0){
            next();
        }else if(strcmp(op, "PREV") == 0){
            prev();
        }else if(strcmp(op, "PRINT") == 0){
            print();
        }else if(strcmp(op, "NOW") == 0){
            now();
        }
    }

}