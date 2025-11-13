#include <windows.h>
#include <GL/glut.h>
#include <math.h>
#define PI 3.14159265358979323846

// --- Global Variables ---
// Animation variables
float cloudOffsetA = 0.0f;
float cloudOffsetB = -55.0f;
float bladeAngle = 0.0f; // windmill rotation

float msunX = 10.0f;
float msunY = 74.0f;
float msunVy = -0.025f;

int light = 1;


// --- Function Prototypes for New Features ---
void startForestSound();
void stopForestSound();
void toggleForestLight();
void triggerForestAnimation();


// --- Utility Functions ---
void keyboard_A(unsigned char key, int x, int y)
{
    if (key == '1')
        light = 1;
    else if (key == '2')
        light = 2;
}

void Circle(GLfloat x, GLfloat y, GLfloat radius) {
    int i;
    int triangleAmount = 100;
    GLfloat twicePi = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (i = 0; i <= triangleAmount; ++i) {
        glVertex2f(x + (radius * cosf(i * twicePi / triangleAmount)),
                    y + (radius * sinf(i * twicePi / triangleAmount)));
    }
    glEnd();
}

// --- Drawing Functions ---
void mdrawSky() {
    float t = (msunY - 40.0f) / 34.0f;
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;

    float skyR = (1.0f - t) * 0.9f + t * 0.27f;
    float skyG = (1.0f - t) * 0.4f + t * 0.75f;
    float skyB = (1.0f - t) * 0.2f + t * 0.90f;

    glBegin(GL_POLYGON);
    glColor3f(skyR, skyG, skyB);
    glVertex2i(0, 80);
    glVertex2i(70, 80);
    glVertex2i(70, 40);
    glVertex2i(0, 40);
    glEnd();
}

void mdrawSun() {
    glColor3ub(255, 127, 39);
    Circle(msunX, msunY, 2.5f);

    float t = (msunY - 40.0f) / 34.0f;
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;

    float rayScale = 0.6f + 0.4f * t;
    float innerR = 3.5f * rayScale;
    float outerR = 6.0f * rayScale;

    glColor4f(1.0f, 0.8f, 0.2f, t);
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    for (int k = 0; k < 12; ++k) {
        float ang = k * (PI / 6.0f);
        float x1 = msunX + innerR * cosf(ang);
        float y1 = msunY + innerR * sinf(ang);
        float x2 = msunX + outerR * cosf(ang);
        float y2 = msunY + outerR * sinf(ang);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
    }
    glEnd();
    glLineWidth(1.0f);
}

void mdrawField() {
    glColor3ub(20, 89, 14);
    glBegin(GL_POLYGON);
    glVertex2i(0, 30);
    glVertex2i(26, 20);
    glVertex2i(21, 19);
    glVertex2i(21, 17);
    glVertex2i(34, 17);
    glVertex2i(50, 17);
    glVertex2i(64, 17);
    glVertex2i(62, 13);
    glVertex2i(70, 13);
    glVertex2i(70, 40);
    glVertex2i(42, 40);
    glVertex2i(43, 39);
    glVertex2i(18, 39);
    glVertex2i(19, 40);
    glVertex2i(0, 40);
    glVertex2i(0, 30);
    glEnd();
}

void mdrawTree1() {
    glColor3ub(16, 110, 16);
    Circle(4, 55, 4);
    Circle(8, 59, 4);
    Circle(13, 53, 3);
    Circle(8, 53, 4);
    Circle(5, 50, 3);
    Circle(10, 51, 3);
    Circle(11, 57, 3);
    glColor3ub(74, 45, 8);
    glBegin(GL_POLYGON);
    glVertex2i(7, 38);
    glVertex2i(2, 36);
    glVertex2i(7, 37);
    glVertex2i(6, 34);
    glVertex2i(9, 36.5);
    glVertex2i(13, 35);
    glVertex2i(9, 38);
    glVertex2i(7, 38);
    glVertex2i(4, 51.5);
    glEnd();
    glColor3ub(74, 45, 8);
    glBegin(GL_QUADS);
    glVertex2i(7, 49.5);
    glVertex2i(7, 38);
    glVertex2i(9, 38);
    glVertex2i(9, 50);
    glEnd();
    glColor3ub(74, 45, 8);
    glBegin(GL_QUADS);
    glVertex2i(8, 48);
    glVertex2i(9, 48);
    glVertex2i(10.5, 54.5);
    glVertex2i(10, 54.5);
    glEnd();
    glColor3ub(74, 45, 8);
    glBegin(GL_QUADS);
    glVertex2i(4, 53.5);
    glVertex2i(7, 48);
    glVertex2i(8, 48);
    glVertex2i(4.5, 53.5);
    glEnd();
}

