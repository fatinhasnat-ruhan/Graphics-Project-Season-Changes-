#include <GL/glut.h>
#include <math.h>
#define PI 3.14159265358979323846

// Cloud animation state
float cloudX = 0.0f;
float cloudSpeed = 0.1f;

float shipX = 0.0f;
float shipSpeed = 0.1f;

float sunY = 72.5f;
float sunSpeed = -0.01f;

float skyColor[] = {70.0f / 255.0f, 192.0f / 255.0f, 230.0f / 255.0f};
float nightSky[] = {10.0f / 255.0f, 10.0f / 255.0f, 30.0f / 255.0f};

float landColor[] = {107.0f / 255.0f, 142.0f / 255.0f, 35.0f / 255.0f};
float nightland[] = {30.0f / 255.0f, 38.0f / 255.0f, 13.0f / 255.0f};

float riverColor[] = {14.0f / 255.0f, 224.0f / 255.0f, 253.0f / 255.0f};
float nightriver[] = {7.0f / 255.0f, 12.0f / 255.0f, 69.0f / 255.0f};

float window1Color[] = {0.0f , 0.0f, 0.0f};
float lightwindow1[] = {246.0f / 255.0f, 255.0f / 255.0f, 163.0f / 255.0f};

float window2Color[] = {0.0f , 0.0f, 0.0f};
float lightwindow2[] = {246.0f / 255.0f, 255.0f / 255.0f, 163.0f / 255.0f};

float window3Color[] = {0.0f , 0.0f, 0.0f};
float lightwindow3[] = {246.0f / 255.0f, 255.0f / 255.0f, 163.0f / 255.0f};

float window4Color[] = {0.0f , 0.0f, 0.0f};
float lightwindow4[] = {246.0f / 255.0f, 255.0f / 255.0f, 163.0f / 255.0f};

float window5Color[] = {0.0f , 0.0f, 0.0f};
float lightwindow5[] = {246.0f / 255.0f, 255.0f / 255.0f, 163.0f / 255.0f};

float window6Color[] = {0.0f , 0.0f, 0.0f};
float lightwindow6[] = {246.0f / 255.0f, 255.0f / 255.0f, 163.0f / 255.0f};

float window7Color[] = {0.0f , 0.0f, 0.0f};
float lightwindow7[] = {246.0f / 255.0f, 255.0f / 255.0f, 163.0f / 255.0f};

float window8Color[] = {0.0f , 0.0f, 0.0f};
float lightwindow8[] = {246.0f / 255.0f, 255.0f / 255.0f, 163.0f / 255.0f};

float window9Color[] = {0.0f , 0.0f, 0.0f};
float lightwindow9[] = {246.0f / 255.0f, 255.0f / 255.0f, 163.0f / 255.0f};

float FanDoor1Color[] = {0.0f , 0.0f, 0.0f};
float lightFanDoor1[] = {246.0f / 255.0f, 255.0f / 255.0f, 163.0f / 255.0f};

float FanDoor2Color[] = {0.0f , 0.0f, 0.0f};
float lightFanDoor2[] = {246.0f / 255.0f, 255.0f / 255.0f, 163.0f / 255.0f};

float FanDoor3Color[] = {0.0f , 0.0f, 0.0f};
float lightFanDoor3[] = {246.0f / 255.0f, 255.0f / 255.0f, 163.0f / 255.0f};


float skyTransitionSpeed = 0.0005f;
float landTransitionSpeed = 0.0005f;
float riverTransitionSpeed = 0.0005f;
float window1TransitionSpeed = 0.0008f;
float window2TransitionSpeed = 0.0008f;
float window3TransitionSpeed = 0.0008f;
float window4TransitionSpeed = 0.0008f;
float window5TransitionSpeed = 0.0008f;
float window6TransitionSpeed = 0.0008f;
float window7TransitionSpeed = 0.0008f;
float window8TransitionSpeed = 0.0008f;
float window9TransitionSpeed = 0.0008f;
float FanDoor1TransitionSpeed = 0.0008f;
float FanDoor2TransitionSpeed = 0.0008f;
float FanDoor3TransitionSpeed = 0.0008f;

