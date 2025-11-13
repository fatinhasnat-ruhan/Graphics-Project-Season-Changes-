#include <iostream>
#include <GL/gl.h>
#include <GL/glut.h>
#include <windows.h>
#include <math.h>
#include <stdlib.h>
#include <mmsystem.h>



#define MAX_SNOWDROPS 1000
#define PI 3.14159265358979323846


using namespace std;

//Fatin Hasnat

//SCENE CONTROL
int scene_id = 1;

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



//Safwan Mahmud Anik
float _angle1= 0.0f;
float _angle2= 0.0f;
float _move1 = 0.0f;  //wave 1
float _move2 = 0.0f;  //wave 2
float _move3 = 0.0f;  //wave 3
float _move4 = 0.0f;  //wave 4
float _move5 = 0.0f;  //wave 5
float _move6 = 0.0f;  //wave 6
float _move7 = 0.0f;  //wave 7
float _move8 = 0.0f;  //wave 8
float _move9 = 0.0f;  //boat3 moving
float _move10 = 0.0f; //boat1 and boat2 moving
float _move11 = 0.0f; //cloud1 moving
float _move12 = 0.0f; //cloud2 moving
float _move13 = 0.0f; //cloud3 moving
float _move14 = 0.0f; //smoke moving
float _move15 = 0.0f; //bird moving right
float _move16 = 0.0f; //bird moving up
float _move17 = 0.0f; //sun going down
float _move18 = 0.0f; //cloud4 moving
float _move19 = 0.0f; //cloud5 moving
float _move20 = 0.0f; //cloud6 moving
float _move21 = 0.0f; //moon moving

bool autoMode = true;          // auto day-night cycling ON/OFF
const float SUN_SPEED  = 0.014f;
const float MOON_SPEED = 0.014f;

// thresholds for switching (relative to your current drawing coords)
const float SUN_MIN_Y   = -16.0f;  // when sun goes low enough → night
const float MOON_MAX_Y  =  16.0f;  // when moon goes high enough → day


float boatSpeed = 0.15f;
bool sunStopped = false;
bool birdStopped = false;
bool boatSoundOn = false;


void aDay();
void aNight();

//miskat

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

//faejana n

// Animation variables
float sunYPosition = 73.0f;
float sunXPosition = 64.0f;
float cloud1X = 32.0f;
float cloud2X = 16.0f;
int sunDirection = -1;
int animationSpeed = 70;






//Fatin Hasnat

void SafeFrameBegin() {
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_LIGHTING);
    glDisable(GL_TEXTURE_2D);
    glShadeModel(GL_FLAT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // এক ফ্রেমে একবারই clear করবো — display() করবে
    glColor3f(1.0f, 1.0f, 1.0f);
}

void SafeFrameEnd() {
    // double-buffer হলে swap এখানেই হবে (display থেকে কল করবো)
    glutSwapBuffers();
}




