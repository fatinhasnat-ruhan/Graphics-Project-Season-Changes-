#include <iostream>
#include <GL/gl.h>
#include <GL/glut.h>
#include <windows.h>
#include <math.h>
#include <stdlib.h>
using namespace std;

float sunY = 75.0f;   // Sun in Y axis
bool showSun = true;
bool isDay = true;
void circle(float radius, float xc, float yc, float r, float g, float b)
{
    glBegin(GL_POLYGON);
	for(int i=0;i<200;i++)
        {
            glColor3ub(r,g,b);
            float pi=3.1416;
            float A=(i*2*pi)/200;
            float rr=radius;
            float x = rr * cos(A);
            float y = rr * sin(A);
            glVertex2f(x+xc,y+yc);
        }
	glEnd();
}


//tree1
void ttree1()
{
    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);//wood
    glVertex2f(6,15);
    glVertex2f(6,28);
    glVertex2f(8,28);
    glVertex2f(8,15);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(46, 125, 50);//lower green part
    glVertex2f(1,28);
    glVertex2f(13,28);
    glVertex2f(10.5,33);
    glVertex2f(3.5,33);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(46, 125, 50);//lower green part
    glVertex2f(1,28);
    glVertex2f(3,27);
    glVertex2f(5,28);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(46, 125, 50);//lower green part
    glVertex2f(5,28);
    glVertex2f(7,27);
    glVertex2f(9,28);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(46, 125, 50);//lower green part
    glVertex2f(9,28);
    glVertex2f(11,27);
    glVertex2f(13,28);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(56, 142, 60);//middle green part
    glVertex2f(3,33);
    glVertex2f(11,33);
    glVertex2f(8.5,37);
    glVertex2f(5.5,37);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(56, 142, 60);//middle green part
    glVertex2f(3,33);
    glVertex2f(5,32);
    glVertex2f(7,33);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(56, 142, 60);//middle green part
    glVertex2f(7,33);
    glVertex2f(9,32);
    glVertex2f(11,33);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(67, 160, 71);//upper green part
    glVertex2f(5,37);
    glVertex2f(9,37);
    glVertex2f(7,42);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(67, 160, 71);//upper green part
    glVertex2f(5,37);
    glVertex2f(7,36);
    glVertex2f(9,37);
    glEnd();
}

//tree2
void ttree2()
{
    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);//wood
    glVertex2f(62,15);
    glVertex2f(62,28);
    glVertex2f(64,28);
    glVertex2f(64,15);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(46, 125, 50);//lower green part
    glVertex2f(57,28);
    glVertex2f(69,28);
    glVertex2f(66.5,33);
    glVertex2f(59.5,33);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(46, 125, 50);//lower green part
    glVertex2f(57,28);
    glVertex2f(59,27);
    glVertex2f(61,28);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(46, 125, 50);//lower green part
    glVertex2f(61,28);
    glVertex2f(63,27);
    glVertex2f(65,28);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(46, 125, 50);//lower green part
    glVertex2f(65,28);
    glVertex2f(67,27);
    glVertex2f(69,28);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(56, 142, 60);//middle green part
    glVertex2f(59,33);
    glVertex2f(67,33);
    glVertex2f(64.5,37);
    glVertex2f(61.5,37);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(56, 142, 60);//middle green part
    glVertex2f(59,33);
    glVertex2f(61,32);
    glVertex2f(63,33);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(56, 142, 60);//middle green part
    glVertex2f(63,33);
    glVertex2f(65,32);
    glVertex2f(67,33);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(67, 160, 71);//upper green part
    glVertex2f(61,37);
    glVertex2f(65,37);
    glVertex2f(63,42);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(67, 160, 71);//upper green part
    glVertex2f(61,37);
    glVertex2f(63,36);
    glVertex2f(65,37);
    glEnd();
}