float i = 0.0f;


void drawCircle(GLfloat x, GLfloat y, GLfloat radius) {
    int triangleAmount = 100;
    GLfloat twicePi = 2.0f * PI;

    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for (int i = 0; i <= triangleAmount; i++) {
        glVertex2f(x + (radius * cos(i * twicePi / triangleAmount)),
                   y + (radius * sin(i * twicePi / triangleAmount)));
    }
    glEnd();
}



void update_cloud(int value) {
    cloudX += cloudSpeed;


    if (cloudX > 70.0f + 20.0f) {
        cloudX = -50.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(5, update_cloud, 0);
}

void update_ship(int value) {
    shipX -= shipSpeed;


    if (shipX > 70.0f ) {
        shipX = -50.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(15, update_ship, 0);
}


void Idle() {

    if (sunY > 10.0f) {
        sunY += sunSpeed;
    }



    for (int i = 0; i < 3; i++) {
        skyColor[i] += (nightSky[i] - skyColor[i]) * skyTransitionSpeed;
    }

    for (int i = 0; i < 3; i++) {
        landColor[i] += (nightland[i] - landColor[i]) * landTransitionSpeed;
    }

    for (int i = 0; i < 3; i++) {
        riverColor[i] += (nightriver[i] - riverColor[i]) * riverTransitionSpeed;
    }

    for (int i = 0; i < 3; i++) {
        window1Color[i] += (lightwindow1[i] - window1Color[i]) * window1TransitionSpeed;
    }

    for (int i = 0; i < 3; i++) {
        window2Color[i] += (lightwindow2[i] - window2Color[i]) * window2TransitionSpeed;
    }

    for (int i = 0; i < 3; i++) {
        window3Color[i] += (lightwindow3[i] - window3Color[i]) * window3TransitionSpeed;
    }

    for (int i = 0; i < 3; i++) {
        window4Color[i] += (lightwindow4[i] - window4Color[i]) * window4TransitionSpeed;
    }

    for (int i = 0; i < 3; i++) {
        window5Color[i] += (lightwindow5[i] - window5Color[i]) * window5TransitionSpeed;
    }

    for (int i = 0; i < 3; i++) {
        window6Color[i] += (lightwindow6[i] - window6Color[i]) * window6TransitionSpeed;
    }

    for (int i = 0; i < 3; i++) {
        window7Color[i] += (lightwindow7[i] - window7Color[i]) * window7TransitionSpeed;
    }

    for (int i = 0; i < 3; i++) {
        window8Color[i] += (lightwindow8[i] - window8Color[i]) * window8TransitionSpeed;
    }

    for (int i = 0; i < 3; i++) {
        window9Color[i] += (lightwindow9[i] - window9Color[i]) * window9TransitionSpeed;
    }

    for (int i = 0; i < 3; i++) {
        FanDoor1Color[i] += (lightFanDoor1[i] -FanDoor1Color[i]) * FanDoor1TransitionSpeed;
    }

    for (int i = 0; i < 3; i++) {
        FanDoor2Color[i] += (lightFanDoor2[i] -FanDoor2Color[i]) * FanDoor2TransitionSpeed;
    }

    for (int i = 0; i < 3; i++) {
        FanDoor3Color[i] += (lightFanDoor3[i] -FanDoor3Color[i]) * FanDoor3TransitionSpeed;
    }

    i += 0.2f;

    if (i > 360.0f) {
        i = 0.0f;
    }

    glutPostRedisplay();
}


void init()
{
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 70.0, 0.0, 80.0);
}

void drawSky() {                              //Sky
    // Sky color (day to night)
    glColor3f(skyColor[0], skyColor[1], skyColor[2]);

    glBegin(GL_POLYGON);
    glVertex2f(0, 35);
    glVertex2f(70, 35);
    glVertex2f(70, 80);
    glVertex2f(0, 80);
    glEnd();
}

void drawSun(float sunY) {                    //Sun
    glColor3ub(235, 185, 13);
    drawCircle(10.0f, sunY, 3.0f);
}

void drawClouds(float cloudX) {
    // Cloud-1
    glColor3f(0.878f, 0.878f, 0.878f);        // Cloud
    drawCircle(4.5f + cloudX, 74.9f, 3.0f);
    drawCircle(4.8f + cloudX, 71.0f, 2.6f);
    drawCircle(8.5f + cloudX, 70.2f, 2.8f);
    drawCircle(11.1f + cloudX, 72.1f, 3.0f);
    drawCircle(8.5f + cloudX, 73.9f, 2.8f);

    // Cloud-2
    drawCircle(23.0f + cloudX, 70.9f, 3.0f);
    drawCircle(25.0f + cloudX, 73.0f, 2.6f);
    drawCircle(26.8f + cloudX, 71.0f, 3.0f);
    drawCircle(25.5f + cloudX, 69.5f, 3.0f);

    // Cloud-3
    drawCircle(42.0f + cloudX, 70.0f, 2.8f);
    drawCircle(45.0f + cloudX, 71.0f, 3.5f);
    drawCircle(46.5f + cloudX, 70.5f, 2.8f);
    drawCircle(44.9f + cloudX, 68.5f, 3.5f);
}

void drawLand() {
    // Land color
    glColor3f(landColor[0], landColor[1], landColor[2]);    //Land

    // Draw the land polygon
    glBegin(GL_POLYGON);
    glVertex2f(0, 35);
    glVertex2f(70, 35);
    glVertex2f(70, 55);
    glVertex2f(0, 55);
    glEnd();
}

void drawTree2() {
    // Tree foliage color (light green)   //Tree-2
    glColor3ub(73, 166, 45);
    drawCircle(25.0f, 60.5f, 2.0f);
    drawCircle(26.5f, 63.0f, 2.0f);
    drawCircle(29.5f, 64.1f, 3.2f);

    // Tree trunk color (dark green)
    glColor3ub(55, 125, 34);
    drawCircle(32.5f, 63.9f, 2.5f);
    drawCircle(35.1f, 62.1f, 2.5f);
    drawCircle(28.9f, 60.9f, 3.5f);
}

void drawTree3() {

    glBegin(GL_POLYGON);
    glColor3f(0.435f, 0.306f, 0.216f);  //Tree-3
    glVertex2f(45.2, 60);
    glVertex2f(45.8, 60);
    glVertex2f(45.8, 63);
    glVertex2f(45.2, 63);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3ub(64, 145, 40);
    glVertex2f(43.8, 63);
    glVertex2f(47.5, 63);
    glVertex2f(45.5, 71.5);
    glVertex2f(45.2, 67.9);
    glVertex2f(44.9, 69.1);
    glEnd();
}

void drawHome1() {

    glBegin(GL_POLYGON);
    glColor3f(0.824f, 0.745f, 0.588f);
    glVertex2f(15, 55);
    glVertex2f(17, 55);
    glVertex2f(21, 59);
    glVertex2f(20, 60);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3f(1.0f, 0.753f, 0.796f); // Pink color
    glVertex2f(17, 55);
    glVertex2f(17, 50);
    glVertex2f(24, 50);
    glVertex2f(24, 55);
    glVertex2f(21, 59);
    glEnd();

    // Window 1
    glBegin(GL_POLYGON);
    glColor3f(window1Color[0], window1Color[1], window1Color[2]); // window-1 color
    glVertex2f(18, 55);
    glVertex2f(18, 53);
    glVertex2f(19, 53);
    glVertex2f(19, 55);
    glEnd();

    // Window 2
    glBegin(GL_POLYGON);
    glColor3f(window2Color[0], window2Color[1], window2Color[2]); // window-2 color
    glVertex2f(20, 55);
    glVertex2f(20, 53);
    glVertex2f(21, 53);
    glVertex2f(21, 55);
    glEnd();

    // Balcony
    glBegin(GL_POLYGON);
    glColor3f(0.435f, 0.306f, 0.216f); // coffee color
    glVertex2f(17, 50);
    glVertex2f(24, 50);
    glVertex2f(24, 49);
    glVertex2f(16, 49);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.435f, 0.306f, 0.216f); // coffee color
    glVertex2f(24, 49);
    glVertex2f(24, 50);
    glVertex2f(30, 50);
    glVertex2f(31, 49);
    glEnd();

    // Square decoration
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 0.271f, 0.0f); // red color
    glVertex2f(21, 60);
    glVertex2f(23, 60);
    glVertex2f(23, 61);
    glVertex2f(21, 61);
    glEnd();
}