void mdrawTree2() {
    glColor3ub(145, 143, 43);
    glBegin(GL_QUADS);
    glVertex2i(48, 51);
    glVertex2i(48, 55);
    glVertex2i(49, 55);
    glVertex2i(49, 51);
    glEnd();
    glColor3ub(77, 176, 48);
    Circle(46, 55, 2);
    Circle(49, 58, 3);
    Circle(50, 56, 3);
    Circle(51, 57, 2);
}

void mdrawCloudsA() {
    glPushMatrix();
    glTranslatef(cloudOffsetA, 0.0f, 0.0f);
    glColor3ub(255, 255, 255);
    Circle(20, 65, 3);
    Circle(22, 70, 3);
    Circle(18, 70, 3);
    Circle(18, 68, 3);
    Circle(24, 66, 2);
    Circle(45, 78, 3);
    Circle(40, 80, 3.5f);
    Circle(55, 80, 3);
    Circle(50, 77, 4);
    Circle(5, 80, 4);
    Circle(7, 77, 2);
    glPopMatrix();
}

void mdrawCloudsB() {
    glPushMatrix();
    glTranslatef(cloudOffsetB, 0.0f, 0.0f);
    glColor3ub(255, 255, 255);
    Circle(30, 72, 2.5f);
    Circle(32, 74, 2.0f);
    Circle(28, 74, 2.0f);
    Circle(60, 68, 2.5f);
    Circle(62, 70, 2.0f);
    Circle(58, 70, 2.0f);
    Circle(12, 66, 2.2f);
    Circle(14, 68, 1.8f);
    Circle(10, 68, 1.8f);
    glPopMatrix();
}

void mdrawHome1() {
    glColor3ub(38, 17, 4);
    glBegin(GL_QUADS);
    glVertex2i(12, 45);
    glVertex2i(17, 50);
    glVertex2i(25, 50);
    glVertex2i(19, 45);
    glEnd();
    glColor3ub(150, 80, 126);
    glBegin(GL_QUADS);
    glVertex2i(13, 45);
    glVertex2i(19, 45);
    glVertex2i(19, 41);
    glVertex2i(13, 41);
    glEnd();
    glColor3ub(171, 105, 19);
    glBegin(GL_QUADS);
    glVertex2i(19, 41);
    glVertex2i(13, 41);
    glVertex2i(11.5, 40);
    glVertex2i(19, 40);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);
    glVertex2i(15, 41);
    glVertex2i(17, 41);
    glVertex2i(17, 44);
    glVertex2i(15, 44);
    glEnd();
}

