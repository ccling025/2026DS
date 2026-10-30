// queue
#include <stdio.h>

int main(){
    int n, m;
    scanf("%d %d", &n, &m);

    double q1[200001], q2[400001];

    double pos_prev, pos_curr;
    scanf("%lf", &pos_prev);

    for(int i = 0; i < n-1; i++){
        scanf("%lf", &pos_curr);
        q1[i] = pos_curr - pos_prev;
        pos_prev = pos_curr;
    }

    int head1 = 0, tail1 = n-1;
    int head2 = 0, tail2 = 0;
    for(int i = 0; i < m; i++){
        double max_g;

        if(head1 < tail1 && head2 < tail2){
            if(q1[head1] >= q2[head2]){
                max_g = q1[head1++];
            }else{
                max_g = q2[head2++];
            }
        }else if(head1 < tail1){
            max_g = q1[head1++];
        }else{
            max_g = q2[head2++];
        }

        double d = max_g / 2;
        printf("%.6f\n", d);
        q2[tail2++] = d;
        q2[tail2++] = d;
    }
}