//hill
void thill()
{
    glBegin(GL_POLYGON);
    glColor3ub(25, 111, 61);

    glVertex2f(0,50);
    glVertex2f(70,50);
    glVertex2f(70,56);
    glVertex2f(0,53);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(25, 111, 61);
    glVertex2f(0,53);
    glVertex2f(3,58);
    glVertex2f(10,50);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(25, 111, 61);
    glVertex2f(2,50);
    glVertex2f(9,65);
    glVertex2f(15,50);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(25, 111, 61);
    glVertex2f(10,50);
    glVertex2f(18,59);
    glVertex2f(25,50);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(25, 111, 61);
    glVertex2f(17,50);
    glVertex2f(27,65);
    glVertex2f(38,50);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(25, 111, 61);
    glVertex2f(32,55);
    glVertex2f(36.5,59);
    glVertex2f(43,50);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(25, 111, 61);
    glVertex2f(32,50);
    glVertex2f(41,57);
    glVertex2f(53,50);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(25, 111, 61);
    glVertex2f(38,50);
    glVertex2f(51,64);
    glVertex2f(65,50);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(25, 111, 61);
    glVertex2f(59,55);
    glVertex2f(62,58);
    glVertex2f(66,50);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(25, 111, 61);
    glVertex2f(60,50);
    glVertex2f(68,64);
    glVertex2f(72,50);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(25, 111, 61);
    glVertex2f(0,45);
    glVertex2f(0,50);
    glVertex2f(70,50);
    glVertex2f(70,45);
    glEnd();
}

//Grass ->  replaced with grass strip (y = 0..15)
void tgrass1()
{
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 255);
    glVertex2f(0,0);
    glVertex2f(70,0);
    glVertex2f(70,15);
    glVertex2f(0,15);
    glEnd();
}

//soil
void tsoil()
{
    glBegin(GL_POLYGON);
    glColor3ub(189, 189, 189);
    glVertex2f(0,37);
    glVertex2f(70,37);
    glVertex2f(70,45);
    glVertex2f(0,45);
    glEnd();
}
//grass (unchanged: y = 15..48)
void tgrass()
{
    glBegin(GL_POLYGON);
    glColor3ub(124, 179, 66);
    glVertex2f(0,15);
    glVertex2f(70,15);
    glVertex2f(70,48);
    glVertex2f(0,48);
    glEnd();
}

//house
void thouse()
{
//first angle
    glBegin(GL_POLYGON);
    glColor3ub(231, 76, 60);
    glVertex2f(37,22);
    glVertex2f(45,21);
    glVertex2f(45,28);
    glVertex2f(41.5,32.1);
    glVertex2f(37,26);
    glEnd();

//second angle
    glBegin(GL_POLYGON);
    glColor3ub(192, 57, 43);
    glVertex2f(45,21);
    glVertex2f(57,21);
    glVertex2f(57,27);
    glVertex2f(45,27);
    glEnd();

//third angle
    glBegin(GL_POLYGON);
    glColor3ub(248, 196, 113);
    glVertex2f(45,28);
    glVertex2f(58,28);
    glVertex2f(54.95,33);
    glVertex2f(40.7,33);
    glEnd();

//forth angle
    glBegin(GL_POLYGON);
    glColor3ub(110, 44, 0);
    glVertex2f(45,27);
    glVertex2f(58,27);
    glVertex2f(58,28);
    glVertex2f(45,28);
    glEnd();

//five angle
    glBegin(GL_POLYGON);
    glColor3ub(110, 44, 0);
    glVertex2f(36,26);
    glVertex2f(37.0787043899825,25.9731640128278);
    glVertex2f(41.629797523855,32.1741453571701);
    glVertex2f(41.1768604103904,32.8859036783288);
    glEnd();

//five angle
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 255);
    glVertex2f(35,26);
    glVertex2f(36,26);
    glVertex2f(41.18027090,33);
    glVertex2f(41.078946447906,34);
    glEnd();

