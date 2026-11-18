#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAXN 750005

char mat[505][505];
bool visited[505][505][3]; // no color, red, green
int dx[4] = {0, 0, -1, 1};
int dy[4] = {1, -1, 0, 0};

int M, N;

typedef struct Cell{
    int x;
    int y;
    int state; // 0, 1, 2
    int dist;
} Cell;


Cell q[MAXN];
int front = 0;
int rear = -1;


void push(Cell cell){
    rear++;
    q[rear] = cell;
}

Cell pop(){
    return q[front++];
}

bool isEmpty(){
    return front > rear;
}

int bfs(Cell start){
    visited[start.x][start.y][start.state] = true;
    push(start);

    while(!isEmpty()){
        Cell cell = pop();
        for(int i = 0; i < 4; i++){
            Cell temp = cell;
            temp.x += dx[i];
            temp.y += dy[i];

            if(temp.x < 0 || temp.y < 0 || temp.x >= M || temp.y >= N) continue;

            if(mat[temp.x][temp.y] == '#') continue;
            if(mat[temp.x][temp.y] == 'R' && temp.state != 1) continue;
            if(mat[temp.x][temp.y] == 'G' && temp.state != 2) continue;

            if(mat[temp.x][temp.y] == 'r') temp.state = 1;
            if(mat[temp.x][temp.y] == 'g') temp.state = 2;

            temp.dist++;

            if(mat[temp.x][temp.y] == 'R' && temp.state == 1) return temp.dist;
            if(mat[temp.x][temp.y] == 'G' && temp.state == 2) return temp.dist;

            if(!visited[temp.x][temp.y][temp.state]){
                visited[temp.x][temp.y][temp.state] = true;
                push(temp);
            }
        }
    }

    return -1;
}

int main(){
    char c;
    Cell start;
    scanf("%d %d", &M, &N);
    for(int i = 0; i < M; i++){
        for(int j = 0; j < N; j++){
            scanf(" %c", &c);
            mat[i][j] = c;
            if(c == 'S'){
                start.x = i;
                start.y = j;
                start.state = 0;
                start.dist = 0;
            }
        }
    }

    printf("%d\n", bfs(start));

}

