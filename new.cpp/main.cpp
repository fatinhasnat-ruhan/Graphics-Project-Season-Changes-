#include <windows.h> // For Windows-specific functions
#include <GL/glut.h> // GLUT, includes glu.h and gl.h
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265358979323846

// Animation variables
float sunYPosition = 73.0f;
float sunXPosition = 64.0f;
float cloud1X = 32.0f;
float cloud2X = 16.0f;
int sunDirection = -1;
int animationSpeed = 70;

// Utility function to draw a circle
void nCircle(GLfloat x, GLfloat y, GLfloat radius) {
    int i;
    int triangleAmount = 100;
    GLfloat twicePi = 2.0f * PI;
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(x, y);
    for(i = 0; i <= triangleAmount; i++) {
        glVertex2f(x + (radius * cos(i * twicePi / triangleAmount)),
                   y + (radius * sin(i * twicePi / triangleAmount)));
    }
    glEnd();
}

// Function to draw the landscape (river, field, and tree)
void ndrawLandscape() {
    // River
    glColor3ub(78,169,171);
    glBegin(GL_POLYGON);
    glVertex2i(0,11);
    glVertex2i(15,15 );
    glVertex2i(40,5);
    glVertex2i(70,4);
    glVertex2i(70,28);
    glVertex2i(65,19);
    glVertex2i(51,19);
    glVertex2i(70,30);
    glVertex2i(9,32);
    glVertex2i(0,32);
    glEnd();

    // Field
    glColor3ub(30,158,68);
    glBegin(GL_POLYGON);
    glVertex2f(0,25);
    glVertex2i(36,22);
    glVertex2i(51,19);
    glVertex2i(65,19);
    glVertex2i(70,19);
    glVertex2i(70,37);
    glVertex2i(6,35);
    glVertex2i(70,35);
    glVertex2i(70,37);
    glVertex2i(0,37);
    glEnd();

    glColor3ub(30,158,68);
    glBegin(GL_POLYGON);
    glVertex2i(0,0);
    glVertex2i(70,0);
    glVertex2i(70,11);
    glVertex2i(0,11);
    glEnd();

    // Tree
    glColor3ub(185,122,87);
    glBegin(GL_POLYGON);
    glVertex2i(7,20);
    glVertex2i(7,10);
    glVertex2i(11,10);
    glVertex2i(11,20);
    glEnd();

    glColor3ub(44,99,27);
    nCircle(9,26,3);
    nCircle(13,26,3);
   nCircle(14,30,3);
    nCircle(11,22,3);
    nCircle(8,21,3);
    nCircle(5,28,3);
    nCircle(5,23,3);
    nCircle(9,32,3);
    nCircle(9,30,3);
}

