#include <iostream>
#include <GL/glew.h>
#include <GL/freeglut.h> 

// ===============================
// Global variables
// ===============================
float lightIntensity = 1.0f; // Intensitas cahaya (0.0 - 1.0)
float charPosZ = -1.5f;      // Posisi karakter di sumbu Z

// ===============================
// Fungsi print interaksi
// ===============================
void printInteraction() {
    std::cout << "Interaction:" << std::endl;
    std::cout << "UP/DOWN arrow keys: Increase/Decrease light intensity" << std::endl;
    std::cout << "K/k keys: Move character forward/backward" << std::endl;
}

// ===============================
// Fungsi setup cahaya
// ===============================
void setupLighting() {
    glEnable(GL_LIGHTING);

    float lightAmbient[] = { 0.2f, 0.2f, 0.2f, 1.0f };
    float lightDiffuse[] = { lightIntensity, lightIntensity, lightIntensity, 1.0f };
    float lightSpecular[] = { lightIntensity, lightIntensity, lightIntensity, 1.0f };
    float lightPosition[] = { 4.0f, 6.0f, 4.0f, 1.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, lightAmbient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lightDiffuse);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightSpecular);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPosition);

    glEnable(GL_LIGHT0);

    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);
}

// ===============================
// Fungsi menggambar papan tulis
// ===============================
void drawBlackboard() {
    float frameThickness = 0.05f;
    float boardWidth = 3.0f;
    float boardHeight = 1.5f;
    float boardDepth = 0.05f;

    glColor3f(0.55f, 0.27f, 0.07f); // Bingkai
    glPushMatrix(); glTranslatef(0.0f, boardHeight / 2 + frameThickness / 2, 0.0f); glScalef(boardWidth + 2 * frameThickness, frameThickness, boardDepth); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.0f, -boardHeight / 2 - frameThickness / 2, 0.0f); glScalef(boardWidth + 2 * frameThickness, frameThickness, boardDepth); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(-boardWidth / 2 - frameThickness / 2, 0.0f, 0.0f); glScalef(frameThickness, boardHeight, boardDepth); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(boardWidth / 2 + frameThickness / 2, 0.0f, 0.0f); glScalef(frameThickness, boardHeight, boardDepth); glutSolidCube(1.0f); glPopMatrix();

    glColor3f(0.0f, 0.0f, 0.0f); // Area tulis
    glPushMatrix(); glScalef(boardWidth, boardHeight, boardDepth / 2); glutSolidCube(1.0f); glPopMatrix();
}

// ===============================
// Fungsi menggambar kursi
// ===============================
void drawChair() {
    glColor3f(0.55f, 0.27f, 0.07f);
    glPushMatrix(); glTranslatef(0.0f, 0.25f, 0.0f); glScalef(0.5f, 0.05f, 0.5f); glutSolidCube(1.0f); glPopMatrix();

    float legHeight = 0.25f;
    float legThickness = 0.05f;
    glPushMatrix(); glTranslatef(-0.225f, legHeight / 2, 0.225f); glScalef(legThickness, legHeight, legThickness); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.225f, legHeight / 2, 0.225f); glScalef(legThickness, legHeight, legThickness); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.225f, legHeight / 2, -0.225f); glScalef(legThickness, legHeight, legThickness); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.225f, legHeight / 2, -0.225f); glScalef(legThickness, legHeight, legThickness); glutSolidCube(1.0f); glPopMatrix();

    glPushMatrix(); glTranslatef(0.0f, 0.5f, -0.225f); glScalef(0.5f, 0.5f, 0.05f); glutSolidCube(1.0f); glPopMatrix();
}

// ===============================
// Fungsi menggambar meja
// ===============================
void drawDesk() {
    glColor3f(0.7f, 0.4f, 0.2f);
    glPushMatrix(); glTranslatef(0.0f, 0.5f, 0.0f); glScalef(0.7f, 0.05f, 0.5f); glutSolidCube(1.0f); glPopMatrix();

    float legHeight = 0.5f;
    float legThickness = 0.05f;
    glPushMatrix(); glTranslatef(-0.325f, legHeight / 2, 0.225f); glScalef(legThickness, legHeight, legThickness); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.325f, legHeight / 2, 0.225f); glScalef(legThickness, legHeight, legThickness); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(-0.325f, legHeight / 2, -0.225f); glScalef(legThickness, legHeight, legThickness); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(0.325f, legHeight / 2, -0.225f); glScalef(legThickness, legHeight, legThickness); glutSolidCube(1.0f); glPopMatrix();
}

