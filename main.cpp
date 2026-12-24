#include <cstdio>
#include <windows.h>
#include <GL/gl.h>
#include <GL/glut.h>
#include <math.h>
#define PI 3.14159265358979323846

// TRAIN
GLfloat trainPosition = 1.8f;
GLfloat trainSpeed = 0.02f;

// BOATS
GLfloat position1 = -1.2f;
GLfloat position2 = 1.2f;

GLfloat boatSpeed = 0.008f;

// SUN / MOON
GLfloat skyAngle = 0.0f;

// SMOKE
GLfloat smokePosition = 0.0f;

// CLOUD
GLfloat cloudPosition = -1.5f;
GLfloat cloudSpeed = 0.004f;

// RAIN
GLfloat rainMove = 0.0f;

// FUNCTION DECLARATIONS
void drawWater();
void drawBackground();

void drawSun();
void drawMoon();
void drawStars();

void drawClouds();

void drawLand();

void drawTower(GLfloat x, GLfloat scale);

void drawSmoke(GLfloat x, GLfloat scale);
void drawAllSmoke();

void drawBridge();

void drawTrain();

void drawBoat1();
void drawBoat2();

void drawRain();

void sound();

// CIRCLE
void circle(GLfloat x, GLfloat y, GLfloat radius)
{
    int i;

    glBegin(GL_TRIANGLE_FAN);

    glVertex2f(x, y);

    for(i = 0; i <= 40; i++)
    {
        GLfloat angle = 2.0f * PI * i / 40;

        glVertex2f(x + radius * cos(angle),
                   y + radius * sin(angle));
    }
    glEnd();
}
// UPDATE
void update(int value)
{
trainPosition -= trainSpeed;

if(trainPosition < -2.0f)
{
    trainPosition = 2.0f;
}
    // BOAT 1
    // LEFT TO RIGHT
    if(position1 > 1.3f)
    {
        position1 = -1.3f;
    }
    position1 += boatSpeed;

    // BOAT 2
    // RIGHT TO LEFT
    if(position2 < -1.3f)
    {
        position2 = 1.3f;
    }
    position2 -= boatSpeed;

    // SUN / MOON
    skyAngle += 0.8f;

    if(skyAngle >= 360.0f)
    {
        skyAngle = 0.0f;
    }
    // SMOKE MOVEMENT
    smokePosition += 0.003f;

    if(smokePosition > 0.12f)
    {
        smokePosition = 0.0f;
    }
    // CLOUD MOVEMENT
    cloudPosition += cloudSpeed;

    if(cloudPosition > 1.5f)
    {
        cloudPosition = -1.5f;
    }
    // RAIN MOVEMENT
    rainMove -= 0.012f;

    if(rainMove < -0.12f)
    {
        rainMove = 0.0f;
    }
    glutPostRedisplay();

    glutTimerFunc(50,update,0);
}

void init()
{
    glClearColor(0.40f,0.75f,1.0f,1.0f);
}
// BACKGROUND
void drawBackground()
{
    GLfloat value = sin(skyAngle * PI / 180.0f);

    if(value >= 0.0f)
    {
        // DAY
        glClearColor(0.40f,0.75f,1.0f,1.0f);
    }
    else
    {
        // NIGHT
        glClearColor(0.02f,0.04f,0.15f,1.0f);
    }

    glClear(GL_COLOR_BUFFER_BIT);
}
// SUN
void drawSun()
{
    GLfloat angle = skyAngle * PI / 180.0f;

    GLfloat sunX = 0.70f * cos(angle);

    GLfloat sunY = 0.15f + 0.70f * sin(angle);

    if(sin(angle) >= 0.0f)
    {
        glColor3f(1.0f,0.85f,0.0f);

        circle(sunX,sunY,0.10f);
    }
}

