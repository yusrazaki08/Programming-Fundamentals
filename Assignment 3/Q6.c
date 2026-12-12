#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        return 1;
    }

    int N = atoi(argv[1]);
    if (N < 1) {
        return 1;
    }
    int count = 0;      
    long long T = 1;    

    while (count < N) {
        int pairs = 0;
        long long a1, b1, a2, b2;
        for (long long a = 1; ; a++) {
            long long a_cube = a * a * a;
            if (a_cube >= T) {
                break;   
        }
            for (long long b = a; ; b++) {
                long long sum = a_cube + (b * b * b);
                if (sum == T) {
                    pairs++;
                    if (pairs == 1) {
                        a1 = a;
                        b1 = b;
            }
                    if (pairs == 2) {
                        a2 = a;
                        b2 = b;
                    }
                    }
                if (sum >= T) {
                    break; 
                }
        }
        }
        
        
        if (pairs >= 2) {
            count++;
            printf("%d. %lld = %lld^3 + %lld^3 = %lld^3 + %lld^3\n", count, T, a1, b1, a2, b2);
        }
        T++;
        }
    return 0;
}