void mdrawHome2() {
    glColor3ub(38, 17, 4);
    glBegin(GL_QUADS);
    glVertex2i(25, 50);
    glVertex2i(40, 50);
    glVertex2i(43, 44);
    glVertex2i(29, 44);
    glEnd();
    glColor3ub(231, 231, 129);
    glBegin(GL_QUADS);
    glVertex2i(25, 50);
    glVertex2i(17.5, 44.5);
    glVertex2i(18, 43);
    glVertex2i(26, 49);
    glEnd();
    glColor3ub(1, 1, 1);
    glBegin(GL_LINES);
    glVertex2i(25, 50);
    glVertex2i(25, 54);
    glEnd();
    if (light == 1) {
        glColor3ub(199, 15, 27);
        Circle(25, 54, 0.5f);
    } else if (light == 2) {
        glColor3ub(255, 255, 255);
        Circle(25, 54, 0.5f);
    }
    glColor3ub(171, 110, 96);
    glBegin(GL_TRIANGLES);
    glVertex2i(26, 49);
    glVertex2i(29, 44);
    glVertex2i(19, 44);
    glEnd();
    glColor3ub(171, 110, 96);
    glBegin(GL_QUADS);
    glVertex2i(29, 44);
    glVertex2i(19, 44);
    glVertex2i(19, 40);
    glVertex2i(29, 40);
    glEnd();
    glColor3ub(150, 80, 126);
    glBegin(GL_QUADS);
    glVertex2i(29, 44);
    glVertex2i(29, 40);
    glVertex2i(42, 40);
    glVertex2i(42, 44);
    glEnd();
    glColor3ub(171, 105, 19);
    glBegin(GL_QUADS);
    glVertex2i(42, 40);
    glVertex2i(43, 39);
    glVertex2i(18, 39);
    glVertex2i(19, 40);
    glEnd();
    glColor3ub(74, 45, 8);
    glBegin(GL_QUADS);
    glVertex2i(33, 48.5);
    glVertex2i(33, 53);
    glVertex2i(34, 54);
    glVertex2i(34, 49);
    glEnd();
    glColor3ub(74, 45, 8);
    glBegin(GL_QUADS);
    glVertex2i(39, 48.5);
    glVertex2i(39, 52);
    glVertex2i(40, 53);
    glVertex2i(40, 49);
    glEnd();
    glColor3ub(237, 237, 188);
    glBegin(GL_QUADS);
    glVertex2i(31, 41);
    glVertex2i(33, 41);
    glVertex2i(33, 43);
    glVertex2i(31, 43);
    glEnd();
    glColor3ub(237, 237, 188);
    glBegin(GL_QUADS);
    glVertex2i(38, 41);
    glVertex2i(40, 41);
    glVertex2i(40, 43);
    glVertex2i(38, 43);
    glEnd();
    glColor3ub(237, 237, 188);
    glBegin(GL_QUADS);
    glVertex2i(21, 41);
    glVertex2i(23, 41);
    glVertex2i(23, 44);
    glVertex2i(21, 44);
    glEnd();
    glColor3ub(237, 237, 188);
    glBegin(GL_QUADS);
    glVertex2i(25, 41);
    glVertex2i(27, 41);
    glVertex2i(27, 44);
    glVertex2i(25, 44);
    glEnd();
}

void mdrawHome3() {
    glColor3ub(38, 17, 4);
    glBegin(GL_POLYGON);
    glVertex2i(44.5, 51);
    glVertex2i(53.5, 51);
    glVertex2i(50, 45);
    glVertex2i(42.5, 45);
    glVertex2i(41.5, 46.5);
    glVertex2i(44.5, 51);
    glEnd();
    glColor3ub(171, 110, 96);
    glBegin(GL_QUADS);
    glVertex2i(50, 44);
    glVertex2i(50, 41);
    glVertex2i(42, 41);
    glVertex2i(42, 44);
    glVertex2i(50, 45);
    glVertex2i(50, 44);
    glVertex2i(43, 44);
    glVertex2i(42.5, 45);
    glEnd();
    glColor3ub(150, 80, 126);
    glBegin(GL_TRIANGLES);
    glVertex2i(53.5, 51);
    glVertex2i(56, 45.5);
    glVertex2i(50, 45);
    glEnd();
    glColor3ub(150, 80, 126);
    glBegin(GL_QUADS);
    glVertex2i(56, 45.5);
    glVertex2i(50, 45);
    glVertex2i(50, 41);
    glVertex2i(56, 41);
    glEnd();
    glColor3ub(74, 45, 8);
    glBegin(GL_QUADS);
    glVertex2i(53.5, 51);
    glVertex2i(57, 45);
    glVertex2i(56.5, 44.75);
    glVertex2i(52.5, 49);
    glEnd();
    glColor3ub(237, 237, 188);
    glBegin(GL_QUADS);
    glVertex2i(51, 42);
    glVertex2i(51, 45);
    glVertex2i(54, 45);
    glVertex2i(54, 42);
    glEnd();
    glColor3ub(0, 0, 0);
    glBegin(GL_LINES);
    glVertex2i(52, 42);
    glVertex2i(52, 45);
    glVertex2i(53, 42);
    glVertex2i(53, 45);
    glEnd();
    glColor3ub(171, 105, 19);
    glBegin(GL_QUADS);
    glVertex2i(42, 41);
    glVertex2i(42, 40);
    glVertex2i(57.5, 40);
    glVertex2i(56, 41);
    glEnd();
}