//six angle
    glBegin(GL_POLYGON);
    glColor3ub(255, 255, 255);
    glVertex2f(41,33);
    glVertex2f(55,33);
    glVertex2f(54.5,34);
    glVertex2f(41,34);
    glEnd();

//seven angle
    glBegin(GL_POLYGON);
    glColor3ub(100, 30, 22);
    glVertex2f(36.5,21.5);
    glVertex2f(45,20);
    glVertex2f(45,21);
    glVertex2f(36.5,22.5);
    glEnd();

//ground angle
    glBegin(GL_POLYGON);
    glColor3ub(100, 30, 22);
    glVertex2f(45,20);
    glVertex2f(58,20);
    glVertex2f(58,21);
    glVertex2f(45,21);
    glEnd();

//ground angle2
    glBegin(GL_POLYGON);
    glColor3ub(231, 76, 60);
    glVertex2f(51.6,31.2);
    glVertex2f(53.2,30.2);
    glVertex2f(53.2,35.2);
    glVertex2f(51.6,35.2);
    glEnd();

//smoke house
    glBegin(GL_POLYGON);
    glColor3ub(123, 36, 28);
    glVertex2f(51,35);
    glVertex2f(53.8,35);
    glVertex2f(53.8,36.3);
    glVertex2f(51,36.3);
    glEnd();

//door
    glBegin(GL_POLYGON);
    glColor3ub(118, 68, 138);
    glVertex2f(40,21.8);
    glVertex2f(42,21.5);
    glVertex2f(42,27.5);
    glVertex2f(40,28);
    glEnd();

//window1
    glBegin(GL_POLYGON);

    glColor3ub(255, 255, 102);
    glVertex2f(38,24);
    glVertex2f(39,24);
    glVertex2f(39,26);
    glVertex2f(38,26);
    glEnd();

//window2
    glBegin(GL_POLYGON);

    glColor3ub(255, 255, 102);
    glVertex2f(43,23.8);
    glVertex2f(44,23.8);
    glVertex2f(44,26);
    glVertex2f(43,26);
    glEnd();

//window3
    glBegin(GL_POLYGON);

    glColor3ub(255, 255, 102);
    glVertex2f(47,22.6);
    glVertex2f(49,22.6);
    glVertex2f(49,26);
    glVertex2f(47,26);
    glEnd();

//window4
    glBegin(GL_POLYGON);

    glColor3ub(255, 255, 102);
    glVertex2f(53,22.6);
    glVertex2f(55,22.6);
    glVertex2f(55,26);
    glVertex2f(53,26);
    glEnd();

//window line
     glLineWidth(1);
     glBegin(GL_LINES);
     glColor3ub(211,84, 0);
     glVertex2f(48,26);
     glVertex2f(48,22.6);

     glVertex2f(47,23.5);
     glVertex2f(49,23.5);

     glVertex2f(47,24.8);
     glVertex2f(49,24.8);

     glVertex2f(54,26);
     glVertex2f(54,22.6);

     glVertex2f(53,23.5);
     glVertex2f(55,23.5);

     glVertex2f(53,24.8);
     glVertex2f(55,24.8);

     glVertex2f(47,22.5);
     glVertex2f(49,22.5);

     glVertex2f(47,22.6);
     glVertex2f(49,22.6);

     glVertex2f(47,26);
     glVertex2f(49,26);
     glEnd();
}

