#include <stdio.h>
#include <math.h>

struct Dot {
    int type; 
    float x;
	float y;
};

struct Line{
    int type; 
    float x1, y1;
	float x2, y2;
};

struct Triangle {
    int type;
    float x1, y1;
	float x2, y2;
	float x3, y3;
};

struct Square {
    int type; 
    float x, y;
	float side;
};

struct Rectangle {
    int type; 
    float x, y;
	float width, height;
};

float dist(float x1, float y1, float x2, float y2){
    float dx = x2 - x1;
    float dy = y2 - y1;
    return sqrt(dx * dx + dy * dy);
}

float cal(void *shapePtr, int pType) {
    int type = *(int *)shapePtr;

    switch (type) {
        case 0: { 
            struct Dot d = *(struct Dot *)shapePtr;
            if (pType == 0) return 0.0;
            if (pType == 1) return 0.0;
            if (pType == 2) return dist(0, 0, d.x, d.y);
            break;
        }
        case 1: { 
            struct Line l = *(struct Line *)shapePtr;
            if (pType == 0) return 0.0;
            if (pType == 1) return dist(l.x1, l.y1, l.x2, l.y2);
            if (pType == 2) return dist(0, 0, l.x1, l.y1);
            break;
        }

        case 2: {
            struct Triangle t = *(struct Triangle *)shapePtr;
            if (pType == 0) {
                return 0.5 * fabs(t.x1 * (t.y2 - t.y3) +
                                  t.x2 * (t.y3 - t.y1) +
                                  t.x3 * (t.y1 - t.y2));
            }
            if (pType == 1) {
                float s1 = dist(t.x1, t.y1, t.x2, t.y2);
                float s2 = dist(t.x2, t.y2, t.x3, t.y3);
                float s3 = dist(t.x3, t.y3, t.x1, t.y1);
                return s1 + s2 + s3;
            }
            if (pType == 2) {
                return dist(0, 0, t.x1, t.y1);
        }
            break;
        }

        case 3: { 
            struct Square s = *(struct Square *)shapePtr;
            if (pType == 0) return s.side * s.side;
            if (pType == 1) return 4 * s.side;
            if (pType == 2) return dist(0, 0, s.x, s.y);
            break;
        }

        case 4: { 
            struct Rectangle r = *(struct Rectangle *)shapePtr;
            if (pType == 0) return r.width * r.height;
            if (pType == 1) return 2 * (r.width + r.height);
            if (pType == 2) return dist(0, 0, r.x, r.y);
            break;
    }
    }
    return 0;
}

int main() {
    struct Dot d = {0, 3, 4};
    struct Line l = {1, 0, 0, 3, 4};
    struct Triangle t = {2, 0, 0, 4, 0, 0, 3};
    struct Square s = {3, 1, 1, 5};
    struct Rectangle r = {4, 2, 2, 4, 6};

    void *shapes[5];
    shapes[0] = &d;
    shapes[1] = &l;
    shapes[2] = &t;
    shapes[3] = &s;
    shapes[4] = &r;

    for (int i = 0; i < 5; i++) {
        printf("Shape %d has Area %.2f , Perimeter %.2f and Distance %.2f", i, cal(shapes[i], 0), cal(shapes[i], 1), cal(shapes[i], 2));
    }

    return 0;
}