void mdrawTurbine() {
    glColor3ub(74, 45, 8);
    glBegin(GL_TRIANGLES);
    glVertex2i(63.5, 63);
    glVertex2i(60, 59);
    glVertex2i(66, 59);
    glEnd();
    glColor3ub(156, 105, 139);
    glBegin(GL_QUADS);
    glVertex2i(60, 59);
    glVertex2i(66, 59);
    glVertex2i(66.5, 57);
    glVertex2i(60.5, 57);
    glEnd();
    glColor3ub(130, 73, 72);
    glBegin(GL_QUADS);
    glVertex2i(66.5, 57);
    glVertex2i(60.5, 57);
    glVertex2i(58, 44);
    glVertex2i(68, 44);
    glEnd();
    glColor3f(0.232f, 0.116f, 0.32f);
    glBegin(GL_QUADS);
    glVertex2i(58, 44);
    glVertex2i(68, 44);
    glVertex2i(68, 40);
    glVertex2i(58, 40);
    glEnd();
    glColor3ub(201, 112, 67);
    glBegin(GL_QUADS);
    glVertex2i(61, 51);
    glVertex2i(61, 55);
    glVertex2i(65, 55);
    glVertex2i(65, 51);
    glEnd();
    glColor3ub(201, 112, 67);
    glBegin(GL_QUADS);
    glVertex2i(60, 45);
    glVertex2i(60, 49);
    glVertex2i(66, 49);
    glVertex2i(66, 45);
    glEnd();
    glColor3ub(255, 255, 255);
    glBegin(GL_LINES);
    glVertex2i(62, 51); glVertex2i(62, 55);
    glVertex2i(63, 55); glVertex2i(63, 51);
    glVertex2i(64, 55); glVertex2i(64, 51);
    glVertex2i(61, 48); glVertex2i(65, 48);
    glVertex2i(61, 46); glVertex2i(61, 48);
    glVertex2i(65, 48); glVertex2i(65, 46);
    glVertex2i(61, 46); glVertex2i(65, 46);
    glEnd();
    const float hubX = 62.75f;
    const float hubY = 60.0f;
    glColor3ub(0, 0, 0);
    Circle(hubX, hubY, 1.5f);
    glPushMatrix();
    glTranslatef(hubX, hubY, 0.0f);
    glRotatef(bladeAngle, 0.0f, 0.0f, 1.0f);
    glColor3ub(0, 0, 0);
    glBegin(GL_QUADS);
    glVertex2f(-6.0f, -0.5f);
    glVertex2f(6.0f, -0.5f);
    glVertex2f(6.0f, 0.5f);
    glVertex2f(-6.0f, 0.5f);
    glEnd();
    glBegin(GL_QUADS);
    glVertex2f(-0.5f, -6.0f);
    glVertex2f(0.5f, -6.0f);
    glVertex2f(0.5f, 6.0f);
    glVertex2f(-0.5f, 6.0f);
    glEnd();
    glPopMatrix();
}

void mdrawRiver() {
    glColor3ub(150, 238, 240);
    glBegin(GL_POLYGON);
    glVertex2i(0, 0);
    glVertex2i(0, 30);
    glVertex2i(26, 20);
    glVertex2i(21, 19);
    glVertex2i(21, 17);
    glVertex2i(34, 17);
    glVertex2i(50, 17);
    glVertex2i(64, 17);
    glVertex2i(62, 13);
    glVertex2i(70, 13);
    glVertex2i(70, 0);
    glVertex2i(0, 0);
    glEnd();
}

void mdrawBoat() {
    glColor3ub(77, 8, 4);
    glBegin(GL_POLYGON);
    glVertex2i(33.5, 19);
    glVertex2i(35, 15);
    glVertex2i(48, 15);
    glVertex2i(51, 19);
    glVertex2i(47, 17);
    glVertex2i(36.5, 17);
    glVertex2i(33.5, 19);
    glEnd();
    glColor3ub(38, 17, 4);
    glBegin(GL_TRIANGLES);
    glVertex2i(36.5, 17);
    glVertex2i(40, 17);
    glVertex2i(38.5, 20);
    glEnd();
    glColor3ub(231, 231, 129);
    glBegin(GL_QUADS);
    glVertex2i(40, 17);
    glVertex2i(47, 17);
    glVertex2i(45, 20);
    glVertex2i(38.5, 20);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2i(34.9, 25);
    glVertex2i(35, 25);
    glVertex2i(35, 18);
    glVertex2i(34.9, 18.5);
    glEnd();
}