void circle(float radius, float xc, float yc, float r, float g, float b)
{
    glBegin(GL_POLYGON);
	for(int i=0;i<200;i++)
        {
            glColor3ub(r,g,b);
            float pi=3.1416;
            float A=(i*2*pi)/200;
            float r=radius;
            float x = r * cos(A);
            float y = r * sin(A);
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
// TIMER FUNCTIONS
void update11(int value) {
    // Corrected train movement logic
    const float BASE_TRAIN_SPEED = -0.08f;
    float currentTrainSpeed = BASE_TRAIN_SPEED + trainSpeed;
    _move41 += currentTrainSpeed;

    // Other movements (clouds, chimney, etc.)
    _move44 += 0.02f;
    _move45 -= 0.02f;
    _move46 += 0.02f;
    _move47 -= 0.02f;
    _move48 += 0.02f;
    _move49 -= 0.08f;
    _move50 += 0.04f;

    // Movement reset logic
    if (_move41 < -81.0f) _move41 = 72.0f;
    if (_move44 > 75.0f)  _move44 = -10.0f;
    if (_move45 < -30.0f) _move45 = 71.0f;
    if (_move46 > 45.0f)  _move46 = -38.0f;
    if (_move47 < -60.0f) _move47 = 30.0f;
    if (_move48 > 10.0f)  _move48 = -70.0f;
    if (_move49 > 70.0f)  _move49 = -5.0f;
    if (_move50 > 4.0f)   _move50 = -3.0f;

    // Wheel rotation based on speed
    const float WHEEL_DEG_PER_TICK_PER_SPEED = 120.0f;
    _angle12 += fabs(currentTrainSpeed) * WHEEL_DEG_PER_TICK_PER_SPEED;
    if (_angle12 >= 360.0f) _angle12 -= 360.0f;
 if (scene_id == 1) {
if (showSun) {
        sunY -= 0.02f;
        if (sunY <= 52.0f) {
            showSun = false;
            showMoon = true;
            isDay = false;
            sunY = 78.0f;
        }
    }
    if (showMoon) {
        moonY += 0.02f;
        if (moonY >= 85.0f) {
            moonY = 52.0f;
            showMoon = false;
            showSun = true;
            isDay = true;
        }
    }


    // Sound handling
    if (scene_id == 1) {
        const float ON_THRESH = 0.0005f;
        const float OFF_THRESH = 0.0003f;
        float v = fabs(currentTrainSpeed);
        if (!trainSoundOn && v > ON_THRESH) {
            startTrainSound();
        } else if (trainSoundOn && v < OFF_THRESH) {
            stopTrainSound();
        }
    } else if (scene_id == 2) {
        if (trainSoundOn) {
            stopTrainSound();
            trainSoundOn = false;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(1, update11, 0);
}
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







//Safwan Mahmud Anik

//SCENE CONTROL







//smalltree
void asmalltree()
{
    glBegin(GL_POLYGON);
    glColor3ub(67, 160, 71);
    glVertex2f(0,47);
    glVertex2f(0,52);
    glVertex2f(70,52);
    glVertex2f(70,47);
    glEnd();
}


void acircle1(float radius, float xc, float yc, float r, float g, float b)
{
    glBegin(GL_POLYGON);
    glColor3ub(r,g,b);
    for(int i=0;i<200;i++)
    {
        float pi =3.1416;
        float A =(i*2*pi)/200;
        float rr = radius;
        float x = rr * cos(A);
        float y = rr * sin(A);
        glVertex2f(x+xc,y+yc);
    }
    glEnd();
}

void acircle2()
{
    glLineWidth(2.0);
    acircle1(2.5,2.3,53.0,67, 160, 71);
    acircle1(1.4,6.0,52.5,67, 160, 71);
    acircle1(2.2,9.7,52.5,67, 160, 71);
    acircle1(2.2,13.0,52.0,67, 160, 71);
    acircle1(2.0,17.8,52.0,67, 160, 71);
    acircle1(2.4,22.5,52.5,67, 160, 71);
    acircle1(1.6,26.5,52.0,67, 160, 71);
    acircle1(1.9,30.0,52.5,67, 160, 71);
    acircle1(1.5,33.5,51.8,67, 160, 71);
    acircle1(1.7,36.5,51.9,67, 160, 71);
    acircle1(1.9,40.0,52.5,67, 160, 71);
    acircle1(1.5,43.4,51.8,67, 160, 71);
    acircle1(1.3,46.0,51.3,67, 160, 71);
    acircle1(2.2,49.0,52.5,67, 160, 71);
    acircle1(2.5,53.5,52.5,67, 160, 71);
    acircle1(1.9,58.0,52.0,67, 160, 71);
    acircle1(1.7,61.5,52.0,67, 160, 71);
    acircle1(1.5,64.8,51.5,67, 160, 71);
    acircle1(2.5,68.8,52.5,67, 160, 71);

    acircle1(2.3,3.5,48.1,25, 111, 61);
    acircle1(2.3,6.2,47.9,25, 111, 61);
    acircle1(2.5,5.0,50.8,25, 111, 61);

    acircle1(2.3,12.5,48.1,25, 111, 61);
    acircle1(2.3,15.5,47.9,25, 111, 61);
    acircle1(2.5,14.0,50.8,25, 111, 61);

}
void acircle3()
{
    // windmill hub
    acircle1(1.0, 35.0, 64.0, 0, 0, 0);        // Black circle
    acircle1(0.8, 35.0, 64.0, 169, 169, 169);  // Grey circle
}

void startBoatSound() {
    if (!boatSoundOn) {
        // Play the boat sound in asynchronous loop
        BOOL ok = PlaySound(TEXT("ship_horn.wav"), NULL,
                            SND_ASYNC | SND_LOOP | SND_FILENAME);
        if (ok) {
            boatSoundOn = true; // Correct flag for boat sound
        } else {
            MessageBox(NULL, TEXT("Failed to play ship_horn.wav.\nCheck path and WAV format (PCM 16-bit)."),
                       TEXT("PlaySound error"), MB_OK | MB_ICONWARNING);
        }
    }
}

void stopBoatSound() {
    if (boatSoundOn) {
        PlaySound(NULL, 0, 0); // Stop the sound
        boatSoundOn = false;   // Update the sound state to off
    }
}

void acloud1()
{
    glPushMatrix();
    glTranslatef(_move11, 0.0f, 0.0f);
    acircle1(2.0,3.5,70.0,236,240,241);
    acircle1(1.5,1.1,70.0,236,240,241);
    acircle1(1.2,6.0,70.0,236,240,241);
    glPopMatrix();
}

void acloud2()
{
    glPushMatrix();
    glTranslatef(_move12, 0.0f, 0.0f);
    acircle1(2.0,36.0,73.0,236,240,241);
    acircle1(1.5,33.1,73.0,236,240,241);
    acircle1(1.6,38.7,73.0,236,240,241);
    glPopMatrix();
}

void acloud3()
{
    glPushMatrix();
    glTranslatef(_move13, 0.0f, 0.0f);
    acircle1(2.0,62.0,69.0,236,240,241);
    acircle1(1.4,59.3,69.0,236,240,241);
    acircle1(1.5,64.7,69.0,236,240,241);
    glPopMatrix();
}

void acloud4()
{
    glPushMatrix();
    glTranslatef(_move18, 0.0f, 0.0f);
    acircle1(2.0,26.0,69.0,236,240,241);
    acircle1(1.4,24.0,69.0,236,240,241);
    acircle1(1.5,28.7,69.0,236,240,241);
    glPopMatrix();
}

void acloud5()
{
    glPushMatrix();
    glTranslatef(_move19, 0.0f, 0.0f);
    acircle1(2.0,50.5,76.0,236,240,241);
    acircle1(1.5,48.1,76.0,236,240,241);
    acircle1(1.2,53.0,76.0,236,240,241);
    glPopMatrix();
}

void acloud6()
{
    glPushMatrix();
    glTranslatef(_move20, 0.0f, 0.0f);
    acircle1(2.0,15.5,78.0,236,240,241);
    acircle1(1.5,13.1,78.0,236,240,241);
    acircle1(1.2,18.0,78.0,236,240,241);
    glPopMatrix();
}

void asmoke()
{
    glPushMatrix();
    glTranslatef(_move9, _move14, 0.0f);
    acircle1(0.4,14.5,25.4,236,240,241);
    acircle1(0.5,14.5,27.0,236,240,241);
    glPopMatrix();
}


//biggrass
void abiggrass()
{
    glBegin(GL_POLYGON);
    glColor3ub(124, 179, 66);
    glVertex2f(0,35);
    glVertex2f(0,50);
    glVertex2f(70,50);
    glVertex2f(70,19.5);
    glEnd();
}



//river
void ariver()
{
    glBegin(GL_POLYGON);
    glColor3ub(2, 136, 209);
    glVertex2f(0,0);  // y + 15
    glVertex2f(0,26);  // y + 15
    glVertex2f(70,26); // y + 15
    glVertex2f(70,0); // y + 15
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(0,26);  // y + 15
    glVertex2f(0,35);  // y + 15
    glVertex2f(28,33); // y + 15
    glVertex2f(25,31); // y + 15
    glVertex2f(25,26); // y + 15
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(25,23);  // y + 15
    glVertex2f(25,30);  // y + 15
    glVertex2f(63,29);  // y + 15
    glVertex2f(60,27);  // y + 15
    glVertex2f(60,23);  // y + 15
    glEnd();
}


//waves
void awave()
{
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move1, 0.0f, 0.0f);
    glLineWidth(3);

    glBegin(GL_LINES);
    glColor3ub(25, 118, 210);
    glVertex2f(4,30); glVertex2f(5,31);  // y + 15
    glVertex2f(5,31); glVertex2f(6,30);  // y + 15
    glVertex2f(6,30); glVertex2f(7,31);  // y + 15
    glVertex2f(7,31); glVertex2f(8,30);  // y + 15
    glVertex2f(8,30); glVertex2f(9,31);  // y + 15
    glVertex2f(9,31); glVertex2f(10,30); // y + 15
    glVertex2f(10,30); glVertex2f(11,31); // y + 15
    glEnd();
    glPopMatrix();

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move2, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(1,22); glVertex2f(2,23);  // y + 15
    glVertex2f(2,23); glVertex2f(3,22);  // y + 15
    glVertex2f(3,22); glVertex2f(4,23);  // y + 15
    glVertex2f(4,23); glVertex2f(5,22);  // y + 15
    glVertex2f(5,22); glVertex2f(6,23);  // y + 15
    glVertex2f(6,23); glVertex2f(7,22);
    glVertex2f(7,22); glVertex2f(8,23);
    glEnd();
    glPopMatrix();

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move3, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(19,27); glVertex2f(20,28);  // y + 15
    glVertex2f(20,28); glVertex2f(21,27);  // y + 15
    glVertex2f(21,27); glVertex2f(22,28);  // y + 15
    glVertex2f(22,28); glVertex2f(23,27);  // y + 15
    glVertex2f(23,27); glVertex2f(24,28);  // y + 15
    glVertex2f(24,28); glVertex2f(25,27);  // y + 15
    glEnd();
    glPopMatrix();

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move4, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(23,20); glVertex2f(24,21);  // y + 15
    glVertex2f(24,21); glVertex2f(25,20);  // y + 15
    glVertex2f(25,20); glVertex2f(26,21);  // y + 15
    glVertex2f(26,21); glVertex2f(27,20);  // y + 15
    glVertex2f(27,20); glVertex2f(28,21);  // y + 15
    glVertex2f(28,21); glVertex2f(29,20);  // y + 15
    glVertex2f(29,20); glVertex2f(30,21);  // y + 15
    glEnd();
    glPopMatrix();

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move5, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(33,17); glVertex2f(34,18);  // y + 15
    glVertex2f(34,18); glVertex2f(35,17);  // y + 15
    glVertex2f(35,17); glVertex2f(36,18);  // y + 15
    glVertex2f(36,18); glVertex2f(37,17);  // y + 15
    glVertex2f(37,17); glVertex2f(38,18);  // y + 15
    glVertex2f(38,18); glVertex2f(39,17);  // y + 15
    glVertex2f(39,17); glVertex2f(40,18);  // y + 15
    glEnd();
    glPopMatrix();

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move6, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(43,21); glVertex2f(44,22);
    glVertex2f(44,22); glVertex2f(45,21);
    glVertex2f(45,21); glVertex2f(46,22);
    glVertex2f(46,22); glVertex2f(47,21);
    glVertex2f(47,21); glVertex2f(48,22);
    glVertex2f(48,22); glVertex2f(49,21);
    glVertex2f(49,21); glVertex2f(50,22);
    glEnd();
    glPopMatrix();

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move6, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(54,23); glVertex2f(55,24);
    glVertex2f(55,24); glVertex2f(56,23);
    glVertex2f(56,23); glVertex2f(57,24);
    glVertex2f(57,24); glVertex2f(58,23);
    glVertex2f(58,23); glVertex2f(59,24);
    glVertex2f(59,24); glVertex2f(60,23);
    glEnd();
    glPopMatrix();

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move6, 0.0f, 0.0f);
    glLineWidth(3);
    glBegin(GL_LINES);
    glVertex2f(62,18); glVertex2f(63,19);
    glVertex2f(63,19); glVertex2f(64,18);
    glVertex2f(64,18); glVertex2f(65,19);
    glVertex2f(65,19); glVertex2f(66,18);
    glVertex2f(66,18); glVertex2f(67,19);
    glVertex2f(67,19); glVertex2f(68,18);
    glVertex2f(68,18); glVertex2f(69,19);
    glEnd();
    glPopMatrix();
}

//stick1
void astick1()
{
    glLineWidth(3);
    glBegin(GL_LINES);
    glColor3ub(135, 54, 0);
    glVertex2f(35,30);
    glVertex2f(35,35);
    glEnd();
}

//stick2
void astick2()
{
    glLineWidth(3);
    glBegin(GL_LINES);
    glColor3ub(135, 54, 0);
    glVertex2f(48,29);
    glVertex2f(48,34);
    glEnd();
}

//boat1
void aboat1()
{
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move10, 0.0f, 0.0f);

    glBegin(GL_POLYGON);
    glColor3ub(78, 52, 46);
    glVertex2f(35,28.5);  // y + 15
    glVertex2f(35,30);    // y + 15
    glVertex2f(43,30);    // y + 15
    glVertex2f(43,28.5);  // y + 15
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(35,28.5);  // y + 15
    glVertex2f(33,31);    // y + 15
    glVertex2f(36,30);    // y + 15
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(43,28.5);  // y + 15
    glVertex2f(45,31);    // y + 15
    glVertex2f(42,30);    // y + 15
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(229, 152, 102);
    glVertex2f(36,30);    // y + 15
    glVertex2f(37,32.2);  // y + 15
    glVertex2f(38,30);    // y + 15
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(211, 84, 0);
    glVertex2f(38,30);    // y + 15
    glVertex2f(37,32.2);  // y + 15
    glVertex2f(41,32.2);  // y + 15
    glVertex2f(42,30);    // y + 15
    glEnd();
    glPopMatrix();
}


//boat2
void aboat2()
{
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move10, 0.0f, 0.0f);

    glBegin(GL_POLYGON);
    glColor3ub(78, 52, 46);
    glVertex2f(48,27.5);
    glVertex2f(48,29);
    glVertex2f(56,29);
    glVertex2f(56,27.5);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(48,27.5);
    glVertex2f(46,30);
    glVertex2f(49,29);
    glEnd();

    glBegin(GL_POLYGON);
    glVertex2f(56,27.5);
    glVertex2f(58,30);
    glVertex2f(55,29);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(230, 126, 34);
    glVertex2f(49,29);
    glVertex2f(50,31.2);
    glVertex2f(51,29);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(165, 42, 42);
    glVertex2f(51,29);
    glVertex2f(50,31.2);
    glVertex2f(54,31.2);
    glVertex2f(55,29);
    glEnd();
    glPopMatrix();
}


//boat3

void aboat3()
{
    asmoke();
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move9, 0.0f, 0.0f);

    // --- Lower blue base ---
    glBegin(GL_QUADS);
    glColor3ub(0,0,205);
    glVertex2f(6,16);
    glVertex2f(18,16);
    glVertex2f(17,12);
    glVertex2f(7,12);
    glEnd();

    // --- White "TITANIC" text on lower blue part ---
    glColor3f(1.0, 1.0, 1.0); // White color
    glRasterPos2f(10.0f, 13.5f); // Adjust position (X ~ center, Y ~ inside blue part)
    const char *label = "TITANIC";
    for (int i = 0; i < strlen(label); i++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, label[i]);
    }

    // --- Upper body polygon ---
    glBegin(GL_POLYGON);
    glColor3ub(245,255,250);
    glVertex2f(12,16);
    glVertex2f(18,16);
    glVertex2f(17.8,17);
    glVertex2f(17,18);
    glVertex2f(15.5,22);
    glVertex2f(10,22);
    glVertex2f(9,18);
    glVertex2f(5.8,17);
    glVertex2f(6,16);
    glEnd();

    // --- Upper blue strip ---
    glBegin(GL_QUADS);
    glColor3ub(0,0,205);
    glVertex2f(9.9,22);
    glVertex2f(16,22);
    glVertex2f(15.7,23);
    glVertex2f(10.2,23);
    glEnd();

    // --- Two dark gray cabins ---
    glBegin(GL_QUADS);
    glColor3ub(47,79,79);
    glVertex2f(10.3,21);
    glVertex2f(12.5,21);
    glVertex2f(12.5,18);
    glVertex2f(9.7,18);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(47,79,79);
    glVertex2f(13,21);
    glVertex2f(13,18);
    glVertex2f(16.2,18);
    glVertex2f(15.2,21);
    glEnd();

    // --- Chimney ---
    glBegin(GL_QUADS);
    glColor3ub(0,0,205);
    glVertex2f(14,25);
    glVertex2f(14,23);
    glVertex2f(15,23);
    glVertex2f(15,25);
    glEnd();

    glPopMatrix();


}