void drawHome2() {             //Home-2
    // Roof of the house
    glBegin(GL_POLYGON);
    glColor3f(0.824f, 0.745f, 0.588f); // offwhite color
    glVertex2f(31, 62);
    glVertex2f(27.8, 58.8);
    glVertex2f(28.8, 57.8);
    glVertex2f(33, 60.5);
    glEnd();

    // Walls of the house
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 0.753f, 0.796f); // Pink color
    glVertex2f(28.8, 58);
    glVertex2f(30, 51);
    glVertex2f(34, 51);
    glVertex2f(34, 57);
    glVertex2f(31.7, 61.3);
    glEnd();

    // Purple color for house structure
    glBegin(GL_POLYGON);
    glColor3f(0.502f, 0.0f, 0.502f); // Purple color
    glVertex2f(24, 55);
    glVertex2f(24, 50);
    glVertex2f(30, 50);
    glVertex2f(30, 55);
    glEnd();

    // Tomato color for decoration
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 0.271f, 0.0f); // Tomato color
    glVertex2f(20, 60);
    glVertex2f(27, 60);
    glVertex2f(31, 55);
    glVertex2f(23, 55);
    glEnd();

    // Window 3 for Home-2
    glBegin(GL_POLYGON);
    glColor3f(window3Color[0], window3Color[1], window3Color[2]); // window-3 color
    glVertex2f(25, 53);
    glVertex2f(25, 50);
    glVertex2f(27, 50);
    glVertex2f(27, 53);
    glEnd();

    // Window 4 for Home-2
    glBegin(GL_POLYGON);
    glColor3f(window4Color[0], window4Color[1], window4Color[2]); // window-4 color
    glVertex2f(28, 53);
    glVertex2f(29, 53);
    glVertex2f(29, 51);
    glVertex2f(28, 51);
    glEnd();

    // Tomato decoration
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 0.271f, 0.0f); // Tomato color
    glVertex2f(39, 62);
    glVertex2f(39, 63);
    glVertex2f(37, 63);
    glVertex2f(37, 62);
    glEnd();

    // Coffee color for base part
    glBegin(GL_POLYGON);
    glColor3f(0.435f, 0.306f, 0.216f); // coffee color
    glVertex2f(30, 51);
    glVertex2f(30, 50);
    glVertex2f(34, 50);
    glVertex2f(34, 51);
    glEnd();

    // Coffee color for the second part
    glBegin(GL_POLYGON);
    glColor3f(0.435f, 0.306f, 0.216f); // coffee color
    glVertex2f(34, 51);
    glVertex2f(34, 50);
    glVertex2f(42, 50);
    glVertex2f(41, 51);
    glEnd();
}

