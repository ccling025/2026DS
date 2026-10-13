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
        if (*r != ',' && *r != '"') // 去除逗號及雙引號
            *w++ = *r;
    *w = '\0';
}

// Safely parse a tab-separated line to avoid sscanf failures on empty fields
void parse_line(char* line, Record* r) {
    char* ptr = line;
    char* cols[11];
    for (int i = 0; i < 11; i++) {
        cols[i] = ptr;
        while (*ptr && *ptr != '\t') ptr++;
        if (*ptr == '\t') {
            *ptr = '\0';
            ptr++;
        }
    }
    // Ensure non-null even if input had fewer columns
    for(int i = 0; i < 11; i++) {
        if(!cols[i]) cols[i] = "";
    }
    
    strcpy(r->school_name, cols[1]);
    strcpy(r->dept_name, cols[3]);
    strcpy(r->day_night, cols[4]);
    strcpy(r->edu_level, cols[5]);
    strcpy(r->num_students, cols[6]);
    strcpy(r->num_teachers, cols[7]);
    strcpy(r->graduates, cols[8]);
    
    strip_number(r->num_students);
    strip_number(r->num_teachers);
    strip_number(r->graduates);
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
        Node* s_parent = cur;
        while(s->left){
            s_parent = s;
            s = s->left;
        }
        cur->data = s->data; // Replace data
        
        // Direct pointer unlinking avoids recursive duplicate name issues
        if(s_parent == cur) s_parent->right = s->right;
        else s_parent->left = s->right;
        
        free(s);
        return root;
    }
    
    //case 2&3: leaf and degree 1
    Node* child = cur->left ? cur->left : cur->right;
    if(!parent) root = child; // target is root
    else if(parent->left == cur) parent->left = child;
    else if(parent->right == cur) parent->right = child;
    free(cur);
    return root;
}

int main(){
    Node* root = NULL;
    char line[LINE_LEN];
    int inserting = 0;
    
    while(fgets(line, sizeof(line), stdin)){
        line[strcspn(line, "\r\n")] = '\0';
        if(line[0] == '\0') continue; // Skip unexpected empty lines

        // A record contains tabs; commands do not. (Protects against trailing spaces on commands)
        if(strchr(line, '\t') != NULL){
            Record r;
            parse_line(line, &r);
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

        // Must read the key first so it doesn't get left in stdin if the tree is empty
        char key[FIELD_LEN];
        if(!fgets(key, sizeof(key), stdin)) break;
        key[strcspn(key, "\r\n")] = '\0';

        // pass cmd 0 and 1, now for cmd 2 and 3, search and delete
        if(!root){
            // Print without headers for empty trees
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
            // Will correctly print height even if there is no match or if the tree becomes empty
            printf("Tree height = %d\n", get_height(root));
        }
    }
    return 0;
}