void aboat4()
{

    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move10, 0.0f, 0.0f);

    glBegin(GL_QUADS);
    glColor3ub(0,0,205);
    glVertex2f(6,35);
    glVertex2f(18,35);
    glVertex2f(17,31);
    glVertex2f(7,31);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(245,255,250);
    glVertex2f(12,35);
    glVertex2f(18,35);
    glVertex2f(17.8,36);
    glVertex2f(17,37);
    glVertex2f(15.5,41);
    glVertex2f(10,41);
    glVertex2f(9,37);
    glVertex2f(5.8,36);
    glVertex2f(6,35);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(0,0,205);
    glVertex2f(9.9,41);
    glVertex2f(16,41);
    glVertex2f(15.7,42);
    glVertex2f(10.2,42);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(47,79,79);
    glVertex2f(10.3,40);
    glVertex2f(12.5,40);
    glVertex2f(12.5,37);
    glVertex2f(9.7,37);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(47,79,79);
    glVertex2f(13,40);
    glVertex2f(13,37);
    glVertex2f(16.2,37);
    glVertex2f(15.2,40);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(0,0,205);
    glVertex2f(14,44);
    glVertex2f(14,42);
    glVertex2f(15,42);
    glVertex2f(15,44);
    glEnd();

    glPopMatrix();
}