// MOON
void drawMoon()
{
    GLfloat angle = skyAngle * PI / 180.0f;

    GLfloat moonX = -0.70f * cos(angle);

    GLfloat moonY = 0.15f -0.70f * sin(angle);

    if(sin(angle) < 0.0f)
    {
        // MOON
        glColor3f(1.0f,1.0f,0.85f);

        circle(moonX,moonY,0.09f);

        // MOON SHADOW
        glColor3f(0.02f,0.04f,0.15f);

        circle(moonX + 0.035f,moonY + 0.015f,0.075f);
    }
}
// STARS
void drawStars()
{
    GLfloat value = sin(skyAngle * PI / 180.0f);

    if(value < 0.0f)
    {
        glPointSize(3.0f);

        glBegin(GL_POINTS);

        glColor3f(1.0f,1.0f,1.0f);

        glVertex2f(-0.85f, 0.80f);
        glVertex2f(-0.60f, 0.90f);
        glVertex2f(-0.35f, 0.75f);
        glVertex2f(-0.10f, 0.85f);

        glVertex2f(0.15f, 0.75f);
        glVertex2f(0.40f, 0.88f);
        glVertex2f(0.65f, 0.76f);
        glVertex2f(0.88f, 0.85f);

        glEnd();
    }
}
// CLOUDS
void drawClouds()
{
    GLfloat value = sin(skyAngle * PI / 180.0f);

    // Clouds only during daytime
    if(value >= 0.0f)
    {
        glPushMatrix();

        glTranslatef(cloudPosition,0.0f,0.0f);

        // CLOUD 1
        glColor3f(1.0f,1.0f,1.0f);

        circle(-0.72f,0.70f,0.07f);
        circle(-0.62f,0.73f,0.10f);
        circle(-0.50f,0.70f,0.07f);

        /*glBegin(GL_QUADS);

        glVertex2f(-0.78f,0.64f);
        glVertex2f(-0.45f,0.64f);
        glVertex2f(-0.45f,0.70f);
        glVertex2f(-0.78f,0.70f);*/

        glEnd();

        // CLOUD 2
        glColor3f(1.0f,1.0f,1.0f);

        circle(0.40f,0.78f,0.06f);
        circle(0.50f,0.82f,0.09f);
        circle(0.61f,0.78f,0.06f);

        /*glBegin(GL_QUADS);

        glVertex2f(0.34f,0.73f);
        glVertex2f(0.67f,0.73f);
        glVertex2f(0.67f,0.79f);
        glVertex2f( 0.34f,0.79f);*/

        glEnd();

        // SMALL CLOUD
        glColor3f(0.95f,0.95f,0.95f);

        circle(0.05f,0.62f,0.05f);
        circle(0.13f,0.65f,0.07f);
        circle(0.22f,0.62f,0.05f);

        /*glBegin(GL_QUADS);

        glVertex2f(0.00f,0.58f);
        glVertex2f(0.27f,0.58f);
        glVertex2f(0.27f,0.63f);
        glVertex2f(0.00f,0.63f);*/

        glEnd();

        glPopMatrix();
    }
}
// GREEN LAND
void drawLand()
{
    // GREEN LAND
    glBegin(GL_QUADS);

    glColor3f(0.10f,0.55f,0.10f);

    glVertex2f(-1.0f,-0.58f);
    glVertex2f(1.0f,-0.58f);
    glVertex2f(1.0f,-0.05f);
    glVertex2f(-1.0f,-0.05f);

    glEnd();

    // SIMPLE TRIANGLE GRASS
    glBegin(GL_TRIANGLES);

    glColor3f(0.02f,0.30f,0.02f);

    // Grass 1
    glVertex2f(-0.92f, -0.42f);
    glVertex2f(-0.88f, -0.42f);
    glVertex2f(-0.90f, -0.34f);

    glVertex2f(-0.90f, -0.42f);
    glVertex2f(-0.86f, -0.42f);
    glVertex2f(-0.88f, -0.36f);

    // Grass 2
    glVertex2f(-0.70f, -0.50f);
    glVertex2f(-0.66f, -0.50f);
    glVertex2f(-0.68f, -0.40f);

    glVertex2f(-0.68f, -0.50f);
    glVertex2f(-0.64f, -0.50f);
    glVertex2f(-0.66f, -0.43f);

    // Grass 3
    glVertex2f(-0.48f, -0.30f);
    glVertex2f(-0.44f, -0.30f);
    glVertex2f(-0.46f, -0.22f);

    glVertex2f(-0.46f, -0.30f);
    glVertex2f(-0.42f, -0.30f);
    glVertex2f(-0.44f, -0.24f);

    // Grass 4
    glVertex2f(-0.20f, -0.48f);
    glVertex2f(-0.16f, -0.48f);
    glVertex2f(-0.18f, -0.38f);

    glVertex2f(-0.18f, -0.48f);
    glVertex2f(-0.14f, -0.48f);
    glVertex2f(-0.16f, -0.41f);

    // Grass 5
    glVertex2f(0.05f, -0.28f);
    glVertex2f(0.09f, -0.28f);
    glVertex2f(0.07f, -0.20f);

    glVertex2f(0.07f, -0.28f);
    glVertex2f(0.11f, -0.28f);
    glVertex2f(0.09f, -0.23f);

    // Grass 6
    glVertex2f(0.30f, -0.45f);
    glVertex2f(0.34f, -0.45f);
    glVertex2f(0.32f, -0.35f);

    glVertex2f(0.32f, -0.45f);
    glVertex2f(0.36f, -0.45f);
    glVertex2f(0.34f, -0.39f);

    // Grass 7
    glVertex2f(0.58f, -0.32f);
    glVertex2f(0.62f, -0.32f);
    glVertex2f(0.60f, -0.23f);

    glVertex2f(0.60f, -0.32f);
    glVertex2f(0.64f, -0.32f);
    glVertex2f(0.62f, -0.26f);

    // Grass 8
    glVertex2f(0.82f, -0.50f);
    glVertex2f(0.86f, -0.50f);
    glVertex2f(0.84f, -0.40f);

    glVertex2f(0.84f, -0.50f);
    glVertex2f(0.88f, -0.50f);
    glVertex2f(0.86f, -0.43f);

    glEnd();
}
// POWER PLANT TOWER
void drawTower(GLfloat x,GLfloat scale)
{
    glPushMatrix();

    glTranslatef(x,0.18f,0.0f);

    glScalef(scale,scale,1.0f);

    // MAIN TOWER
    glBegin(GL_POLYGON);

    glColor3f(0.84f,0.80f,0.64f);

    glVertex2f(-0.17f,-0.35f);
    glVertex2f(0.17f,-0.35f);

    glVertex2f(0.12f,0.18f);
    glVertex2f(0.08f,0.42f);

    glVertex2f(-0.08f,0.42f);
    glVertex2f(-0.12f,0.18f);

    glEnd();

    // TOP
    glBegin(GL_QUADS);

    glColor3f(0.60f,0.57f,0.43f);

    glVertex2f(-0.08f,0.41f);
    glVertex2f(0.08f,0.41f);
    glVertex2f(0.08f,0.44f);
    glVertex2f(-0.08f,0.44f);

    glEnd();

    /*// HORIZONTAL LINES
    glBegin(GL_LINES);

    glColor3f(0.50f,0.47f,0.35f);

    glVertex2f(-0.13f,0.25f);
    glVertex2f(0.13f,0.25f);

    glVertex2f(-0.15f,0.08f);
    glVertex2f(0.15f,0.08f);

    glVertex2f(-0.16f,-0.10f);
    glVertex2f(0.16f,-0.10f);

    glEnd();*/

    // RED BANDS
    glBegin(GL_LINES);

    glColor3f(0.65f,0.08f,0.05f);

    glVertex2f(-0.11f,0.23f);
    glVertex2f(0.11f,0.23f);

    glVertex2f(-0.125f,0.095f);
    glVertex2f(0.125f,0.095f);

    glVertex2f(-0.145f,-0.10f);
    glVertex2f(0.145f,-0.10f);

    glEnd();

    /*// CHIMNEY
    glBegin(GL_QUADS);

    glColor3f(0.40f,0.40f,0.32f);

    glVertex2f(-0.025f,0.44f);
    glVertex2f(0.025f,0.44f);
    glVertex2f(0.025f,0.50f);
    glVertex2f(-0.025f,0.50f);

    glEnd();*/

    glPopMatrix();
}
// SMOKE
void drawSmoke(GLfloat x,GLfloat scale)
{
    glPushMatrix();

    glTranslatef(x,smokePosition,0.0f);

    glScalef(scale,scale,1.0f);

    // Smoke 1
    glColor3f(0.75f,0.75f,0.75f);

    circle(0.0f,0.59f,0.045f);

    // Smoke 2
    glColor3f(0.68f,0.68f,0.68f);

    circle(0.035f,0.66f,0.055f);

    // Smoke 3
    glColor3f(0.80f,0.80f,0.80f);

    circle(-0.025f,0.73f,0.055f);

    // Smoke 4
    glColor3f(0.72f,0.72f,0.72f);

    circle(0.04f,0.80f,0.045f);

    glPopMatrix();
}