void drawHome3() {
    // Roof of the house
    glBegin(GL_POLYGON);
    glColor3f(0.824f, 0.745f, 0.588f); // offwhite color
    glVertex2f(40, 60);
    glVertex2f(49, 60);
    glVertex2f(45, 56);
    glVertex2f(41, 56);
    glEnd();

    // Tomato color for decoration
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 0.271f, 0.0f); // Tomato color
    glVertex2f(31, 62);
    glVertex2f(31.7, 61.3);
    glVertex2f(34, 57);
    glVertex2f(42, 57);
    glVertex2f(39, 62);
    glEnd();

    // Purple color for structure
    glBegin(GL_POLYGON);
    glColor3f(0.502f, 0.0f, 0.502f); // Purple color
    glVertex2f(34, 57);
    glVertex2f(34, 51);
    glVertex2f(41, 51);
    glVertex2f(41, 57);
    glEnd();

    // Window 1 (window-5)
    glBegin(GL_POLYGON);
    glColor3f(window1Color[0], window1Color[1], window1Color[2]); // window-5 color
    glVertex2f(36, 54);
    glVertex2f(36, 51);
    glVertex2f(38, 51);
    glVertex2f(38, 54);
    glEnd();

    // Window 2 (window-6)
    glBegin(GL_POLYGON);
    glColor3f(window1Color[0], window1Color[1], window1Color[2]); // window-6 color
    glVertex2f(39, 53);
    glVertex2f(40, 53);
    glVertex2f(40, 55);
    glVertex2f(39, 55);
    glEnd();

    // Pink color for the walls
    glBegin(GL_POLYGON);
    glColor3f(1.0f, 0.753f, 0.796f); // Pink color
    glVertex2f(41, 56);
    glVertex2f(45, 56);
    glVertex2f(45, 52);
    glVertex2f(41, 52);
    glEnd();

    // Window 3 (window-7)
    glBegin(GL_POLYGON);
    glColor3f(window7Color[0], window7Color[1], window7Color[2]); // window-7 color
    glVertex2f(42, 54);
    glVertex2f(42, 52);
    glVertex2f(43, 52);
    glVertex2f(43, 54);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3f(0.502f, 0.0f, 0.502f); // Purple color
    glVertex2f(48, 59);
    glVertex2f(45, 56);
    glVertex2f(45, 52);
    glVertex2f(51, 52);
    glVertex2f(51, 56);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3f(1.0f, 0.271f, 0.0f); // Tomato color
    glVertex2f(48, 59);
    glVertex2f(49, 60);
    glVertex2f(52, 56);
    glVertex2f(50.5, 56);
    glEnd();

    // Window 4 (window-8)
    glBegin(GL_POLYGON);
    glColor3f(window8Color[0], window8Color[1], window8Color[2]); // window-8 color
    glVertex2f(47, 56);
    glVertex2f(48, 56);
    glVertex2f(48, 54);
    glVertex2f(47, 54);
    glEnd();

    // Window 5 (window-9)
    glBegin(GL_POLYGON);
    glColor3f(window9Color[0], window9Color[1], window9Color[2]); // window-9 color
    glVertex2f(49, 56);
    glVertex2f(49, 54);
    glVertex2f(50, 54);
    glVertex2f(50, 56);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3f(0.435f, 0.306f, 0.216f); // coffee color
    glVertex2f(41, 52);
    glVertex2f(41, 51);
    glVertex2f(45, 51);
    glVertex2f(45, 52);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3f(0.435f, 0.306f, 0.216f); // coffee color
    glVertex2f(45, 52);
    glVertex2f(45, 51);
    glVertex2f(52, 51);
    glVertex2f(51, 52);
    glEnd();
}