// ===============================
// Fungsi menggambar ruangan
// ===============================
void drawRoom() {
    glColor3f(0.8f, 0.8f, 0.7f); // lantai
    glPushMatrix(); glTranslatef(0.0f, -0.05f, 0.0f); glScalef(6.0f, 0.1f, 5.0f); glutSolidCube(1.0f); glPopMatrix();

    glColor3f(0.9f, 0.9f, 0.9f); // dinding belakang
    glPushMatrix(); glTranslatef(0.0f, 1.0f, -2.5f); glScalef(6.0f, 2.0f, 0.1f); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(-3.0f, 1.0f, 0.0f); glScalef(0.1f, 2.0f, 5.0f); glutSolidCube(1.0f); glPopMatrix();
    glPushMatrix(); glTranslatef(3.0f, 1.0f, 0.0f); glScalef(0.1f, 2.0f, 5.0f); glutSolidCube(1.0f); glPopMatrix();

    glColor3f(0.9f, 0.95f, 0.95f); // atap
    glPushMatrix(); glTranslatef(0.0f, 2.0f, 0.0f); glScalef(6.0f, 0.1f, 5.0f); glutSolidCube(1.0f); glPopMatrix();
}

// ===============================
// Fungsi menggambar karakter sederhana (balok-balok)
// ===============================
void drawCharacter() {
    glColor3f(0.0f, 0.0f, 1.0f); // biru
    glPushMatrix();
    glTranslatef(0.0f, 0.25f, charPosZ); // posisi karakter
    glScalef(0.3f, 0.5f, 0.2f);          // tubuh
    glutSolidCube(1.0f);
    glPopMatrix();

    glColor3f(1.0f, 0.8f, 0.6f); // kepala
    glPushMatrix();
    glTranslatef(0.0f, 0.55f, charPosZ);
    glScalef(0.2f, 0.2f, 0.2f);
    glutSolidCube(1.0f);
    glPopMatrix();
}

// ===============================
// Fungsi display
// ===============================
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();
    gluLookAt(4.0, 2.0, 8.0, 0.0, 1.0, 0.0, 0.0, 1.0, 0.0);

    setupLighting();

    drawRoom();

    glPushMatrix();
    glTranslatef(0.0f, 1.0f, -2.45f);
    drawBlackboard();
    glPopMatrix();

    int rows = 2, cols = 3;
    float xStart = -1.5f, zStart = -1.2f, xSpacing = 1.5f, zSpacing = -1.2f;

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < cols; ++c) {
            glPushMatrix();
            glTranslatef(xStart + c * xSpacing, 0.0f, zStart + r * zSpacing);
            drawDesk();
            glTranslatef(0.0f, 0.0f, 0.5f);
            glRotatef(180.0f, 0.0f, 1.0f, 0.0f);
            drawChair();
            glPopMatrix();
        }
    }

    drawCharacter(); // gambar karakter

    glutSwapBuffers();
}

// ===============================
// Keyboard
// ===============================
void specialKeys(int key, int x, int y) {
    if (key == GLUT_KEY_UP) {
        lightIntensity += 0.1f;
        if (lightIntensity > 1.0f) lightIntensity = 1.0f;
        glutPostRedisplay();
    }
    else if (key == GLUT_KEY_DOWN) {
        lightIntensity -= 0.1f;
        if (lightIntensity < 0.0f) lightIntensity = 0.0f;
        glutPostRedisplay();
    }
}

void keyboard(unsigned char key, int x, int y) {
    if (key == 'K') {       // maju
        charPosZ -= 0.1f;
        glutPostRedisplay();
    }
    else if (key == 'k') {  // mundur
        charPosZ += 0.1f;
        glutPostRedisplay();
    }
}

// ===============================
// Resize window
// ===============================
void resize(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60.0, (float)w / h, 0.1, 50.0);
    glMatrixMode(GL_MODELVIEW);
}

// ===============================
// Main
// ===============================
int main(int argc, char** argv) {
    printInteraction();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Ruang Kelas + Karakter Animasi");

    glewInit();
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutReshapeFunc(resize);
    glutSpecialFunc(specialKeys); // untuk kontrol cahaya
    glutKeyboardFunc(keyboard);   // untuk kontrol karakter

    glutMainLoop();
}