// ALL SMOKE
void drawAllSmoke()
{
    drawSmoke(-0.65f,1.0f);

    drawSmoke(-0.25f,0.82f);

    drawSmoke(0.30f,1.0f);

    drawSmoke(0.65f,0.80f);
}
// BRIDGE
void drawBridge()
{
    // UPPER BEAM
    glBegin(GL_QUADS);

    glColor3f(0.60f,0.08f,0.05f);

    glVertex2f(-1.0f,-0.29f);
    glVertex2f(1.0f,-0.29f);
    glVertex2f(1.0f,-0.33f);
    glVertex2f(-1.0f,-0.33f);

    glEnd();

    // LOWER BEAM
    glBegin(GL_QUADS);

    glColor3f(0.48f,0.05f,0.04f);

    glVertex2f(-1.0f,-0.47f);
    glVertex2f(1.0f,-0.47f);
    glVertex2f(1.0f,-0.51f);
    glVertex2f(-1.0f,-0.51f);

    glEnd();

    // BRIDGE TRUSS
    glBegin(GL_LINES);

    glColor3f(0.65f,0.10f,0.06f);

    for(
        GLfloat x = -1.0f;x < 1.0f;x += 0.15f)
    {
        glVertex2f(x,-0.29f);

        glVertex2f(x + 0.15f,-0.51f);

        glVertex2f(x + 0.15f,-0.29f);

        glVertex2f(x,-0.51f);
    }
    glEnd();

    // BRIDGE SUPPORTS
    glBegin(GL_QUADS);

    glColor3f(0.50f,0.06f,0.04f);

    // Support 1
    glVertex2f(-0.82f,-0.51f);
    glVertex2f(-0.76f,-0.51f);
    glVertex2f(-0.76f,-0.65f);
    glVertex2f(-0.82f,-0.65f);

    // Support 2
    glVertex2f(-0.04f,-0.51f);
    glVertex2f(0.02f,-0.51f);
    glVertex2f(0.02f,-0.65f);
    glVertex2f(-0.04f,-0.65f);

    // Support 3
    glVertex2f(0.76f,-0.51f);
    glVertex2f(0.82f,-0.51f);
    glVertex2f(0.82f,-0.65f);
    glVertex2f(0.76f,-0.65f);

    glEnd();

    // TRAIN TRACK
    glLineWidth(4.0f);

    glBegin(GL_LINES);

    glColor3f(0.18f,0.07f,0.02f);

    // Rail 1
    glVertex2f(-1.0f,-0.27f);
    glVertex2f(1.0f,-0.27f);

    // Rail 2
    glVertex2f(-1.0f,-0.36f);
    glVertex2f(1.0f,-0.36f);

    glEnd();

    // WOODEN SLEEPERS
    glLineWidth(3.0f);

    glBegin(GL_LINES);

    glColor3f(0.25f,0.10f,0.03f);

    for(GLfloat x = -1.0f;x <= 1.0f;x += 0.07f)
    {
        glVertex2f(x,-0.24f);
        glVertex2f(x,-0.39f);
    }
    glEnd();
}
// TRAIN
void drawTrain()
{
    glPushMatrix();

    // Move train from right to left
    glTranslatef(trainPosition, 0.0f, 0.0f);

    // Position train on bridge
    glTranslatef(0.0f, 0.08f, 0.0f);

    // Resize train
    glScalef(0.55f, 0.55f, 1.0f);

    // TRAIN COMPARTMENT 1
    glBegin(GL_QUADS);

    glColor3ub(43, 50, 54);

    glVertex2f(-0.70,-0.60);
    glVertex2f(-0.80,-0.78);
    glVertex2f(-0.80,-0.80);
    glVertex2f(-0.70,-0.80);

    glEnd();

    glBegin(GL_QUADS);

    glColor3ub(43, 50, 54);

    glVertex2f(-0.70,-0.60);
    glVertex2f(-0.70,-0.62);
    glVertex2f(0.10,-0.62);
    glVertex2f(0.10,-0.60);

    glEnd();

    // Upper blue part
    glBegin(GL_QUADS);

    glColor3ub(65, 90, 173);

    glVertex2f(-0.70,-0.62);
    glVertex2f(-0.70,-0.64);
    glVertex2f(0.10,-0.64);
    glVertex2f(0.10,-0.62);

    glEnd();

    glBegin(GL_QUADS);

    glColor3ub(65, 90, 173);

    glVertex2f(-0.70,-0.64);
    glVertex2f(-0.70,-0.65);
    glVertex2f(0.10,-0.65);
    glVertex2f(0.10,-0.64);

    glEnd();

    glBegin(GL_QUADS);

    glColor3ub(43, 50, 54);

    glVertex2f(-0.70,-0.78);
    glVertex2f(-0.70,-0.80);
    glVertex2f(0.10,-0.80);
    glVertex2f(0.10,-0.78);

    glEnd();

    // Black part
    glBegin(GL_QUADS);

    glColor3ub(43, 50, 54);

    glVertex2f(-0.7,-0.65);
    glVertex2f(-0.7,-0.73);
    glVertex2f(0.10,-0.73);
    glVertex2f(0.10,-0.65);

    glEnd();

    // White part
    glBegin(GL_QUADS);

    glColor3ub(255,255,255);

    glVertex2f(-0.7,-0.73);
    glVertex2f(-0.7,-0.78);
    glVertex2f(0.10,-0.78);
    glVertex2f(0.10,-0.73);

    glEnd();

    // Lower blue part
    glBegin(GL_QUADS);

    glColor3ub(65, 90, 173);

    glVertex2f(-0.66,-0.75);
    glVertex2f(-0.69,-0.78);
    glVertex2f(0.10,-0.78);
    glVertex2f(0.10,-0.75);

    glEnd();

    // Joint
    glBegin(GL_QUADS);

    glColor3ub(43, 50, 54);

    glVertex2f(0.10,-0.60);
    glVertex2f(0.10,-0.80);
    glVertex2f(0.12,-0.80);
    glVertex2f(0.12,-0.64);

    glEnd();

    // TRAIN COMPARTMENT 2
    glBegin(GL_QUADS);

    glColor3ub(255,255,255);

    glVertex2f(0.14,-0.78);
    glVertex2f(0.14,-0.62);
    glVertex2f(0.95,-0.62);
    glVertex2f(0.95,-0.78);

    glEnd();

    glBegin(GL_QUADS);

    glColor3ub(43, 50, 54);

    glVertex2f(0.17,-0.60);
    glVertex2f(0.14,-0.62);
    glVertex2f(0.95,-0.62);
    glVertex2f(0.95,-0.60);

    glEnd();

    // Black part
    glBegin(GL_QUADS);

    glColor3ub(43, 50, 54);

    glVertex2f(0.22,-0.62);
    glVertex2f(0.22,-0.73);
    glVertex2f(0.95,-0.73);
    glVertex2f(0.95,-0.62);

    glEnd();

    // Upper blue
    glBegin(GL_QUADS);

    glColor3ub(65, 90, 173);

    glVertex2f(0.14,-0.62);
    glVertex2f(0.14,-0.65);
    glVertex2f(0.95,-0.65);
    glVertex2f(0.95,-0.62);

    glEnd();

    // Lower blue
    glBegin(GL_QUADS);

    glColor3ub(65, 90, 173);

    glVertex2f(0.22,-0.75);
    glVertex2f(0.19,-0.78);
    glVertex2f(0.95,-0.78);
    glVertex2f(0.95,-0.75);

    glEnd();

    // Bottom
    glBegin(GL_QUADS);

    glColor3ub(43, 50, 54);

    glVertex2f(0.14,-0.78);
    glVertex2f(0.17,-0.80);
    glVertex2f(0.95,-0.80);
    glVertex2f(0.95,-0.78);

    glEnd();

    // Side
    glBegin(GL_QUADS);

    glColor3ub(43, 50, 54);

    glVertex2f(0.14,-0.62);
    glVertex2f(0.14,-0.78);
    glVertex2f(0.17,-0.78);
    glVertex2f(0.17,-0.62);

    glEnd();

    glBegin(GL_QUADS);

    glColor3ub(43, 50, 54);

    glVertex2f(0.95,-0.60);
    glVertex2f(0.95,-0.80);
    glVertex2f(0.98,-0.80);
    glVertex2f(0.98,-0.63);

    glEnd();

    glBegin(GL_QUADS);

    glColor3ub(27, 33, 36);

    glVertex2f(0.12,-0.75);
    glVertex2f(0.12,-0.78);
    glVertex2f(0.14,-0.78);
    glVertex2f(0.14,-0.75);

    glEnd();

    glBegin(GL_QUADS);

    glColor3ub(43, 50, 54);

    glVertex2f(0.98,-0.75);
    glVertex2f(0.98,-0.78);
    glVertex2f(1.0,-0.78);
    glVertex2f(1.0,-0.75);

    glEnd();

    // ENGINE WINDOW

    glBegin(GL_QUADS);

    glColor3ub(160, 212, 235);

    glVertex2f(-0.727,-0.65);
    glVertex2f(-0.76,-0.71);
    glVertex2f(-0.76,-0.73);
    glVertex2f(-0.72,-0.70);

    glEnd();

    // WINDOWS - FIRST COMPARTMENT
    glColor3ub(160, 212, 235);

    GLfloat windows1[][2] =
    {
        {-0.65,-0.66}, {-0.57,-0.66},
        {-0.49,-0.66}, {-0.41,-0.66},
        {-0.33,-0.66}, {-0.24,-0.66},
        {-0.16,-0.66}, {-0.08,-0.66},
        { 0.00,-0.66}
    };
    for(int i = 0; i < 9; i++)
    {
        glBegin(GL_QUADS);

        glVertex2f(windows1[i][0], windows1[i][1]);
        glVertex2f(windows1[i][0], -0.72);
        glVertex2f(windows1[i][0] + 0.05, -0.72);
        glVertex2f(windows1[i][0] + 0.05, -0.66);

        glEnd();
    }
    // WINDOWS - SECOND COMPARTMENT
    GLfloat windows2[] =
    {
        0.25, 0.33, 0.41, 0.49,
        0.57, 0.65, 0.73, 0.81, 0.89
    };
    for(int i = 0; i < 9; i++)
    {
        glBegin(GL_QUADS);

        glVertex2f(windows2[i], -0.66);
        glVertex2f(windows2[i], -0.72);
        glVertex2f(windows2[i] + 0.05, -0.72);
        glVertex2f(windows2[i] + 0.05, -0.66);

        glEnd();
    }
    glPopMatrix();
}
// BOAT 1
void drawBoat1()
{
    glPushMatrix();

    glTranslatef(position1,-0.68f,0.0f);

    // BODY
    glBegin(GL_QUADS);

    glColor3f(0.0f,0.0f,0.0f);

    glVertex2f(-0.18f,-0.05f);
    glVertex2f(0.18f,-0.05f);
    glVertex2f(0.12f,-0.13f);
    glVertex2f(-0.12f,-0.13f);

    glEnd();

    // UPPER PART
    glBegin(GL_QUADS);

    glColor3f(0.90f,0.05f,0.05f);

    glVertex2f(-0.12f,-0.05f);
    glVertex2f(0.12f,-0.05f);
    glVertex2f(0.08f,0.03f);
    glVertex2f(-0.08f,0.03f);

    glEnd();

    glPopMatrix();
}
// BOAT 2
void drawBoat2()
{
    glPushMatrix();

    glTranslatef(position2,-0.83f,0.0f);

    // BODY
    glBegin(GL_QUADS);

    glColor3f(0.0f,0.45f,0.05f);

    glVertex2f(-0.18f,-0.05f);
    glVertex2f(0.18f,-0.05f);
    glVertex2f(0.12f,-0.13f);
    glVertex2f(-0.12f,-0.13f);

    glEnd();

    // UPPER PART
    glBegin(GL_QUADS);

    glColor3f(1.0f,0.75f,0.0f);

    glVertex2f(-0.12f,-0.05f);
    glVertex2f(0.12f,-0.05f);
    glVertex2f(0.08f,0.03f);
    glVertex2f(-0.08f,0.03f);

    glEnd();

    glPopMatrix();
}