//birds
    void abird()
    {
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glTranslatef(_move15,_move16, 0.0f);

   // Small bird 1
    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(22.0,72.0);
    glVertex2f(21.8,72.5);
    glVertex2f(22.0,72.0);
    glVertex2f(22.2,72.5);
    glEnd();

    // Small bird 2
    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(24.0,71.0);
    glVertex2f(23.8,71.5);
    glVertex2f(24.0,71.0);
    glVertex2f(24.2,71.5);
    glEnd();

    // Small bird 3
    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(20.0,70.5);
    glVertex2f(19.8,71.0);
    glVertex2f(20.0,70.5);
    glVertex2f(20.2,71.0);
    glEnd();

    // Small bird 4
    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(23.5,69.0);
    glVertex2f(23.3,69.5);
    glVertex2f(23.5,69.0);
    glVertex2f(23.7,69.5);
    glEnd();

    // Small bird 5
    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(21.0,68.0);
    glVertex2f(20.8,68.5);
    glVertex2f(21.0,68.0);
    glVertex2f(21.2,68.5);
    glEnd();

    glPopMatrix();
}

void abladerotation()
{
    glPushMatrix();
    glTranslatef(35.0f, 64.0f, 0.0f);  // Shifted the y-coordinate by +15
    glRotatef(_angle2, 0.0f, 0.0f, 1.0f);
    glTranslatef(-35.0f, -64.0f, 0.0f);  // Adjusted the second translation to match the new center

    glBegin(GL_POLYGON);
    glColor3ub(169, 169, 169);
    glVertex2f(33,62);   // Shifted y-value by +15
    glVertex2f(33.5,61.5); // Shifted y-value by +15
    glVertex2f(37,66);   // Shifted y-value by +15
    glVertex2f(36.5,66.5); // Shifted y-value by +15
    glEnd();

    glLineWidth(2.5);
    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(33.5,61.5); glVertex2f(37,66);   // Shifted y-value by +15
    glVertex2f(36.5,66.5); glVertex2f(33,62);   // Shifted y-value by +15
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(239, 228, 228);
    glVertex2f(34,61);   // Shifted y-value by +15
    glVertex2f(29.5,55.5); // Shifted y-value by +15
    glVertex2f(27.5,58.5); // Shifted y-value by +15
    glVertex2f(32,63);   // Shifted y-value by +15
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(34,61);     glVertex2f(29.5,55.5);  // Shifted y-value by +15
    glVertex2f(29.5,55.5); glVertex2f(27.5,58.5);  // Shifted y-value by +15
    glVertex2f(27.5,58.5); glVertex2f(32,63);      // Shifted y-value by +15
    glVertex2f(32,63);     glVertex2f(34,61);      // Shifted y-value by +15

    glVertex2f(33.5,61.5); glVertex2f(29.1,56.3);  // Shifted y-value by +15
    glVertex2f(32.6,62.2); glVertex2f(28.2,57.6);  // Shifted y-value by +15
    glVertex2f(31,57.2);   glVertex2f(29,60);     // Shifted y-value by +15
    glVertex2f(32.5,59.2); glVertex2f(30.5,61.6);  // Shifted y-value by +15
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(239, 228, 228);
    glVertex2f(37.5,65.5);  // Shifted y-value by +15
    glVertex2f(41.6,71);    // Shifted y-value by +15
    glVertex2f(39.7,74);    // Shifted y-value by +15
    glVertex2f(35.5,67.5);  // Shifted y-value by +15
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(37.5,65.5); glVertex2f(41.6,71);   // Shifted y-value by +15
    glVertex2f(41.6,71);   glVertex2f(39.7,74);    // Shifted y-value by +15
    glVertex2f(39.7,74);   glVertex2f(35.5,67.5);  // Shifted y-value by +15
    glVertex2f(35.5,67.5); glVertex2f(37.5,65.5);  // Shifted y-value by +15

    glVertex2f(36.2,66.9); glVertex2f(40.4,73);    // Shifted y-value by +15
    glVertex2f(36.2,64.9); glVertex2f(41.2,71.8);  // Shifted y-value by +15
    glVertex2f(38.3,71.9); glVertex2f(40.2,68.9);  // Shifted y-value by +15
    glVertex2f(37.2,69.9); glVertex2f(39,67.3);    // Shifted y-value by +15
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(169, 169, 169);
    glVertex2f(33,66);    // Shifted y-value by +15
    glVertex2f(33.5,66.5); // Shifted y-value by +15
    glVertex2f(37,62);    // Shifted y-value by +15
    glVertex2f(36.5,61.5); // Shifted y-value by +15
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(33.5,66.5); glVertex2f(37,62);    // Shifted y-value by +15
    glVertex2f(36.5,61.5); glVertex2f(33,66);    // Shifted y-value by +15
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(239, 228, 228);
    glVertex2f(32.5,65.5);  // Shifted y-value by +15
    glVertex2f(28,71);      // Shifted y-value by +15
    glVertex2f(30.2,74);    // Shifted y-value by +15
    glVertex2f(34.5,67.5);  // Shifted y-value by +15
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(32.5,65.5); glVertex2f(28,71);     // Shifted y-value by +15
    glVertex2f(28,71);     glVertex2f(30.2,74);    // Shifted y-value by +15
    glVertex2f(30.2,74);   glVertex2f(34.5,67.5);  // Shifted y-value by +15
    glVertex2f(34.5,67.5); glVertex2f(32.5,65.5);  // Shifted y-value by +15

    glVertex2f(33,66);     glVertex2f(28.7,72);    // Shifted y-value by +15
    glVertex2f(33.9,66.7); glVertex2f(29.4,73.2);  // Shifted y-value by +15
    glVertex2f(29.8,68.7); glVertex2f(31.8,71.5);    // Shifted y-value by +15
    glVertex2f(31.5,66.7);   glVertex2f(33.6,69.2);  // Shifted y-value by +15
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(239, 228, 228);
    glVertex2f(36,61);    // Shifted y-value by +15
    glVertex2f(40.5,55.5); // Shifted y-value by +15
    glVertex2f(42.5,57.5); // Shifted y-value by +15
    glVertex2f(38,64);    // Shifted y-value by +15
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(36,61);     glVertex2f(40.5,55.5);  // Shifted y-value by +15
    glVertex2f(40.5,55.5); glVertex2f(42.5,57.5);  // Shifted y-value by +15
    glVertex2f(42.5,57.5); glVertex2f(38,64);      // Shifted y-value by +15
    glVertex2f(38,64);     glVertex2f(36,61);      // Shifted y-value by +15

    glVertex2f(37.3,63);   glVertex2f(41.8,56.8);  // Shifted y-value by +15
    glVertex2f(36.6,62);   glVertex2f(41.1,56);    // Shifted y-value by +15
    glVertex2f(39.1,62.3); glVertex2f(37.1,59.4);  // Shifted y-value by +15
    glVertex2f(41.1,59.7); glVertex2f(39.1,57.4);  // Shifted y-value by +15
    glEnd();

    glPopMatrix();
        acircle3();
}