// Function to draw the house
void ndrawHouse() {
    // All the original drawing code for the house
    // munniHOME
    //glColor3f(0.72f, 0.25f, 0.05f);
    glColor3f(0.65f, 0.32f, 0.17f);
    //glColor3f(0.0f,0.0f,0.0f);
    glBegin(GL_TRIANGLES);
    glVertex2i(16,65);
    glVertex2i(6,55);
    glVertex2i(24,55);
    glEnd();
    //glColor3f(0.65f, 0.32f, 0.17f);
    //glColor3f(0.72f, 0.25f, 0.05f);
    glColor3f(0.72f, 0.25f, 0.05f);
    glBegin(GL_TRIANGLES);
    glVertex2i(31,46);
    glVertex2i(24,55);
    glVertex2i(38,55);
    glEnd();
    //
    glColor3f(1.0f, 1.0f, 1.0f);//
    glBegin(GL_LINES);
    glVertex2f(31,46);
    glVertex2f(37,46);
    glEnd();
    glColor3f(0.72f, 0.25f, 0.05f);
    //glColor3ub(255,253,208);//cr
    glBegin(GL_TRIANGLES);
    glVertex2i(40,52);
    glVertex2i(37,48);
    glVertex2i(43,48);
    glEnd();
    glColor3f(0.72f, 0.25f, 0.05f);
    glBegin(GL_TRIANGLES);
    glVertex2i(45,55);
    glVertex2i(43,52);
    glVertex2i(46,52);
    glEnd();
    glColor3f(0.72f, 0.25f, 0.05f);
    //glColor3f(0.0f, 0.0f, 0.0f);
    glColor3ub(145, 81,48);
    glBegin(GL_TRIANGLES);
    glVertex2i(49,72);
    glVertex2i(38,62);
    glVertex2i(58,62);
    glEnd();
    glColor3f(0.72f, 0.25f, 0.05f);
    glBegin(GL_TRIANGLES);
    glVertex2i(65,53);
    glVertex2i(63,48);
    glVertex2i(68,48);
    glEnd();
    glColor3f(0.72f, 0.25f, 0.05f);
    glBegin(GL_TRIANGLES);
    glVertex2i(58,52);
    glVertex2i(58,48);
    glVertex2i(63,48);
    glEnd();
    //
    glColor3f(1.0f, 1.0f, 1.0f);//
    glBegin(GL_LINES);
    glVertex2f(31,46);
    glVertex2f(37,46);
    glEnd();
    //lines
    glColor3f(0.1f, 0.1f, 0.1f);//
    glBegin(GL_LINES);
    glVertex2f(49,72);
    glVertex2f(58,62);
    glEnd();
    glColor3f(0.1f, 0.1f, 0.1f);//
    glBegin(GL_LINES);
    glVertex2f(49,72);
    glVertex2f(49,62);
    glEnd();
    glColor3f(0.1f, 0.1f, 0.1f);//
    glBegin(GL_LINES);
    glVertex2f(49,72);
    glVertex2f(38,62);
    glEnd();
    glColor3f(0.1f, 0.1f, 0.1f);//
    glBegin(GL_LINES);
    glVertex2f(49,62);
    glVertex2f(58,62);
    glEnd();
    glColor3f(0.1f, 0.1f, 0.1f);//
    glBegin(GL_LINES);
    glVertex2f(49,72);
    glVertex2f(49,62);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//white
    glBegin(GL_LINES);
    glVertex2f(40,52);
    glVertex2f(37,48);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//white
    glBegin(GL_LINES);
    glVertex2f(40,52);
    glVertex2f(43,48);
    glEnd();
    glColor3f(0.1f, 0.1f, 0.1f);//........
    glBegin(GL_LINES);
    glVertex2f(42,47);
    glVertex2f(52,47);
    glEnd();
    glColor3f(0.0f, 0.0f, 0.0f);
    glBegin(GL_LINES);
    glVertex2f(3,39);
    glVertex2f(43,39);
    glEnd();
    //pm
    glBegin(GL_POLYGON);
    //glColor3f(0.5f,0.5f,0.5f);
    glColor3ub(128,0,0);
    glVertex2f(22,39);
    glVertex2f(31,39);
    glVertex2f(31,46);
    glVertex2f(24,55);
    glVertex2f(22,55);
    glEnd();
    glColor3f(0.545f,0.27f,0.07f);//brk clr
    //glColor3f(0.5f,0.5f,0.5f);
    //glColor3ub(240,134,80);
    glBegin(GL_POLYGON);
    //glColor3f(0.3f,0.3f,0.3f);
    //glColor3f(0.72f, 0.25f, 0.05f);
    glVertex2f(14,39);
    glVertex2f(22,39);
    glVertex2f(22,55);
    glVertex2f(14,55);
    glEnd();
    glBegin(GL_POLYGON);
    //glColor3f(0.88f,0.52f,0.31f);//rgb
    glColor3f(0.0f,0.0f,0.0f);
    glVertex2f(43,48);
    glVertex2f(53,48);
    glVertex2f(50,52);
    glVertex2f(40,52);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.88f,0.52f,0.31f);//rgb2
    glVertex2f(37,39);
    glVertex2f(43,39);
    glVertex2f(43,48);
    glVertex2f(37,48);
    glEnd();
    glBegin(GL_POLYGON);
    //glColor3f(0.4f,0.4f,0.4f);//rgb3
    glColor3f(0.0f,0.0f,0.0f);
    glVertex2f(31,39);
    glVertex2f(37,39);
    glVertex2f(37,45);
    glVertex2f(31,45);
    glEnd();
    glBegin(GL_TRIANGLES);
    //glColor3f(0.4f,0.4f,0.4f);//rgb3
    glColor3f(0.0f,0.0f,0.0f);
    glColor3ub(122,0,19);
    //glColor3ub(128,128,128);
    glVertex2f(49,72);
    glVertex2f(49,62);
    glVertex2f(58,62);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.6f,0.6f,0.6f);//rgb4
    glVertex2f(43,37);
    glVertex2f(53,37);
    glVertex2f(53,48);
    glVertex2f(43,48);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.0f,0.0f,0.0f);
    glVertex2f(23,39);
    glVertex2f(25,39);
    glVertex2f(25,44);
    glVertex2f(23,44);
    glEnd();
    glColor3f(1.0f,1.0f,1.0f);//white
    glBegin(GL_LINES);
    glVertex2f(23,39);
    glVertex2f(25,39);
    glEnd();
    glColor3f(1.0f,1.0f,1.0f);//white
    glBegin(GL_LINES);
    glVertex2f(23,39);
    glVertex2f(23,44);
    glEnd();
    glColor3f(1.0f,1.0f,1.0f);//white
    glBegin(GL_LINES);
    glVertex2f(25,39);
    glVertex2f(25,44);
    glEnd();
    glColor3f(1.0f,1.0f,1.0f);//white
    glBegin(GL_LINES);
    glVertex2f(23,44);
    glVertex2f(25,44);
    glEnd();
    glColor3f(1.0f,1.0f,1.0f);//white
    glBegin(GL_LINES);
    glVertex2f(48,52);
    glVertex2f(49,55);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(255,253,208);//cr
    glVertex2f(42,52);
    glVertex2f(43,52);
    glVertex2f(45,55);
    glVertex2f(44,55);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(255,253,208);//cr
    glVertex2f(39,52);
    glVertex2f(42,48);
    glVertex2f(43,48);
    glVertex2f(40,52);
    glBegin(GL_POLYGON);
    glColor3ub(255,253,208);//cr
    glVertex2f(39,51);
    glVertex2f(37,48);
    glVertex2f(38,48);
    glVertex2f(40,51);
    glEnd();
    glBegin(GL_TRIANGLES);
    //glColor3ub(  239,136,190);//pink
    glColor3ub(125,0,19);
    glVertex2f(16,65);
    glVertex2f(13,55);
    glVertex2f(24,55);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(255,253,208);//cr
    glVertex2f(31,45);
    glVertex2f(31,46);
    glVertex2f(24,55);
    glVertex2f(23,55);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(255,253,208);//cr
    glVertex2f(31,45);
    glVertex2f(37,47);
    glVertex2f(37,45);
    glVertex2f(31,46);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.2f,0.2f,0.2f);
    glVertex2f(63,48);
    glVertex2f(65,53);
    glVertex2f(61,53);
    glVertex2f(59,51);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.2f,0.2f,0.2f);
    glVertex2f(64,40);
    glVertex2f(68,40);
    glVertex2f(68,48);
    glVertex2f(64,48);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.4f,0.4f,0.4f);
    glVertex2f(61,40);
    glVertex2f(64,40);
    glVertex2f(64,48);
    glVertex2f(61,48);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.96f,0.96f,0.86f);
    glVertex2f(58,40);
    glVertex2f(61,40);
    glVertex2f(61,48);
    glVertex2f(58,48);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.545f,0.27f,0.07f);//brk clr
    glVertex2f(53,48);
    glVertex2f(53,40);
    glVertex2f(58,40);
    glVertex2f(58,62);
    glVertex2f(49,62);
    glVertex2f(49,52);
    glVertex2f(51,52);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.2f,0.2f,0.02f);
    //glColor3f(0.545f,0.27f,0.07f);
    glVertex2f(31,46);
    glVertex2f(37,46);
    glVertex2f(37,48);
    glVertex2f(40,52);
    glVertex2f(42,54);
    glVertex2f(43,55);
    glVertex2f(38,55);
    glVertex2f(37,55);
    glEnd();
    glBegin(GL_POLYGON);
    //glColor3f(0.2f,0.2f,0.02f);//blk
    //glColor3f(0.545f,0.27f,0.07f);
    glColor3ub(128,0,0);
    glVertex2f(45,55);
    glVertex2f(46,52);
    glVertex2f(49,52);
    glVertex2f(49,62);
    glVertex2f(38,62);
    glVertex2f(38,55);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.2f,0.2f,0.02f);
    glVertex2f(3,37);
    glVertex2f(68,37);
    glVertex2f(68,38);
    glVertex2f(3,38);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(1.0,1.0f,1.0f);
    glVertex2f(26,40);
    glVertex2f(30,40);
    glVertex2f(30,45);
    glVertex2f(26,45);
    glEnd();
    //glColor3ub(255,253,208);//cr
    glBegin(GL_POLYGON);
    glColor3f(0.0,0.0f,0.0f);
    glVertex2f(27,41);
    glVertex2f(29,41);
    glVertex2f(29,44);
    glVertex2f(27,44);
    glEnd();
    glColor3ub(255,253,208);//cr
    glBegin(GL_LINES);
    glVertex2f(28,44);
    glVertex2f(28,41);
    glVertex2f(27,42);
    glVertex2f(29,42);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.2f,0.2f,0.02f);
    glVertex2f(42,55);
    glVertex2f(40,52);
    glVertex2f(42,52);
    glVertex2f(44,55);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(178,34,34);
    glVertex2f(3,38);
    glVertex2f(43,38);
    glVertex2f(43,39);
    glVertex2f(3,39);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.72f, 0.25f, 0.05f);
    glVertex2f(53,38);
    glVertex2f(68,38);
    glVertex2f(68,39);
    glVertex2f(53,39);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.11f, 0.11f, 0.11f);
    glVertex2f(53,39);
    glVertex2f(68,39);
    glVertex2f(68,40);
    glVertex2f(53,40);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3ub(128,0,0);//dark red
    glVertex2f(3,39);
    glVertex2f(14,39);
    glVertex2f(14,55);
    glVertex2f(6,55);
    glVertex2f(3,49);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.11f, 0.11f, 0.11f);
    glVertex2f(23,45);
    glVertex2f(25,45);
    glVertex2f(25,52);
    glVertex2f(23,52);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//white
    glBegin(GL_LINES);
    glVertex2f(23,45);
    glVertex2f(25,45);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//white
    glBegin(GL_LINES);
    glVertex2f(25,45);
    glVertex2f(25,52);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//white
    glBegin(GL_LINES);
    glVertex2f(23,52);
    glVertex2f(25,52);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);//white
    glBegin(GL_LINES);
    glVertex2f(23,45);
    glVertex2f(23,52);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.11f, 0.11f, 0.11f);//dark gray
    glVertex2f(16,39);
    glVertex2f(21,39);
    glVertex2f(21,44);
    glVertex2f(16,44);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(21,39);
    glVertex2f(21,44);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(21,39);
    glVertex2f(16,39);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(21,44);
    glVertex2f(16,44);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(16,39);
    glVertex2f(16,44);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.11f, 0.11f, 0.11f);//dark gray
    glVertex2f(16,48);
    glVertex2f(21,48);
    glVertex2f(21,53);
    glVertex2f(16,53);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(16,48);
    glVertex2f(21,48);
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(21,48);
    glVertex2f(21,53);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(21,53);
    glVertex2f(16,53);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(16,53);
    glVertex2f(16,48);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.11f, 0.11f, 0.11f);//dark gray
    glVertex2f(7,47);
    glVertex2f(12,47);
    glVertex2f(12,53);
    glVertex2f(7,53);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(7,47);
    glVertex2f(12,47);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(12,47);
    glVertex2f(12,53);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(12,53);
    glVertex2f(7,53);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(7,53);
    glVertex2f(7,47);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.11f, 0.11f, 0.11f);//dark gray
    glVertex2f(7,39);
    glVertex2f(12,39);
    glVertex2f(12,44);
    glVertex2f(7,44);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(7,39);
    glVertex2f(12,39);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(7,44);
    glVertex2f(12,44);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(7,39);
    glVertex2f(7,44);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINES);
    glVertex2f(12,44);
    glVertex2f(12,39);
    glEnd();
    glBegin(GL_POLYGON);
    glColor3f(0.0f, 0.0f, 0.0f);//dark gray
    glVertex2f(51,53);
    glVertex2f(56,53);
    glVertex2f(56,59);
    glVertex2f(51,59);
    glEnd();
    glColor3f(1.0f, 1.0f, 1.0f); // white
    glBegin(GL_LINES);
    // Bottom
    glVertex2f(51,53);
    glVertex2f(56,53);
    // Right
    glVertex2f(56,53);
    glVertex2f(56,59);
    // Top
    glVertex2f(56,59);
    glVertex2f(51,59);
    // Left
    glVertex2f(51,59);
    glVertex2f(51,53);
    glEnd();
    //homeline
    glColor3f(1.0f,1.0f,1.0f); // white
    glBegin(GL_LINES);
    glVertex2f(38,62);
    glVertex2f(58,62);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(38,61);
    glVertex2f(58,61);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(38,60);
    glVertex2f(58,60);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(38,59);
    glVertex2f(58,59);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(38,58);
    glVertex2f(52,58);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(38,57);
    glVertex2f(52,57);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(38,56);
    glVertex2f(52,56);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(38,55);
    glVertex2f(52,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(45,55);
    glVertex2f(58,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(46,54);
    glVertex2f(58,54);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(46,53);
    glVertex2f(58,53);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(46,52);
    glVertex2f(58,52);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(49,51);
    glVertex2f(58,51);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(49,50);
    glVertex2f(58,50);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(50,49);
    glVertex2f(58,49);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(51,48);
    glVertex2f(58,48);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(53,47);
    glVertex2f(58,47);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(53,46);
    glVertex2f(58,46);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(53,45);
    glVertex2f(58,45);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(53,44);
    glVertex2f(58,44);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(53,43);
    glVertex2f(58,43);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(53,42);
    glVertex2f(58,42);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(53,41);
    glVertex2f(58,41);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(53,40);
    glVertex2f(58,40);
    glEnd();
    //homeline2
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(39,62);
    glVertex2f(39,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(40,62);
    glVertex2f(40,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(41,62);
    glVertex2f(41,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(42,62);
    glVertex2f(42,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(43,62);
    glVertex2f(43,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(44,62);
    glVertex2f(44,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(45,62);
    glVertex2f(45,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(46,62);
    glVertex2f(46,52);//////
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(47,62);
    glVertex2f(47,52);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(48,62);
    glVertex2f(48,52);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(49,62);
    glVertex2f(49,52);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(50,62);
    glVertex2f(50,50);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(51,62);
    glVertex2f(51,48);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(57,62);
    glVertex2f(57,40);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(56,55);
    glVertex2f(56,40);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(56,62);
    glVertex2f(56,59);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(55,62);
    glVertex2f(55,59);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(54,62);
    glVertex2f(54,59);
    glEnd();
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(53,62);
    glVertex2f(53,59);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(52,62);
    glVertex2f(52,59);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(54,55);
    glVertex2f(54,40);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(55,55);
    glVertex2f(55,40);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(55,55);
    glVertex2f(55,40);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(53,55);
    glVertex2f(53,38);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(52,55);
    glVertex2f(52,48);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(56,58);
    glVertex2f(58,58);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(56,57);
    glVertex2f(58,57);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(56,56);
    glVertex2f(58,56);
    glEnd();
    //ROOF
    glColor3f(0.0f,0.0f,.0f);//white
    glBegin(GL_LINES);
    glVertex2f(38,62);
    glVertex2f(49,72);
    glVertex2f(38,62);
    glVertex2f(58,62);
    glVertex2f(49,72);
    glVertex2f(58,62);
    glVertex2f(41,62);
    glVertex2f(51,70);
    glVertex2f(44,62);
    glVertex2f(53,68);
    glVertex2f(47,62);
    glVertex2f(54,66);
    glVertex2f(51,62);
    glVertex2f(56,64);
    glVertex2f(48,71);
    glVertex2f(56,62);
    glVertex2f(47,70);
    glVertex2f(54,62);
    glVertex2f(46,69);
    glVertex2f(52,62);
    glVertex2f(45,68);
    glVertex2f(50,62);
    glVertex2f(43,67);
    glVertex2f(48,62);
    glVertex2f(41,65);//
    glVertex2f(45,62);
    glVertex2f(40,64);
    glVertex2f(43,62);
    //homep2
    glColor3f(1.0f,1.0f,1.0f);//white
    glBegin(GL_LINES);
    glVertex2f(43,48);
    glVertex2f(53,48);
    glVertex2f(43,47);
    glVertex2f(53,47);
    glVertex2f(43,46);
    glVertex2f(53,46);
    glVertex2f(43,45);
    glVertex2f(53,45);
    glVertex2f(43,44);
    glVertex2f(53,44);
    glVertex2f(43,43);
    glVertex2f(53,43);
    glVertex2f(43,42);
    glVertex2f(53,42);
    glVertex2f(43,41);
    glVertex2f(53,41);
    glVertex2f(43,40);
    glVertex2f(53,40);
    glVertex2f(43,39);
    glVertex2f(53,39);
    glVertex2f(43,48);
    glVertex2f(43,38);
    glVertex2f(44,48);
    glVertex2f(44,38);
    glVertex2f(45,48);
    glVertex2f(45,38);
    glVertex2f(46,48);
    glVertex2f(46,38);
    glVertex2f(47,48);
    glVertex2f(47,38);
    glVertex2f(48,48);
    glVertex2f(48,38);
    glVertex2f(49,48);
    glVertex2f(49,38);
    glVertex2f(50,48);
    glVertex2f(50,38);
    glVertex2f(51,48);
    glVertex2f(51,38);
    glVertex2f(51,48);
    glVertex2f(51,38);
    glVertex2f(52,48);
    glVertex2f(52,38);
    //
    glColor3f(0.0f,0.0f,0.0f);//white
    glBegin(GL_LINES);
    glVertex2f(37,48);
    glVertex2f(37,39);
    glVertex2f(38,48);
    glVertex2f(38,39);
    glVertex2f(39,48);
    glVertex2f(39,39);
    glVertex2f(40,48);
    glVertex2f(40,39);
    glVertex2f(41,48);
    glVertex2f(41,39);
    glVertex2f(42,48);
    glVertex2f(42,39);
    glVertex2f(43,48);
    glVertex2f(43,39);
    glVertex2f(37,48);
    glVertex2f(43,48);
    glVertex2f(37,47);
    glVertex2f(43,47);
    glVertex2f(37,46);
    glVertex2f(43,46);
    glVertex2f(37,45);
    glVertex2f(43,45);
    glVertex2f(37,44);
    glVertex2f(43,44);
    glVertex2f(37,43);
    glVertex2f(43,43);
    glVertex2f(37,42);
    glVertex2f(43,42);
    glVertex2f(37,41);
    glVertex2f(43,41);
    glVertex2f(37,40);
    glVertex2f(43,40);
    glVertex2f(37,39);
    glVertex2f(43,39);
    glEnd();
    //p3
    glColor3f(1.0f,1.0f,1.0f);//white
    glBegin(GL_LINES);
    glVertex2f(37,52);
    glVertex2f(49,52);
    glVertex2f(41,51);
    glVertex2f(50,51);
    glVertex2f(42,50);
    glVertex2f(51,50);
    glVertex2f(43,49);
    glVertex2f(52,49);
    //1
    glVertex2f(40,52);
    glVertex2f(43,48);
    glVertex2f(41,52);
    glVertex2f(44,48);
    glVertex2f(42,52);
    glVertex2f(46,48);
    glVertex2f(44,52);
    glVertex2f(48,48);
    glVertex2f(46,52);
    glVertex2f(50,48);
    glEnd();
    //home1line
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(7,56);
    glVertex2f(23,56);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(9,58);
    glVertex2f(21,58);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(11,60);
    glVertex2f(20,60);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(13,62);
    glVertex2f(18,62);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(14,63);
    glVertex2f(17,63);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(24,55);
    glVertex2f(16,65);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(16,65);
    glVertex2f(6,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(14,63);
    glVertex2f(19,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(13,62);
    glVertex2f(17,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(12,61);
    glVertex2f(15,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(11,60);
    glVertex2f(14,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(10,59);
    glVertex2f(13,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(8,57);
    glVertex2f(10,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(9,58);
    glVertex2f(11,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(7,56);
    glVertex2f(8,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(17,63);
    glVertex2f(23,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(15,64);
    glVertex2f(21,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(15,64);
    glVertex2f(17,64);
    glEnd();
    //PLINE
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(24,55);
    glVertex2f(45,55);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(25,54);
    glVertex2f(43,54);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(26,52);
    glVertex2f(41,52);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(27,51);
    glVertex2f(39,51);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(29,49);
    glVertex2f(38,49);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(30,48);
    glVertex2f(37,48);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(31,47);
    glVertex2f(37,47);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(31,46);
    glVertex2f(37,46);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(24,55);
    glVertex2f(31,46);
    glEnd();
    glColor3f(0.0f,0.0f,0.0f); // blk
    glBegin(GL_LINES);
    glVertex2f(25,55);
    glVertex2f(32,46);
    glVertex2f(27,55);
    glVertex2f(34,46);
    glVertex2f(29,55);
    glVertex2f(36,46);
    glVertex2f(31,55);
    glVertex2f(37,47);
    glVertex2f(33,55);
    glVertex2f(38,49);
    glVertex2f(35,55);
    glVertex2f(39,51);
    glVertex2f(37,55);
    glVertex2f(40,52);
    glVertex2f(39,55);
    glVertex2f(42,52);
    glVertex2f(41,55);
    glVertex2f(43,53);
    glVertex2f(44,55);
    glVertex2f(42,52);
    glEnd();
    //
    glColor3f(1.0f,1.0f,1.0f); //
    glBegin(GL_LINES);
    glVertex2f(31,45);
    glVertex2f(37,45);
    glVertex2f(31,45);
    glVertex2f(31,39);
    glVertex2f(32,45);
    glVertex2f(32,39);
    glVertex2f(33,45);
    glVertex2f(33,39);
    glVertex2f(34,45);
    glVertex2f(34,39);
    glVertex2f(35,45);
    glVertex2f(35,39);
    glVertex2f(36,45);
    glVertex2f(36,39);
    glVertex2f(37,45);
    glVertex2f(37,39);
    glVertex2f(31,44);
    glVertex2f(37,44);
    glVertex2f(31,43);
    glVertex2f(37,43);
    glVertex2f(31,42);
    glVertex2f(37,42);
    glVertex2f(31,41);
    glVertex2f(37,41);
    glVertex2f(31,40);
    glVertex2f(37,40);
    glVertex2f(31,39);
    glVertex2f(37,39);
    glEnd();
    glColor3ub(255,253,208);//cr
    glBegin(GL_POLYGON);
    glVertex2i(49,52);
    glVertex2i(52,48);
    glVertex2i(53,48);
    glVertex2i(50,52);
    glEnd();
}

// Function to draw the clouds
void ndrawClouds() {
    glColor3f(1.0f, 1.0f, 1.0f);
    nCircle(cloud1X, 71.0f, 2.0f);
    nCircle(cloud1X + 1.0f, 70.0f, 2.0f);
    nCircle(cloud1X - 1.0f, 74.0f, 2.0f);
    nCircle(cloud1X + 2.0f, 74.0f, 2.0f);
    nCircle(cloud1X - 1.0f, 70.0f, 2.0f);
    nCircle(cloud1X - 3.0f, 72.0f, 2.0f);
    nCircle(cloud1X + 3.0f, 71.0f, 2.0f);

    glColor3f(1.0f, 1.0f, 1.0f);
    nCircle(cloud2X, 79.0f, 3.0f);
    nCircle(cloud2X - 4.0f, 79.0f, 2.0f);
   nCircle(cloud2X - 7.0f, 79.0f, 2.0f);
    nCircle(cloud2X + 3.0f, 79.0f, 2.0f);
}

// Function to draw the sun
void ndrawSun() {
    // Change sun color based on position (sunset/sunrise effect)
    if (sunYPosition > 70.0f) {
        glColor3f(1.0f, 1.0f, 0.0f); // Yellow at high position
    } else if (sunYPosition > 60.0f) {
        glColor3f(1.0f, 0.8f, 0.0f); // Orange-yellow
    } else if (sunYPosition > 50.0f) {
        glColor3f(1.0f, 0.6f, 0.0f); // Orange
    } else if (sunYPosition > 40.0f) {
        glColor3f(1.0f, 0.4f, 0.0f); // Red-orange
    } else {
        glColor3f(1.0f, 0.2f, 0.0f); // Red at low position
    }
   nCircle(sunXPosition, sunYPosition, 3.0f);
}

// Initialization function
void init() {
    // Set up 2D orthographic viewing region
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 70.0, 0.0, 80.0);
    // Initialize random seed for cloud movement variation
    srand(time(NULL));
}

// Update function for animation logic
void update(int value) {
    // Update sun position
    sunYPosition += 0.05f * sunDirection;
    // Change sun direction when it reaches certain points
    if (sunYPosition > 78.0f) {
        sunDirection = -1; // Start setting
    } else if (sunYPosition < 30.0f) {
        sunDirection = 1; // Start rising
    }
    // Update cloud position
    cloud1X += 0.03f;
    cloud2X += 0.02f;
    if (cloud1X > 80.0f) cloud1X = -10.0f;
    if (cloud2X > 80.0f) cloud2X = -15.0f;
    // Redraw
    glutPostRedisplay();
    // Set next update
    glutTimerFunc(animationSpeed, update, 0);
}

// Display callback handler
void display() {
    glClearColor(0.6f, 0.8f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw all components by calling their respective functions
    ndrawLandscape();
    ndrawHouse();
    ndrawSun();
    ndrawClouds();

    glFlush(); // Render now
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitWindowSize(1400, 800);
    glutInitWindowPosition(70, 80);
    glutCreateWindow("2D Scene with Animation");
    init();
    glutDisplayFunc(display);
    glutTimerFunc(animationSpeed, update, 0);
    glutMainLoop();
    return 0;
}