void drawTree1() {

    glBegin(GL_POLYGON);
    glColor3f(0.435f, 0.306f, 0.216f); // coffee color
    glVertex2f(7, 37);
    glVertex2f(9, 37);
    glVertex2f(9, 55);
    glVertex2f(7, 55);
    glEnd();


    glColor3ub(73, 166, 45);
    drawCircle(5.5f, 59.0f, 3.2f);
    glEnd();

    glColor3ub(73, 166, 45);
    drawCircle(8.5f, 62.0f, 4.5f);
    glEnd();

    glColor3ub(73, 166, 45);
    drawCircle(11.8f, 59.0f, 3.2f);
    glEnd();


    glColor3ub(55, 125, 34);
    drawCircle(4.2f, 56.2f, 2.5f);
    glEnd();

    glColor3ub(55, 125, 34);
    drawCircle(8.0f, 56.2f, 2.5f);
    glEnd();

    glColor3ub(55, 125, 34);
    drawCircle(11.9f, 56.2f, 2.5f);
    glEnd();
}

void drawFan(float i) {

    glBegin(GL_POLYGON);
    glColor3f(0.294f, 0.212f, 0.129f); // Dark coffee
    glVertex2f(55, 54);
    glVertex2f(55, 50);
    glVertex2f(60, 50);
    glVertex2f(60, 54);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(FanDoor1Color[0], FanDoor1Color[1], FanDoor1Color[2]);  // FanDoor-1 Black
    glVertex2f(57, 50);
    glVertex2f(58, 50);
    glVertex2f(58, 52);
    glVertex2f(57, 52);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.0f, 0.0f); // Black
    glVertex2f(60, 54);
    glVertex2f(60, 50);
    glVertex2f(64, 50);
    glVertex2f(64, 54);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.737f, 0.561f, 0.561f); // Soft Brown-Pink
    glVertex2f(54, 54);
    glVertex2f(65, 54);
    glVertex2f(62.8, 69);
    glVertex2f(57, 69);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(FanDoor2Color[0], FanDoor2Color[1], FanDoor2Color[2]);  // FanDoor-2
    glVertex2f(58, 60);
    glVertex2f(58, 62);
    glVertex2f(57, 62);
    glVertex2f(57, 60);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(FanDoor3Color[0], FanDoor3Color[1], FanDoor3Color[2]);  // FanDoor-3
    glVertex2f(61, 64);
    glVertex2f(62, 64);
    glVertex2f(62, 66);
    glVertex2f(61, 66);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.294f, 0.212f, 0.129f); // Dark coffee
    glVertex2f(56, 68);
    glVertex2f(63.8, 68);
    glVertex2f(63, 72);
    glVertex2f(59.8, 76);
    glVertex2f(57, 72);
    glEnd();

    glLineWidth(10.0f);
    glBegin(GL_LINE_STRIP);
    glColor3f(0.294f, 0.212f, 0.129f); // Dark coffee (Pipe)
    glVertex2f(62.5, 70);
    glVertex2f(69, 70);
    glVertex2f(64.3, 59);
    glEnd();

    glPushMatrix();

    glTranslatef(60.0f, 70.0f, 0.0f);

    glRotatef(i, 0.0, 0.0, 1.0);

    // Draw fan blades
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.0f, 0.0f); // Black (fan-1)
    glVertex2f(-9.0f, -6.f);
    glVertex2f(-8.1f, -6.9f);
    glVertex2f(5.5f, 4.9f);
    glVertex2f(5.0f, 6.0f);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.0f, 0.0f); // Black (fan-2)
    glVertex2f(7.2f, -6.4f);
    glVertex2f(8.1f, -5.7f);
    glVertex2f(-5.0f, 4.1f);
    glVertex2f(-5.1f, 3.5f);
    glEnd();

    glPopMatrix();


}

