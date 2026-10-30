// stack
#include <stdio.h>
#include <string.h>

#define MAXSIZE 1001


char stack[1001];
int top_idx = -1;

void push(char c){
    if(top_idx < MAXSIZE-1){
        top_idx++;
        stack[top_idx] = c;
    }
}

char pop(){
    char c = stack[top_idx];
    top_idx--;
    return c;
}

char top(){
    return stack[top_idx];
}

int isEmpty(){
    return top_idx == -1;
}

int main(){
    int T;
    scanf("%d", &T);
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF);
    
    while(T--){
        top_idx = -1;
        char line[1001];
        if (fgets(line, sizeof(line), stdin) == NULL) {
            line[0] = '\0';
        }
        int len = strlen(line);

        int isValid = 1; int pairs = 0;
        for(int i = 0; i < len; i++){

            if (line[i] == '\r' || line[i] == '\n') continue;

            if(line[i] == '(' || line[i] == '[' || line[i] == '{'){
                push(line[i]);
            }else if(line[i] == ')'){
                if(isEmpty()) {isValid = 0; break;}
                char temp = pop();
                if(temp != '(') {isValid = 0; break;}
                pairs++;
            }else if(line[i] == ']'){
                if(isEmpty()) {isValid = 0; break;}
                char temp = pop();
                if(temp != '[') {isValid = 0; break;}
                pairs++;
            }else if(line[i] == '}'){
                if(isEmpty()) {isValid = 0; break;}
                char temp = pop();
                if(temp != '{') {isValid = 0; break;}
                pairs++;
            }
        }
        if(!isEmpty()) isValid = 0;

        if(isValid){
            printf("Valid\n");
            printf("Total pairs = %d\n", pairs);
        }else{
            printf("Invalid\n");
        }

    }
    
}