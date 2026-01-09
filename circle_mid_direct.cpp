#include <GL/glut.h>
#include <bits/stdc++.h>
using namespace std;

int cx1 = 50, cy1 = 50;
int cx2 = -50, cy2 = 50;

void FourWaySymmetric(int cx, int cy, int x, int y) {
    glVertex2i(cx + x, cy + y);
    glVertex2i(cx + x, cy - y);
    glVertex2i(cx - x, cy + y);
    glVertex2i(cx - x, cy - y);
}

void DirectCircle(int cx, int cy, int radius) {
    for (int i = 0; i <= radius; i++) {
        int y = sqrt((radius * radius) - (i * i));
        FourWaySymmetric(cx, cy, i, y);
    }
}

// Midpoint circle drawing
void MidPointCircle(int cx, int cy, int radius) {
    int x = 0;
    int y = radius;
    int p = 1 - radius;

    while (x < y) {
        if (p >= 0) {
            x++;
            y--;
            p = p + 2 * x - 2 * y + 5;
        } else {
            x++;
            p = p + 2 * x + 3;
        }
        FourWaySymmetric(cx, cy, x, y);
        FourWaySymmetric(cx, cy, y, x);
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw coordinate axes
    glBegin(GL_LINES);
    glVertex2f(100.0, 0.0);
    glVertex2f(-100.0, 0.0);
    glVertex2f(0.0, 100.0);
    glVertex2f(0.0, -100.0);
    glEnd();

    glPointSize(2.0);

    glColor3f(0.0, 0.0, 1.0); // Blue
    glBegin(GL_POINTS);
    DirectCircle(cx1, cy1, 30);
    glEnd();

    glColor3f(1.0, 0.0, 0.0); // Red
    glBegin(GL_POINTS);
    MidPointCircle(cx2, cy2, 40);
    glEnd();

    glFlush();
}

int main(int argc, char *argv[]) {
    glutInit(&argc, argv);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Two Circles in Two Quadrants");
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(-100, 100, -100, 100);
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