// RAIN - FULL

void drawRain()
{
    GLfloat value = sin(skyAngle * PI / 180.0f);

    // Rain at night
    if(value < -0.25f)
    {
        glLineWidth(1.5f);

        glBegin(GL_LINES);

        glColor3f(0.65f,0.80f,1.0f);

        // COLUMN 1
        glVertex2f(-0.95f,0.95f + rainMove);
        glVertex2f(-0.99f,0.82f + rainMove);

        glVertex2f(-0.82f,0.70f + rainMove);
        glVertex2f(-0.86f,0.57f + rainMove);

        glVertex2f(-0.70f,0.45f + rainMove);
        glVertex2f(-0.74f,0.32f + rainMove);

        glVertex2f(-0.58f,0.20f + rainMove);
        glVertex2f(-0.62f,0.07f + rainMove);

        glVertex2f(-0.46f,-0.05f + rainMove);
        glVertex2f(-0.50f,-0.18f + rainMove);

        glVertex2f(-0.34f,-0.30f + rainMove);
        glVertex2f(-0.38f,-0.43f + rainMove);

        glVertex2f(-0.22f,-0.55f + rainMove);
        glVertex2f(-0.26f,-0.68f + rainMove);

        glVertex2f(-0.10f,-0.70f + rainMove);
        glVertex2f(-0.14f,-0.84f + rainMove);

        // COLUMN 2
        glVertex2f(-0.65f,0.95f + rainMove);
        glVertex2f(-0.69f,0.82f + rainMove);

        glVertex2f(-0.52f,0.72f + rainMove);
        glVertex2f(-0.56f,0.59f + rainMove);

        glVertex2f(-0.40f,0.48f + rainMove);
        glVertex2f(-0.44f,0.35f + rainMove);

        glVertex2f(-0.28f,0.24f + rainMove);
        glVertex2f(-0.32f,0.11f + rainMove);

        glVertex2f(-0.16f,-0.01f + rainMove);
        glVertex2f(-0.20f,-0.14f + rainMove);

        glVertex2f(-0.04f,-0.28f + rainMove);
        glVertex2f(-0.08f,-0.41f + rainMove);

        glVertex2f(0.08f,-0.55f + rainMove);
        glVertex2f(0.04f,-0.68f + rainMove);

        glVertex2f(0.20f,-0.70f + rainMove);
        glVertex2f(0.16f,-0.84f + rainMove);

        // COLUMN 3
        glVertex2f(-0.30f,0.95f + rainMove);
        glVertex2f(-0.34f,0.82f + rainMove);

        glVertex2f(-0.17f,0.70f + rainMove);
        glVertex2f(-0.21f,0.57f + rainMove);

        glVertex2f(-0.04f,0.44f + rainMove);
        glVertex2f(-0.08f,0.31f + rainMove);

        glVertex2f(0.09f,0.18f + rainMove);
        glVertex2f(0.05f,0.05f + rainMove);

        glVertex2f(0.22f,-0.08f + rainMove);
        glVertex2f(0.18f,-0.21f + rainMove);

        glVertex2f(0.35f,-0.34f + rainMove);
        glVertex2f(0.31f,-0.47f + rainMove);

        glVertex2f(0.44f,-0.60f + rainMove);
        glVertex2f(0.40f,-0.73f + rainMove);

        glVertex2f(0.53f,-0.75f + rainMove);

        glVertex2f(0.49f,-0.88f + rainMove);

        // COLUMN 4
        glVertex2f(0.05f,0.95f + rainMove);
        glVertex2f(0.01f,0.82f + rainMove);

        glVertex2f(0.18f,0.70f + rainMove);
        glVertex2f(0.14f,0.57f + rainMove);

        glVertex2f(0.31f,0.45f + rainMove);
        glVertex2f(0.27f,0.32f + rainMove);

        glVertex2f(0.44f,0.20f + rainMove);
        glVertex2f( 0.40f,0.07f + rainMove);

        glVertex2f(0.57f,-0.05f + rainMove);
        glVertex2f(0.53f,-0.18f + rainMove);

        glVertex2f(0.70f,-0.30f + rainMove);
        glVertex2f(0.66f,-0.43f + rainMove);

        glVertex2f(0.83f,-0.55f + rainMove);
        glVertex2f(0.79f,-0.68f + rainMove);

        glVertex2f(0.92f,-0.70f + rainMove);
        glVertex2f(0.88f,-0.84f + rainMove);

        // COLUMN 5
        glVertex2f(0.40f,0.95f + rainMove);
        glVertex2f(0.36f,0.82f + rainMove);

        glVertex2f(0.53f,0.70f + rainMove);
        glVertex2f(0.49f,0.57f + rainMove);

        glVertex2f(0.66f,0.45f + rainMove);
        glVertex2f(0.62f,0.32f + rainMove);

        glVertex2f(0.79f,0.20f + rainMove);
        glVertex2f(0.75f,0.07f + rainMove);

        glVertex2f(0.90f,-0.05f + rainMove);
        glVertex2f(0.86f,-0.18f + rainMove);

        glVertex2f(0.95f,-0.30f + rainMove);
        glVertex2f(0.91f,-0.43f + rainMove);

        // COLUMN 6
        glVertex2f(-0.95f,0.40f + rainMove);
        glVertex2f(-0.99f,0.27f + rainMove);

        glVertex2f(-0.85f,0.15f + rainMove);
        glVertex2f(-0.89f,0.02f + rainMove);

        glVertex2f(-0.76f,-0.10f + rainMove);
        glVertex2f(-0.80f,-0.23f + rainMove);

        glVertex2f(-0.67f,-0.36f + rainMove);
        glVertex2f(-0.71f,-0.49f + rainMove);

        glVertex2f(-0.57f,-0.62f + rainMove);
        glVertex2f(-0.61f,-0.75f + rainMove);

        glVertex2f(-0.48f,-0.80f + rainMove);
        glVertex2f(-0.52f,-0.93f + rainMove);

        // COLUMN 7
        glVertex2f(0.95f,0.40f + rainMove);
        glVertex2f(0.91f,0.27f + rainMove);

        glVertex2f(0.82f,0.15f + rainMove);
        glVertex2f(0.78f,0.02f + rainMove);

        glVertex2f(0.69f,-0.10f + rainMove);
        glVertex2f(0.65f,-0.23f + rainMove);

        glVertex2f(0.56f,-0.36f + rainMove);
        glVertex2f(0.52f,-0.49f + rainMove);

        glVertex2f(0.43f,-0.62f + rainMove);
        glVertex2f(0.39f,-0.75f + rainMove);

        glVertex2f(0.30f,-0.80f + rainMove);
        glVertex2f(0.26f,-0.93f + rainMove);

        glEnd();
    }
}
// SOUND
void sound()
{
    PlaySound(
        TEXT("a.wav"),
        NULL,
        SND_ASYNC |
        SND_FILENAME |
        SND_LOOP
    );
}
// WATER
void drawWater()
{

    glBegin(GL_QUADS);

    glColor3f(0.0f,0.35f,0.80f);

    glVertex2f(-1.0f,-1.0f);
    glVertex2f(1.0f,-1.0f);
    glVertex2f(1.0f,-0.58f);
    glVertex2f(-1.0f,-0.58f);

    glEnd();

    // WATER WAVES
    glBegin(GL_LINES);

    glColor3f(0.3f,0.7f,1.0f);

    // ROW 1
    glVertex2f(-0.90f,-0.65f);
    glVertex2f(-0.65f,-0.65f);

    glVertex2f(-0.40f,-0.65f);
    glVertex2f(-0.15f,-0.65f);

    glVertex2f(0.10f,-0.65f);
    glVertex2f(0.35f,-0.65f);

    glVertex2f(0.60f,-0.65f);
    glVertex2f(0.85f,-0.65f);

    // ROW 2
    glVertex2f(-0.75f,-0.75f);
    glVertex2f(-0.50f,-0.75f);

    glVertex2f(-0.25f,-0.75f);
    glVertex2f(0.00f,-0.75f);

    glVertex2f(0.25f,-0.75f);
    glVertex2f(0.50f,-0.75f);

    glVertex2f(0.70f,-0.75f);
    glVertex2f(0.95f,-0.75f);

    // ROW 3
    glVertex2f(-0.90f,-0.86f);
    glVertex2f(-0.65f,-0.86f);

    glVertex2f(-0.40f,-0.86f);
    glVertex2f(-0.15f,-0.86f);

    glVertex2f(0.10f,-0.86f);
    glVertex2f(0.35f,-0.86f);

    glVertex2f(0.60f,-0.86f);
    glVertex2f(0.85f,-0.86f);

    // ROW 4
    glVertex2f(-0.75f,-0.96f);
    glVertex2f(-0.50f,-0.96f);

    glVertex2f(-0.25f,-0.96f);
    glVertex2f(0.00f,-0.96f);

    glVertex2f(0.25f,-0.96f);
    glVertex2f(0.50f,-0.96f);

    glVertex2f(0.70f,-0.96f);
    glVertex2f(0.95f,-0.96f);

    glEnd();
}

// DISPLAY
void display()
{
    // BACKGROUND
    drawBackground();

    glLoadIdentity();

    // SKY
    drawStars();

    drawSun();

    drawMoon();

    drawClouds();

    // GREEN LAND
    drawLand();

    // POWER PLANTS
    drawTower(-0.65f,1.0f);

    drawTower(-0.25f,0.82f);

    drawTower(0.30f,1.0f);

    drawTower(0.65f,0.80f);

    // SMOKE
    drawAllSmoke();

    // WATER
    drawWater();

    // BRIDGE
    drawBridge();

    // BOATS
    drawBoat1();

    drawBoat2();

    // TRAIN
    drawTrain();

    // RAIN
    drawRain();

    glFlush();
}
// MAIN
int main(
    int argc,
    char** argv
)
{
    glutInit(&argc,argv);

    glutInitWindowSize(900,600);

    glutInitWindowPosition(50,50);

    glutCreateWindow(
        "Power Plant Animation"
    );
    glutDisplayFunc(
        display
    );

    init();

    glutTimerFunc(
        50,
        update,
        0
    );
    // TRAIN SOUND
    sound();

    glutMainLoop();

    return 0;
}
