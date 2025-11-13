#include <iostream>
#include <GL/gl.h>
#include <GL/glut.h>
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <mmsystem.h>



#define MAX_SNOWDROPS 1000

using namespace std;
float _angle11= 0.0f;
float _angle12= 0.0f;//train wheel rotate

float _move41 = 0.0f;  //train
float _move44 = 0.0f;  //cloud1
float _move45 = 0.0f;  //cloud2
float _move46 = 0.0f;  //cloud3
float _move47 = 0.0f;  //cloud4
float _move48 = 0.0f;  //cloud5
float _move49 = 0.0f;  //Sun
float _move50 = 0.0f;//chimney smoke

float trainSpeed = 0.0f;//train speed
float sunY = 75.0f;   // Sun in Y axis
float moonY = 50.0f;  // Moon in Y axis

float snowX[MAX_SNOWDROPS];
float snowY[MAX_SNOWDROPS];
int totalSnowdrops = 0;

bool showSun = true;
bool showMoon = false;
bool isDay = true;
bool trainSoundOn = false;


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





void startTrainSound() {
    if (!trainSoundOn) {
        BOOL ok = PlaySound(TEXT("train_16bit.wav"), NULL,
                            SND_ASYNC | SND_LOOP | SND_FILENAME);
        if (ok) {
            trainSoundOn = true;
        } else {
            MessageBox(NULL, TEXT("Failed to play train_16bit.wav.\nCheck path and WAV format (PCM 16-bit)."),
                       TEXT("PlaySound error"), MB_OK | MB_ICONWARNING);
        }
    }
}



void stopTrainSound() {
    if (trainSoundOn) {
        PlaySound(NULL, 0, 0);
        trainSoundOn = false;
    }
}