void mdrawGrass1() {
    glColor3f(0.0f, 0.678f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2i(21, 30);
    glVertex2i(25, 30);
    glVertex2i(26, 33);
    glVertex2i(24, 31);
    glVertex2i(23, 34);
    glVertex2i(22, 31);
    glVertex2i(20, 33);
    glVertex2i(21, 30);
    glEnd();
}

void mdrawGrass2() {
    glColor3f(0.0f, 0.678f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2i(32, 26);
    glVertex2i(37, 26);
    glVertex2i(39, 30);
    glVertex2i(36, 27);
    glVertex2i(36, 31);
    glVertex2i(35, 29);
    glVertex2i(34, 31.5);
    glVertex2i(33.5, 27);
    glVertex2i(32, 30);
    glVertex2i(32, 26);
    glEnd();
}

void mdrawGrass3() {
    glColor3f(0.0f, 0.678f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2i(50, 30);
    glVertex2i(48, 33);
    glVertex2i(50.5, 32);
    glVertex2i(50.5, 36);
    glVertex2i(52, 32);
    glVertex2i(54.5, 36);
    glVertex2i(54, 32);
    glVertex2i(58, 35);
    glVertex2i(55, 32);
    glVertex2i(58, 31.5);
    glVertex2i(55, 30);
    glVertex2i(50, 30);
    glEnd();
}

void mdrawGrass4() {
    glColor3f(0.0f, 0.678f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2i(55, 25);
    glVertex2i(53, 28);
    glVertex2i(55.5, 27);
    glVertex2i(55.5, 31);
    glVertex2i(57, 27);
    glVertex2i(59.5, 31);
    glVertex2i(59, 27);
    glVertex2i(63, 30);
    glVertex2i(60, 27);
    glVertex2i(63, 26.5);
    glVertex2i(60, 25);
    glVertex2i(55, 25);
    glEnd();
}

void mdrawGrass5() {
    glColor3f(0.0f, 0.678f, 0.0f);
    glBegin(GL_POLYGON);
    glVertex2i(41, 30);
    glVertex2i(45, 30);
    glVertex2i(46, 33);
    glVertex2i(44, 31);
    glVertex2i(43, 34);
    glVertex2i(42, 31);
    glVertex2i(40, 33);
    glVertex2i(41, 30);
    glEnd();
}

// --- New Feature Functions (Placeholders) ---
void startForestSound() {
    // TODO: Implement with an audio library like OpenAL or FMOD
    // For example: playSound("forest_ambiance.wav");
}

void stopForestSound() {
    // TODO: Implement sound stopping logic
}

void toggleForestLight() {
    // TODO: Implement light toggling logic
    // This could be a day/night cycle or a flash effect
}

void triggerForestAnimation() {
    // TODO: Implement specific forest animations
    // For example: change coordinates of objects to simulate swaying trees or flying birds
}

// --- Main Program Logic ---
void init() {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 70.0, 0.0, 80.0);
}

void update(int value) {
    bladeAngle += 2.0f;
    if (bladeAngle >= 360.0f) bladeAngle -= 360.0f;

    const float speed = 0.10f;
    cloudOffsetA += speed;
    cloudOffsetB += speed;
    if (cloudOffsetA > 90.0f) cloudOffsetA = -55.0f;
    if (cloudOffsetB > 90.0f) cloudOffsetB = -55.0f;

    msunY += msunVy;
    if (msunY < 38.0f) {
        msunY = 74.0f;
        msunX = 10.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

void display() {
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    mdrawSky();
    mdrawSun();
    mdrawField();
    mdrawTree1();
    mdrawTree2();
    mdrawCloudsA();
    mdrawCloudsB();
    mdrawHome1();
    mdrawHome2();
    mdrawHome3();
    mdrawTurbine();
    mdrawRiver();
    mdrawBoat();
    mdrawGrass1();
    mdrawGrass2();
    mdrawGrass3();
    mdrawGrass4();
    mdrawGrass5();

    glutSwapBuffers();
}


int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1400, 800);
    glutCreateWindow("2D Scene with Animation");
    init();
    glutKeyboardFunc(keyboard_A);
    glutDisplayFunc(display);
    glutTimerFunc(0, update, 0);

    // Call the new functions to start the sound and animations
    startForestSound();
    triggerForestAnimation();

    glutMainLoop();

    // Stop the sound when the application closes
    stopForestSound();

    return 0;
}