void drawLandGrass() {
    // First patch of grass
    glBegin(GL_POLYGON);
    glColor3ub(31, 71, 19); // Dark green color
    glVertex2f(21.2, 40);
    glVertex2f(19, 42);
    glVertex2f(24.0, 40);
    glVertex2f(21.0, 44.0);
    glVertex2f(22.9, 41.0);
    glVertex2f(23.2, 45.1);
    glVertex2f(23.9, 41.1);
    glVertex2f(25.5, 42.0);
    glVertex2f(25.0, 40.0);
    glVertex2f(21.2, 40);
    glEnd();

    // Second patch of grass
    glBegin(GL_POLYGON);
    glColor3ub(31, 71, 19); // Dark green color
    glVertex2f(30, 36);
    glVertex2f(27.9, 39);
    glVertex2f(30, 38);
    glVertex2f(29.9, 40);
    glVertex2f(31, 38.2);
    glVertex2f(31.1, 42.1);
    glVertex2f(31.7, 39);
    glVertex2f(33.2, 40);
    glVertex2f(32.2, 38);
    glVertex2f(35, 39);
    glVertex2f(32, 36);
    glVertex2f(30, 36);
    glEnd();

    // Third patch of grass
    glBegin(GL_POLYGON);
    glColor3ub(31, 71, 19); // Dark green color
    glVertex2f(54, 39);
    glVertex2f(51.1, 42);
    glVertex2f(53, 41);
    glVertex2f(53.1, 43.6);
    glVertex2f(54, 41);
    glVertex2f(54.5, 45);
    glVertex2f(55, 41);
    glVertex2f(56, 44);
    glVertex2f(56, 41);
    glVertex2f(57.8, 42.1);
    glVertex2f(55.1, 39);
    glVertex2f(54, 39);
    glEnd();
}

