#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Error");
        return 0;
    }
    
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("File not found");
        return 0;
    }

    int n, gen;
    fscanf(file, "%d", &n);
    fscanf(file, "%d", &gen);

    int **curr_grid = malloc(n * sizeof(int *));
    int **next_grid = malloc(n * sizeof(int *));

    for (int i = 0; i < n; i++) {
        curr_grid[i] = malloc(n * sizeof(int));
        next_grid[i] = malloc(n * sizeof(int));
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fscanf(file, "%d", &curr_grid[i][j]);
        }
    }
    
    fclose(file);

    for (int G = 0; G < gen; G++) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {

                int neighbors = 0;
                if (i - 1 >= 0 && j - 1 >= 0) {
                    if (curr_grid[i - 1][j - 1] == 1) neighbors++;
                }
                
                if (i - 1 >= 0) {
                    if (curr_grid[i - 1][j] == 1) neighbors++;
                }
                
                if (i - 1 >= 0 && j + 1 < n) {
                    if (curr_grid[i - 1][j + 1] == 1) neighbors++;
                }
               
                if (j - 1 >= 0) {
                    if (curr_grid[i][j - 1] == 1) neighbors++;
                }
               
                if (j + 1 < n) {
                    if (curr_grid[i][j + 1] == 1) neighbors++;
                }
              
                if (i + 1 < n && j - 1 >= 0) {
                    if (curr_grid[i + 1][j - 1] == 1) neighbors++;
                }
              
                if (i + 1 < n) {
                    if (curr_grid[i + 1][j] == 1) neighbors++;
                }
              
                if (i + 1 < n && j + 1 < n) {
                    if (curr_grid[i + 1][j + 1] == 1) neighbors++;
                }

              
                if (curr_grid[i][j] == 1) {
                    if (neighbors < 2) {
                        next_grid[i][j] = 0;
                    }else if (neighbors == 2 || neighbors == 3) {
                        next_grid[i][j] = 1;
                    } else {
                        next_grid[i][j] = 0;
                    }
                } else {
                    if (neighbors == 3) {
                        next_grid[i][j] = 1;
                    } else {
                        next_grid[i][j] = 0;
                    }
                }
           	 	}
        	}

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                curr_grid[i][j] = next_grid[i][j];
            }
        	}
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", curr_grid[i][j]);
        }
        printf("\n");
    }

    for (int i = 0; i < n; i++) {
        free(curr_grid[i]);
        free(next_grid[i]);
    }
    free(curr_grid);
    free(next_grid);

    return 0;
}

