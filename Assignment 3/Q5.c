#include <stdio.h>

int main() {
    int n;
    printf("Enter an odd number ");
    scanf("%d", &n);

    if (n < 3 || n % 2 == 0) {
        printf("not an odd number");
        return 0;
    }

    int width = 3 * n - 2;
    int center = (width - 1) / 2;

    for (int i = 0; i < n - 1; i++) {
        int left = center - i;
        int right = center + i;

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
    }

    for (int i = 0; i < n; i++) {
        printf("*");
    }
    for (int s = 0; s < n - 2; s++) {
        printf(" ");
    }
    for (int i = 0; i < n; i++) {
        printf("*");
    }
    printf("\n");

    for (int i = 1; i <= n - 1; i++) {
        int left = i;
        int right = (width - 1) - i;

        for (int s = 0; s < left; s++) {
            printf(" ");
        }
        printf("*");

        for (int s = 0; s < right - left - 1; s++) {
            printf(" ");
        }
        printf("*\n");
    }

    int left = n - 2;
    int l = n;
    int r = 2 * n - 3;
    int right = 2 * n - 1;

    for (int row = 0; row < n - 1; row++) {
        for (int col = 0; col < width; col++) {
            if (col == left || col == l ||
                col == r || col == right) {
                printf("*");
            }else {
                printf(" ");
        }
        }
        printf("\n");

        left--;
        l++;
        r--;
        right++;
    }
    return 0;
}