//house2
void thouse2()
{
//backside
    glBegin(GL_POLYGON);
    glColor3ub(248, 196, 113);
    glVertex2f(24,25);
    glVertex2f(31,24);
    glVertex2f(31,30);
    glVertex2f(27,35.2);
    glVertex2f(24,31);
    glEnd();

//body
    glBegin(GL_POLYGON);
    glColor3ub(245, 176, 65);
    glVertex2f(31,24);
    glVertex2f(45,24);
    glVertex2f(45,30);
    glVertex2f(31,30);
    glEnd();

//roof
    glBegin(GL_POLYGON);
    glColor3ub(211, 84, 0);
    glVertex2f(31,30);
    glVertex2f(45,30);
    glVertex2f(39,35.2);
    glVertex2f(27,35.2);
    glEnd();

//backcorner ice
    glBegin(GL_POLYGON);
    glColor3ub(255,255,255);
    glVertex2f(23,30);
    glVertex2f(24,30);
    glVertex2f(27,35);
    glVertex2f(26.5,35.9);
    glEnd();

//roof ice
    glBegin(GL_POLYGON);
    glColor3ub(255,255,255);
    glVertex2f(26.8,35);
    glVertex2f(39.3,35);
    glVertex2f(38.5,36);
    glVertex2f(26.5,36);
    glEnd();


//window
    glBegin(GL_POLYGON);

    glColor3ub(255, 255, 102);
    glVertex2f(32,26);
    glVertex2f(34,26);
    glVertex2f(34,28);
    glVertex2f(32,28);
    glEnd();

//window line
     glLineWidth(1);
     glBegin(GL_LINES);
     glColor3ub(211,84, 0);
     glVertex2f(33,26);
     glVertex2f(33,28);

     glVertex2f(32,27);
     glVertex2f(34,27);
     glEnd();


}

