#include "smmh.h"
#include <stdio.h>
#include <stdlib.h>

int main() {
    int value;

    while (scanf("%d", &value) != EOF) {
        insert_element(value);
    }

    print_level_order();

    return 0;
}
