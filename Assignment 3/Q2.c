#include <stdio.h>
#include <stdlib.h>
#include <math.h>

void fft(float *real, float *imag, int n) {
    float *temp = malloc(n * sizeof(float));
    float *img = malloc(n * sizeof(float));

    for (int k = 0; k < n; k++) {
        float sum = 0.0;
        float im = 0.0;

        for (int x = 0; x < n; x++) {
            float angle = -2.0 * 3.142 * k * x / n;
            sum += real[x] * cos(angle) - imag[x] * sin(angle);
        	im += real[x] * sin(angle) + imag[x] * cos(angle);
        }

        temp[k] = sum;
        img[k] = im;
    }

    for (int k = 0; k < n; k++) {
        real[k] = temp[k];
        imag[k] = img[k];
    }

    free(temp);
    free(img);
}

void fft2D(float realSheet[50][50], float imgSheet[50][50], int N){
    for (int i = 0; i < N; i++) {
        fft(realSheet[i], imgSheet[i], N);
    }

    float *colr = malloc(N * sizeof(float));
    float *coli = malloc(N * sizeof(float));

    for (int j = 0; j < N; j++) {
        for (int i = 0; i < N; i++) {
            colr[i] = realSheet[i][j];
            coli[i] = imgSheet[i][j];
        }
        fft(colr, coli, N);

        for (int i = 0; i < N; i++) {
            realSheet[i][j] = colr[i];
            imgSheet[i][j] = coli[i];
        	}
    	}
    free(colr);
    free(coli);
}

int main() {
    FILE *file = fopen("grid3d.txt", "r");
    int N;
    fscanf(file, "%d", &N);
    
    float real[50][50][50];
    float image[50][50][50];
    float treal[50][50][50];
    float timg[50][50][50];
    
    for (int z = 0; z < N; z++) {
        for (int y = 0; y < N; y++) {
            for (int x = 0; x < N; x++) {
                fscanf(file, "%f", &real[z][y][x]);
                image[z][y][x] = 0;
            }
        	}
    }
    fclose(file);

    for (int z = 0; z < N; z++) {
        fft2D(real[z], image[z], N);
    }
    
    for (int x = 0; x < N; x++) {
        for (int y = 0; y < N; y++) {
            for (int z = 0; z < N; z++) {
                treal[z][y][x] = real[x][y][z];
                timg[z][y][x] = image[x][y][z];
            }
        }
    	}

    for (int z = 0; z < N; z++) {
        for (int y = 0; y < N; y++) {
            fft(treal[z][y], timg[z][y], N);
        }
    }
    
    for (int y = 0; y < N; y++) {
        for (int x = 0; x < N; x++) {
            float r = treal[x][y][0];
            float i = timg[x][y][0];
            printf("%.2f ", sqrt(r * r + i * i));
        }
        printf("\n");
}
    return 0;
}