void drawBorder() {

    glLineWidth(10.0f);


    glBegin(GL_LINE_STRIP);
    glColor3f(0.698f, 0.745f, 0.710f);
    glVertex2f(0, 35);
    glVertex2f(70, 35);
    glEnd();
}

void drawRiver() {

    glColor3f(riverColor[0], riverColor[1], riverColor[2]);


    glBegin(GL_POLYGON);


    glVertex2f(0, 0);
    glVertex2f(70, 0);
    glVertex2f(70, 35);
    glVertex2f(0, 35);

    glEnd();
}
void drawShip(float shipX) {

    glBegin(GL_POLYGON);
    glColor3ub(55, 55, 55);
    glVertex2f(30 + shipX, 9.6);
    glVertex2f(33 + shipX, 9.6);
    glVertex2f(33 + shipX, 10);
    glVertex2f(41.1 + shipX, 10);
    glVertex2f(43 + shipX, 13);
    glVertex2f(27 + shipX, 13);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3ub(178, 190, 181);
    glVertex2f(30 + shipX, 13);
    glVertex2f(29.5 + shipX, 14);
    glVertex2f(28.2 + shipX, 14);
    glVertex2f(28 + shipX, 13);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3ub(140, 63, 57);
    glVertex2f(30 + shipX, 13);
    glVertex2f(31 + shipX, 15);
    glVertex2f(39 + shipX, 15);
    glVertex2f(40 + shipX, 13);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3ub(178, 190, 181);
    glVertex2f(32 + shipX, 15);
    glVertex2f(32.8 + shipX, 17);
    glVertex2f(33.1 + shipX, 17);
    glVertex2f(33.1 + shipX, 18);
    glVertex2f(33.6 + shipX, 18);
    glVertex2f(33.6 + shipX, 17);
    glVertex2f(34.1 + shipX, 17);
    glVertex2f(35 + shipX, 15);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3ub(178, 190, 181);
    glVertex2f(35.2 + shipX, 15);
    glVertex2f(36 + shipX, 16);
    glVertex2f(37.1 + shipX, 16);
    glVertex2f(37.8 + shipX, 16.8);
    glVertex2f(38 + shipX, 16.8);
    glVertex2f(37.5 + shipX, 15.8);
    glVertex2f(38 + shipX, 15);
    glEnd();
}