//rail-line
void trailline()
{
    glLineWidth(6);
    glBegin(GL_LINES);
    glColor3ub(52,73, 94);
    glVertex2f(0,38);
    glVertex2f(70,38);

    glVertex2f(0,44);
    glVertex2f(70,44);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(1,37.5);
    glVertex2f(2,37.5);
    glVertex2f(2,44.5);
    glVertex2f(1,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(4,37.5);
    glVertex2f(5,37.5);
    glVertex2f(5,44.5);
    glVertex2f(4,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(7,37.5);
    glVertex2f(8,37.5);
    glVertex2f(8,44.5);
    glVertex2f(7,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(10,37.5);
    glVertex2f(11,37.5);
    glVertex2f(11,44.5);
    glVertex2f(10,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(13,37.5);
    glVertex2f(14,37.5);
    glVertex2f(14,44.5);
    glVertex2f(13,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(16,37.5);
    glVertex2f(17,37.5);
    glVertex2f(17,44.5);
    glVertex2f(16,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(19,37.5);
    glVertex2f(20,37.5);
    glVertex2f(20,44.5);
    glVertex2f(19,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(22,37.5);
    glVertex2f(23,37.5);
    glVertex2f(23,44.5);
    glVertex2f(22,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(25,37.5);
    glVertex2f(26,37.5);
    glVertex2f(26,44.5);
    glVertex2f(25,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(28,37.5);
    glVertex2f(29,37.5);
    glVertex2f(29,44.5);
    glVertex2f(28,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(31,37.5);
    glVertex2f(32,37.5);
    glVertex2f(32,44.5);
    glVertex2f(31,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(34,37.5);
    glVertex2f(35,37.5);
    glVertex2f(35,44.5);
    glVertex2f(34,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(37,37.5);
    glVertex2f(38,37.5);
    glVertex2f(38,44.5);
    glVertex2f(37,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(40,37.5);
    glVertex2f(41,37.5);
    glVertex2f(41,44.5);
    glVertex2f(40,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(43,37.5);
    glVertex2f(44,37.5);
    glVertex2f(44,44.5);
    glVertex2f(43,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(46,37.5);
    glVertex2f(47,37.5);
    glVertex2f(47,44.5);
    glVertex2f(46,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(49,37.5);
    glVertex2f(50,37.5);
    glVertex2f(50,44.5);
    glVertex2f(49,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(52,37.5);
    glVertex2f(53,37.5);
    glVertex2f(53,44.5);
    glVertex2f(52,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(55,37.5);
    glVertex2f(56,37.5);
    glVertex2f(56,44.5);
    glVertex2f(55,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(58,37.5);
    glVertex2f(59,37.5);
    glVertex2f(59,44.5);
    glVertex2f(58,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(61,37.5);
    glVertex2f(62,37.5);
    glVertex2f(62,44.5);
    glVertex2f(61,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(64,37.5);
    glVertex2f(65,37.5);
    glVertex2f(65,44.5);
    glVertex2f(64,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(67,37.5);
    glVertex2f(68,37.5);
    glVertex2f(68,44.5);
    glVertex2f(67,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(52, 73, 94);
    glVertex2f(70,37.5);
    glVertex2f(71,37.5);
    glVertex2f(71,44.5);
    glVertex2f(70,44.5);
    glEnd();
}
//train
void ttrain()
{
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();

//last bogie
    glBegin(GL_POLYGON);
    glColor3ub(171, 71, 188);
    glVertex2f(49,39);
    glVertex2f(57,39);
    glVertex2f(57,48);
    glVertex2f(49,48);
    glEnd();

//window1
    glBegin(GL_POLYGON);

    glColor3ub(255,255,102);
    glVertex2f(50,43);
    glVertex2f(52,43);
    glVertex2f(52,46);
    glVertex2f(50,46);
    glEnd();

//window2
    glBegin(GL_POLYGON);

    glColor3ub(255,255,102);
    glVertex2f(54,43);
    glVertex2f(56,43);
    glVertex2f(56,46);
    glVertex2f(54,46);
    glEnd();

//last 2nd bogie
    glBegin(GL_POLYGON);
    glColor3ub(255, 235, 59);
    glVertex2f(39,39);
    glVertex2f(47,39);
    glVertex2f(47,48);
    glVertex2f(39,48);
    glEnd();

//window1
    glBegin(GL_POLYGON);

    glColor3ub(255,255,102);
    glVertex2f(40,43);
    glVertex2f(42,43);
    glVertex2f(42,46);
    glVertex2f(40,46);
    glEnd();

//window2
    glBegin(GL_POLYGON);

    glColor3ub(255,255,102);
    glVertex2f(44,43);
    glVertex2f(46,43);
    glVertex2f(46,46);
    glVertex2f(44,46);
    glEnd();

//last 3rd bogie
    glBegin(GL_POLYGON);
    glColor3ub(21, 101, 192);
    glVertex2f(29,39);
    glVertex2f(37,39);
    glVertex2f(37,48);
    glVertex2f(29,48);
    glEnd();

//window1
    glBegin(GL_POLYGON);

    glColor3ub(255,255,102);
    glVertex2f(30,43);
    glVertex2f(32,43);
    glVertex2f(32,46);
    glVertex2f(30,46);
    glEnd();

//window2
    glBegin(GL_POLYGON);

    glColor3ub(255,255,102);
    glVertex2f(34,43);
    glVertex2f(36,43);
    glVertex2f(36,46);
    glVertex2f(34,46);
    glEnd();

//engine
    circle(2.4,18,41.4,229, 57, 53);

//down site of engine
    glBegin(GL_POLYGON);
    glColor3ub(229, 57, 53);
    glVertex2f(17,39);
    glVertex2f(27,39);
    glVertex2f(27,43.5);
    glVertex2f(17,43.5);
    glEnd();


// up side of engine
    glBegin(GL_POLYGON);
    glColor3ub(229, 57, 53);
    glVertex2f(21,43);
    glVertex2f(27,43);
    glVertex2f(27,49);
    glVertex2f(21,49);
    glEnd();

//top of up side
    glBegin(GL_POLYGON);
    glColor3ub(27, 38, 49);
    glVertex2f(20.6,49);
    glVertex2f(27.4,49);
    glVertex2f(27.4,49.7);
    glVertex2f(20.6,49.7);
    glEnd();

//window engine
    glBegin(GL_POLYGON);

    glColor3ub(255,255,102);
    glVertex2f(22,43);
    glVertex2f(26,43);
    glVertex2f(26,48);
    glVertex2f(22,48);
    glEnd();

//window engine lines
    glLineWidth(1.5);
    glBegin(GL_LINES);
    glColor3ub(255, 255, 0);
    glVertex2f(22,43);
    glVertex2f(26,43);

    glVertex2f(26,43);
    glVertex2f(26,48);

    glVertex2f(26,48);
    glVertex2f(22,48);

    glVertex2f(22,48);
    glVertex2f(22,43);
    glEnd();

//connection between bogie
    glLineWidth(12);
    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(27,41);
    glVertex2f(29,41);

    glVertex2f(37,41);
    glVertex2f(39,41);

    glVertex2f(47,41);
    glVertex2f(49,41);
    glEnd();
    glPopMatrix();

;


    glEnd();
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(17, 39);
    glVertex2f(19, 39);
    glEnd();
    glPopMatrix();

//2nd wheel
    glPushMatrix();
    glTranslatef(21.0f, 39.0f, 0.0f); // wheel center
    glTranslatef(-21.0f, -39.0f, 0.0f);

// draw circle for wheel
    glBegin(GL_POLYGON);
    float xOff1 = 21;
    float yOff1 = 39;
    for (int i = 0; i < 300; i++) {
        glColor3ub(0, 0, 0); // black color
        float pi = 3.1416;
        float a = (i * 2 * pi) / 300;
        float r1 = 1.0;  // radius of the wheel
        float x1 = r1* cos(a) + xOff1;
        float y1= r1* sin(a) + yOff1;
        glVertex2f(x1, y1);
    }
    glEnd();
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(20, 39);
    glVertex2f(22, 39);
    glEnd();
    glPopMatrix();

//3rd wheel
    glPushMatrix();
    glTranslatef(24.8f, 39.0f, 0.0f); // wheel center
    glTranslatef(-24.8f, -39.0f, 0.0f);

// draw circle for wheel
    glBegin(GL_POLYGON);
    float xOff2 = 24.8;
    float yOff2 = 39;
    for (int i = 0; i < 300; i++) {
        glColor3ub(0, 0, 0); // black color
        float pi = 3.1416;
        float a = (i * 2 * pi) / 300;
        float r2 = 1.5;  // radius of the wheel
        float x2 = r2* cos(a) + xOff2;
        float y2= r2* sin(a) + yOff2;
        glVertex2f(x2, y2);
    }
    glEnd();
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(23.4, 39);
    glVertex2f(26.2, 39);
    glEnd();
    glPopMatrix();

//4th wheel
    glPushMatrix();
    glTranslatef(31.0f, 39.0f, 0.0f); // wheel center
    glTranslatef(-31.0f, -39.0f, 0.0f);

// draw circle for wheel
    glBegin(GL_POLYGON);
    float xOff3 = 31;
    float yOff3 = 39;
    for (int i = 0; i < 300; i++) {
        glColor3ub(0, 0, 0); // black color
        float pi = 3.1416;
        float a = (i * 2 * pi) / 300;
        float r3 = 1;  // radius of the wheel
        float x3 = r3* cos(a) + xOff3;
        float y3= r3* sin(a) + yOff3;
        glVertex2f(x3, y3);
    }
    glEnd();
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(30, 39);
    glVertex2f(32, 39);
    glEnd();
    glPopMatrix();

//5th wheel
    glPushMatrix();
    glTranslatef(35.0f, 39.0f, 0.0f); // wheel center
    glTranslatef(-35.0f, -39.0f, 0.0f);

// draw circle for wheel
    glBegin(GL_POLYGON);
    float xOff4 = 35;
    float yOff4 = 39;
    for (int i = 0; i < 300; i++) {
        glColor3ub(0, 0, 0); // black color
        float pi = 3.1416;
        float a = (i * 2 * pi) / 300;
        float r4 = 1;  // radius of the wheel
        float x4 = r4* cos(a) + xOff4;
        float y4= r4* sin(a) + yOff4;
        glVertex2f(x4, y4);
    }
    glEnd();
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(34, 39);
    glVertex2f(36, 39);
    glEnd();
    glPopMatrix();

//6th wheel
    glPushMatrix();
    glTranslatef(41.0f, 39.0f, 0.0f); // wheel center
    glTranslatef(-41.0f, -39.0f, 0.0f);

// draw circle for wheel
    glBegin(GL_POLYGON);
    float xOff5 = 41;
    float yOff5 = 39;
    for (int i = 0; i < 300; i++) {
        glColor3ub(0, 0, 0);
        float pi = 3.1416;
        float a = (i * 2 * pi) / 300;
        float r5 = 1;
        float x5 = r5* cos(a) + xOff5;
        float y5= r5* sin(a) + yOff5;
        glVertex2f(x5, y5);
    }
    glEnd();
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(40, 39);
    glVertex2f(42, 39);
    glEnd();
    glPopMatrix();

//7th wheel
    glPushMatrix();
    glTranslatef(45.0f, 39.0f, 0.0f); // wheel center
    glTranslatef(-45.0f, -39.0f, 0.0f);

// draw circle for wheel
    glBegin(GL_POLYGON);
    float xOff6 = 45;
    float yOff6 = 39;
    for (int i = 0; i < 300; i++) {
        glColor3ub(0, 0, 0); // black color
        float pi = 3.1416;
        float a = (i * 2 * pi) / 300;
        float r6 = 1;  // radius of the wheel
        float x6 = r6* cos(a) + xOff6;
        float y6= r6* sin(a) + yOff6;
        glVertex2f(x6, y6);
    }
    glEnd();
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(44, 39);
    glVertex2f(46, 39);
    glEnd();
    glPopMatrix();

//8th wheel
    glPushMatrix();
    glTranslatef(51.0f, 39.0f, 0.0f); // wheel center
    glTranslatef(-51.0f, -39.0f, 0.0f);

// draw circle for wheel
    glBegin(GL_POLYGON);
    float xOff7 = 51;
    float yOff7 = 39;
    for (int i = 0; i < 300; i++) {
        glColor3ub(0, 0, 0); // black color
        float pi = 3.1416;
        float a = (i * 2 * pi) / 300;
        float r7 = 1;
        float x7 = r7* cos(a) + xOff7;
        float y7= r7* sin(a) + yOff7;
        glVertex2f(x7, y7);
    }
    glEnd();
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(50, 39);
    glVertex2f(52, 39);
    glEnd();
    glPopMatrix();

//9th wheel
    glPushMatrix();
    glTranslatef(55.0f, 39.0f, 0.0f); // wheel center
    glTranslatef(-55.0f, -39.0f, 0.0f);

// draw circle for wheel
    glBegin(GL_POLYGON);
    float xOff8 = 55;
    float yOff8 = 39;
    for (int i = 0; i < 300; i++) {
        glColor3ub(0, 0, 0); // black color
        float pi = 3.1416;
        float a = (i * 2 * pi) / 300;
        float r8 = 1;
        float x8 = r8* cos(a) + xOff8;
        float y8= r8* sin(a) + yOff8;
        glVertex2f(x8, y8);
    }
    glEnd();
    glLineWidth(1.0f);
    glBegin(GL_LINES);
    glColor3f(1.0f, 1.0f, 1.0f);
    glVertex2f(54, 39);
    glVertex2f(56, 39);
    glEnd();
    glPopMatrix();
}
//snowman
void tsnowman()
{
//body
    circle(4,17.5,22.5,251,252,252);
//head
    circle(2.2,17.5,28,251,252,252);
//smile
    circle(1.4,17.5,27.7,230,81,0); //orange
    circle(1.7,17.5,28.3,251,252,252); //white

//eye left
    circle(0.3,16.5,28.5,0,0,0);

//eye right
    circle(0.3,18.5,28.5,0,0,0);

//nose
    glBegin(GL_POLYGON);
    glColor3ub(204, 0, 0);
    glVertex2f(17,27.5);
    glVertex2f(17.9,28);
    glVertex2f(17.5,28.5);
    glEnd();

//hand right
    glBegin(GL_POLYGON);
    glColor3ub(204, 0, 0);
    glVertex2f(21,24);
    glVertex2f(22.8,26.2);
    glVertex2f(22,26.2);
    glVertex2f(20.5,25);
    glEnd();

//hand left
    glBegin(GL_POLYGON);
    glColor3ub(204, 0, 0);
    glVertex2f(12,26);
    glVertex2f(14,24);
    glVertex2f(14.5,25);
    glVertex2f(12.8,26.2);
    glEnd();
}
//cloud1
void tcloud1()
{
    glPushMatrix();
    circle(1.3,4,73.8,251,252,252);
    circle(1.3,6,74.8,251,252,252);
    circle(1.3,6,72.8,251,252,252);
    circle(1.3,8,73.8,251,252,252);
    glPopMatrix();
}
//cloud2
void tcloud2()
{
    glPushMatrix();
    circle(1.3,19.6,70,251,252,252);
    circle(1.3,19.6,72,251,252,252);
    circle(1.3,21.4,70,251,252,252);
    circle(1.3,21.4,72,251,252,252);
    circle(1,18.2,71,251,252,252);
    circle(1,22.7,71,251,252,252);
    glPopMatrix();
}
//cloud3
void tcloud3()
{
    glPushMatrix();
    circle(1.3,31,75.8,251,252,252);
    circle(1.3,33,76.8,251,252,252);
    circle(1.3,33,74.8,251,252,252);
    circle(1.3,35,75.8,251,252,252);
    glPopMatrix();
}
//cloud4
void tcloud4()
{
    glPushMatrix();
    circle(1.3,44.6,67,251,252,252);
    circle(1.3,44.6,69,251,252,252);
    circle(1.3,46.4,67,251,252,252);
    circle(1.3,46.4,69,251,252,252);
    circle(1,43.2,68,251,252,252);
    circle(1,47.7,68,251,252,252);
    glPopMatrix();
}
//cloud5
void tcloud5()
{
    glPushMatrix();
    circle(1.3,64,73.8,251,252,252);
    circle(1.3,66,74.8,251,252,252);
    circle(1.3,66,72.8,251,252,252);
    circle(1.3,68,73.8,251,252,252);
    glPopMatrix();
}



//sun
void tdrawSun() {
    glPushMatrix();
    glColor3ub(255, 255, 0); // Yellow
    circle(2.0, 45, sunY, 255, 255, 0);
    glPopMatrix();
}


void handleMouse(int button, int state, int x, int y) {
    if (state == GLUT_DOWN) {
        if (button == GLUT_LEFT_BUTTON) {
            isDay = true;
            showSun = true;
            sunY = 75.0f;
        }
        else if (button == GLUT_RIGHT_BUTTON) {
            isDay = false;
            showSun = false;
        }

        glutPostRedisplay();
    }
}

void drawScene() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
     if (isDay) {
        glClearColor(0.6f, 0.8f, 1.0f, 1.0f); // Light blue for day
    } else {
        glClearColor(0.0f, 0.0f, 0.2f, 1.0f); // Dark for night sky
    }
    if (showSun) tdrawSun();
      if (!isDay) {
    }

    thill();
    tgrass();
    tsoil();
    trailline();
    ttrain();
    ttree1();
    ttree2();
    thouse2();
    thouse();
    tgrass1();
    tsnowman();
    tcloud1();
    tcloud2();
    tcloud3();
    tcloud4();
    tcloud5();

    glutSwapBuffers();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1400, 800);
    glutCreateWindow("WINTER");
    glClearColor(0.6f, 0.8f, 1.0f, 1.0f);  // Light sky blue background
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-0.0, 70.0, -0.0, 80.0);
    glMatrixMode(GL_MODELVIEW);
    glutDisplayFunc(drawScene);
    glutMouseFunc(handleMouse);
    glutMainLoop();
    return 0;
}
