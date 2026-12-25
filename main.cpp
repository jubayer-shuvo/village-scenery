#include <GL/glut.h>
#include <math.h>

float cloudX = 0, boatX = 0;
bool isDay = true, paused = false;

void rect(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
    glVertex2f(x1, y1); glVertex2f(x2, y1);
    glVertex2f(x2, y2); glVertex2f(x1, y2);
    glEnd();
}

void tri(float x1, float y1, float x2, float y2, float x3, float y3) {
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1); glVertex2f(x2, y2); glVertex2f(x3, y3);
    glEnd();
}

void circle(float cx, float cy, float r) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < 100; i++) {
        float a = 2 * 3.1416f * i / 100;
        glVertex2f(cx + r * cos(a), cy + r * sin(a));
    }
    glEnd();
}

void cloud(float x, float y) {
    glColor3f(1, 1, 1);
    circle(x, y, 30);
    circle(x + 30, y + 12, 36);
    circle(x + 65, y, 28);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    // sky
    if (isDay) glColor3f(0.53f, 0.81f, 0.98f);
    else       glColor3f(0.05f, 0.05f, 0.2f);
    rect(0, 250, 800, 600);

    // sun or moon
    if (isDay) glColor3f(1, 0.85f, 0);
    else       glColor3f(0.9f, 0.9f, 0.9f);
    circle(680, 510, 45);

    cloud(cloudX, 500);
    cloud(cloudX - 350, 450);

    // ground
    glColor3f(0.2f, 0.65f, 0.2f);
    rect(0, 150, 800, 250);

    // house
    glColor3f(0.9f, 0.7f, 0.45f);
    rect(120, 210, 300, 330);
    glColor3f(0.7f, 0.15f, 0.1f);
    tri(100, 330, 320, 330, 210, 420);
    glColor3f(0.4f, 0.2f, 0.05f);
    rect(190, 210, 230, 285);
    if (isDay) glColor3f(0.3f, 0.5f, 0.8f);
    else       glColor3f(1, 0.9f, 0.3f);
    rect(140, 260, 175, 295);
    rect(245, 260, 280, 295);

    // tree
    glColor3f(0.45f, 0.25f, 0.05f);
    rect(520, 220, 550, 330);
    glColor3f(0.05f, 0.45f, 0.1f);
    circle(535, 370, 60);
    circle(495, 340, 45);
    circle(575, 340, 45);

    // river
    glColor3f(0.1f, 0.4f, 0.8f);
    rect(0, 0, 800, 150);

    // boat
    glColor3f(0.35f, 0.18f, 0.05f);
    glBegin(GL_QUADS);
    glVertex2f(boatX, 90);       glVertex2f(boatX + 160, 90);
    glVertex2f(boatX + 130, 55); glVertex2f(boatX + 30, 55);
    glEnd();
    rect(boatX + 77, 90, boatX + 83, 170);
    glColor3f(0.95f, 0.95f, 0.9f);
    tri(boatX + 83, 100, boatX + 83, 170, boatX + 140, 100);

    glutSwapBuffers();
}

void update(int value) {
    if (!paused) {
        cloudX += 1;
        if (cloudX > 1150) cloudX = -100;
        boatX += 1.5f;
        if (boatX > 800) boatX = -160;
    }
    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 'd') isDay = true;
    if (key == 'n') isDay = false;
    if (key == ' ') paused = !paused;
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Village Scenery - 2D OpenGL");
    glClearColor(0, 0, 0, 1);
    gluOrtho2D(0, 800, 0, 600);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, update, 0);
    glutMainLoop();
    return 0;
}