void update1(int value)
{

    _move1 += 0.20f;
    _move2 += 0.20f;
    _move3 += 0.20f;
    _move4 += 0.20f;
    _move5 += 0.20f;
    _move6 += 0.20f;
    _move7 += 0.20f;
    _move8 += 0.20f;
    _move9 += boatSpeed;
    _move10 += 0.003;
    _move11 += 0.01f;
    _move12 -= 0.01f;
    _move13 -= 0.01f;
    _move14 += 0.09f; //smoke goes up
    _move18 -= 0.01f;
    _move19 += 0.01f;
    _move20 += 0.01f;
    _move21 += 0.014f;


    if (_move1 > 14.0f) _move1 = -15.5f;
    if (_move2 > 69.0f) _move2 = -10.5f;
    if (_move3 > 35.0f) _move3 = -20.5f;
    if (_move4 > 45.0f) _move4 = -30.5f;
    if (_move5 > 40.0f) _move5 = -40.5f;
    if (_move6 > 30.0f) _move6 = -50.5f;
    if (_move7 > 20.0f) _move7 = -60.5f;
    if (_move8 > 10.0f) _move8 = -65.5f;
    if (_move9 > 65.0f) _move9 = -75.5f;
    if (_move9 < -75.5f) _move9 = 65.0f;
    if (_move10 > 0.3f) _move10 = 0.0f;
    if (_move11 > 73.0f) _move11 = -10.0f;
    if (_move12 < -42.0f) _move12 = 42.0f;
    if (_move13 < -66.0f) _move13 = 23.0f;
    if (_move14 > 2.0f) _move14 = -2.0f;
    if (_move18 < -30.0f) _move18 = 60.0f;
    if (_move19 > 30.0f) _move19 = -70.0f;
    if (_move20 > 65.0f) _move20 = -15.0f;
    if (_move21 > 20.0f) _move21 = 20.0f;

    _move21 += 0.0f; // (neutralize the old always-up increment)

    // Birds (unchanged)
    if (!birdStopped) {
        _move15 += 0.05f;
        _move16 += 0.002f;
    }

    // ===== AUTO DAY↔NIGHT STATE MACHINE =====
    if (autoMode) {
        if (isDay) {
            // Sun moves down during day
            if (!sunStopped) _move17 -= SUN_SPEED;

            // when sun goes low enough, switch to night
            if (_move17 <= SUN_MIN_Y) {
                isDay = false;
                // start moon from below so it rises in night
                _move21 = -20.0f;
            }
        } else {
            // Moon rises during night
            _move21 += MOON_SPEED;

            // when moon high enough, switch to day
            if (_move21 >= MOON_MAX_Y) {
                isDay = true;
                // reset sun above so it will travel down again
                _move17 = 20.0f;
                // optional: let sun move again
                sunStopped = false;
            }
        }
    } else {
        // manual mode keeps your old behavior:
        // sun only moves if not stopped (your original control)
        if (!sunStopped) _move17 -= SUN_SPEED;
        // don't auto-move the moon here
    }

    if (scene_id == 2) {
        const float ON_THRESH = 0.0005f;
        const float OFF_THRESH = 0.0003f;
        float v = fabs(boatSpeed);
        if (!boatSoundOn && v > ON_THRESH) {
            startBoatSound();
            boatSoundOn = true;
        } else if (boatSoundOn && v < OFF_THRESH) {
            stopBoatSound();
            boatSoundOn = false;
        }
    } else {
        if (boatSoundOn) {
            stopBoatSound();
            boatSoundOn = false;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(1, update1, 0);
}



void update2(int value) {
    _angle1 += 1.0f;
    if (_angle1 > 360) _angle1 -= 360;

    _angle2 += 2.0f;
    if (_angle2 > 360) _angle2 -= 360;

    glutPostRedisplay();
    glutTimerFunc(20, update2, 0);
}


// House-1 -> Left Side
void ahouse1() {
    // ceiling left
    glBegin(GL_POLYGON);
    glColor3ub(192, 57, 43);
    glVertex2f(41.0,42);
    glVertex2f(44.0,46);
    glVertex2f(44.5,45);
    glVertex2f(42.0,42);
    glEnd();

    // ceiling right
    glBegin(GL_POLYGON);
    glColor3ub(192, 57, 43);
    glVertex2f(44.0,46);
    glVertex2f(52.0,46);
    glVertex2f(54.0,42);
    glVertex2f(46.0,42);
    glEnd();

    // middle left
    glBegin(GL_POLYGON);
    glColor3ub(248, 196, 113);
    glVertex2f(42.0,38.5);
    glVertex2f(42.0,42);
    glVertex2f(44.5,45);
    glVertex2f(46.0,42);
    glVertex2f(46.0,38.5);
    glEnd();

    // middle right
    glBegin(GL_POLYGON);
    glColor3ub(245, 176, 65);
    glVertex2f(46.0,38.5);
    glVertex2f(46.0,42);
    glVertex2f(53.0,42);
    glVertex2f(53.0,38.5);
    glEnd();

    // lower left
    glBegin(GL_POLYGON);
    glColor3ub(192, 57, 43);
    glVertex2f(41.0,37.5);
    glVertex2f(42.0,38.5);
    glVertex2f(46.0,38.5);
    glVertex2f(47.0,37.5);
    glEnd();

    // lower right
    glBegin(GL_POLYGON);
    glColor3ub(192, 57, 43);
    glVertex2f(47.0,37.5);
    glVertex2f(46.0,38.5);
    glVertex2f(53.0,38.5);
    glVertex2f(54.0,37.5);
    glEnd();

    // door
    glBegin(GL_POLYGON);
    glColor3ub(110, 44, 0);
    glVertex2f(48.5,38.5);
    glVertex2f(48.5,41);
    glVertex2f(50.5,41);
    glVertex2f(50.5,38.5);
    glEnd();
}

// House-2 -> right Side
void ahouse2() {
    // ceiling left
    glBegin(GL_POLYGON);
    glColor3ub(211, 84, 0);
    glVertex2f(55.0,43);  // x + 3
    glVertex2f(58.0,47);  // x + 3
    glVertex2f(58.5,46);  // x + 3
    glVertex2f(56.0,43);  // x + 3
    glEnd();

    // ceiling right
    glBegin(GL_POLYGON);
    glColor3ub(211, 84, 0);
    glVertex2f(58.0,47);  // x + 3
    glVertex2f(66.0,47);  // x + 3
    glVertex2f(68.0,43);  // x + 3
    glVertex2f(60.0,43);  // x + 3
    glEnd();

    // middle left
    glBegin(GL_POLYGON);
    glColor3ub(245, 222, 179);
    glVertex2f(56.0,39.5);  // x + 3
    glVertex2f(56.0,43);    // x + 3
    glVertex2f(58.5,46);    // x + 3
    glVertex2f(60.0,43);    // x + 3
    glVertex2f(60.0,39.5);  // x + 3
    glEnd();

    // middle right
    glBegin(GL_POLYGON);
    glColor3ub(248, 196, 113);
    glVertex2f(60.0,39.5);  // x + 3
    glVertex2f(60.0,43);    // x + 3
    glVertex2f(67.0,43);    // x + 3
    glVertex2f(67.0,39.5);  // x + 3
    glEnd();

    // lower left
    glBegin(GL_POLYGON);
    glColor3ub(211, 84, 0);
    glVertex2f(55.0,38.5);  // x + 3
    glVertex2f(56.0,39.5);  // x + 3
    glVertex2f(60.0,39.5);  // x + 3
    glVertex2f(61.0,38.5);  // x + 3
    glEnd();

    // lower right
    glBegin(GL_POLYGON);
    glColor3ub(211, 84, 0);
    glVertex2f(61.0,38.5);  // x + 3
    glVertex2f(60.0,39.5);  // x + 3
    glVertex2f(67.0,39.5);  // x + 3
    glVertex2f(68.0,38.5);  // x + 3
    glEnd();

    // door
    glBegin(GL_POLYGON);
    glColor3ub(139, 69, 19);
    glVertex2f(62.5,39.5);  // x + 3
    glVertex2f(62.5,42);    // x + 3
    glVertex2f(64.5,42);    // x + 3
    glVertex2f(64.5,39.5);  // x + 3
    glEnd();
}





void abigtree1()
{
    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(3,47);
    glVertex2f(3.5,48);
    glVertex2f(5,45);
    glVertex2f(4,44.3);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(7,47);
    glVertex2f(6,47.7);
    glVertex2f(5,45);
    glVertex2f(6,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(4,37);
    glVertex2f(4,45);
    glVertex2f(6,45);
    glVertex2f(6,37);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(2,36.5);
    glVertex2f(5,37.5);
    glVertex2f(4,36.5);
    glVertex2f(2,36.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(5,37.5);
    glVertex2f(5.5,36);
    glVertex2f(3.8,36.8);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(6,37.5);
    glVertex2f(7.5,36);
    glVertex2f(4.8,36.7);
    glEnd();
}

void abigtree2()
{
    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(12,47);
    glVertex2f(12.5,48);
    glVertex2f(14,45);
    glVertex2f(13,44.3);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(16,47);
    glVertex2f(15,47.7);
    glVertex2f(14,45);
    glVertex2f(15,44.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(13,37);
    glVertex2f(13,45);
    glVertex2f(15,45);
    glVertex2f(15,37);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(11,36.5);
    glVertex2f(14,37.5);
    glVertex2f(13,36.5);
    glVertex2f(11,36.5);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(14,37.5);
    glVertex2f(14.5,36);
    glVertex2f(12.8,36.8);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(93, 64, 55);
    glVertex2f(15,37.5);
    glVertex2f(16.5,36);
    glVertex2f(13.8,36.7);
    glEnd();
}

void awindmil()
{
    glBegin(GL_POLYGON);
    glColor3ub(51, 16, 21);
    glVertex2f(31,41);  // shifted y-value +20
    glVertex2f(30.8,39.5);  // shifted y-value +20
    glVertex2f(33.8,39);  // shifted y-value +20
    glVertex2f(36.2,39);  // shifted y-value +20
    glVertex2f(39.2,39.5);  // shifted y-value +20
    glVertex2f(39,41);  // shifted y-value +20
    glEnd();

    glLineWidth(1.7);
    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(31,41);     glVertex2f(30.8,39.5);  // shifted y-value +20
    glVertex2f(30.8,39.5); glVertex2f(33.8,39);  // shifted y-value +20
    glVertex2f(33.8,39);   glVertex2f(36.2,39);  // shifted y-value +20
    glVertex2f(36.2,39);   glVertex2f(39.2,39.5);  // shifted y-value +20
    glVertex2f(39.2,39.5); glVertex2f(39,41);  // shifted y-value +20
    glVertex2f(33.8,40.5); glVertex2f(33.6,39);  // shifted y-value +20
    glVertex2f(36.2,40.5); glVertex2f(36.4,39);  // shifted y-value +20
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(139, 69, 19);
    glVertex2f(31,41);  // shifted y-value +20
    glVertex2f(34,40.5);  // shifted y-value +20
    glVertex2f(36,40.5);  // shifted y-value +20
    glVertex2f(39,41);  // shifted y-value +20
    glVertex2f(37.5,58);  // shifted y-value +20
    glVertex2f(32.5,58);  // shifted y-value +20
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0, 0, 0);
    glVertex2f(31,41);   glVertex2f(34,40.5);  // shifted y-value +20
    glVertex2f(34,40.5); glVertex2f(36,40.5);  // shifted y-value +20
    glVertex2f(36,40.5); glVertex2f(39,41);  // shifted y-value +20
    glVertex2f(39,41);   glVertex2f(37.5,58);  // shifted y-value +20
    glVertex2f(32.5,58); glVertex2f(31,41);  // shifted y-value +20
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(139, 69, 19);
    glVertex2f(32.5,58);  // shifted y-value +20
    glVertex2f(37.5,58);  // shifted y-value +20
    glVertex2f(37.8,60.5);  // shifted y-value +20
    glVertex2f(32.2,60.5);  // shifted y-value +20
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3ub(248,248,255);
    glVertex2f(31,60.5);  // shifted y-value +20
    glVertex2f(39,60.5);  // shifted y-value +20
    glVertex2f(35,71);  // shifted y-value +20
    glEnd();

    //door
    glBegin(GL_POLYGON);
    glColor3ub(64, 3, 3);
    glVertex2f(34,40.5);  // shifted y-value +20
    glVertex2f(36,40.5);  // shifted y-value +20
    glVertex2f(36,48.5);  // shifted y-value +20
    glVertex2f(34,48.5);  // shifted y-value +20
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3ub(0,0,0);
    glVertex2f(34,40.5);  // shifted y-value +20
    glVertex2f(36,40.5);  // shifted y-value +20
    glVertex2f(36,48.5);  // shifted y-value +20
    glVertex2f(34,48.5);  // shifted y-value +20
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(0,0,0);
    glVertex2f(34.2,53.5);  // shifted y-value +20
    glVertex2f(35.8,53.5);  // shifted y-value +20
    glVertex2f(35.8,57.5);  // shifted y-value +20
    glVertex2f(34.2,57.5);  // shifted y-value +20
    glEnd();

    glLineWidth(1.7);
    glBegin(GL_LINES);
    glColor3ub(237, 245, 245);
    glVertex2f(34.2,53.5); glVertex2f(35.8,53.5);  // shifted y-value +20
    glVertex2f(35.8,53.5); glVertex2f(35.8,57.5);  // shifted y-value +20
    glVertex2f(35.8,57.5); glVertex2f(34.2,57.5);  // shifted y-value +20
    glVertex2f(34.2,57.5); glVertex2f(34.2,53.5);  // shifted y-value +20
    glEnd();
}



void CommonObjects()
{
    asmalltree();
    abiggrass();
    ariver();
    awave();
    astick1();
    astick2();
    aboat1();
    aboat2();
    ahouse1();
    ahouse2();
    abigtree1();
    abigtree2();
    acircle2();
    acloud4();
    acloud1();
    acloud2();
    acloud3();
    acloud5();
    acloud6();
    abird();
    awindmil();




}

void asun() {
    glPushMatrix();
    glTranslatef(0.0f, _move17, 0.0f);
    acircle1(2.0, 47.0, 68.0, 255, 209, 72);
    glPopMatrix();
}

void amoon() {
    glPushMatrix();
    glTranslatef(0.0f, _move21, 0.0f);
    acircle1(2.0, 47.0, 52.0, 254, 252, 215);
    glPopMatrix();
}

void astar()
{
    glBegin(GL_LINES);
    glColor3ub(255, 255, 255);
    glVertex2f(2.0, 71.5); glVertex2f(2.0, 72.5);
    glVertex2f(1.7, 72);   glVertex2f(2.3, 72);
    glVertex2f(7.0, 76.5); glVertex2f(7.0, 77.5);
    glVertex2f(6.7, 77);   glVertex2f(7.3, 77);
    glVertex2f(11.0,71.5); glVertex2f(11.0,72.5);
    glVertex2f(10.7,72);   glVertex2f(11.3,72);
    glVertex2f(17.0,73.5); glVertex2f(17.0,74.5);
    glVertex2f(16.7,74);   glVertex2f(17.3,74);
    glVertex2f(23.0,70.5); glVertex2f(23.0,71.5);
    glVertex2f(22.7,71);   glVertex2f(23.3,71);
    glVertex2f(29.0,76.5); glVertex2f(29.0,77.5);
    glVertex2f(28.7,77);   glVertex2f(29.3,77);
    glVertex2f(35.0,73.5); glVertex2f(35.0,74.5);
    glVertex2f(34.7,74);   glVertex2f(35.3,74);
    glVertex2f(41.0,70.5); glVertex2f(41.0,71.5);
    glVertex2f(40.7,71);   glVertex2f(41.3,71);
    glVertex2f(48.0,77.5); glVertex2f(48.0,78.5);
    glVertex2f(47.7,78);   glVertex2f(48.3,78);
    glVertex2f(54.0,73.5); glVertex2f(54.0,72.5);
    glVertex2f(53.7,73);   glVertex2f(54.3,73);
    glVertex2f(61.0,76.5); glVertex2f(61.0,77.5);
    glVertex2f(60.7,77);   glVertex2f(61.3,77);
    glVertex2f(67.0,71.5); glVertex2f(67.0,72.5);
    glVertex2f(66.7,72);   glVertex2f(67.3,72);
    glEnd();
}

void aDay() {
    glClearColor(0.6f, 0.8f, 1.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    asun();
    CommonObjects();
    aboat3();
    abladerotation();
    glBegin(GL_POLYGON);
    glColor3ub(135, 45, 0);
    glVertex2f(43.5,40);
    glVertex2f(43.5,42);
    glVertex2f(44.7,42);
    glVertex2f(44.7,40);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(139, 69, 19);
    glVertex2f(57.4,41);
    glVertex2f(57.4,43);
    glVertex2f(58.8,43);
    glVertex2f(58.8,41);
    glEnd();
    glutSwapBuffers();
}

void aNight() {
    glClearColor(0.05f, 0.05f, 0.2f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();
    amoon();
    astar();

    CommonObjects();
    aboat4();
    glBegin(GL_POLYGON);
    glColor3ub(255,215,0);
    glVertex2f(34.2,53.5);  // shifted y-value +20
    glVertex2f(35.8,53.5);  // shifted y-value +20
    glVertex2f(35.8,57.5);  // shifted y-value +20
    glVertex2f(34.2,57.5);  // shifted y-value +20
    glEnd();
    abladerotation();

    glBegin(GL_POLYGON);
    glColor3ub(255, 215, 0);
    glVertex2f(43.5,40);
    glVertex2f(43.5,42);
    glVertex2f(44.7,42);
    glVertex2f(44.7,40);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3ub(128, 100, 0);
    glVertex2f(43.5,40);
    glVertex2f(43.5,42);
    glVertex2f(44.7,42);
    glVertex2f(44.7,40);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(255, 215, 0);
    glVertex2f(57.4,41);
    glVertex2f(57.4,43);
    glVertex2f(58.8,43);
    glVertex2f(58.8,41);
    glEnd();

    glBegin(GL_LINE_LOOP);
    glColor3ub(128, 100, 0);
    glVertex2f(57.4,41);
    glVertex2f(57.4,43);
    glVertex2f(58.8,43);
    glVertex2f(58.8,41);
    glEnd();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.0f, 0.0f, 0.2f);
    glBegin(GL_QUADS);
    glVertex2f(0.0f, 0.0f);
    glVertex2f(70.0f, 0.0f);
    glVertex2f(70.0f, 80.0f);
    glVertex2f(0.0f, 80.0f);
    glEnd();
    glDisable(GL_BLEND);
    glutSwapBuffers();
}







//miskat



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

void update33(int value) {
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
    glutTimerFunc(16, update33, 0);
}

void mcommonobject() {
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


//farzana n

// Utility function to draw a circle
void nCircle(GLfloat x, GLfloat y, GLfloat radius) {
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
    Circle(9,26,3);
    Circle(13,26,3);
    Circle(14,30,3);
    Circle(11,22,3);
    Circle(8,21,3);
    Circle(5,28,3);
    Circle(5,23,3);
    Circle(9,32,3);
    Circle(9,30,3);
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
    Circle(cloud1X, 71.0f, 2.0f);
    Circle(cloud1X + 1.0f, 70.0f, 2.0f);
    Circle(cloud1X - 1.0f, 74.0f, 2.0f);
    Circle(cloud1X + 2.0f, 74.0f, 2.0f);
    Circle(cloud1X - 1.0f, 70.0f, 2.0f);
    Circle(cloud1X - 3.0f, 72.0f, 2.0f);
    Circle(cloud1X + 3.0f, 71.0f, 2.0f);

    glColor3f(1.0f, 1.0f, 1.0f);
    Circle(cloud2X, 79.0f, 3.0f);
    Circle(cloud2X - 4.0f, 79.0f, 2.0f);
    Circle(cloud2X - 7.0f, 79.0f, 2.0f);
    Circle(cloud2X + 3.0f, 79.0f, 2.0f);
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
    Circle(sunXPosition, sunYPosition, 3.0f);
}

// Update function for animation logic
void update44(int value) {
    sunYPosition += 0.05f * sunDirection;
    if (sunYPosition > 78.0f) sunDirection = -1;
    else if (sunYPosition < 30.0f) sunDirection = 1;

    cloud1X += 0.03f;
    cloud2X += 0.02f;
    if (cloud1X > 80.0f) cloud1X = -10.0f;
    if (cloud2X > 80.0f) cloud2X = -15.0f;

    glutPostRedisplay();          // ✅ এইটা খুব দরকার
    glutTimerFunc(70, update44, 0);
}


void nobject() {
    // Clear the screen with white color
    glClearColor(0.6f, 0.8f, 1.0f, 1.0f); // Sky blue background
    glClear(GL_COLOR_BUFFER_BIT);

    // Draw the landscape
    ndrawLandscape();

    // Draw the house
    ndrawHouse();

    // Draw the clouds
    ndrawClouds();

    // Draw the sun
    ndrawSun();

    // Flush the OpenGL pipeline
    glFlush();
}




void display() {
    if (scene_id == 1) {
        if (showSun) {
            glClearColor(0.6f, 0.8f, 1.0f, 1.0f); // Day sky blue
        } else {
            glClearColor(0.05f, 0.07f, 0.18f, 1.0f); // Night navy
        }
    }
    else if (scene_id == 2) {
        if (isDay) glClearColor(0.6f,0.8f,1.0f,1.0f);
        else       glClearColor(0.05f,0.07f,0.18f,1.0f);
    }
    else if (scene_id == 3) {
        glClearColor(0.1f,0.1f,0.1f,1.0f);
    }
    else if (scene_id == 4) {
        glClearColor(0.6f,0.8f,1.0f,1.0f);
    }

    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (scene_id == 1) {
        glPushMatrix();
         drawScene();
          glPopMatrix();
    } else if (scene_id == 2) {
        glPushMatrix();
         CommonObjects();
          if (isDay) aDay();
           else aNight(); glPopMatrix();
    } else if (scene_id == 3) {
        glPushMatrix();
         mcommonobject();
          glPopMatrix();
    } else if (scene_id == 4) {
        glPushMatrix();
         nobject();
          glPopMatrix();
    }

}





// KEYBOARD INTERACTION
void handleKey(unsigned char key, int x, int y) {
    // Scene switching controls
    switch (key) {
        case '1':
            scene_id = 1;
            // If train is moving in scene 1, allow sound
            if (fabs(trainSpeed) > 0.0005f) startTrainSound();
            break;

        case '2':
            scene_id = 2;
            stopTrainSound(); // Stop train sound as it's not in scene 2
            break;

        case '3':
            scene_id = 3;
            stopTrainSound(); // Stop train sound as it's not in scene 3
            break;

        case '4':
            scene_id = 4;
            stopTrainSound(); // Stop train sound as it's not in scene 4
            break;
    }

    // Scene-specific controls
    if (scene_id == 1) {
        // Winter/Train scene controls
        switch (key) {
            case 'w': // Increase train speed (moves further left)
                trainSpeed -= 0.05f;
                break;
            case 'q': // Gradually bring speed towards zero (brake from left)
                if (trainSpeed < 0.0f) {
                    trainSpeed += 0.05f;
                    if (trainSpeed > 0.0f) trainSpeed = 0.0f;
                }
                break;
            case 'r': // Manually start sound
                startTrainSound();
                break;
            case 't': // Manually stop sound
                stopTrainSound();
                break;
            case 'e': // Reset all speed
                trainSpeed = 0.0f;
                break;
        }
    } else if (scene_id == 2) {
        // River/Windmill scene controls
        switch (key) {
            case 'D': // Day
                isDay = true;
                break;
            case 'f': // Night
                isDay = false;
                break;
            case 'a': // Manually start boat sound
                startBoatSound();
                break;
            case 's': // Manually stop boat sound
                stopBoatSound();
                break;
            case 'g': // Toggle auto cycle
                autoMode = !autoMode;
                if (autoMode) {
                    if (isDay) {
                        _move17 = 20.0f;
                        _move21 = -20.0f;
                    } else {
                        _move21 = -20.0f;
                        _move17 = 20.0f;
                    }
                }
                break;
        }
    }

    glutPostRedisplay();
}
//MOUSE INTERACTION

void mouse(int button, int state, int x, int y) {

  if (scene_id == 1 && state == GLUT_DOWN) {
        if (button == GLUT_LEFT_BUTTON) {
            isDay = true;
            showSun = true;
            showMoon = false;
            sunY = 75.0f;
            moonY = 52.0f;
        } else if (button == GLUT_RIGHT_BUTTON) {
            isDay = false;
            showSun = false;
            showMoon = true;
            moonY = 52.0f;
        }
    }

if (scene_id == 2 && state == GLUT_DOWN) {
        if (button == GLUT_RIGHT_BUTTON) {
            if (boatSpeed < 0.0f) {
                boatSpeed = 0.05f;
            } else {
                boatSpeed += 0.05f;
            }
            sunStopped = true;
        } else if (button == GLUT_LEFT_BUTTON) {
            if (boatSpeed > 0.0f) {
                boatSpeed = -0.05f;
            } else {
                boatSpeed -= 0.05f;
            }
        }
    }
    glutPostRedisplay();
}

void reshape(int w,int h){
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, 70.0, 0.0, 80.0);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);

    glutInitWindowSize(1400, 800);
    glutCreateWindow("five SEASON OF NATURE");

    glClearColor(0.6f, 0.8f, 1.0f, 1.0f);

    glutReshapeFunc(reshape);

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(handleKey);

    glutTimerFunc(3,  update1,  0);
    glutTimerFunc(40, update2,  0);
    glutTimerFunc(10, update10, 0);
    glutTimerFunc(1,  update11, 0);
    glutTimerFunc(16, update33, 0);
    glutTimerFunc(70, update44, 0);

    glutMainLoop();
    return 0;
}

