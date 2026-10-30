// BST
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define LINE_LEN 2048
#define FIELD_LEN 256

//data structure

typedef struct Record{
    char school_name[FIELD_LEN];
    char dept_name[FIELD_LEN];
    char day_night[FIELD_LEN];
    char edu_level[FIELD_LEN];
    char num_students[FIELD_LEN];
    char num_teachers[FIELD_LEN];
    char graduates[FIELD_LEN];
} Record;

typedef struct Node{
    Record data;
    struct Node* left;
    struct Node* right;
} Node;

//helper functions

// Strip commas and double quotes from number fields
static void strip_number(char *s) {
    char *w = s;
    for (char *r = s; *r; r++)
        if (*r != ',' && *r != '"') *w++ = *r;
    *w = '\0';
}

int get_height(Node* root){
    if(!root) return 0;
    int l = get_height(root->left);
    int r = get_height(root->right);
    return 1 + ((l>r) ? l : r);
}

Node* create_node(Record rec){
    Node* new_node = malloc(sizeof(Node));
    new_node->data = rec;
    new_node->left = NULL;
    new_node->right = NULL;
    return new_node;
}

// BST functions

Node* insert_node(Node* root, Record rec){
    if(root == NULL){
        return create_node(rec);
    }
    if(strcmp(rec.school_name, root->data.school_name) < 0){
        root->left = insert_node(root->left, rec);
    }else{
        root->right = insert_node(root->right, rec);
    }
    return root;
}

int printMatches(Node* cur, char* key){
    int count = 0;
    while(cur){
        int c = strcmp(key, cur->data.school_name);
        if(c < 0){
            cur = cur->left;
        }else if(c > 0){
            cur = cur->right;
        }else{
            Record r = cur->data;
            printf("[%d]\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n", ++count, r.school_name, r.dept_name,
                   r.day_night, r.edu_level, r.num_students, r.num_teachers, r.graduates);
            // same school name is always to the right
            cur = cur->right;
        }
    }
    return count;
}

Node* delete_one(Node* root, char* key){
    Node* cur = root;
    Node* parent = NULL;
    while(cur){
        int c = strcmp(key, cur->data.school_name);
        if(c < 0){
            parent = cur;
            cur = cur->left;
        }else if(c > 0){
            parent = cur;
            cur = cur->right;
        }
        // found
        else break;
    }
    // case 1: not found
    if(!cur) return root;
    // case 4: degree 2
    if(cur->left && cur->right){
        Node* s = cur->right;
        while(s->left){
            s = s->left;
        }
        cur->data = s->data;
        cur->right = delete_one(cur->right, cur->data.school_name);
        return root;
    }
    //case 2&3: leaf and degree 1 (deal with case 4 first, so no need to check both exists)
    Node* child = cur->left ? cur->left : cur->right;
    if(!parent) root = child; //cur and parent is never moved, so the target is root (**important**)
    else if(parent->left == cur) parent->left = child;
    else if(parent->right == cur) parent->right = child;
    free(cur);
    return root;
}

#define KEEP "%[^\t]%*c"
#define SKIP "%*[^\t]%*c"

int main(){
    Node* root = NULL;
    char line[LINE_LEN];
    int inserting = 0;
    //decide whether it's the end of cmd 1
    while(fgets(line, sizeof(line), stdin)){
        //strlen and other functions won't stop until meeting '\0', we have to manually set it for fgets
        line[strcspn(line, "\r\n")] = '\0';

        //cmd 1, still inserting
        if(strlen(line) > 1){
            Record r;
            sscanf(line, SKIP KEEP SKIP KEEP KEEP KEEP KEEP KEEP "%[^\t]", r.school_name, r.dept_name, r.day_night, r.edu_level, r.num_students, r.num_teachers, r.graduates);
            
            // Clean up commas and double quotes before insertion
            strip_number(r.num_students);
            strip_number(r.num_teachers);
            strip_number(r.graduates);
            
            root = insert_node(root, r);
            continue;
        }

        if(inserting){
            printf("Tree height = %d\n", get_height(root));
            inserting = 0;
        }

        int cmd = line[0] - '0';
        if(cmd==0) return 0;
        else if(cmd==1){
            inserting = 1;
            continue;
        }

        char key[FIELD_LEN];
        fgets(key, sizeof(key), stdin);
        key[strcspn(key, "\r\n")] = '\0';

        // pass cmd 0 and 1, now for cmd 2 and 3, search and delete
        if(!root){
            printf("Tree is empty!\n");
            continue;
        }

        if(cmd == 2){
            printf("Search results:\n");
            if(printMatches(root, key)==0) printf("There is no match!\n");
        }else if(cmd == 3){
            printf("Delete records:\n");
            int cnt = printMatches(root, key);
            if(cnt == 0){
                printf("There is no match!\n");
            }
            for(int i = 0; i < cnt; i++){
                root = delete_one(root, key);
            }
            
            printf("Tree height = %d\n", get_height(root));
        }
    };
    return 0;
}