void drawBoat1() {

    glBegin(GL_POLYGON);
    glColor3f(0.0, 0.0f, 0.50f);
    glVertex2f(15, 25);
    glVertex2f(25, 25);
    glVertex2f(28, 28);
    glVertex2f(12, 28);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3f(0.412f, 0.451f, 0.431f);
    glVertex2f(15, 28);
    glVertex2f(19, 28);
    glVertex2f(17, 31);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3f(0.804f, 0.361f, 0.361f);
    glVertex2f(17, 31);
    glVertex2f(19, 28);
    glVertex2f(24, 28);
    glVertex2f(22, 31);
    glEnd();


    glLineWidth(10.0f);
    glBegin(GL_LINE_STRIP);
    glColor3f(0.294f, 0.212f, 0.129f);
    glVertex2f(17, 35);
    glVertex2f(10, 21);
    glEnd();
}

void drawBoat2() {

    glBegin(GL_POLYGON);
    glColor3f(0.412f, 0.412f, 0.412f);
    glVertex2f(45, 25);
    glVertex2f(55, 25);
    glVertex2f(58, 28);
    glVertex2f(42, 28);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3f(0.0, 0.0f, 0.50f);
    glVertex2f(45, 28);
    glVertex2f(51, 28);
    glVertex2f(48, 31);
    glEnd();


    glBegin(GL_POLYGON);
    glColor3f(0.804f, 0.361f, 0.361f);
    glVertex2f(51, 28);
    glVertex2f(55, 28);
    glVertex2f(53, 31);
    glVertex2f(48, 31);
    glEnd();


    glLineWidth(10.0f);
    glBegin(GL_LINE_STRIP);
    glColor3f(0.294f, 0.212f, 0.129f);
    glVertex2f(41, 35);
    glVertex2f(48, 20);
    glEnd();
}

void drawGrass1() {
    // Grass-1
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.5f, 0.0f);
    glVertex2f(0, 0);
    glVertex2f(0, 1.1);
    glVertex2f(0, 3);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.5f, 0.0f);
    glVertex2f(3, 0);
    glVertex2f(0, 8);
    glVertex2f(3, 4);
    glVertex2f(2, 12);
    glVertex2f(4.9, 2.8);
    glVertex2f(7.5, 15);
    glVertex2f(5.5, 0);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.5f, 0.0f);
    glVertex2f(5.5, 0);
    glVertex2f(6, 9);
    glVertex2f(7.9, 3);
    glVertex2f(10.2, 16);
    glVertex2f(9.9, 3);
    glVertex2f(14, 14);
    glVertex2f(11, 0);
    glEnd();
}

void drawGrass2() {

    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.5f, 0.0f);
    glVertex2f(54, 0);
    glVertex2f(53, 8);
    glVertex2f(55, 0);
    glVertex2f(54, 12);
    glVertex2f(57, 0);
    glVertex2f(57.5, 18);
    glVertex2f(58.6, 5);
    glVertex2f(60, 20);
    glVertex2f(61, 6);
    glVertex2f(62.5, 22);
    glVertex2f(63.1, 7);
    glVertex2f(65, 15);
    glVertex2f(66, 9);
    glVertex2f(68, 17);
    glVertex2f(68, 7);
    glVertex2f(70, 10);
    glVertex2f(68.9, 0);
    glEnd();
}

void display()
{
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glClearColor(1.0f, 1.0f, 1.0f, 0.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    drawSky();
    drawSun(sunY);
    drawClouds(cloudX);
    drawLand();
    drawTree2();
    drawTree3();
    drawHome1();
    drawHome2();
    drawHome3();
    drawTree1();
    drawFan(i);

    drawLandGrass();
    drawBorder();
    drawRiver();
    drawShip(shipX);
    drawBoat1();
    drawBoat2();
    drawGrass1();
    drawGrass2();
    glFlush();
}

int main (int argc, char *argv[])
{
    glutInit(&argc, argv);
    glutInitWindowSize(1400, 800);
    glutInitWindowPosition(80,80);
    glutCreateWindow("Weather Change");
    init();
    glutDisplayFunc(display);
      glutIdleFunc(Idle);
    glutTimerFunc(0, update_cloud, 0);
    glutTimerFunc(0, update_ship, 0);
    glutMainLoop();
    return 0;
}

