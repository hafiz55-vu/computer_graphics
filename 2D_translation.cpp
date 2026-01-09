#include <GL/glut.h>
#include <math.h>
#include <stdio.h>

float triangleVertices[3][2] = {
    {20.0, 20.0},
    {30.0, 20.0},
    {25.0, 35.0}
};

int choice = 0; // কোন transformation active

void drawTriangle(float t[3][2]) {
    glBegin(GL_LINES);
        glVertex2f(t[0][0], t[0][1]); glVertex2f(t[1][0], t[1][1]);
        glVertex2f(t[1][0], t[1][1]); glVertex2f(t[2][0], t[2][1]);
        glVertex2f(t[2][0], t[2][1]); glVertex2f(t[0][0], t[0][1]);
    glEnd();
}
void translation(float tx, float ty) {
    float temp[3][2];
    for(int i=0;i<3;i++){
        temp[i][0] = triangleVertices[i][0] + tx;
        temp[i][1] = triangleVertices[i][1] + ty;
    }
    drawTriangle(temp);
}

void scaling(float sx, float sy) {
    float temp[3][2];
    for(int i=0;i<3;i++){
        temp[i][0] = triangleVertices[i][0] * sx;
        temp[i][1] = triangleVertices[i][1] * sy;
    }
    drawTriangle(temp);
}

void rotation(float degree) {
    float rad = degree * 3.1416 / 180;
    float temp[3][2];
    for(int i=0;i<3;i++){
        temp[i][0] = triangleVertices[i][0]*cos(rad) - triangleVertices[i][1]*sin(rad);
        temp[i][1] = triangleVertices[i][0]*sin(rad) + triangleVertices[i][1]*cos(rad);
    }
    drawTriangle(temp);
}

void reflection(int axis) {
    float temp[3][2];
    for(int i=0;i<3;i++){
        if(axis==1){ // X-axis
            temp[i][0] = triangleVertices[i][0];
            temp[i][1] = -triangleVertices[i][1];
        } else { // Y-axis
            temp[i][0] = -triangleVertices[i][0];
            temp[i][1] = triangleVertices[i][1];
        }
    }
    drawTriangle(temp);
}

void shearing(float sh, int axis) {
    float temp[3][2];
    for (int i = 0; i < 3; i++) {
        if (axis == 1) {
            // X-axis shear
            temp[i][0] = triangleVertices[i][0] + sh * triangleVertices[i][1];
            temp[i][1] = triangleVertices[i][1];
        } else {
            // Y-axis shear
            temp[i][0] = triangleVertices[i][0];
            temp[i][1] = triangleVertices[i][1] + sh * triangleVertices[i][0];
        }
    }
    drawTriangle(temp);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // Coordinate axes
    glColor3f(0.0, 0.0, 1.0);
    glBegin(GL_LINES);
        glVertex2f(0.0, 100.0); glVertex2f(0.0, -100.0);
        glVertex2f(-100.0, 0.0); glVertex2f(100.0, 0.0);
    glEnd();

    // Original triangle (red)
    glColor3f(1.0, 0.0, 0.0);
    drawTriangle(triangleVertices);

    // Transformation (green)
    glColor3f(0.0, 1.0, 0.0);
    switch(choice) {
        case 1: translation(30, 20); break;   // Translation
        case 2: scaling(1.5, 1.5); break;     // Scaling
        case 3: rotation(45); break;          // Rotation
        case 4: reflection(1); break;         // Reflection over X-axis
        case 5: reflection(0); break;         // Reflection over Y-axis
        case 6: shearing(1.5, 1); break;      // X-axis Shear
        case 7: shearing(1.5, 0); break;      // Y-axis Shear
        default: break;
    }

    glFlush();
}

// Keyboard input handler
void keyboard(unsigned char key, int x, int y) {
    switch(key) {
        case 't': case 'T': choice = 1; break; // Translation
        case 's': case 'S': choice = 2; break; // Scaling
        case 'r': case 'R': choice = 3; break; // Rotation
        case 'x': case 'X': choice = 4; break; // Reflection X-axis
        case 'y': case 'Y': choice = 5; break; // Reflection Y-axis
        case 'h': case 'H': choice = 6; break; // Shearing X-axis
        case 'g': case 'G': choice = 7; break; // Shearing Y-axis
        case 27: exit(0); break; // ESC to exit
    }
    glutPostRedisplay(); // Update display
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(500, 500);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("2D Triangle Transformations (Keyboard Controlled)");
    glMatrixMode(GL_PROJECTION);
    gluOrtho2D(-100, 100, -100, 100);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}
