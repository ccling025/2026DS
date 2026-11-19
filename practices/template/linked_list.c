// old school method, directly change (need double pointer)
#include <stdio.h>
#include <stdlib.h>

typedef struct Node{
    int data;
    struct Node* next;
} Node;

Node *createNode(int data){
    Node* node = malloc(sizeof(Node));
    node->data = data;
    node->next = NULL;
    return node;
}

void insertAtFront(Node** head, int data){
    Node* node = createNode(data);
    node->next = *head;
    *head = node;
}

void insertAtRear(Node** head, int data){
    Node* node = createNode(data);
    if(*head == NULL){
        *head = node;
        return;
    }

    Node* ptr = *head;
    while(ptr->next != NULL){
        ptr = ptr->next;
    }
    ptr->next = node;
}

void deleteNode(Node** head, int data){
    Node* prev = NULL;
    Node* ptr = *head;

    // case 1: delete the first node
    if(ptr != NULL && ptr->data == data){
        *head = ptr->next;
        return;
    }

    // case 2: normal case
    while(ptr != NULL && ptr->data != data){
        prev = ptr;
        ptr = ptr->next;
    }

    if(ptr == NULL) return;

    prev->next = ptr->next;
}

void displayList(Node** head){
    Node* ptr = *head;
    while(ptr != NULL){
        printf("%d -> ", ptr->data);
        ptr = ptr->next;
    }
    printf("NULL\n");
}

int main(){
    Node* head = NULL;
    int data = 8;

    insertAtFront(&head, data); // & is important like int a = 1, b = 2, swap(&a, &b);
    displayList(&head);
    return 0;
}