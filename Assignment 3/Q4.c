#include <stdio.h>

int main() {
    int num;
    printf("Enter an odd number");
    scanf("%d", &num);

    if (num < 3 || num % 2 == 0) {
        printf("not an odd number");
        return 0;
    }

    int width = 3 * num - 2;
    int center = (width - 1) / 2;

    int i = 0;
    while (1) {
        int left = center - 2 * i;
        if (left < 0) {
            left = 0; 
        }
        int right = (width - 1) - left;

        for (int s = 0; s < left; s++) {
            printf(" ");
        }

        if (left == right) {
            printf("*\n");
        } else {
            printf("*");
            for (int s = 0; s < right - left - 1; s++) {
                printf(" ");
            }
            printf("*\n");
        }
        if (left == 0) {
            break;
        }
        i++;
}

    for (int j = 1; j <= num - 2; j++) {
        int left = j;
        int right = ((width - 1) - j);

        for (int s = 0; s < left; s++) {
            printf(" ");
        }
        printf("*");
        for (int s = 0; s < right - left - 1; s++) {
            printf(" ");
        }
        printf("*\n");
    }

    for (int s = 0; s < num - 1; s++) {
        printf(" ");
    }
    for (int k = 0; k < num; k++) {
        printf("*");
        if (k < num - 1) {
            printf(" ");
    }
    }
    printf("\n");

    return 0;
}

