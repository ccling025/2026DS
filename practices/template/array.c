// dynamically declare an array in C
#include <stdio.h>
#include <stdlib.h>

int main(){
    // 2D array
    int row = 4, col = 3;
    int **arr2D = malloc(row * sizeof(int*));
    for(int i = 0; i < row; i++){
        arr2D[i] = malloc(col * sizeof(int));
    }
    // access 
    arr2D[1][2] = 3;
    
    // flatten
    int *arrFlat = malloc(row * col * sizeof(int));
    arrFlat[row*1 + 2] = 3;
}