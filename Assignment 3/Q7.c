#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    int type; 
    double x;
    double y;
} Dot;

typedef struct {
    int type; 
    double x1, y1;
    double x2, y2;
} Line;

Line* computeConvexHull(const Dot *points, int n, int *hullEdgeCount) {
    Line *hull = malloc(n * sizeof(Line));
    int count = 0;
    int start = 0;
    for (int i = 1; i < n; i++) {
        if (points[i].x < points[start].x) {
            start = i;
    }
    }

    int current = start;
    while (1) {
        int next = ((current + 1) % n);
        for (int i = 0; i < n; i++) {
            double turn = (points[i].x - points[current].x) * (points[next].y - points[current].y) - (points[i].y - points[current].y) * (points[next].x - points[current].x);
            if (turn > 0) {
                next = i;
            }
            }


        hull[count].type = 1;
        hull[count].x1 = points[current].x;
        hull[count].y1 = points[current].y;
        hull[count].x2 = points[next].x;
        hull[count].y2 = points[next].y;
        count++;
        current = next;


        if (current == start) {
            break;
        }
        }
    *hullEdgeCount = count;
    return hull;
}

double calculateProperty(Line *edge) {
    double dx = (edge->x2) - (edge->x1);
    double dy = (edge->y2)- (edge->y1);
    double length = sqrt(dx * dx + dy * dy);
    printf("Edge: (%.4f, %.4f) to (%.4f, %.4f) , Length: %.4f\n", edge->x1, edge->y1, edge->x2, edge->y2, length);

    return length;
    }

int main() {
    FILE *file = fopen("points.txt", "r");
    if (file == NULL) {
        printf("error\n");
        return 1;
    }

    int n;
    fscanf(file, "%d", &n);
    Dot *points = malloc(n * sizeof(Dot));

    for (int i = 0; i < n; i++) {
        points[i].type = 0;
        fscanf(file, "%lf,%lf", &points[i].x, &points[i].y);
        }
    fclose(file);
    
    int edgeCount = 0;
    Line *hull = computeConvexHull(points, n, &edgeCount);

    double perimeter = 0.0;
    for (int i = 0; i < edgeCount; i++) {
        perimeter += calculateProperty(&hull[i]);
    }
    printf("Perimeter %.4f\n", perimeter);

    free(points);
    free(hull);
    return 0;
}

