#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int isPrime(int n){
    if(n <= 1) return 0;
    if(n == 2 || n == 3) return 1;
    if(n % 2 == 0) return 0;
    for(int i = 3; i * i <= n; i+=2){
        if(n % i == 0) return 0;
    } 
    return 1;
} 

int main(){
    int n;
    char key[505][15];
    scanf("%d", &n);
    for(int i = 0; i < n; i++){
        scanf("%s", key[i]);
    }

    int M = (115*n) / 100 + 1;
    while(!isPrime(M)) M++;

    printf("%d\n", M);

    int* linear = malloc(M * sizeof(int));
    int* qudratic = malloc(M * sizeof(int));
    for(int i = 0; i < M; i++){
        linear[i] = 0;
        qudratic[i] = 0;
    }

    for(int i = 0; i < n; i++){
        // hash value
        int h = 1;
        int len = strlen(key[i]);
        for(int j = 0; j < len; j++){
            h = (h * key[i][j]) % M; 
        }

        //linear probe
        int l_pos = -1;
        int l_probe = M;
        for(int p = 0; p < M; p++){
            int pos = (h + p) % M;
            if(!linear[pos]){
                linear[pos] = 1;
                l_pos = pos;
                l_probe = p+1;
                break;
            }
        }

        //quadratic probe
        int q_pos = -1;
        int q_probe = M;
        for(int p = 0; p < M; p++){
            int pos = (h + p*p) % M;
            if(!qudratic[pos]){
                qudratic[pos] = 1;
                q_pos = pos;
                q_probe = p+1;
                break;
            }
        }

        printf("%d %d %d %d %d\n", h, l_pos, l_probe, q_pos, q_probe);
    }

}