//fence
void tfence()
{
    glBegin(GL_POLYGON);
    glColor3ub(175, 96, 26);
    glVertex2f(57,24);
    glVertex2f(57,25);
    glVertex2f(70,25);
    glVertex2f(70,24);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(57,22);
    glVertex2f(57,21);
    glVertex2f(70,21);
    glVertex2f(70,22);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(57,18);
    glVertex2f(57,19);
    glVertex2f(70,19);
    glVertex2f(70,18);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(59,15);
    glVertex2f(59,26);
    glVertex2f(60,26);
    glVertex2f(60,15);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(66,15);
    glVertex2f(66,26);
    glVertex2f(67,26);
    glVertex2f(67,15);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(69,15);
    glVertex2f(69,26);
    glVertex2f(70,26);
    glVertex2f(70,15);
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

void tgrass1()
{
    // main base strip
    glBegin(GL_POLYGON);
    glColor3ub(124, 179, 66); // grass green
    glVertex2f(0,0);
    glVertex2f(70,0);
    glVertex2f(70,15);
    glVertex2f(0,15);
    glEnd();


    // small random grass tufts (dark green)
    glLineWidth(2.0f);
    glColor3ub(46, 125, 50);
    glBegin(GL_LINES);
    for (float x = 2; x <= 68; x += 4) {
        glVertex2f(x, 0.0f);     glVertex2f(x-0.5f, 2.0f);
        glVertex2f(x, 0.0f);     glVertex2f(x+0.5f, 2.5f);
        glVertex2f(x+0.3f, 0.0f);glVertex2f(x+0.1f, 1.8f);
    }
    glEnd();

    // stones (small gray rocks)
    glBegin(GL_POLYGON);
    glColor3ub(120, 120, 120);
    glVertex2f(20,3); glVertex2f(21,4);
    glVertex2f(22,4); glVertex2f(22.5,3);
    glVertex2f(21.5,2.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(100, 100, 100);
    glVertex2f(40,2); glVertex2f(41,3);
    glVertex2f(42,3); glVertex2f(42.5,2);
    glVertex2f(41.5,1.5);
    glEnd();

    // flowers (keep low; winterে একটু কম দেখাও)
    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glColor3ub(27, 94, 32);
    glVertex2f(30,0); glVertex2f(30,4);
    glEnd();
    circle(0.45, 30, 4.5, 255, 99, 132);
    circle(0.45, 29.6, 4.1, 255, 99, 132);
    circle(0.45, 30.4, 4.1, 255, 99, 132);
    circle(0.35, 30, 4.2, 255, 215, 0);

    glBegin(GL_LINES);
    glColor3ub(27, 94, 32);
    glVertex2f(36,0); glVertex2f(36,3.5);
    glEnd();
    circle(0.35, 36,   4.0,  54, 162, 235);
    circle(0.35, 35.6, 3.7,  54, 162, 235);
    circle(0.35, 36.4, 3.7,  54, 162, 235);
    circle(0.28, 36,   3.85, 255, 215, 0);

    //  Snow clumps
    circle(1.2, 15,  2.2, 240,243,244);
    circle(0.9,  62, 3.2, 240,243,244);
    circle(0.8,  26, 1.6, 245,247,248);
    circle(1.0,  52, 2.0, 245,247,248);

    //  Icicles
    glBegin(GL_TRIANGLES);
    glColor3ub(230, 240, 255);
    // left cluster
    glVertex2f(8.0f,  15.0f); glVertex2f(8.4f, 15.0f); glVertex2f(8.2f, 13.8f);
    glVertex2f(9.1f,  15.0f); glVertex2f(9.4f, 15.0f); glVertex2f(9.25f, 14.1f);
    glVertex2f(10.0f, 15.0f); glVertex2f(10.3f,15.0f); glVertex2f(10.15f,14.0f);
    // right cluster
    glVertex2f(58.0f, 15.0f); glVertex2f(58.3f,15.0f); glVertex2f(58.15f,13.9f);
    glVertex2f(59.0f, 15.0f); glVertex2f(59.4f,15.0f); glVertex2f(59.2f, 14.2f);
    glVertex2f(60.0f, 15.0f); glVertex2f(60.2f,15.0f); glVertex2f(60.1f, 14.0f);
    glEnd();

    // Footprints on snow
    glColor3ub(210, 220, 230);
    circle(0.28, 48.2, 2.0, 210,220,230);
    circle(0.24, 49.0, 1.6, 210,220,230);

    circle(0.28, 49.6, 2.5, 210,220,230);
    circle(0.24, 50.4, 2.1, 210,220,230);

    circle(0.28, 51.0, 3.0, 210,220,230);
    circle(0.24, 51.8, 2.6, 210,220,230);

    // Frozen puddle (
    glBegin(GL_POLYGON);
    glColor3ub(185, 220, 245); // icy blue
    glVertex2f(24.0f, 4.5f);
    glVertex2f(27.0f, 4.0f);
    glVertex2f(30.0f, 4.6f);
    glVertex2f(31.5f, 5.3f);
    glVertex2f(29.8f, 6.0f);
    glVertex2f(27.2f, 6.3f);
    glVertex2f(25.0f, 5.6f);
    glEnd();
    // white rim
    glLineWidth(1.5f);
    glBegin(GL_LINE_LOOP);
    glColor3ub(240, 245, 255);
    glVertex2f(24.0f, 4.5f);
    glVertex2f(27.0f, 4.0f);
    glVertex2f(30.0f, 4.6f);
    glVertex2f(31.5f, 5.3f);
    glVertex2f(29.8f, 6.0f);
    glVertex2f(27.2f, 6.3f);
    glVertex2f(25.0f, 5.6f);
    glEnd();

    // Tree stump
    circle(1.3, 18, 2.0, 101, 67, 33);   // dark brown wood
    circle(1.1, 18, 2.1, 160, 110, 60);  // lighter ring



    // Snow-covered bench


    // (Center bench)
    // seat
    glBegin(GL_POLYGON);
    glColor3ub(139,69,19); // brown
    glVertex2f(25,6); glVertex2f(32,6);
    glVertex2f(32,7); glVertex2f(25,7);
    glEnd();
    // snow on seat
    glBegin(GL_POLYGON);
    glColor3ub(245,245,245);
    glVertex2f(25,7); glVertex2f(32,7);
    glVertex2f(31.8,7.4); glVertex2f(25.2,7.4);
    glEnd();
    // legs
    glBegin(GL_POLYGON);
    glColor3ub(100,50,20);
    glVertex2f(26,5); glVertex2f(27,5);
    glVertex2f(27,6); glVertex2f(26,6);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(30,5); glVertex2f(31,5);
    glVertex2f(31,6); glVertex2f(30,6);
    glEnd();

    // (Left bench)
    // seat
    glBegin(GL_POLYGON);
    glColor3ub(139,69,19);
    glVertex2f(5,6); glVertex2f(12,6);
    glVertex2f(12,7); glVertex2f(5,7);
    glEnd();
    // snow on seat
    glBegin(GL_POLYGON);
    glColor3ub(245,245,245);
    glVertex2f(5,7); glVertex2f(12,7);
    glVertex2f(11.8,7.4); glVertex2f(5.2,7.4);
    glEnd();
    // legs
    glBegin(GL_POLYGON);
    glColor3ub(100,50,20);
    glVertex2f(6,5); glVertex2f(7,5);
    glVertex2f(7,6); glVertex2f(6,6);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(10,5); glVertex2f(11,5);
    glVertex2f(11,6); glVertex2f(10,6);
    glEnd();

    // (Right bench)
    // seat
    glBegin(GL_POLYGON);
    glColor3ub(139,69,19);
    glVertex2f(55,6); glVertex2f(62,6);
    glVertex2f(62,7); glVertex2f(55,7);
    glEnd();
    // snow on seat
    glBegin(GL_POLYGON);
    glColor3ub(245,245,245);
    glVertex2f(55,7); glVertex2f(62,7);
    glVertex2f(61.8,7.4); glVertex2f(55.2,7.4);
    glEnd();
    // legs
    glBegin(GL_POLYGON);
    glColor3ub(100,50,20);
    glVertex2f(56,5); glVertex2f(57,5);
    glVertex2f(57,6); glVertex2f(56,6);
    glEnd();
    glBegin(GL_POLYGON);
    glVertex2f(60,5); glVertex2f(61,5);
    glVertex2f(61,6); glVertex2f(60,6);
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
    if (isDay)
    glColor3ub(93,173, 226);
   else
    glColor3ub(255, 255, 102);
    glVertex2f(38,24);
    glVertex2f(39,24);
    glVertex2f(39,26);
    glVertex2f(38,26);
    glEnd();

//window2
    glBegin(GL_POLYGON);
    if (isDay)
    glColor3ub(93,173, 226);
   else
    glColor3ub(255, 255, 102);
    glVertex2f(43,23.8);
    glVertex2f(44,23.8);
    glVertex2f(44,26);
    glVertex2f(43,26);
    glEnd();

//window3
    glBegin(GL_POLYGON);
    if (isDay)
    glColor3ub(93,173, 226);
    else
    glColor3ub(255, 255, 102);
    glVertex2f(47,22.6);
    glVertex2f(49,22.6);
    glVertex2f(49,26);
    glVertex2f(47,26);
    glEnd();

//window4
    glBegin(GL_POLYGON);
    if (isDay)
    glColor3ub(93,173, 226);
    else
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
//circle
    if (isDay)
    circle(1.00, 27.5, 30, 93, 173, 226);
   else
    circle(1.00, 27.5, 30, 255, 255, 102); //for night

//window
    glBegin(GL_POLYGON);
    if (isDay)
    glColor3ub(93,173, 226);
   else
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

     //khuti
     glBegin(GL_POLYGON);
     glColor3ub(211, 84, 0);
     glVertex2f(24,24);
     glVertex2f(31,23);
     glVertex2f(31,24);
     glVertex2f(24,25);
     glEnd();

//khuti
    glBegin(GL_POLYGON);
    glColor3ub(211, 84, 0);
    glVertex2f(31,23);
    glVertex2f(38,23);
    glVertex2f(38,24);
    glVertex2f(31,24);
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
    glTranslatef(_move41, 0.0f, 0.0f);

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
    if (isDay)
    glColor3ub(133, 193, 233);
    else
    glColor3ub(255,255,102);
    glVertex2f(50,43);
    glVertex2f(52,43);
    glVertex2f(52,46);
    glVertex2f(50,46);
    glEnd();

//window2
    glBegin(GL_POLYGON);
    if (isDay)
    glColor3ub(133, 193, 233);
    else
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
    if (isDay)
    glColor3ub(133, 193, 233);
    else
    glColor3ub(255,255,102);
    glVertex2f(40,43);
    glVertex2f(42,43);
    glVertex2f(42,46);
    glVertex2f(40,46);
    glEnd();

//window2
    glBegin(GL_POLYGON);
    if (isDay)
    glColor3ub(133, 193, 233);
    else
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
    if (isDay)
    glColor3ub(133, 193, 233);
    else
    glColor3ub(255,255,102);
    glVertex2f(30,43);
    glVertex2f(32,43);
    glVertex2f(32,46);
    glVertex2f(30,46);
    glEnd();

//window2
    glBegin(GL_POLYGON);
    if (isDay)
    glColor3ub(133, 193, 233);
    else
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

//smokey site
    glBegin(GL_POLYGON);
    glColor3ub(229, 57, 53);
    glVertex2f(17,43);
    glVertex2f(19,43);
    glVertex2f(19,46);
    glVertex2f(17,46);
    glEnd();

//top of smokey site
    glBegin(GL_POLYGON);
    glColor3ub(27, 38, 49);
    glVertex2f(16.8,46);
    glVertex2f(19.2,46);
    glVertex2f(19.2,46.7);
    glVertex2f(16.8,46.7);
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
    if (isDay)
    glColor3ub(133, 193, 233);
    else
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

// Rotating First Wheel of Train
    glPushMatrix();
    glTranslatef(_move41, 0.0f, 0.0f); // move train
    glTranslatef(18.0f, 39.0f, 0.0f); // wheel center
    glRotatef(_angle12, 0.0f, 0.0f, 1.0f);
    glTranslatef(-18.0f, -39.0f, 0.0f);

// draw circle for wheel
    glBegin(GL_POLYGON);
    float xOff = 18;
    float yOff = 39;
    for (int i = 0; i < 300; i++) {
        glColor3ub(0, 0, 0); // black color
        float pi = 3.1416;
        float a = (i * 2 * pi) / 300;
        float r = 1.0;  // radius of the wheel
        float x = r * cos(a) + xOff;
        float y = r * sin(a) + yOff;
        glVertex2f(x, y);
    }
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
    glTranslatef(_move41, 0.0f, 0.0f); // move train
    glTranslatef(21.0f, 39.0f, 0.0f); // wheel center
    glRotatef(_angle12, 0.0f, 0.0f, 1.0f);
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
    glTranslatef(_move41, 0.0f, 0.0f); // move train
    glTranslatef(24.8f, 39.0f, 0.0f); // wheel center
    glRotatef(_angle12, 0.0f, 0.0f, 1.0f);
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
    glTranslatef(_move41, 0.0f, 0.0f); // move train
    glTranslatef(31.0f, 39.0f, 0.0f); // wheel center
    glRotatef(_angle12, 0.0f, 0.0f, 1.0f);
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
    glTranslatef(_move41, 0.0f, 0.0f); // move train
    glTranslatef(35.0f, 39.0f, 0.0f); // wheel center
    glRotatef(_angle12, 0.0f, 0.0f, 1.0f);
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
    glTranslatef(_move41, 0.0f, 0.0f); // move train
    glTranslatef(41.0f, 39.0f, 0.0f); // wheel center
    glRotatef(_angle12, 0.0f, 0.0f, 1.0f);
    glTranslatef(-41.0f, -39.0f, 0.0f);

// draw circle for wheel
    glBegin(GL_POLYGON);
    float xOff5 = 41;
    float yOff5 = 39;
    for (int i = 0; i < 300; i++) {
        glColor3ub(0, 0, 0); // black color
        float pi = 3.1416;
        float a = (i * 2 * pi) / 300;
        float r5 = 1;  // radius of the wheel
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
    glTranslatef(_move41, 0.0f, 0.0f); // move train
    glTranslatef(45.0f, 39.0f, 0.0f); // wheel center
    glRotatef(_angle12, 0.0f, 0.0f, 1.0f);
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
    glTranslatef(_move41, 0.0f, 0.0f); // move train
    glTranslatef(51.0f, 39.0f, 0.0f); // wheel center
    glRotatef(_angle12, 0.0f, 0.0f, 1.0f);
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
    glTranslatef(_move41, 0.0f, 0.0f); // move train
    glTranslatef(55.0f, 39.0f, 0.0f); // wheel center
    glRotatef(_angle12, 0.0f, 0.0f, 1.0f);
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
//snow
void tsnow()
{
//Circle1
    circle(2.5,2,16,240,243,244);
//Circle2
    circle(2,5.8,15,240,243,244);
//Circle3
    circle(1.8,8,14.5,240,243,244);
//Circle4
    circle(4,12.5,15,240,243,244);
//Circle5
    circle(4,18.5,16,240,243,244);
//Circle6
    circle(3.5,23.8,15,240,243,244);
//Circle7
    circle(2.5,28.8,15,240,243,244);
//Circle8
    circle(2.5,32.8,15,240,243,244);
//Circle9
    circle(3.5,37.8,15,240,243,244);
//Circle10
    circle(2.8,42.8,15,240,243,244);
//Circle11
    circle(3,47.8,15,240,243,244);
//Circle12
    circle(3.5,52.8,15,240,243,244);
//Circle13
    circle(2.5,57.8,15,240,243,244);
//Circle14
    circle(1.8,61.8,15,240,243,244);
//Circle15
    circle(2.8,65.8,15,240,243,244);
//Circle15
    circle(3.8,70.8,16,240,243,244);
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
    glTranslatef(_move44, 0.0f, 0.0f);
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
    glTranslatef(_move45, 0.0f, 0.0f);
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
    glTranslatef(_move46, 0.0f, 0.0f);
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
    glTranslatef(_move47, 0.0f, 0.0f);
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
    glTranslatef(_move48, 0.0f, 0.0f);
    circle(1.3,64,73.8,251,252,252);
    circle(1.3,66,74.8,251,252,252);
    circle(1.3,66,72.8,251,252,252);
    circle(1.3,68,73.8,251,252,252);
    glPopMatrix();
}
//chimney
void tchimney()
{
    glPushMatrix();
    glTranslatef(0.0f, _move50, 0.0f);
    circle(0.6,52.3,36,251,252,252);
    circle(0.5,52.3,38,251,252,252);
    circle(0.7,52.3,34,251,252,252);
    glPopMatrix();
}
//train chinmey
void ttrainchinmey()
{
    glPushMatrix();
    glTranslatef(_move41, _move50, 0.0f);
    circle(0.8,18,51,251,252,252);
    circle(0.9,18,48,251,252,252);
    circle(1,18,45,251,252,252);
    glPopMatrix();
}
//sun
void tdrawSun() {
    glPushMatrix();
    glColor3ub(255, 255, 0); // Yellow
    circle(2.0, 45, sunY, 255, 255, 0);
    glPopMatrix();
}
//moon
void tdrawMoon() {
    glPushMatrix();
    glColor3ub(230, 230, 250); // Light grayish
    circle(1.5, 45,moonY, 230, 230, 250);
    glPopMatrix();
}
//star
void tStars() {
    glLineWidth(2.0f);
    glColor3ub(255, 255, 255);
    glBegin(GL_LINES);

// Star 1
glVertex2f(1.0, 73.5);
glVertex2f(1.0, 74.5);
glVertex2f(0.7, 74);
glVertex2f(1.3, 74);

//Star 2
glVertex2f(5.0, 76.0);
glVertex2f(5.0, 77.0);
glVertex2f(4.7, 76.5);
glVertex2f(5.3, 76.5);

//Star 3
glVertex2f(9.0, 71.5);
glVertex2f(9.0, 72.5);
glVertex2f(8.7, 72.0);
glVertex2f(9.3, 72.0);

// Star 4
glVertex2f(13.0, 74.0);
glVertex2f(13.0, 75.0);
glVertex2f(12.7, 74.5);
glVertex2f(13.3, 74.5);

//Star 5
glVertex2f(17.0, 72.0);
glVertex2f(17.0, 73.0);
glVertex2f(16.7, 72.5);
glVertex2f(17.3, 72.5);

// Star 6
glVertex2f(21.0, 77.0);
glVertex2f(21.0, 78.0);
glVertex2f(20.7, 77.5);
glVertex2f(21.3, 77.5);

// Star 7
glVertex2f(24.0, 73.0);
glVertex2f(24.0, 74.0);
glVertex2f(23.7, 73.5);
glVertex2f(24.3, 73.5);

// Star 8
glVertex2f(29.0, 70.0);
glVertex2f(29.0, 71.0);
glVertex2f(28.7, 70.5);
glVertex2f(29.3, 70.5);

// Star 9
glVertex2f(33.0, 76.0);
glVertex2f(33.0, 77.0);
glVertex2f(32.7, 76.5);
glVertex2f(33.3, 76.5);

// Star 10
glVertex2f(37.0, 73.0);
glVertex2f(37.0, 74.0);
glVertex2f(36.7, 73.5);
glVertex2f(37.3, 73.5);

// Star 11
glVertex2f(42.0, 74.0);
glVertex2f(42.0, 75.0);
glVertex2f(41.7, 74.5);
glVertex2f(42.3, 74.5);

// Star 12
glVertex2f(45.0, 71.0);
glVertex2f(45.0, 72.0);
glVertex2f(44.7, 71.5);
glVertex2f(45.3, 71.5);

// Star 13
glVertex2f(49.0, 76.0);
glVertex2f(49.0, 77.);
glVertex2f(48.7, 76.5);
glVertex2f(49.3, 76.5);

// Star 14
glVertex2f(53.0, 73.0);
glVertex2f(53.0, 74.0);
glVertex2f(52.7, 73.5);
glVertex2f(53.3, 73.5);

// Star 15
glVertex2f(57.0, 71.0);
glVertex2f(57.0, 72.0);
glVertex2f(56.7, 71.5);
glVertex2f(57.3, 71.5);

// Star 16
glVertex2f(61.0, 75.0);
glVertex2f(61.0, 76.0);
glVertex2f(60.7, 75.5);
glVertex2f(61.3, 75.5);

//Star 17
glVertex2f(65.0, 72.0);
glVertex2f(65.0, 73.0);
glVertex2f(64.7, 72.5);
glVertex2f(65.3, 72.5);

// Star 18
glVertex2f(69.0, 75.0);
glVertex2f(69.0, 76.0);
glVertex2f(68.7, 75.5);
glVertex2f(69.3, 75.5);

// Star 19
glVertex2f(20.0, 68.0);
glVertex2f(20.0, 69.0);
glVertex2f(19.7, 68.5);
glVertex2f(20.3, 68.5);

// Star 20
glVertex2f(40.0, 70.0);
glVertex2f(40.0, 71.0);
glVertex2f(39.7, 70.5);
glVertex2f(40.3, 70.5);

 glEnd();
}
//snowdrop
void tSnowDrop() {
    if (totalSnowdrops < MAX_SNOWDROPS) {
        snowX[totalSnowdrops] = static_cast<float>(rand()) / RAND_MAX * 70.0f;
        snowY[totalSnowdrops] = 80.0f; // Top of the screen
        totalSnowdrops++;
    }
}

void update10(int value) {
    for (int i = 0; i < totalSnowdrops; i++) {
        snowY[i] -= 0.5f;

        if (snowY[i] < 0.0f) { // bottom of the screen
            for (int j = i; j < totalSnowdrops - 1; j++) {
                snowX[j] = snowX[j + 1];
                snowY[j] = snowY[j + 1];
            }
            totalSnowdrops--;
            i--;
        }
    }

    for (int i = 0; i < 3; i++) {
        tSnowDrop();
    }

    glutPostRedisplay();
    glutTimerFunc(10, update10, 0);
}
//snow size
void tSnowfall() {
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(3.0f);
    glBegin(GL_POINTS);
    for (int i = 0; i < totalSnowdrops; i++) {
        glVertex2f(snowX[i], snowY[i]);
    }
    glEnd();
}
void update11(int value) {
    const float BASE_TRAIN_SPEED = -0.08f;
    float currentSpeed = BASE_TRAIN_SPEED + trainSpeed;

    //train movement
    _move41 += currentSpeed;

    // all movment
    _move44 += 0.02f;  // cloud1
    _move45 -= 0.02f;  // cloud2
    _move46 += 0.02f;  // cloud3
    _move47 -= 0.02f;  // cloud4
    _move48 += 0.02f;  // cloud5
    _move49 -= 0.08f;  // sun
    _move50 += 0.04f;  // chimney smoke

    // loop condition
    if (_move41 < -81.0f) _move41 = 72.0f;
    if (_move44 > 75.0f)  _move44 = -10.0f;
    if (_move45 < -30.0f) _move45 = 71.0f;
    if (_move46 > 45.0f)  _move46 = -38.0f;
    if (_move47 < -60.0f) _move47 = 30.0f;
    if (_move48 > 10.0f)  _move48 = -70.0f;
    if (_move49 > 70.0f)  _move49 = -5.0f;
    if (_move50 > 4.0f)   _move50 = -3.0f;

   //wheel ghurbe
    const float WHEEL_DEG_PER_TICK_PER_SPEED = 120.0f;
    _angle12 += fabs(currentSpeed) * WHEEL_DEG_PER_TICK_PER_SPEED;
    if (_angle12 >= 360.0f) _angle12 -= 360.0f;


    if (showSun) {
        sunY -= 0.02f;
        if (sunY <= 52.0f) {
            showSun = false; showMoon = true; isDay = false;
            sunY = 78.0f;
        }
    }
    if (showMoon) {
        moonY += 0.02f;
        if (moonY >= 85.0f) {
            moonY = 52.0f; showMoon = false; showSun = true; isDay = true;
        }
    }

    //    trainSoundOn
    const float ON_THRESH  = 0.0005f;
    const float OFF_THRESH = 0.0003f;
    float v = fabs(currentSpeed);

    if (!trainSoundOn && v > ON_THRESH) {
        startTrainSound();
        // startTrainSound()
    } else if (trainSoundOn && v < OFF_THRESH) {
        stopTrainSound();
    }


    glutPostRedisplay();
    glutTimerFunc(1, update11, 0);
}


void handleMouse(int button, int state, int x, int y) {
    if (state == GLUT_DOWN) {
        if (button == GLUT_LEFT_BUTTON) {
            isDay = true;
            showSun = true;
            showMoon = false;
            sunY = 75.0f;
            moonY = 52.0f; // reset moon so it is hidden
        }
        else if (button == GLUT_RIGHT_BUTTON) {
            isDay = false;
            showSun = false;
            showMoon = true;
            moonY = 52.0f;
        }


        glutPostRedisplay();
    }
}
void handleKeypress(unsigned char key, int x, int y) {
    switch (key) {



        case 'w':  // Increase train speed (left)
            trainSpeed -= 0.01f;
            break;

       case 'q':
        if (trainSpeed < 0.0f) {
        trainSpeed += 0.01f;  // decreasing step by step
        if (trainSpeed > 0.0f) trainSpeed = 0.0f;  // will not go down
    }
        break;

        case 'e':  // Reset all speeds
            trainSpeed = 0;
            break;

        case 27: // ESC
            exit(0);

            case '1':  // Play sound manually
    startTrainSound();
    break;

case '2':  // Stop sound manually
    stopTrainSound();
    break;

    }
    glutPostRedisplay();
}
void drawScene() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
     if (isDay) {
        glClearColor(0.6f, 0.8f, 1.0f, 1.0f); // Light blue for day
    } else {
        glClearColor(0.0f, 0.0f, 0.2f, 1.0f); // Dark night sky
    }
    if (showSun) tdrawSun();
    if (showMoon) tdrawMoon();
      if (!isDay) {
        tStars();
    }

    thill();
    tgrass();
    tsoil();
    trailline();
    ttrainchinmey();
    ttrain();
    ttree1();
    ttree2();
    thouse2();
    tchimney();
    thouse();
    tfence();
    tsnow();
    tgrass1();
    tsnowman();
    tcloud1();
    tcloud2();
    tcloud3();
    tcloud4();
    tcloud5();
    tSnowfall();
    glutSwapBuffers();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1400, 800);
    glutCreateWindow("WINTER");
    glClearColor(0.6f, 0.8f, 1.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-0.0, 70.0, -0.0, 80.0);
    glMatrixMode(GL_MODELVIEW);
    glutDisplayFunc(drawScene);
    glutMouseFunc(handleMouse);
    glutKeyboardFunc(handleKeypress);
    glutTimerFunc(10, update10, 0);
    glutTimerFunc(1, update11, 0);
    glutMainLoop();
    return 0;
}
