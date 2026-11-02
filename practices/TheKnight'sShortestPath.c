#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

// A struct to store the state in your BFS queue
typedef struct {
    int x;
    int y;
    int distance;
} Position;

Position* createPosition(int x, int y, int distance){
    Position* p = malloc(sizeof(Position));
    p->x = x;
    p->y = y;
    p->distance = distance;
    return p;
}

// The 8 possible directional moves for a Knight
int dx[] = {2, 2, -2, -2, 1, 1, -1, -1};
int dy[] = {1, -1, 1, -1, 2, -2, 2, -2};

bool visited[8][8] = {false};

Position* queue[64];
int front = 0;
int rear = -1;

void push(Position* p){
    rear++;
    queue[rear] = p;
}

Position* pop(){
    return queue[front++];
}

bool isEmpty(){
    return front > rear;
}

int minKnightMoves(int startX, int startY, int targetX, int targetY) {
    // deal with first case before loop
    if(startX == targetX && startY == targetY) return 0;
    
    visited[startX][startY] = true;
    
    Position* p_start = createPosition(startX, startY, 0);
    push(p_start);
    // 5. Execute the BFS loop
    //    - Dequeue the front position
    //    - Check if it is the target (if yes, return distance)
    //    - Loop through the 8 possible moves (dx[i], dy[i])
    //    - If a move is within bounds (0-7) and unvisited:
    //         - Mark visited and enqueue it with distance + 1
    while(!isEmpty()){
        Position* p = pop();
        if(p->x == targetX && p->y == targetY){
            return p->distance;
        }
        for(int i = 0; i < 8; i++){
            int newX = p->x + dx[i];
            int newY = p->y + dy[i];
            if(newX >= 0 && newY >= 0 && newX < 8 && newY < 8 && !visited[newX][newY]){
                visited[newX][newY] = true;
                Position* p_new = createPosition(newX, newY, p->distance + 1);
                push(p_new);
            }
        }

    }
    
    return -1; // Fallback (should not be reached on a valid board)
}

int main() {
    int startX = 0, startY = 0;
    int targetX = 7, targetY = 7;
    
    int result = minKnightMoves(startX, startY, targetX, targetY);
    printf("Minimum moves from (0,0) to (7,7): %d\n", result); // Expected: 6
    
    return 0;
}