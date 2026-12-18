#include<windows.h>
#include <GL/glut.h>
#define PI 3.1416
#include<math.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <stdio.h>

// winmm link na korei PlaySound cholbe (runtime e winmm.dll load kore)
typedef BOOL (WINAPI *PlaySoundA_t)(LPCSTR, HMODULE, DWORD);
static BOOL SafePlaySound(LPCSTR name, HMODULE hmod, DWORD flags)
{
    static HMODULE lib = LoadLibraryA("winmm.dll");
    static PlaySoundA_t fn = lib ? (PlaySoundA_t)(void*)GetProcAddress(lib, "PlaySoundA") : NULL;
    return fn ? fn(name, hmod, flags) : FALSE;
}

GLfloat wheelAngle = 0;
GLfloat HRwheelRotate = 1;
GLfloat HRcloud1 = 0;
GLfloat HRcloud2 = 0;
GLfloat HRcloud3 = 0;
GLfloat HRcloud4 = 0;
GLfloat HRkitex = 0;
GLfloat HRkitey = 0;
GLfloat HRkiteScale = 1;
GLfloat HRkiteMove = 1;
GLfloat HRballoonX = 0;
GLfloat HRballoonScale = 1;
GLfloat HRballoonMove = 1;
GLfloat HRbirdsx = 0;
GLfloat HRbirdsy = 0;
GLfloat HRbirdScale = 1;
GLfloat HRisMoving = 0;
GLfloat HRsmoke1 = 0;
GLfloat HRsmokeScale1 = 1;
GLfloat HRsmokeOp1 = 1;
GLfloat HRsmoke2 = -15;
GLfloat HRsmokeScale2 = 1;
GLfloat HRsmokeOp2 = 1;
GLfloat HRcloth1 = 0.0f;
GLfloat HRcloth2 = 0.0f;
GLfloat HRcloth3 = 0.0f;
GLfloat HRclothDir = 1.0f;
GLfloat HRrippleX1 = 0.0f;
GLfloat HRrippleX2 = 0.0f;
GLfloat HRrippleX3 = 0.0f;
GLfloat HRflag = 0.0f;


void drawCircle(GLfloat p1, GLfloat q1, GLfloat r1, int red, int green, int blue)
{
    int i;
    int tringle2 = 40;
    GLfloat tp2 = 2.0f * PI;
    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(red, green, blue);
    glVertex2f(p1, q1);
    for(i = 0; i <= tringle2; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp2 / tringle2)),
            q1 + (r1 * sin(i * tp2 / tringle2))
        );
    }

    glEnd();
}
// ================= SMALL TREE FUNCTION =================


void drawNtree(GLfloat x, GLfloat y, GLfloat scale)
{
    glPushMatrix();

    // x, y = exact trunk base location
    glTranslatef(x, y, 0);

    // size control
    glScalef(scale, scale, 1);

    // ====================== LEAVES ========================

    drawCircle(-5, 10, 6, 34, 139, 34);

    drawCircle(-10, 20, 12, 34, 139, 34);
    drawCircle(0, 20, 12, 34, 139, 34);

    drawCircle(-15, 30, 12, 34, 139, 34);
    drawCircle(10, 30, 12, 34, 139, 34);

    drawCircle(-5, 50, 12, 34, 139, 34);

    drawCircle(-10, 45, 10, 34, 139, 34);
    drawCircle(5, 40, 12, 34, 139, 34);


    // ================= WHITE FLOWER / DOTS ===============


    drawCircle(-5, 28, 2, 255, 255, 255);
    drawCircle(-5, 48, 2, 255, 255, 255);

    drawCircle(5, 48, 2, 255, 255, 255);
    drawCircle(0, 37, 2, 255, 255, 255);

    drawCircle(-10, 43, 2.5, 255, 255, 255);


    // ======================= TRUNK ========================


    glBegin(GL_TRIANGLE_FAN);
    glColor3ub(75,35,5);

    glVertex2f(0,0);
    glVertex2f(3,0);
    glVertex2f(2,10);
    glVertex2f(-3,40);

    glEnd();


    // =====================================================
    // ==================== LEFT BRANCH ====================
    // =====================================================

    glBegin(GL_QUADS);
    glColor3ub(75,35,5);

    glVertex2f(0,0);
    glVertex2f(3,0);
    glVertex2f(-1,10);
    glVertex2f(-7,20);

    glEnd();


    // =====================================================
    // ==================== RIGHT BRANCH ===================
    // =====================================================

    glBegin(GL_QUADS);
    glColor3ub(75,35,5);

    glVertex2f(-1,0);
    glVertex2f(3,0);
    glVertex2f(4,20);
    glVertex2f(7,50);

    glEnd();

    glPopMatrix();
}
void SmokeCircle(GLfloat p1, GLfloat q1, GLfloat r1, int red, int green, int blue, GLfloat alpha)
{
    int i;
    int triangle = 40;
    GLfloat tp = 2.0f * PI;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBegin(GL_TRIANGLE_FAN);

    glColor4f(red / 255.0f,
              green / 255.0f,
              blue / 255.0f,
              alpha);

    glVertex2f(p1, q1);

    for(i = 0; i <= triangle; i++)
    {
        glVertex2f(
            p1 + (r1 * cos(i * tp / triangle)),
            q1 + (r1 * sin(i * tp / triangle))
        );
    }

    glEnd();

    glDisable(GL_BLEND);
}





void drawHotAirBalloon()
{
    //============= Hot Air Balloon =============

    drawCircle(104, 756, 49.5, 220, 20, 60);

    glBegin(GL_POLYGON);
    glColor3ub(220,20,60);
    glVertex2f(75, 717);
    glVertex2f(87, 710);
    glVertex2f(90, 704);
    glVertex2f(86, 704);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(220,20,60);
    glVertex2f(99, 708);
    glVertex2f(112, 708);
    glVertex2f(111, 704);
    glVertex2f(99, 704);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(220,20,60);
    glVertex2f(136, 719);
    glVertex2f(126, 713);
    glVertex2f(120, 704);
    glVertex2f(123, 704);
    glEnd();

    // Gold left upper
    glBegin(GL_POLYGON);
    glColor3ub(255,215,0);
    glVertex2f(86, 710);
    glVertex2f(99, 708);
    glVertex2f(99, 704);
    glVertex2f(90, 704);
    glEnd();

    // Gold right upper
    glBegin(GL_POLYGON);
    glColor3ub(255,215,0);
    glVertex2f(112, 708);
    glVertex2f(126, 713);
    glVertex2f(120, 704);
    glVertex2f(111, 704);
    glEnd();

    // Gold left upper body
    glBegin(GL_POLYGON);
    glColor3ub(255,215,0);
    glVertex2f(86, 710);
    glVertex2f(79, 722);
    glVertex2f(73, 735);
    glVertex2f(90, 742);
    glVertex2f(93, 728);
    glVertex2f(99, 708);
    glEnd();

    // Gold left body
    glBegin(GL_POLYGON);
    glColor3ub(255,215,0);
    glVertex2f(73, 735);
    glVertex2f(69, 746);
    glVertex2f(67, 756);
    glVertex2f(67, 766);
    glVertex2f(69, 776);
    glVertex2f(90, 780);
    glVertex2f(89, 769);
    glVertex2f(89, 757);
    glVertex2f(90, 742);
    glEnd();

    // Gold left bottom
    glBegin(GL_POLYGON);
    glColor3ub(255,215,0);
    glVertex2f(69, 776);
    glVertex2f(74, 788);
    glVertex2f(84, 799);
    glVertex2f(93, 805);
    glVertex2f(101, 806);
    glVertex2f(95, 797);
    glVertex2f(92, 790);
    glVertex2f(90, 780);
    glEnd();

    // Gold right upper body
    glBegin(GL_POLYGON);
    glColor3ub(255,215,0);
    glVertex2f(112, 708);
    glVertex2f(116, 722);
    glVertex2f(119, 736);
    glVertex2f(121, 751);
    glVertex2f(142, 751);
    glVertex2f(139, 739);
    glVertex2f(134, 727);
    glVertex2f(126, 713);
    glEnd();

    // Gold right body
    glBegin(GL_POLYGON);
    glColor3ub(255,215,0);
    glVertex2f(121, 751);
    glVertex2f(121, 764);
    glVertex2f(121, 776);
    glVertex2f(118, 788);
    glVertex2f(114, 798);
    glVertex2f(110, 806);
    glVertex2f(118, 804);
    glVertex2f(124, 800);
    glVertex2f(130, 795);
    glVertex2f(137, 785);
    glVertex2f(142, 775);
    glVertex2f(143, 764);
    glVertex2f(142, 751);
    glEnd();

    // Brown connector
    glBegin(GL_POLYGON);
    glColor3ub(101,67,33);
    glVertex2f(86, 704);
    glVertex2f(124, 704);
    glVertex2f(122, 697);
    glVertex2f(89, 697);
    glEnd();

    // Ropes
    glLineWidth(2.5f);

    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(90, 697);
    glVertex2f(95, 680);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(99, 697);
    glVertex2f(102, 680);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(112, 697);
    glVertex2f(109, 680);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(0,0,0);
    glVertex2f(120, 697);
    glVertex2f(116, 680);
    glEnd();

    // Basket upper
    glBegin(GL_POLYGON);
    glColor3ub(100,65,23);
    glVertex2f(92, 680);
    glVertex2f(92, 676);
    glVertex2f(119, 676);
    glVertex2f(119, 680);
    glEnd();

    // Basket
    glBegin(GL_POLYGON);
    glColor3ub(127,85,30);
    glVertex2f(94, 676);
    glVertex2f(116, 676);
    glVertex2f(116, 662);
    glVertex2f(94, 662);
    glEnd();
}
void drawFlower(GLfloat x, GLfloat y, GLfloat scale,
                int red, int green, int blue)
{
    glPushMatrix();

    glTranslatef(x, y, 0);
    glScalef(scale, scale, 1);

    // Stem
    glLineWidth(3.0f);
    glBegin(GL_LINES);
    glColor3ub(10, 110, 10);
    glVertex2f(0, 0);
    glVertex2f(0, -90);
    glEnd();

    // Flower petals
    drawCircle(1, 15, 9.7, red, green, blue);
    drawCircle(14, 4, 9.7, red, green, blue);
    drawCircle(9, -11, 9.7, red, green, blue);
    drawCircle(-9, -12, 9.7, red, green, blue);
    drawCircle(-13, 5, 9.7, red, green, blue);

    // Center
    drawCircle(0, 0, 7.7, 255, 255, 30);

    // Right leaf
    glBegin(GL_POLYGON);
    glColor3ub(0, 102, 0);
    glVertex2f(0, -72);
    glVertex2f(4, -61);
    glVertex2f(12, -50);
    glVertex2f(23, -44);
    glVertex2f(35, -43);
    glVertex2f(31, -54);
    glVertex2f(25, -65);
    glVertex2f(15, -70);
    glEnd();

    // Left leaf
    glBegin(GL_POLYGON);
    glColor3ub(0, 102, 0);
    glVertex2f(0, -76);
    glVertex2f(-5, -64);
    glVertex2f(-11, -53);
    glVertex2f(-22, -44);
    glVertex2f(-35, -42);
    glVertex2f(-33, -56);
    glVertex2f(-27, -66);
    glVertex2f(-13, -73);
    glEnd();

    glPopMatrix();
}
void drawTree(GLfloat x, GLfloat y, GLfloat scale)
{
    glPushMatrix();

    glTranslatef(x, y, 0);
    glScalef(scale, scale, 1);

    // Trunk
    glBegin(GL_QUADS);
    glColor3ub(105, 65, 30);
    glVertex2f(45, 0);
    glVertex2f(65, 0);
    glVertex2f(65, 75);
    glVertex2f(45, 75);
    glEnd();

    // Bottom foliage
    glBegin(GL_TRIANGLES);
    glColor3ub(35, 115, 40);
    glVertex2f(0, 45);
    glVertex2f(110, 45);
    glVertex2f(55, 130);
    glEnd();

    // Middle foliage
    glBegin(GL_TRIANGLES);
    glColor3ub(40, 130, 45);
    glVertex2f(10, 90);
    glVertex2f(100, 90);
    glVertex2f(55, 170);
    glEnd();

    // Top foliage
    glBegin(GL_TRIANGLES);
    glColor3ub(45, 145, 50);
    glVertex2f(20, 135);
    glVertex2f(90, 135);
    glVertex2f(55, 205);
    glEnd();

    glPopMatrix();
}

void drawCart(int red, int green, int blue)
{
    //Top Part

    glBegin(GL_QUADS);
    glColor3ub(red, green, blue);
    glVertex2f(24, 17);
    glVertex2f(16, 30);
    glVertex2f(-15, 30);
    glVertex2f(-24, 17);
    glEnd();

// dag gula
    glLineWidth(2.5f);

    glBegin(GL_LINES);
    glColor3ub(10, 10, 10);
    glVertex2f(-13, 17);
    glVertex2f(-19, 0);
    glEnd();


    glBegin(GL_LINES);
    glVertex2f(0, 17);
    glVertex2f(0, 0);
    glEnd();


    glBegin(GL_LINES);
    glVertex2f(12, 17);
    glVertex2f(19, 0);
    glEnd();


    //Bottom Part

    glBegin(GL_QUADS);
    glColor3ub(red, green, blue);
    glVertex2f(25, 0);
    glVertex2f(-25, 0);
    glVertex2f(-17, -21);
    glVertex2f(16, -21);
    glEnd();
}

void drawGrassTuft(GLfloat x, GLfloat y, GLfloat scale)
{
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(scale, scale, 1);

    glBegin(GL_TRIANGLES);
    glColor3ub(34, 139, 34);

    // Blade 1 (leftmost, leaning left)
    glVertex2f(-2, 0);
    glVertex2f(-14, 30);
    glVertex2f(-6, 0);

    // Blade 2
    glVertex2f(-6, 0);
    glVertex2f(-4, 36);
    glVertex2f(-1, 0);

    // Blade 3 (middle, tallest, straight up)
    glVertex2f(-1, 0);
    glVertex2f(2, 42);
    glVertex2f(4, 0);

    // Blade 4
    glVertex2f(3, 0);
    glVertex2f(8, 34);
    glVertex2f(9, 0);

    // Blade 5 (rightmost, leaning right)
    glVertex2f(8, 0);
    glVertex2f(16, 26);
    glVertex2f(12, 0);

    glEnd();

    glPopMatrix();
}


// =====================================================================
// =====================================================================
//   NEW PART :  FARMERS + COWS + GOATS + STORY (Village -> Field ->
//               Market -> Village).   Keys:  s = play   S = pause
//               n = restart story
// =====================================================================
// =====================================================================

#define SC_VILLAGE 0
#define SC_FIELD   1
#define SC_MARKET  2

enum { PH_HOME_WAIT = 0, PH_VILLAGE_OUT, PH_FIELD_IN, PH_FIELD_WORK, PH_FIELD_OUT,
       PH_MARKET_IN, PH_MARKET_BUY, PH_MARKET_OUT, PH_VILLAGE_BACK, PH_HOME_END };

int   sceneId      = SC_VILLAGE;
int   phase        = PH_HOME_WAIT;
float phaseT       = 0;
float workProgress = 0;       // 0..1 while working in the field
float fadeA        = 0;       // black fade overlay
int   fadeState    = 0;       // 0 none, 1 fading out, 2 fading in
int   pendingPhase = 0;

// ---------------------------------------------------------------------
//  small helpers
// ---------------------------------------------------------------------
static float lerpf(float a, float b, float t) { return a + (b - a) * t; }
static float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

static void quadc(int r, int g, int b,
                  float x1, float y1, float x2, float y2,
                  float x3, float y3, float x4, float y4)
{
    glBegin(GL_QUADS);
    glColor3ub(r, g, b);
    glVertex2f(x1, y1); glVertex2f(x2, y2); glVertex2f(x3, y3); glVertex2f(x4, y4);
    glEnd();
}

static void tri(int r, int g, int b, float x1, float y1, float x2, float y2, float x3, float y3)
{
    glBegin(GL_TRIANGLES);
    glColor3ub(r, g, b);
    glVertex2f(x1, y1); glVertex2f(x2, y2); glVertex2f(x3, y3);
    glEnd();
}

static void drawEllipseA(GLfloat cx, GLfloat cy, GLfloat rx, GLfloat ry,
                         int r, int g, int b, GLfloat alpha)
{
    if(alpha < 1.0f)
    {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    }
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(r / 255.0f, g / 255.0f, b / 255.0f, alpha);
    glVertex2f(cx, cy);
    for(int i = 0; i <= 32; i++)
    {
        float a = 2.0f * PI * i / 32;
        glVertex2f(cx + rx * cos(a), cy + ry * sin(a));
    }
    glEnd();
    if(alpha < 1.0f) glDisable(GL_BLEND);
}

static void drawEllipse(GLfloat cx, GLfloat cy, GLfloat rx, GLfloat ry, int r, int g, int b)
{
    drawEllipseA(cx, cy, rx, ry, r, g, b, 1.0f);
}

static void skyQuad(float yTop, float yBot, int r1, int g1, int b1, int r2, int g2, int b2)
{
    glBegin(GL_QUADS);
    glColor3ub(r1, g1, b1);
    glVertex2f(0, yTop); glVertex2f(1672, yTop);
    glColor3ub(r2, g2, b2);
    glVertex2f(1672, yBot); glVertex2f(0, yBot);
    glEnd();
}

static void drawText(float x, float y, const char* s, void* font, int r, int g, int b)
{
    glColor3ub(r, g, b);
    glRasterPos2f(x, y);
    for(; *s; s++) glutBitmapCharacter(font, *s);
}

static float textWidth(const char* s, void* font)
{
    return (float)glutBitmapLength(font, (const unsigned char*)s);
}

// same clouds as the village scene (re-used in field + market)
static void drawClouds()
{
    glPushMatrix(); glTranslatef(HRcloud1, 0, 0);
    drawCircle(100, 830, 30, 255, 245, 220); drawCircle(140, 855, 39, 255, 245, 220);
    drawCircle(182, 835, 30, 255, 245, 220); drawCircle(142, 820, 35, 255, 245, 220);
    glPopMatrix();

    glPushMatrix(); glTranslatef(HRcloud2, 0, 0);
    drawCircle(550, 800, 30, 255, 245, 220); drawCircle(590, 825, 39, 255, 245, 220);
    drawCircle(632, 805, 30, 255, 245, 220); drawCircle(592, 790, 35, 255, 245, 220);
    glPopMatrix();

    glPushMatrix(); glTranslatef(HRcloud3, 0, 0);
    drawCircle(1050, 830, 30, 255, 245, 220); drawCircle(1090, 855, 39, 255, 245, 220);
    drawCircle(1132, 835, 30, 255, 245, 220); drawCircle(1092, 820, 35, 255, 245, 220);
    glPopMatrix();

    glPushMatrix(); glTranslatef(HRcloud4, 0, 0);
    drawCircle(1430, 850, 30, 255, 245, 220); drawCircle(1470, 875, 39, 255, 245, 220);
    drawCircle(1512, 855, 30, 255, 245, 220); drawCircle(1472, 840, 35, 255, 245, 220);
    glPopMatrix();
}

static void drawHut(float x, float y, float sc)
{
    glPushMatrix();
    glTranslatef(x, y, 0);
    glScalef(sc, sc, 1);
    quadc(235, 205, 150, -50, 0, 50, 0, 50, 55, -50, 55);
    tri(190, 140, 50, -68, 50, 68, 50, 0, 112);
    tri(165, 115, 40, -68, 50, 68, 50, 0, 56);
    quadc(110, 65, 30, -10, 0, 10, 0, 10, 34, -10, 34);
    quadc(110, 65, 30, 24, 22, 40, 22, 40, 40, 24, 40);
    quadc(80, 150, 190, 26, 24, 38, 24, 38, 38, 26, 38);
    glPopMatrix();
}

// =====================================================================
//   LIMBS + INVERSE KINEMATICS  (used for walking / digging poses)
//   angle convention: 0 = hanging straight down, + = swings toward +x
// =====================================================================
static void limb(float x, float y, float len, float w, float ang, int r, int g, int b)
{
    glPushMatrix();
    glTranslatef(x, y, 0);
    glRotatef(ang, 0, 0, 1);
    glBegin(GL_QUADS);
    glColor3ub(r, g, b);
    glVertex2f(-w / 2, 0);         glVertex2f(w / 2, 0);
    glVertex2f(w * 0.40f, -len);   glVertex2f(-w * 0.40f, -len);
    glEnd();
    drawCircle(0, 0, w / 2, r, g, b);
    glPopMatrix();
}

static void limb2(float sx, float sy, float l1, float l2, float w1, float w2,
                  float a1, float a2,
                  int r1, int g1, int b1, int r2, int g2, int b2)
{
    glPushMatrix();
    glTranslatef(sx, sy, 0);
    glRotatef(a1, 0, 0, 1);
    limb(0, 0, l1, w1, 0, r1, g1, b1);
    glTranslatef(0, -l1, 0);
    glRotatef(a2, 0, 0, 1);
    limb(0, 0, l2, w2, 0, r2, g2, b2);
    drawCircle(0, -l2, w2 * 0.62f, r2, g2, b2);
    glPopMatrix();
}

// two-bone IK. bend=+1 : elbow goes backwards (arms)  bend=-1 : knee goes forwards (legs)
static void ik2(float sx, float sy, float tx, float ty, float l1, float l2, float bend,
                float* a1d, float* a2d, float* ox, float* oy)
{
    float dx = tx - sx, dy = ty - sy;
    float d = sqrt(dx * dx + dy * dy);
    if(d < 0.001f) d = 0.001f;
    float maxd = l1 + l2 - 0.05f;
    if(d > maxd) { dx *= maxd / d; dy *= maxd / d; d = maxd; }
    float base = atan2(dx, -dy);
    float c = (l1 * l1 + d * d - l2 * l2) / (2.0f * l1 * d);
    c = clampf(c, -1.0f, 1.0f);
    float A = acos(c);
    float a1 = base - bend * A;
    float ex = sx + l1 * sin(a1), ey = sy - l1 * cos(a1);
    float abs2 = atan2(sx + dx - ex, -(sy + dy - ey));
    float a2 = abs2 - a1;
    while(a2 > PI)  a2 -= 2 * PI;
    while(a2 < -PI) a2 += 2 * PI;
    *a1d = a1 * 180.0f / PI;
    *a2d = a2 * 180.0f / PI;
    *ox = sx + dx;
    *oy = sy + dy;
}

// world (feet-relative) point -> torso frame (hip origin, leaned forward)
static void w2f(float wx, float wy, float hipY, float lean, float* fx, float* fy)
{
    float l = lean * PI / 180.0f;
    float dx = wx, dy = wy - hipY;
    *fx = dx * cos(l) - dy * sin(l);
    *fy = dx * sin(l) + dy * cos(l);
}

static void hoe(float x, float y, float ang, float bladeSign)
{
    glPushMatrix();
    glTranslatef(x, y, 0);
    glRotatef(ang, 0, 0, 1);
    quadc(120, 75, 35, -14, -1.6f, 58, -1.6f, 58, 1.6f, -14, 1.6f);
    quadc(150, 155, 165, 54, 0, 60, 0, 62, bladeSign * 17, 50, bladeSign * 17);
    glPopMatrix();
}

static void drawBag(float x, float y, int n)
{
    static const int ic[6][3] = { {220,50,40}, {70,170,70}, {255,150,20}, {120,55,130}, {235,205,40}, {200,60,60} };
    for(int i = 0; i < n && i < 6; i++)
        drawCircle(x - 6 + i * 2.6f, y - 6 + (i % 2) * 2.0f, 4.4f, ic[i][0], ic[i][1], ic[i][2]);
    quadc(185, 145, 85, x - 9, y - 7, x + 9, y - 7, x + 11, y - 27, x - 11, y - 27);
    quadc(150, 110, 55, x - 11, y - 23, x + 11, y - 23, x + 11, y - 27, x - 11, y - 27);
    glLineWidth(2.0f);
    glBegin(GL_LINE_STRIP);
    glColor3ub(110, 80, 40);
    glVertex2f(x - 7, y - 7); glVertex2f(x - 4, y + 1); glVertex2f(x, y + 3);
    glVertex2f(x + 4, y + 1); glVertex2f(x + 7, y - 7);
    glEnd();
}

// =====================================================================
//   FARMER / VILLAGER / VENDOR
//   type : 0 farmer (man, straw hat, hoe)   1 farmer woman (red sari, basket)
//          2 man (cap)   3 villager man (white cap)   4 woman (yellow blouse)
//   work : 0 walking   1 working (dig / plant)   2 standing
// =====================================================================
struct Farmer
{
    float x, y;
    int   facing;
    float wp;
    int   type;
    int   work;
    int   bag;
    int   visible;
    float scale;
    float handout;
    float pathS;
    int   vend;
};

Farmer farmerA, farmerB;
Farmer vendors[3];
Farmer bystanders[3];

static Farmer makeFarmer(int type, float x, float y, float scale)
{
    Farmer f;
    f.x = x; f.y = y; f.facing = 1; f.wp = 0; f.type = type; f.work = 2;
    f.bag = 0; f.visible = 1; f.scale = scale; f.handout = 0; f.pathS = 0; f.vend = 0;
    return f;
}

void drawFarmer(const Farmer& f)
{
    if(!f.visible) return;

    int  T = f.type;
    bool female  = (T == 1 || T == 4);
    bool working = (f.work == 1);
    bool walking = (f.work == 0);
    float wp = f.wp;
    float s = sin(wp), c = cos(wp);
    float e = 0.5f + 0.5f * sin(wp);

    const int skR = 168, skG = 115, skB = 74;     // skin
    const int fsR = 138, fsG = 92,  fsB = 58;     // far-side skin (darker)

    float hipY = 43.0f, lean = 0.0f;
    float f1x, f1y, f2x, f2y;
    if(walking)
    {
        hipY = 42.0f + 1.6f * fabs(s);
        f1x = 11 * s;  f1y = (c > 0) ? 6 * c : 0;
        f2x = -11 * s; f2y = (c < 0) ? -6 * c : 0;
    }
    else if(working && !female)
    {
        hipY = 40; lean = 12 + 24 * e;
        f1x = 16; f1y = 0; f2x = -9; f2y = 0;
    }
    else if(working && female)
    {
        hipY = 23; lean = 46 + 4 * sin(wp);
        f1x = 8; f1y = 0; f2x = -3; f2y = 0;
    }
    else
    {
        f1x = 5; f1y = 0; f2x = -5; f2y = 0;
    }

    glPushMatrix();
    glTranslatef(f.x, f.y, 0);
    glScalef(f.facing * f.scale, f.scale, 1.0f);

    drawEllipseA(0, 0, 26, 5, 0, 0, 0, 0.28f);       // shadow

    float a1, a2, ex, ey, hx, hy;

    // ---------------- legs ----------------
    ik2(0, hipY, f2x, f2y, 22, 22, -1, &a1, &a2, &ex, &ey);
    limb2(0, hipY, 22, 22, 9, 7.5f, a1, a2, fsR, fsG, fsB, fsR, fsG, fsB);
    drawEllipse(ex + 3, ey + 1.5f, 6.5f, 3.0f, 45, 32, 22);

    ik2(0, hipY, f1x, f1y, 22, 22, -1, &a1, &a2, &ex, &ey);
    limb2(0, hipY, 22, 22, 9, 7.5f, a1, a2, skR, skG, skB, skR, skG, skB);
    drawEllipse(ex + 3, ey + 1.5f, 6.5f, 3.0f, 55, 40, 28);

    // ---------------- lungi / sari ----------------
    int sr, sg, sb;                                   // main cloth colour
    if(!female)
    {
        sr = 40; sg = 80; sb = 150;
        if(T == 2) { sr = 130; sg = 60; sb = 60; }
        if(T == 3) { sr = 70;  sg = 120; sb = 80; }
        quadc(sr, sg, sb, -10, hipY + 4, 10, hipY + 4, 14.5f, hipY - 21, -14.5f, hipY - 21);
        glLineWidth(1.5f);
        glBegin(GL_LINES);
        glColor3ub(235, 235, 235);
        glVertex2f(-4, hipY + 2); glVertex2f(-6.5f, hipY - 20);
        glVertex2f(4, hipY + 2);  glVertex2f(6.5f, hipY - 20);
        glVertex2f(-12, hipY - 12); glVertex2f(12, hipY - 12);
        glEnd();
    }
    else
    {
        sr = 205; sg = 45; sb = 75;
        if(T == 4) { sr = 60; sg = 140; sb = 110; }
        float wid = 17 + (43 - hipY) * 0.28f;
        quadc(sr, sg, sb, -11, hipY + 4, 11, hipY + 4, wid, 7, -wid, 7);
        quadc(235, 190, 60, -wid, 7, wid, 7, wid + 0.4f, 11, -wid - 0.4f, 11);
    }

    // ---------------- upper body (leaned frame) ----------------
    glPushMatrix();
    glTranslatef(0, hipY, 0);
    glRotatef(-lean, 0, 0, 1);

    int shR, shG, shB;                                // shirt / blouse
    if(!female)
    {
        shR = 235; shG = 228; shB = 205;
        if(T == 2) { shR = 120; shG = 180; shB = 210; }
        if(T == 3) { shR = 210; shG = 95;  shB = 70; }
    }
    else
    {
        shR = 40; shG = 140; shB = 110;
        if(T == 4) { shR = 235; shG = 200; shB = 60; }
    }
    int slR = (int)(shR * 0.82f), slG = (int)(shG * 0.82f), slB = (int)(shB * 0.82f);

    bool hoeCarry   = (T == 0 && !working && !f.vend);
    bool basketHead = (T == 1 && !working && !f.vend);

    // hand targets in WORLD coordinates
    float nX, nY, fX, fY;                 // nX = near arm, fX = far arm
    if(working && !female)
    {
        float hxw = lerpf(14, 38, e), hyw = lerpf(84, 40, e);
        nX = hxw; nY = hyw; fX = hxw - 4; fY = hyw + 2;
    }
    else if(working && female)
    {
        nX = 30; nY = 4; fX = 24; fY = 10;
    }
    else if(f.vend)
    {
        nX = lerpf(8, 38, f.handout); nY = hipY + lerpf(-4, 12, f.handout);
        fX = 3; fY = hipY - 6;
    }
    else
    {
        if(f.bag > 0) { nX = 10; nY = hipY - 3; }
        else if(walking) { nX = -10 * s + 4; nY = hipY - 8; }
        else { nX = 3; nY = hipY - 6; }

        if(hoeCarry)        { fX = 22; fY = hipY + 18; }
        else if(basketHead) { fX = 13; fY = hipY + 55; }
        else if(walking)    { fX = 10 * s + 3; fY = hipY - 8; }
        else                { fX = -2; fY = hipY - 6; }
    }

    // far arm (behind torso)
    float tfx, tfy;
    w2f(fX, fY, hipY, lean, &tfx, &tfy);
    ik2(0, 32, tfx, tfy, 16, 15, +1, &a1, &a2, &hx, &hy);
    limb2(0, 32, 16, 15, 6.5f, 5.5f, a1, a2, slR, slG, slB, fsR, fsG, fsB);
    if(hoeCarry)             hoe(hx, hy, 150.0f + lean, +1);
    else if(T == 0 && working) hoe(hx, hy, lerpf(135, -38, e) + lean, -1);

    // torso
    quadc(shR, shG, shB, -9, 0, 9, 0, 10.5f, 33, -10.5f, 33);
    if(T == 0)  quadc(200, 55, 55, -10, 33, -3, 33, 9, 17, 2, 17);              // gamcha
    if(female)  quadc(sr, sg, sb, -10, 33, -3, 33, 9, 3, 1, 3);                 // sari pallu
    quadc(skR, skG, skB, -2, 33, 4.5f, 33, 4.5f, 39, -2, 39);                  // neck

    // head
    drawCircle(-1.5f, 49.5f, 9.6f, 20, 15, 12);                                 // hair
    drawCircle(2.5f, 47.0f, 8.6f, skR, skG, skB);                               // face
    drawCircle(-1.5f, 46.0f, 2.2f, fsR, fsG, fsB);                              // ear
    drawCircle(7.2f, 48.5f, 1.3f, 15, 10, 8);                                   // eye
    tri(150, 100, 62, 10.5f, 46.5f, 10.8f, 43.2f, 13.2f, 44.8f);                // nose
    if(!female) quadc(25, 18, 12, 6, 42.3f, 11, 42.3f, 11, 43.8f, 6, 43.8f);   // moustache

    if(T == 0)                                                                   // straw hat
    {
        drawEllipse(2, 56.5f, 17, 3.4f, 225, 190, 95);
        drawEllipse(2, 58.5f, 9.5f, 6.5f, 238, 205, 110);
        quadc(170, 60, 40, -6.5f, 57, 10.5f, 57, 10.3f, 59, -6.3f, 59);
    }
    else if(T == 2) drawEllipse(2, 56.5f, 9, 4.5f, 190, 50, 50);
    else if(T == 3) drawEllipse(2, 56, 8, 4.2f, 248, 248, 248);
    else if(female) drawEllipse(0.5f, 50, 11, 9.8f, sr, sg, sb);                 // head cloth

    if(female && T == 1)
    {
        drawCircle(2, 47, 8.4f, skR, skG, skB);                                  // face over head-cloth
        drawCircle(7.2f, 48.5f, 1.3f, 15, 10, 8);
        tri(150, 100, 62, 10.5f, 46.5f, 10.8f, 43.2f, 13.2f, 44.8f);
    }
    if(female && T == 4)
    {
        drawCircle(2, 47, 8.4f, skR, skG, skB);
        drawCircle(7.2f, 48.5f, 1.3f, 15, 10, 8);
        tri(150, 100, 62, 10.5f, 46.5f, 10.8f, 43.2f, 13.2f, 44.8f);
    }

    if(basketHead)                                                               // basket on head
    {
        drawEllipse(2, 59, 15, 5.5f, 200, 150, 60);
        drawCircle(-4, 63, 5, 70, 170, 70);
        drawCircle(3, 65, 5.5f, 220, 50, 40);
        drawCircle(10, 63, 4.5f, 255, 150, 20);
        glLineWidth(1.5f);
        glBegin(GL_LINES); glColor3ub(140, 95, 35);
        glVertex2f(-12, 59); glVertex2f(16, 59);
        glEnd();
    }

    // near arm (in front of torso)
    float tnx, tny;
    w2f(nX, nY, hipY, lean, &tnx, &tny);
    ik2(0, 32, tnx, tny, 16, 15, +1, &a1, &a2, &hx, &hy);
    limb2(0, 32, 16, 15, 6.5f, 5.5f, a1, a2, shR, shG, shB, skR, skG, skB);

    glPopMatrix();

    // shopping bag in the near hand
    if(f.bag > 0 && !working) drawBag(10, hipY - 3, f.bag);

    glPopMatrix();
}

// =====================================================================
//   COW + GOAT
// =====================================================================
static int cl255(int v) { return v < 0 ? 0 : (v > 255 ? 255 : v); }

static void legHoof(float x, float y, float len, float w, float ang, int r, int g, int b)
{
    r = cl255(r); g = cl255(g); b = cl255(b);
    limb(x, y, len, w, ang, r, g, b);
    float rad = ang * PI / 180.0f;
    float tx = x + len * sin(rad), ty = y - len * cos(rad);
    drawEllipse(tx + 1.5f, ty + 1.2f, w * 0.75f, 2.4f, 45, 35, 30);
}

static void drawCow(float ph, float amp, float graze, int variant, float tailPh)
{
    int mr = 245, mg = 240, mb = 232;    // main
    int pr = 60,  pg = 45,  pb = 40;     // patches
    if(variant == 1) { mr = 160; mg = 100; mb = 58; pr = 120; pg = 70; pb = 38; }

    float sw = 14.0f * amp * sin(ph);

    drawEllipseA(0, 0, 46, 6, 0, 0, 0, 0.25f);

    // far legs
    legHoof(-16, 34, 32, 8, -sw, mr - 45, mg - 45, mb - 45);
    legHoof(15, 34, 32, 8, sw, mr - 45, mg - 45, mb - 45);

    // tail
    float tsw = 10.0f * sin(tailPh);
    limb(-40, 56, 28, 3.2f, 8 + tsw, pr + 10, pg + 10, pb + 10);
    drawEllipse(-40 + 28 * sin((8 + tsw) * PI / 180.0f) - 1, 56 - 28 * cos((8 + tsw) * PI / 180.0f), 3.6f, 5.5f, 40, 30, 28);

    // body
    drawEllipse(0, 46, 42, 20, mr, mg, mb);
    drawEllipse(19, 66, 10, 8, mr, mg, mb);                 // hump
    drawEllipse(-14, 52, 13, 10, pr, pg, pb);
    drawEllipse(16, 40, 11, 8, pr, pg, pb);
    drawEllipse(2, 62, 8, 4.5f, pr, pg, pb);
    drawEllipse(-12, 29, 7, 5, 235, 170, 170);              // udder

    // near legs
    legHoof(-26, 34, 32, 8.5f, sw, mr - 15, mg - 15, mb - 15);
    legHoof(25, 34, 32, 8.5f, -sw, mr - 15, mg - 15, mb - 15);

    // neck + head
    float hxp = lerpf(52, 60, graze), hyp = lerpf(62, 20, graze);
    quadc(mr, mg, mb, 28, 70, 34, 38, hxp - 6, hyp - 9, hxp - 8, hyp + 8);
    glPushMatrix();
    glTranslatef(hxp, hyp, 0);
    glRotatef(-lerpf(8, 62, graze), 0, 0, 1);
    drawEllipse(0, 0, 14, 8.6f, mr - 20, mg - 20, mb - 20);
    drawEllipse(11, -1.5f, 6.5f, 6.5f, 232, 172, 160);       // muzzle
    drawCircle(14, 0.5f, 1.4f, 80, 40, 40);                  // nostril
    drawCircle(3, 3.5f, 1.8f, 15, 10, 8);                    // eye
    drawEllipse(-6, 6, 6, 3, mr - 30, mg - 30, mb - 30);     // ear
    tri(235, 225, 190, -2, 7, 3, 7, -1, 16);                 // horn
    glPopMatrix();
}

static void drawGoat(float ph, float amp, float graze, int variant, float tailPh)
{
    int mr = 238, mg = 230, mb = 212;
    int pr = 120, pg = 78,  pb = 45;
    if(variant == 1) { mr = 90; mg = 65; mb = 48; pr = 55; pg = 38; pb = 28; }

    float sw = 15.0f * amp * sin(ph);
    drawEllipseA(0, 0, 26, 4, 0, 0, 0, 0.25f);

    legHoof(-12, 20, 20, 5, -sw, mr - 50, mg - 50, mb - 50);
    legHoof(10, 20, 20, 5, sw, mr - 50, mg - 50, mb - 50);

    tri(mr, mg, mb, -21, 30, -21, 23, -27, 36 + 2 * sin(tailPh));

    drawEllipse(0, 27, 23, 11, mr, mg, mb);
    drawEllipse(-6, 30, 8, 6, pr, pg, pb);

    legHoof(-17, 20, 20, 5.5f, sw, mr - 20, mg - 20, mb - 20);
    legHoof(16, 20, 20, 5.5f, -sw, mr - 20, mg - 20, mb - 20);

    float hxp = lerpf(30, 34, graze), hyp = lerpf(40, 12, graze);
    quadc(mr, mg, mb, 16, 34, 20, 22, hxp - 4, hyp - 5, hxp - 5, hyp + 5);
    glPushMatrix();
    glTranslatef(hxp, hyp, 0);
    glRotatef(-lerpf(6, 55, graze), 0, 0, 1);
    drawEllipse(0, 0, 8.5f, 5.5f, mr, mg, mb);
    drawEllipse(7, -1.5f, 4, 3.6f, mr - 25, mg - 25, mb - 25);
    drawCircle(2, 2.2f, 1.2f, 15, 10, 8);
    drawEllipse(-4, -1.5f, 5, 2.2f, pr, pg, pb);              // droopy ear
    tri(70, 55, 40, -3, 4, 0.5f, 4, -9, 13);                   // horn
    tri(240, 240, 235, 5, -4, 2, -4, 3.5f, -11);               // beard
    glPopMatrix();
}

struct Animal
{
    float x, y, minX, maxX, speed, scale, phase, timer;
    int   dir, type, state, variant;
    float graze, tailPh;
};

// type 0 = cow, 1 = goat ; state 0 = walking, 1 = grazing
// (x, y, minX, maxX, speed, scale, phase, timer, dir, type, state, variant, graze, tailPh)
Animal villageAnimals[6] =
{
    { 470, 250, 400, 540, 0.22f, 0.75f, 0.0f, 150, 1,  1, 0, 0, 0, 0.0f },
    { 430, 175, 380, 520, 0.25f, 0.70f, 1.0f, 260, -1, 1, 0, 1, 0, 1.0f },
    { 1400, 125, 1370, 1470, 0.28f, 0.85f, 0.5f, 180, -1, 0, 0, 1, 0, 2.0f },
    { 430, 95, 360, 545, 0.30f, 0.90f, 2.0f, 220, 1,  0, 0, 0, 0, 3.0f },
    { 1380, 60, 1340, 1470, 0.25f, 0.70f, 1.5f, 120, 1,  1, 0, 0, 0, 4.0f },
    { 1060, 35, 1010, 1290, 0.35f, 0.95f, 0.8f, 300, 1,  0, 0, 0, 0, 5.0f }
};

Animal fieldAnimals[4] =
{
    { 95, 285, 40, 200, 0.20f, 0.60f, 0.0f, 100, 1,  0, 1, 0, 0, 0.0f },
    { 150, 215, 40, 200, 0.28f, 0.80f, 1.0f, 250, -1, 0, 0, 1, 0, 1.0f },
    { 70, 150, 35, 200, 0.22f, 0.70f, 2.0f, 180, 1,  1, 0, 0, 0, 2.0f },
    { 150, 100, 40, 200, 0.22f, 0.68f, 3.0f, 100, -1, 1, 0, 1, 0, 3.0f }
};

void updateAnimals(Animal* a, int n)
{
    for(int i = 0; i < n; i++)
    {
        Animal& q = a[i];
        q.tailPh += 0.08f;
        if(q.state == 0)
        {
            q.x += q.dir * q.speed;
            q.phase += q.speed * 0.42f;
            if(q.x > q.maxX) { q.x = q.maxX; q.dir = -1; }
            if(q.x < q.minX) { q.x = q.minX; q.dir = 1; }
            q.timer -= 1;
            if(q.timer <= 0) { q.state = 1; q.timer = 120 + rand() % 200; }
        }
        else
        {
            q.timer -= 1;
            if(q.timer <= 0) { q.state = 0; q.timer = 250 + rand() % 300; if(rand() % 3 == 0) q.dir = -q.dir; }
        }
        float target = (q.state == 1) ? 1.0f : 0.0f;
        if(q.graze < target) { q.graze += 0.03f; if(q.graze > target) q.graze = target; }
        if(q.graze > target) { q.graze -= 0.03f; if(q.graze < target) q.graze = target; }
    }
}

void drawAnimal(const Animal& a)
{
    glPushMatrix();
    glTranslatef(a.x, a.y, 0);
    glScalef(a.dir * a.scale, a.scale, 1);
    float amp = (a.state == 0) ? 1.0f : 0.0f;
    if(a.type == 0) drawCow(a.phase, amp, a.graze, a.variant, a.tailPh);
    else            drawGoat(a.phase, amp, a.graze, a.variant, a.tailPh);
    glPopMatrix();
}

// =====================================================================
//   VILLAGE ROAD PATH  (house door -> along the road -> bottom of screen)
// =====================================================================
#define NPATH 25
static const float PATHPTS[NPATH][2] =
{
    { 985, 438 }, { 978, 420 }, { 930, 414 }, { 870, 418 }, { 815, 426 },
    { 785, 428 }, { 750, 421 }, { 712, 412 }, { 690, 398 }, { 700, 378 },
    { 740, 368 }, { 800, 350 }, { 845, 330 }, { 800, 310 }, { 740, 290 },
    { 690, 262 }, { 655, 232 }, { 660, 205 }, { 690, 170 }, { 725, 130 },
    { 735, 90 },  { 715, 50 },  { 690, 15 },  { 680, -30 }, { 672, -175 }
};
static float pathCum[NPATH];
static float pathTotal = 0;

static void buildPath()
{
    pathCum[0] = 0;
    for(int i = 1; i < NPATH; i++)
    {
        float dx = PATHPTS[i][0] - PATHPTS[i - 1][0];
        float dy = PATHPTS[i][1] - PATHPTS[i - 1][1];
        pathCum[i] = pathCum[i - 1] + sqrt(dx * dx + dy * dy);
    }
    pathTotal = pathCum[NPATH - 1];
}

static void pathAt(float s, float* x, float* y, float* dx)
{
    s = clampf(s, 0, pathTotal);
    int i = 0;
    while(i < NPATH - 2 && s > pathCum[i + 1]) i++;
    float seg = pathCum[i + 1] - pathCum[i];
    float t = (seg > 0.0001f) ? (s - pathCum[i]) / seg : 0;
    *x = lerpf(PATHPTS[i][0], PATHPTS[i + 1][0], t);
    *y = lerpf(PATHPTS[i][1], PATHPTS[i + 1][1], t);
    *dx = PATHPTS[i + 1][0] - PATHPTS[i][0];
}

// perspective: far up the road = small, near bottom = big
static float vscale(float y)
{
    float t = (430.0f - y) / 430.0f;
    t = clampf(t, 0.0f, 1.12f);
    return 0.44f + 0.86f * t;
}

// dir = +1 : house -> bottom ,  dir = -1 : bottom -> house.  returns true when finished
static bool walkPath(Farmer& f, int dir)
{
    float sc = vscale(f.y);
    f.pathS += dir * 1.5f * sc;
    bool done = false;
    if(dir > 0 && f.pathS >= pathTotal) { f.pathS = pathTotal; done = true; }
    if(dir < 0 && f.pathS <= 0)         { f.pathS = 0;         done = true; }
    float x, y, dx;
    pathAt(f.pathS, &x, &y, &dx);
    f.x = x; f.y = y; f.scale = vscale(y);
    if(dx * dir > 0.01f) f.facing = 1; else if(dx * dir < -0.01f) f.facing = -1;
    if(!done) f.wp += 0.2f;
    return done;
}

static bool walkTo(Farmer& f, float tx, float ty, float spd)
{
    float dx = tx - f.x, dy = ty - f.y;
    float d = sqrt(dx * dx + dy * dy);
    if(d <= spd) { f.x = tx; f.y = ty; return true; }
    f.x += dx / d * spd;
    f.y += dy / d * spd;
    if(fabs(dx) > 0.3f) f.facing = (dx > 0) ? 1 : -1;
    f.wp += 0.2f;
    return false;
}

// =====================================================================
//   VILLAGE : draw the people + animals on top of the original scene
// =====================================================================
void drawVillageActors()
{
    for(int i = 0; i < 6; i++) drawAnimal(villageAnimals[i]);

    if(farmerA.y >= farmerB.y) { drawFarmer(farmerA); drawFarmer(farmerB); }
    else                       { drawFarmer(farmerB); drawFarmer(farmerA); }
}

// =====================================================================
//   FIELD SCENE
// =====================================================================
static void drawCropRow(float y, float sc)
{
    glBegin(GL_TRIANGLES);
    for(float x = 240; x < 1672; x += 15)
    {
        for(int k = -1; k <= 1; k++)
        {
            float bx = x + k * 5 * sc;
            float h = sc * (34 + (((int)x * 13 + k * 7) % 9 + 9) % 9);
            float sway = 3.0f * sc * sin(HRflag * 1.3f + x * 0.03f + k);
            glColor3ub(80, 145, 40);
            glVertex2f(bx - 2.6f * sc, y);
            glVertex2f(bx + 2.6f * sc, y);
            glColor3ub(205, 190, 70);
            glVertex2f(bx + sway, y + h);
        }
    }
    glEnd();
}

static void drawSeedling(float x, float y)
{
    glBegin(GL_TRIANGLES);
    glColor3ub(60, 170, 50);
    glVertex2f(x - 1, y); glVertex2f(x + 1, y); glVertex2f(x - 7, y + 11);
    glVertex2f(x - 1, y); glVertex2f(x + 1, y); glVertex2f(x + 6, y + 12);
    glColor3ub(90, 195, 65);
    glVertex2f(x - 1, y); glVertex2f(x + 1, y); glVertex2f(x, y + 15);
    glEnd();
}

static void drawScarecrow(float x, float y)
{
    quadc(110, 75, 40, x - 2, y, x + 2, y, x + 2, y + 92, x - 2, y + 92);
    quadc(110, 75, 40, x - 32, y + 60, x + 32, y + 64, x + 32, y + 67, x - 32, y + 63);
    quadc(165, 60, 50, x - 16, y + 78, x + 16, y + 78, x + 12, y + 42, x - 12, y + 42);
    tri(165, 60, 50, x - 32, y + 63, x - 16, y + 74, x - 20, y + 52);
    tri(165, 60, 50, x + 32, y + 66, x + 16, y + 74, x + 20, y + 52);
    drawCircle(x, y + 98, 10, 232, 212, 165);
    drawCircle(x - 3.5f, y + 100, 1.3f, 20, 15, 10);
    drawCircle(x + 3.5f, y + 100, 1.3f, 20, 15, 10);
    drawEllipse(x, y + 106, 17, 3.5f, 100, 65, 30);
    tri(110, 72, 35, x - 11, y + 106, x + 11, y + 106, x, y + 128);
}

static void drawBirds(float baseY)
{
    glLineWidth(2.5f);
    for(int i = 0; i < 3; i++)
    {
        float bx = fmod(HRflag * 26.0f + i * 620.0f, 1900.0f) - 120.0f;
        float by = baseY + i * 38 + 22 * sin(HRflag * 1.6f + i * 2.0f);
        float fl = 9.0f * sin(HRflag * 9.0f + i);
        glBegin(GL_LINE_STRIP);
        glColor3ub(35, 35, 40);
        glVertex2f(bx - 16, by + fl);
        glVertex2f(bx, by);
        glVertex2f(bx + 16, by + fl);
        glEnd();
    }
}

void drawFieldScene()
{
    float p = clampf(workProgress, 0, 1);
    float k = sin(PI * p); if(k < 0) k = 0;

    // ---- sky : sunrise orange -> blue noon -> sunset orange ----
    skyQuad(941, 330,
            (int)lerpf(255, 80, k),  (int)lerpf(170, 160, k), (int)lerpf(100, 235, k),
            (int)lerpf(220, 200, k), (int)lerpf(110, 232, k), (int)lerpf(55, 250, k));

    // sun
    float sx = lerpf(220, 1450, p);
    float sy = 365 + 400 * sin(PI * p);
    drawCircle(sx, sy, 62, (int)lerpf(255, 255, k), (int)lerpf(235, 250, k), (int)lerpf(170, 205, k));
    drawCircle(sx, sy, 40, 255, (int)lerpf(150, 215, k), (int)lerpf(40, 80, k));

    // far mountains
    tri(135, 125, 165, 0, 330, 190, 470, 400, 330);
    tri(155, 145, 185, 300, 330, 560, 520, 900, 330);
    tri(135, 125, 165, 800, 330, 1100, 480, 1450, 330);
    tri(155, 145, 185, 1280, 330, 1560, 440, 1700, 330);

    drawClouds();
    drawBirds(690);

    // ---- ground ----
    quadc(95, 155, 45, 0, 0, 1672, 0, 1672, 332, 0, 332);
    quadc(120, 172, 62, 0, 295, 1672, 295, 1672, 332, 0, 332);

    // distant tree line
    for(int i = 0; i < 30; i++)
        drawTree(i * 58.0f + (float)((i * 37) % 23), 318 + (i % 3) * 5, 0.36f + 0.05f * (i % 4));

    drawHut(1500, 306, 1.05f);
    drawHut(1330, 308, 0.8f);

    // big trees on the left meadow
    drawTree(-20, 296, 1.5f);
    drawTree(115, 302, 1.0f);

    // dirt path along the bottom
    quadc(208, 168, 102, 0, 0, 1672, 0, 1672, 40, 0, 40);
    quadc(185, 145, 85, 0, 36, 1672, 36, 1672, 41, 0, 41);

    // field plot
    quadc(150, 110, 60, 224, 42, 1672, 42, 1672, 306, 224, 306);
    quadc(112, 72, 38, 230, 48, 1672, 48, 1672, 300, 230, 300);
    for(int i = 0; i < 8; i++)                                    // faint furrows
    {
        float yy = 62 + i * 31;
        quadc(104, 66, 34, 230, yy, 1672, yy, 1672, yy + 5, 230, yy + 5);
    }

    // mature crop rows at the back
    quadc(92, 58, 30, 230, 280, 1672, 280, 1672, 290, 230, 290);
    drawCropRow(286, 0.62f);
    quadc(92, 58, 30, 230, 242, 1672, 242, 1672, 252, 230, 252);
    drawCropRow(248, 0.78f);
    quadc(92, 58, 30, 230, 200, 1672, 200, 1672, 210, 230, 210);
    drawCropRow(206, 0.95f);
    drawScarecrow(1180, 214);

    // animals on the left meadow
    for(int i = 0; i < 4; i++) drawAnimal(fieldAnimals[i]);

    // ---- woman's strip : planting seedlings ----
    quadc(126, 84, 46, 230, 122, 1672, 122, 1672, 160, 230, 160);
    {
        float startX = 520 + 38 * farmerB.scale;
        float endX = farmerB.x + 38 * farmerB.scale;
        if(phase < PH_FIELD_WORK) endX = startX - 1;
        if(phase > PH_FIELD_WORK) endX = 1260 + 38 * farmerB.scale;
        for(float x = startX; x <= endX; x += 34) drawSeedling(x, 140);
    }
    drawFarmer(farmerB);

    // ---- man's strip : digging with the hoe ----
    quadc(118, 76, 40, 230, 56, 1672, 56, 1672, 96, 230, 96);
    {
        float startX = 300 + 92 * farmerA.scale;
        float endX = farmerA.x + 92 * farmerA.scale;
        if(phase < PH_FIELD_WORK) endX = startX - 1;
        if(phase > PH_FIELD_WORK) endX = 1040 + 92 * farmerA.scale;
        for(float x = startX; x <= endX; x += 46)
        {
            drawEllipse(x, 74, 19, 7, 74, 46, 22);
            drawCircle(x - 8, 78, 3.2f, 150, 100, 55);
            drawCircle(x + 7, 77, 2.6f, 140, 92, 50);
            drawCircle(x + 1, 71, 2.2f, 150, 100, 55);
        }
    }
    drawFarmer(farmerA);
}

// =====================================================================
//   MARKET SCENE
// =====================================================================
static void drawBasketProduce(float x, float y, int kind)
{
    // basket
    quadc(190, 140, 60, x - 32, y + 20, x + 32, y + 20, x + 26, y, x - 26, y);
    quadc(160, 112, 40, x - 30, y + 12, x + 30, y + 12, x + 29, y + 9, x - 29, y + 9);
    if(kind == 0)       // tomatoes
    {
        drawCircle(x - 17, y + 24, 9, 220, 45, 40); drawCircle(x, y + 27, 9, 230, 55, 45);
        drawCircle(x + 17, y + 24, 9, 215, 40, 35); drawCircle(x - 8, y + 34, 9, 225, 50, 42);
        drawCircle(x + 9, y + 35, 9, 220, 45, 40);  drawCircle(x, y + 42, 8, 230, 60, 48);
    }
    else if(kind == 1)  // green leafy
    {
        drawCircle(x - 16, y + 26, 11, 50, 150, 50); drawCircle(x + 14, y + 27, 11, 60, 165, 55);
        drawCircle(x - 4, y + 36, 12, 70, 175, 60);  drawCircle(x + 6, y + 44, 9, 55, 155, 50);
        drawCircle(x - 14, y + 40, 8, 80, 185, 70);
    }
    else if(kind == 2)  // potato + brinjal
    {
        drawEllipse(x - 15, y + 25, 11, 8, 170, 125, 70); drawEllipse(x + 4, y + 26, 11, 8, 160, 115, 62);
        drawEllipse(x - 6, y + 35, 10, 7, 175, 130, 75);
        drawEllipse(x + 15, y + 34, 7, 12, 110, 50, 120); drawEllipse(x + 26, y + 28, 6, 11, 120, 55, 130);
    }
}

static void drawStallBack(float cx, int kind)
{
    int br = 215, bg = 170, bb = 110;
    if(kind == 1) { br = 150; bg = 185; bb = 205; }
    if(kind == 2) { br = 200; bg = 215; bb = 140; }
    quadc(br, bg, bb, cx - 150, 150, cx + 150, 150, cx + 150, 320, cx - 150, 320);
    quadc(br - 30, bg - 30, bb - 30, cx - 150, 150, cx - 140, 150, cx - 140, 320, cx - 150, 320);
    // posts
    quadc(110, 70, 35, cx - 156, 70, cx - 144, 70, cx - 144, 340, cx - 156, 340);
    quadc(110, 70, 35, cx + 144, 70, cx + 156, 70, cx + 156, 340, cx + 144, 340);
}

static void drawStallFront(float cx, int kind, const char* label)
{
    // awning
    int c1r = 215, c1g = 55, c1b = 50;
    if(kind == 1) { c1r = 40;  c1g = 110; c1b = 190; }
    if(kind == 2) { c1r = 60;  c1g = 150; c1b = 70; }
    float x0 = cx - 175, w = 350.0f / 10.0f;
    for(int i = 0; i < 10; i++)
    {
        int cr = (i % 2 == 0) ? c1r : 245, cg = (i % 2 == 0) ? c1g : 240, cb = (i % 2 == 0) ? c1b : 230;
        float xa = x0 + i * w, xb = xa + w;
        quadc(cr, cg, cb, xa, 338, xb, 338, xb, 298, xa, 298);
        tri(cr, cg, cb, xa, 298, xb, 298, (xa + xb) * 0.5f, 282);
    }
    // label board
    quadc(255, 250, 235, cx - 58, 300, cx + 58, 300, cx + 58, 326, cx - 58, 326);
    float tw = textWidth(label, GLUT_BITMAP_HELVETICA_18);
    drawText(cx - tw * 0.5f, 307, label, GLUT_BITMAP_HELVETICA_18, 70, 40, 20);

    // counter
    quadc(140, 90, 45, cx - 140, 90, cx + 140, 90, cx + 140, 160, cx - 140, 160);
    for(int i = 1; i < 6; i++)
        quadc(110, 68, 32, cx - 140 + i * 46.6f, 90, cx - 139 + i * 46.6f, 90, cx - 139 + i * 46.6f, 160, cx - 140 + i * 46.6f, 160);
    quadc(175, 120, 62, cx - 150, 160, cx + 150, 160, cx + 140, 174, cx - 140, 174);

    // goods
    if(kind == 0)
    {
        drawBasketProduce(cx - 90, 172, 0);
        drawBasketProduce(cx, 172, 1);
        drawBasketProduce(cx + 90, 172, 2);
    }
    else if(kind == 1)
    {
        quadc(120, 80, 40, cx - 120, 174, cx + 120, 174, cx + 110, 188, cx - 110, 188);
        for(int i = 0; i < 6; i++)
        {
            float fx = cx - 90 + i * 36;
            drawEllipse(fx, 196, 16, 7, 195, 205, 215);
            tri(180, 190, 200, fx + 14, 196, fx + 24, 205, fx + 24, 187);
            drawCircle(fx - 9, 198, 1.6f, 20, 20, 20);
            drawEllipse(fx - 4, 195, 3, 4, 210, 90, 80);
        }
    }
    else
    {
        // bananas
        for(int i = 0; i < 5; i++)
            limb(cx - 110 + i * 6, 238, 34, 7, -28 + i * 14, 250, 215, 50);
        drawBasketProduce(cx - 20, 172, 0);
        // oranges / mangoes
        for(int i = 0; i < 4; i++) drawCircle(cx - 22 + i * 13, 212, 9, 255, 150, 30);
        drawEllipse(cx + 50, 190, 14, 10, 240, 195, 50);
        drawEllipse(cx + 76, 190, 14, 10, 235, 170, 40);
        // watermelon
        drawCircle(cx + 108, 192, 19, 40, 125, 55);
        glLineWidth(2.0f);
        glBegin(GL_LINES); glColor3ub(20, 85, 35);
        glVertex2f(cx + 108, 211); glVertex2f(cx + 108, 173);
        glVertex2f(cx + 97, 208);  glVertex2f(cx + 97, 176);
        glVertex2f(cx + 119, 208); glVertex2f(cx + 119, 176);
        glEnd();
    }
}

static void drawBunting(float x1, float y1, float x2, float y2, int n)
{
    glLineWidth(2.0f);
    glBegin(GL_LINE_STRIP);
    glColor3ub(90, 60, 30);
    for(int i = 0; i <= 20; i++)
    {
        float t = i / 20.0f;
        glVertex2f(lerpf(x1, x2, t), lerpf(y1, y2, t) - 28 * sin(PI * t));
    }
    glEnd();
    static const int fc[5][3] = { {255,215,0}, {220,50,60}, {60,160,230}, {70,180,80}, {255,140,0} };
    for(int i = 1; i <= n; i++)
    {
        float t = i / (float)(n + 1);
        float bx = lerpf(x1, x2, t), by = lerpf(y1, y2, t) - 28 * sin(PI * t);
        float sw = 2.5f * sin(HRflag * 2.0f + i);
        tri(fc[i % 5][0], fc[i % 5][1], fc[i % 5][2], bx - 8, by, bx + 8, by, bx + sw, by - 20);
    }
}

void drawMarketScene()
{
    // sky
    skyQuad(941, 400, 255, 170, 100, 255, 215, 150);
    drawCircle(1250, 440, 58, 255, 235, 170);
    drawCircle(1250, 430, 36, 255, 150, 40);

    tri(140, 120, 165, 0, 400, 240, 520, 480, 400);
    tri(160, 140, 185, 350, 400, 640, 560, 980, 400);
    tri(140, 120, 165, 880, 400, 1180, 540, 1500, 400);
    tri(160, 140, 185, 1350, 400, 1560, 500, 1700, 400);

    drawClouds();

    // ground
    quadc(205, 165, 108, 0, 0, 1672, 0, 1672, 400, 0, 400);
    for(int i = 0; i < 34; i++)
        drawEllipse((float)((i * 263) % 1672), (float)((i * 127) % 330 + 10), 40 + (i % 5) * 12, 6 + (i % 3) * 2, 218, 180, 125);

    // far trees / huts
    for(int i = 0; i < 29; i++)
        drawTree(i * 60.0f + (float)((i * 29) % 17), 392 + (i % 2) * 4, 0.40f + 0.06f * (i % 4));
    drawHut(120, 388, 0.9f);
    drawHut(1000, 388, 0.7f);
    drawHut(1580, 388, 1.0f);

    // sign poles + board
    quadc(105, 65, 30, 585, 330, 597, 330, 597, 560, 585, 560);
    quadc(105, 65, 30, 883, 330, 895, 330, 895, 560, 883, 560);
    quadc(95, 55, 25, 556, 466, 924, 466, 924, 548, 556, 548);
    quadc(240, 210, 130, 566, 474, 914, 474, 914, 540, 566, 540);
    {
        const char* t1 = "VILLAGE MARKET";
        float w1 = textWidth(t1, GLUT_BITMAP_TIMES_ROMAN_24);
        drawText(740 - w1 * 0.5f, 508, t1, GLUT_BITMAP_TIMES_ROMAN_24, 120, 40, 20);
        const char* t2 = "(Gram-er Haat)";
        float w2 = textWidth(t2, GLUT_BITMAP_HELVETICA_18);
        drawText(740 - w2 * 0.5f, 482, t2, GLUT_BITMAP_HELVETICA_18, 90, 60, 30);
    }
    drawBunting(556, 540, 300, 342, 9);
    drawBunting(924, 540, 1180, 342, 9);

    // distant villagers (behind stalls)
    for(int i = 0; i < 3; i++) drawFarmer(bystanders[i]);

    // stalls : back -> vendor -> front
    drawStallBack(300, 0);
    drawStallBack(740, 1);
    drawStallBack(1180, 2);
    drawFarmer(vendors[0]);
    drawFarmer(vendors[1]);
    drawFarmer(vendors[2]);
    drawStallFront(300, 0, "VEGETABLES");
    drawStallFront(740, 1, "FISH");
    drawStallFront(1180, 2, "FRUITS");

    // customers (our farmers)
    drawFarmer(farmerB);
    drawFarmer(farmerA);

    // coins + goods travelling during the shopping
    if(phase == PH_MARKET_BUY)
    {
        for(int who = 0; who < 2; who++)
        {
            Farmer& cu = (who == 0) ? farmerA : farmerB;
            Farmer& ve = vendors[who];
            float chx = cu.x + 14 * cu.scale, chy = cu.y + 46 * cu.scale;
            float vhx = ve.x - 36 * ve.scale, vhy = ve.y + 56 * ve.scale;
            for(int kk = 0; kk < 3; kk++)
            {
                float u = (phaseT - (kk * 100 + 12)) / 40.0f;
                if(u >= 0 && u <= 1)
                {
                    float cx = lerpf(chx, vhx, u), cy = lerpf(chy, vhy, u) + 14 * sin(PI * u);
                    drawCircle(cx, cy, 5, 255, 215, 0);
                    drawCircle(cx, cy, 2.5f, 220, 170, 0);
                }
                float u2 = (phaseT - (kk * 100 + 52)) / 38.0f;
                if(u2 >= 0 && u2 <= 1)
                {
                    float bx = cu.x + 10 * cu.scale, by = cu.y + 40 * cu.scale;
                    float ix = lerpf(vhx, bx, u2), iy = lerpf(vhy, by, u2) + 12 * sin(PI * u2);
                    if(who == 0) drawCircle(ix, iy, 6, 220, 50, 40);
                    else         drawEllipse(ix, iy, 9, 4, 195, 205, 215);
                }
            }
        }
    }
}

// =====================================================================
//   CAPTION + FADE OVERLAY
// =====================================================================
static void drawCaption()
{
    const char* txt = "";
    switch(phase)
    {
        case PH_HOME_WAIT:
        case PH_VILLAGE_OUT:  txt = "Morning: the farmers leave home and walk down the village road"; break;
        case PH_FIELD_IN:     txt = "Reaching the farming field"; break;
        case PH_FIELD_WORK:   txt = "Working in the field - digging soil and planting seedlings"; break;
        case PH_FIELD_OUT:    txt = "Work is done - walking to the village market"; break;
        case PH_MARKET_IN:    txt = "Arriving at the village market (haat)"; break;
        case PH_MARKET_BUY:   txt = "Buying vegetables and fish"; break;
        case PH_MARKET_OUT:   txt = "Shopping done - heading back home"; break;
        case PH_VILLAGE_BACK: txt = "Walking back home along the village road"; break;
        case PH_HOME_END:     txt = "Home sweet home"; break;
    }
    void* font = GLUT_BITMAP_HELVETICA_18;
    float w = textWidth(txt, font);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_QUADS);
    glColor4f(0, 0, 0, 0.45f);
    glVertex2f(18, 895); glVertex2f(48 + w, 895); glVertex2f(48 + w, 931); glVertex2f(18, 931);
    glEnd();
    glDisable(GL_BLEND);
    drawText(33, 907, txt, font, 255, 255, 255);

    if(!HRisMoving)
        drawText(33, 20, "PAUSED -  press 's' to play,  'n' to restart the story", font, 255, 255, 255);
}

static void drawFade()
{
    if(fadeA <= 0.001f) return;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_QUADS);
    glColor4f(0, 0, 0, fadeA);
    glVertex2f(0, 0); glVertex2f(1672, 0); glVertex2f(1672, 941); glVertex2f(0, 941);
    glEnd();
    glDisable(GL_BLEND);
}

// =====================================================================
//   STORY MACHINE
// =====================================================================
static void resetAmbient()
{
    HRkitex = 0; HRkitey = 0; HRkiteScale = 1;
    HRballoonX = 0; HRballoonScale = 1;
    HRbirdsx = 0; HRbirdsy = 0; HRbirdScale = 1;
}

static void startFadeTo(int p) { pendingPhase = p; fadeState = 1; }

void enterPhase(int p)
{
    phase = p;
    phaseT = 0;
    switch(p)
    {
    case PH_HOME_WAIT:
        sceneId = SC_VILLAGE;
        resetAmbient();
        farmerA = makeFarmer(0, 985, 438, 0.44f); farmerA.work = 0;
        farmerB = makeFarmer(1, 985, 438, 0.44f); farmerB.work = 0;
        farmerA.visible = 0; farmerB.visible = 0;
        break;

    case PH_VILLAGE_OUT:
        farmerA.visible = 1; farmerA.pathS = 0;
        farmerB.visible = 0; farmerB.pathS = -70;
        break;

    case PH_FIELD_IN:
        sceneId = SC_FIELD;
        workProgress = 0;
        farmerA = makeFarmer(0, -100, 22, 1.2f);  farmerA.work = 0;
        farmerB = makeFarmer(1, -200, 22, 1.1f);  farmerB.work = 0;
        break;

    case PH_FIELD_WORK:
        farmerA.work = 1; farmerB.work = 1;
        farmerA.facing = 1; farmerB.facing = 1;
        farmerA.wp = 0; farmerB.wp = 0;
        break;

    case PH_FIELD_OUT:
        farmerA.work = 0; farmerB.work = 0;
        break;

    case PH_MARKET_IN:
        sceneId = SC_MARKET;
        farmerA = makeFarmer(0, -90, 50, 1.15f);   farmerA.work = 0;
        farmerB = makeFarmer(1, -190, 50, 1.15f);  farmerB.work = 0;
        vendors[0] = makeFarmer(2, 330, 168, 0.95f);  vendors[0].facing = -1; vendors[0].vend = 1;
        vendors[1] = makeFarmer(4, 770, 168, 0.95f);  vendors[1].facing = -1; vendors[1].vend = 1;
        vendors[2] = makeFarmer(3, 1210, 168, 0.95f); vendors[2].facing = -1; vendors[2].vend = 1;
        bystanders[0] = makeFarmer(3, 400, 362, 0.60f);  bystanders[0].work = 0; bystanders[0].facing = 1;
        bystanders[1] = makeFarmer(4, 1000, 366, 0.58f); bystanders[1].work = 0; bystanders[1].facing = -1;
        bystanders[2] = makeFarmer(2, 1400, 360, 0.62f); bystanders[2].work = 0; bystanders[2].facing = -1;
        break;

    case PH_MARKET_BUY:
        farmerA.work = 2; farmerB.work = 2;
        farmerA.facing = 1; farmerB.facing = 1;
        break;

    case PH_MARKET_OUT:
        farmerA.work = 0; farmerB.work = 0;
        break;

    case PH_VILLAGE_BACK:
        sceneId = SC_VILLAGE;
        resetAmbient();
        farmerA.work = 0; farmerB.work = 0; farmerA.bag = 3; farmerB.bag = 3;
        farmerA.visible = 1; farmerB.visible = 0;
        farmerA.pathS = pathTotal; farmerB.pathS = pathTotal + 70;
        farmerA.y = -175; farmerB.y = -175;
        break;

    case PH_HOME_END:
        break;
    }
}

void resetStory()
{
    buildPath();
    fadeA = 0; fadeState = 0;
    enterPhase(PH_HOME_WAIT);
}

void storyUpdate()
{
    updateAnimals(villageAnimals, 6);
    updateAnimals(fieldAnimals, 4);

    // fade handling
    if(fadeState == 1)
    {
        fadeA += 0.022f;
        if(fadeA >= 1.0f) { fadeA = 1.0f; enterPhase(pendingPhase); fadeState = 2; }
        return;
    }
    if(fadeState == 2)
    {
        fadeA -= 0.022f;
        if(fadeA <= 0.0f) { fadeA = 0.0f; fadeState = 0; }
    }

    phaseT += 1;

    switch(phase)
    {
    case PH_HOME_WAIT:
        if(phaseT > 100) enterPhase(PH_VILLAGE_OUT);
        break;

    case PH_VILLAGE_OUT:
    {
        bool dA = walkPath(farmerA, +1);
        bool dB = walkPath(farmerB, +1);
        farmerB.visible = (farmerB.pathS > 0) ? 1 : 0;
        if(dA && dB) startFadeTo(PH_FIELD_IN);
        break;
    }

    case PH_FIELD_IN:
    {
        bool dA = walkTo(farmerA, 300, 75, 1.9f);
        bool dB = walkTo(farmerB, 520, 140, 1.9f);
        if(dA && dB) enterPhase(PH_FIELD_WORK);
        break;
    }

    case PH_FIELD_WORK:
    {
        farmerA.wp += 0.075f;
        farmerB.wp += 0.055f;
        float p = phaseT / 1100.0f;
        if(p > 1) p = 1;
        workProgress = p;
        farmerA.x = lerpf(300, 1040, p);
        farmerB.x = lerpf(520, 1260, p);
        if(phaseT >= 1100) enterPhase(PH_FIELD_OUT);
        break;
    }

    case PH_FIELD_OUT:
    {
        bool dA = walkTo(farmerA, 1850, 22, 1.9f);
        bool dB = walkTo(farmerB, 1850, 22, 1.9f);
        if(dA && dB) startFadeTo(PH_MARKET_IN);
        break;
    }

    case PH_MARKET_IN:
    {
        bool dA = walkTo(farmerA, 245, 62, 2.0f);
        bool dB = walkTo(farmerB, 685, 62, 2.0f);
        for(int i = 0; i < 3; i++)
        {
            bystanders[i].x += bystanders[i].facing * 0.6f;
            bystanders[i].wp += 0.12f;
            if(bystanders[i].x < 120) bystanders[i].facing = 1;
            if(bystanders[i].x > 1550) bystanders[i].facing = -1;
        }
        if(dA && dB) enterPhase(PH_MARKET_BUY);
        break;
    }

    case PH_MARKET_BUY:
    {
        for(int i = 0; i < 3; i++)
        {
            bystanders[i].x += bystanders[i].facing * 0.6f;
            bystanders[i].wp += 0.12f;
            if(bystanders[i].x < 120) bystanders[i].facing = 1;
            if(bystanders[i].x > 1550) bystanders[i].facing = -1;
        }
        float t = phaseT;
        for(int v = 0; v < 2; v++)
        {
            vendors[v].handout = 0;
            for(int kk = 0; kk < 3; kk++)
            {
                float u = (t - (kk * 100 + 15)) / 70.0f;
                if(u >= 0 && u <= 1) vendors[v].handout = sin(PI * u);
            }
        }
        vendors[2].handout = 0.5f + 0.5f * sin(t * 0.05f);
        for(int kk = 0; kk < 3; kk++)
            if(t >= kk * 100 + 92) { farmerA.bag = kk + 1; farmerB.bag = kk + 1; }
        if(t >= 345) enterPhase(PH_MARKET_OUT);
        break;
    }

    case PH_MARKET_OUT:
    {
        vendors[0].handout = 0; vendors[1].handout = 0;
        for(int i = 0; i < 3; i++)
        {
            bystanders[i].x += bystanders[i].facing * 0.6f;
            bystanders[i].wp += 0.12f;
            if(bystanders[i].x < 120) bystanders[i].facing = 1;
            if(bystanders[i].x > 1550) bystanders[i].facing = -1;
        }
        bool dA = walkTo(farmerA, 1850, 45, 2.0f);
        bool dB = walkTo(farmerB, 1850, 45, 2.0f);
        if(dA && dB) startFadeTo(PH_VILLAGE_BACK);
        break;
    }

    case PH_VILLAGE_BACK:
    {
        bool dA = walkPath(farmerA, -1);
        bool dB = walkPath(farmerB, -1);
        farmerB.visible = (farmerB.pathS < pathTotal) ? 1 : 0;
        if(dA) farmerA.visible = 0;          // gone inside the house
        if(dB) farmerB.visible = 0;
        if(dA && dB) enterPhase(PH_HOME_END);
        break;
    }

    case PH_HOME_END:
        if(phaseT > 220) startFadeTo(PH_HOME_WAIT);
        break;
    }
}


void init()
{
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    glOrtho(0, 1672, 0, 941, -1, 1);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}


void drawVillageScene()
{
    //sky
glBegin(GL_QUADS);

// Top-left
glColor3ub(255, 170, 100);
glVertex2f(0, 941);
glVertex2f(1672, 941);

// Bottom-right
glColor3ub(220, 110, 55);
glVertex2f(1672, 561);
glVertex2f(0, 561);

glEnd();

    //Sun
    drawCircle(826, 558, 60, 255, 235, 170);
    drawCircle(825, 542, 37, 255, 150, 40);


    //ground
    glBegin(GL_QUADS);
    glColor3ub(95, 155, 45);
    glVertex2f(0, 465);
    glVertex2f(1672, 465);
    glVertex2f(1672, 0);
    glVertex2f(0, 0);
    glEnd();

//Mountain 1
glBegin(GL_QUADS);
glColor3ub(95, 88, 125);
glVertex2f(0, 642);
glColor3ub(190, 175, 200);
glVertex2f(52, 670);
glColor3ub(95, 88, 125);
glVertex2f(364, 465);
glColor3ub(95, 88, 125);
glVertex2f(0, 465);
glEnd();

// M2

glBegin(GL_QUADS);
glColor3ub(190, 175, 200);
glVertex2f(183, 673);
glColor3ub(95, 88, 125);
glVertex2f(0, 561);
glVertex2f(0,465);
glVertex2f(505, 465);
glEnd();

//M3

glBegin(GL_TRIANGLES);
glColor3ub(175, 160, 190);
glVertex2f(424, 603);
glColor3ub(95, 88, 125);
glVertex2f(234, 465);
glColor3ub(95, 88, 125);
glVertex2f(683, 465);
glEnd();
//M4
glBegin(GL_TRIANGLES);
glColor3ub(175, 160, 190);
glVertex2f(643, 636);
glColor3ub(95, 88, 125);
glVertex2f(355, 465);
glColor3ub(95, 88, 125);
glVertex2f(940, 465);
glEnd();
//M6
glBegin(GL_QUADS);
glColor3ub(150, 130, 165);
glVertex2f(726, 465);
glVertex2f(1004, 636);
glVertex2f(1425,465);
glVertex2f(726, 465);
glEnd();
//m7
glBegin(GL_TRIANGLES);
glColor3ub(175, 160, 190);
glVertex2f(1200, 764);
glColor3ub(95, 88, 125);
glVertex2f(806, 465);
glColor3ub(95, 88, 125);
glVertex2f(1672,465);
glEnd();

glBegin(GL_QUADS);
glColor3ub(160, 145, 175);
glVertex2f(1381, 752);
glColor3ub(130, 115, 150);
glVertex2f(901,465);
glVertex2f(1672,465);
glVertex2f(1672,600);
glEnd();


//+++++++++++++++++++CLOUDS++++++++++++++++++++++++++
//================ CLOUD 1 =================

glPushMatrix();

glTranslatef(HRcloud1, 0.0f, 0.0f);

drawCircle(100, 830, 30, 255, 245, 220);
drawCircle(140, 855, 39, 255, 245, 220);
drawCircle(182, 835, 30, 255, 245, 220);
drawCircle(142, 820, 35, 255, 245, 220);

glPopMatrix();


//================ CLOUD 2 =================

glPushMatrix();

glTranslatef(HRcloud2, 0.0f, 0.0f);

drawCircle(550, 800, 30, 255, 245, 220);
drawCircle(590, 825, 39, 255, 245, 220);
drawCircle(632, 805, 30, 255, 245, 220);
drawCircle(592, 790, 35, 255, 245, 220);

glPopMatrix();


//================ CLOUD 3 =================

glPushMatrix();

glTranslatef(HRcloud3, 0.0f, 0.0f);

drawCircle(1050, 830, 30, 255, 245, 220);
drawCircle(1090, 855, 39, 255, 245, 220);
drawCircle(1132, 835, 30, 255, 245, 220);
drawCircle(1092, 820, 35, 255, 245, 220);

glPopMatrix();


//================ CLOUD 4 =================

glPushMatrix();

glTranslatef(HRcloud4, 0.0f, 0.0f);

drawCircle(1430, 850, 30, 255, 245, 220);
drawCircle(1470, 875, 39, 255, 245, 220);
drawCircle(1512, 855, 30, 255, 245, 220);
drawCircle(1472, 840, 35, 255, 245, 220);

glPopMatrix();

//=======================KITE===========================

    glPushMatrix();
    glTranslatef(HRkitex, HRkitey, 0.0f);
glScalef(HRkiteScale, HRkiteScale, 1.0f);


    glBegin(GL_TRIANGLES);
    glColor3ub(255, 0, 0);
    glVertex2f(912, 906);
    glVertex2f(900, 840);
    glVertex2f(940,875);
    glEnd();

     glBegin(GL_TRIANGLES);
    glColor3ub(255, 255, 0);
    glVertex2f(900, 840);
    glVertex2f(972, 839);
    glVertex2f(939,875);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3ub(255, 0, 0);
    glVertex2f(939,875);
    glVertex2f(972, 839);
    glVertex2f(971, 899);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3ub(255, 255, 0);
    glVertex2f(939,875);
    glVertex2f(971, 899);
    glVertex2f(912, 906);
    glEnd();

//================ KITE ROPE ================

glLineWidth(2.5f);
glColor3ub(70, 70, 70);

glBegin(GL_LINE_STRIP);

glVertex2f(900, 840);
glVertex2f(870, 807);
glVertex2f(841, 790);
glVertex2f(798, 783);
glVertex2f(762, 772);
glVertex2f(740, 746);
glVertex2f(728, 729);
glVertex2f(707, 718);
glEnd();

glPopMatrix();


// ===============BACKGROUND TREES  ====================
drawTree(20, 464, 0.95);
drawTree(130, 465, 0.88);
drawTree(230, 465, 0.78);
drawTree(310, 465, 0.72);
drawTree(390, 465, 0.68);
drawTree(470, 465, 0.62);
drawTree(550, 465, 0.56);
drawTree(620, 465, 0.50);
drawTree(680, 465, 0.44);
drawTree(730, 465, 0.27);


drawTree(810, 465, 0.25);
drawTree(850, 465, 0.30);
drawTree(885, 465, 0.45);
drawTree(940, 465, 0.6);


drawTree(1530, 470, 1.1);


//===============round trrr===========

//drawRoundTree(1590, 400, 2.15);

//=============================ROAD=======================

glBegin(GL_POLYGON);

glColor3ub(220, 160, 70);

glVertex2f(780, 465);
glVertex2f(732, 457);
glVertex2f(732, 453);
glVertex2f(797, 465);
glVertex2f(780, 465);
glEnd();
//ROAD part 2
glBegin(GL_POLYGON);

glColor3ub(220, 160, 70);
glVertex2f(732, 457);
glVertex2f(713, 453);
glVertex2f(710, 451);
glVertex2f(727, 451);
glVertex2f(732, 453);
glVertex2f(732, 457);
glEnd();

//ROAD part 3
glBegin(GL_POLYGON);

glColor3ub(220, 160, 70);
glVertex2f(710, 451);
glVertex2f(712, 448);
glVertex2f(746, 439);
glVertex2f(761, 436);//I
glVertex2f(792, 436);//H
glVertex2f(770, 442);
glVertex2f(743, 447);
glVertex2f(727, 451);
glVertex2f(710, 451);
glEnd();

//ROAD part 4
glBegin(GL_POLYGON);

glColor3ub(220, 160, 70);
glVertex2f(761, 436);//I
glVertex2f(759, 431);//H
glVertex2f(749, 427);
glVertex2f(678, 416);
glVertex2f(640, 405);//C
glVertex2f(718, 405);
glVertex2f(750, 415);
glVertex2f(792, 426);
glVertex2f(795, 430);
glVertex2f(792, 436);
glVertex2f(761, 436);
glEnd();


//ROAD part 5
drawCircle(646, 395, 11, 220, 160, 70);
glBegin(GL_POLYGON);

glColor3ub(220, 160, 70);
glVertex2f(640, 405);
glVertex2f(640,385);
glVertex2f(742,385);
glVertex2f(714,397);
glVertex2f(715,400);
glVertex2f(718,405);
glVertex2f(640, 405);
glEnd();

glBegin(GL_POLYGON);

glColor3ub(220, 160, 70);
glVertex2f(640, 385);
glVertex2f(672, 370);
glVertex2f(783, 336);
glVertex2f(903, 336);
glVertex2f(860, 358);
glVertex2f(742, 385);
glVertex2f(640, 385);
glEnd();

drawCircle(881, 314, 30, 220, 160, 70);
drawCircle(609, 213, 39, 220, 160, 70);
drawCircle(852, 80, 65, 220, 160, 70);
glBegin(GL_POLYGON);

glColor3ub(220, 160, 70);
glVertex2f(783, 336);
glVertex2f(788, 323);
glVertex2f(774, 314);
glVertex2f(638, 277);
glVertex2f(591, 249);
glVertex2f(591, 181);
glVertex2f(802, 182);
glVertex2f(773, 200);
glVertex2f(728, 214);
glVertex2f(774, 227);
glVertex2f(893, 286);
glVertex2f(903, 336);
glVertex2f(783, 336);
glEnd();

glBegin(GL_POLYGON);

glColor3ub(220, 160, 70);
glVertex2f(591, 181);
glVertex2f(638, 147);
glVertex2f(597, 57);
glVertex2f(892,26);
glVertex2f(868, 146);
glVertex2f(802, 182);
glVertex2f(591, 181);
glEnd();

drawCircle(620, 113, 32, 95, 155, 45);
drawCircle(812, 216, 31, 95, 155, 45);

glBegin(GL_POLYGON);

glColor3ub(220, 160, 70);
glVertex2f(610, 77);
glVertex2f(484, 0);
glVertex2f(866, 0);
glVertex2f(892, 26);
glVertex2f(597, 57);
glVertex2f(610, 77);
glEnd();

glBegin(GL_POLYGON);

glColor3ub(95, 155, 45);
glVertex2f(574, 188);
glVertex2f(635, 143);
glVertex2f(525, 131);
glVertex2f(565, 54);
glVertex2f(629, 85);
glVertex2f(574, 188);
glEnd();

//HOUSE1


// CHIMNEY

// Chimney body
glBegin(GL_QUADS);
glColor3ub(130, 75, 45);
glVertex2f(1010, 535);
glVertex2f(1028, 535);
glVertex2f(1028, 575);
glVertex2f(1010, 575);
glEnd();


// Chimney top
glBegin(GL_QUADS);
glColor3ub(105, 60, 40);
glVertex2f(1007, 572);
glVertex2f(1031, 572);
glVertex2f(1031, 580);
glVertex2f(1007, 580);
glEnd();


//================ SMOKE FROM CHIMNEY 1 ================

glPushMatrix();

glTranslatef(1019, 580 + HRsmoke1, 0);
glScalef(HRsmokeScale1, HRsmokeScale1, 1);

SmokeCircle(0, 0, 7, 190, 190, 190, HRsmokeOp1);

glPopMatrix();


glPushMatrix();

glTranslatef(1019, 590 + HRsmoke2, 0);
glScalef(HRsmokeScale2, HRsmokeScale2, 1);

SmokeCircle(0, 0, 7, 190, 190, 190, HRsmokeOp2);

glPopMatrix();

//Red roof
glBegin(GL_QUADS);
glColor3ub(170, 55, 35);
glVertex2f(950, 496);
glVertex2f(1049, 496);
glVertex2f(1097, 560);
glVertex2f(998, 558);
glEnd();

//body
glBegin(GL_QUADS);
glColor3ub(245, 220, 170);
glVertex2f(961, 496);
glVertex2f(1049, 496);
glVertex2f(1049, 428);
glVertex2f(961, 428);
glEnd();
//Side body
glBegin(GL_POLYGON);
glColor3ub(220, 195, 145);
glVertex2f(1049, 428);
glVertex2f(1049, 496);
glVertex2f(1097, 560);
glVertex2f(1133, 513);
glVertex2f(1133, 466);
glEnd();
//side red
glBegin(GL_QUADS);
glColor3ub(170, 55, 35);
glVertex2f(1097, 560);
glVertex2f(1142, 503);
glVertex2f(1138, 499);
glVertex2f(1093, 554);
glEnd();
//Door
glBegin(GL_QUADS);
glColor3ub(120, 70, 30);
glVertex2f(975, 483);
glVertex2f(996, 483);
glVertex2f(996, 437);
glVertex2f(975, 437);
glEnd();

glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(988, 477);
glVertex2f(992, 477);
glVertex2f(992, 461);
glVertex2f(988, 461);
glEnd();

glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(986, 477);
glVertex2f(982, 477);
glVertex2f(982, 461);
glVertex2f(986, 461);
glEnd();
//Window
glBegin(GL_QUADS);
glColor3ub(120, 70, 30);
glVertex2f(1017, 484);
glVertex2f(1037, 484);
glVertex2f(1037, 458);
glVertex2f(1017, 458);
glEnd();

glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1022, 470);
glVertex2f(1027, 470);
glVertex2f(1027, 462);
glVertex2f(1022, 462);
glEnd();

glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1034, 470);
glVertex2f(1029, 470);
glVertex2f(1029, 462);
glVertex2f(1034, 462);
glEnd();

glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1022, 471);
glVertex2f(1027, 471);
glVertex2f(1027, 480);
glVertex2f(1022, 480);
glEnd();

glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1034, 471);
glVertex2f(1029, 471);
glVertex2f(1029, 480);
glVertex2f(1034, 480);
glEnd();

// WINDOW FRAME
glBegin(GL_QUADS);
glColor3ub(120, 70, 30);
glVertex2f(1059, 469);
glVertex2f(1080, 469);
glVertex2f(1080, 498);
glVertex2f(1059, 498);
glEnd();


// WINDOW - TOP LEFT
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1062, 483);
glVertex2f(1069, 483);
glVertex2f(1069, 495);
glVertex2f(1062, 495);
glEnd();


// WINDOW - TOP RIGHT
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1071, 483);
glVertex2f(1077, 483);
glVertex2f(1077, 495);
glVertex2f(1071, 495);
glEnd();


// WINDOW - BOTTOM LEFT
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1062, 472);
glVertex2f(1069, 472);
glVertex2f(1069, 481);
glVertex2f(1062, 481);
glEnd();


// WINDOW - BOTTOM RIGHT
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1071, 472);
glVertex2f(1077, 472);
glVertex2f(1077, 481);
glVertex2f(1071, 481);
glEnd();

// SECOND SMALL WINDOW FRAME
glBegin(GL_QUADS);
glColor3ub(120, 70, 30);
glVertex2f(1104, 476);
glVertex2f(1123, 476);
glVertex2f(1123, 500);
glVertex2f(1104, 500);
glEnd();


// TOP LEFT
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1107, 488);
glVertex2f(1113, 488);
glVertex2f(1113, 497);
glVertex2f(1107, 497);
glEnd();


// TOP RIGHT
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1115, 488);
glVertex2f(1120, 488);
glVertex2f(1120, 497);
glVertex2f(1115, 497);
glEnd();


// BOTTOM LEFT
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1107, 479);
glVertex2f(1113, 479);
glVertex2f(1113, 486);
glVertex2f(1107, 486);
glEnd();


// BOTTOM RIGHT
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1115, 479);
glVertex2f(1120, 479);
glVertex2f(1120, 486);
glVertex2f(1115, 486);
glEnd();

//++++++++++++++Tree++++++++++++++++++

drawNtree(948, 421, 1.1);
drawNtree(1060, 407, 1.0);
drawNtree(1106, 424, 0.9);

drawNtree(1130, 456, 0.65);



glBegin(GL_POLYGON);
glColor3ub(0,125,0);
glVertex2f(254, 202);
glVertex2f(460,202);
glVertex2f(347, 245);
glVertex2f(285,241);
glEnd();


drawCircle(333, 257, 29, 0,128,0); // Light Green
drawCircle(291, 234, 18,  34,139,34);    // Medium Green
drawCircle(276, 211, 10,  0, 100, 0);      // Dark Green
drawCircle(386, 240, 27,  34,139,34);    // Medium Green
drawCircle(415, 218, 19,  0, 100, 0);      // Dark Green
drawCircle(435, 208, 19,  0, 128, 0);      // Dark Green
drawCircle(313, 228, 15,  0, 100, 0);      // Dark Green
drawCircle(347, 234, 20,  34,120,34);    // Medium Green


//================ FLOWERS ================

// Flower
drawFlower(980, 429, 0.3f, 220, 40, 40);       // Red
drawFlower(1010, 428, 0.3f, 255, 150, 20);     // Orange
drawFlower(1040, 430, 0.3f, 206, 147, 216);   // Purple
drawFlower(1070, 430, 0.3f, 220, 40, 100);     // Pink
drawFlower(1090, 431, 0.3f, 255, 180, 20);    // Yellow
drawFlower(1120, 435, 0.3f, 255, 80, 100);     // Pink



// Flower
drawFlower(315, 212, 0.4f, 220, 40, 40);       // Red
drawFlower(264, 215, 0.4f, 236, 64, 122);      // Pink
drawFlower(290, 218, 0.4f, 255, 150, 20);      // Orange
drawFlower(340, 215, 0.4f, 206, 147, 216);     // Purple
drawFlower(370, 218, 0.4f, 255, 150, 20);      // Orange
drawFlower(400, 215, 0.4f, 220, 40, 40);       // Red
drawFlower(425, 208, 0.4f, 206, 147, 216);     // purple




//Shop


glBegin(GL_QUADS);
glColor3ub(105, 60, 40);
glVertex2f(139, 314);
glVertex2f(139, 407);
glVertex2f(131, 407);
glVertex2f(131, 314);
glEnd();
glBegin(GL_QUADS);
glColor3ub(105, 60, 40);
glVertex2f(300, 306);
glVertex2f(300, 400);
glVertex2f(291, 400);
glVertex2f(291, 306);
glEnd();

glBegin(GL_QUADS);
glColor3ub(105, 60, 40);
glVertex2f(261, 360);
glVertex2f(261, 403);
glVertex2f(254, 403);
glVertex2f(254, 360);
glEnd();

glBegin(GL_QUADS);
glColor3ub(105, 60, 40);
glVertex2f(300, 306);
glVertex2f(300, 400);
glVertex2f(291, 400);
glVertex2f(291, 306);
glEnd();

glBegin(GL_QUADS);
glColor3ub(190, 145, 55); //pichone
glVertex2f(152, 370);
glVertex2f(173, 345);
glVertex2f(292, 349);
glVertex2f(270,373);
glEnd();


glBegin(GL_QUADS);
glColor3ub(105, 60, 40);
glVertex2f(172, 297);
glVertex2f(172, 407);
glVertex2f(180, 407);
glVertex2f(180, 300);
glEnd();
//shed
glBegin(GL_QUADS);
glColor3ub(255,0,56);
glVertex2f(170, 405);
glVertex2f(143, 438);
glVertex2f(280, 439);
glVertex2f(310, 405);
glEnd();

glBegin(GL_QUADS);
glColor3ub(255,64,64);
glVertex2f(170, 405);
glVertex2f(310, 405);
glVertex2f(310, 398);
glVertex2f(170,398 );
glEnd();

glBegin(GL_QUADS);
glColor3ub(255, 255, 255);
glVertex2f(126, 400);
glVertex2f(155, 426);
glVertex2f(145, 439);
glVertex2f(114, 407);
glEnd();

glColor3ub(105, 60, 40);
glLineWidth(7.0f);
glBegin(GL_LINES);
glVertex2f(155, 427);
glVertex2f(140, 406);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(255, 255, 255);
glVertex2f(140, 400);
glVertex2f(170, 400);
glVertex2f(170, 405);
glVertex2f(157, 423);
glVertex2f(140, 410);
glEnd();


glColor3ub(105, 60, 40);
glLineWidth(7.0f); // Red
glBegin(GL_LINES);
glVertex2f(153, 424);
glVertex2f(135, 406);
glEnd();

glBegin(GL_QUADS);
glColor3ub(105, 60, 40);
glVertex2f(179, 345);
glVertex2f(180, 302);
glVertex2f(299, 312);
glVertex2f(299,350);
glEnd();

glBegin(GL_QUADS);
glColor3ub(120, 70, 45);
glVertex2f(179, 335);
glVertex2f(291, 341);
glVertex2f(291, 319);
glVertex2f(180,310);
glEnd();

glBegin(GL_QUADS);
glColor3ub(105, 60, 40);
glVertex2f(139, 351);
glVertex2f(172, 346);
glVertex2f(172, 302);
glVertex2f(140,310);
glEnd();

glBegin(GL_QUADS);
glColor3ub(120, 70, 45);
glVertex2f(139, 343);
glVertex2f(172, 336);
glVertex2f(172, 303);
glVertex2f(139,311);
glEnd();

glBegin(GL_TRIANGLES);
glColor3ub(125, 72, 45);
glVertex2f(152, 370);
glVertex2f(142, 351);
glVertex2f(172, 346);
glEnd();
//Fruits
glPointSize(7.0f);
glBegin(GL_POINTS);
glColor3ub(255, 165, 0);
glVertex2f(285, 355);
glColor3ub(255, 150, 0);
glVertex2f(275, 355);
glColor3ub(255, 160, 0);
glVertex2f(265, 355);

//lemon
glColor3ub(239, 253, 95);
glVertex2f(255, 355);
glColor3ub(238,244,79);
glVertex2f(245, 355);
glColor3ub(255,225,53);
glVertex2f(235, 355);

//Red apple
glColor3ub(255,8,0);
glVertex2f(225, 355);
glColor3ub(255,99,71);
glVertex2f(215, 355);
glColor3ub(255,69,0);
glVertex2f(205, 355);

//Green apple
glColor3ub(204,255,0);
glVertex2f(185, 355);
glColor3ub(167,252,0);
glVertex2f(195, 355);
glEnd();

glPointSize(6.0f);
glBegin(GL_POINTS);
glColor3ub(255, 162, 0);
glVertex2f(275, 364);
glColor3ub(255, 150, 0);
glVertex2f(265, 364);
glColor3ub(255, 158, 0);
glVertex2f(255, 364);
//lemon
glColor3ub(255,225,53);
glVertex2f(245, 364);
glColor3ub(254,254,51);
glVertex2f(235, 364);
glColor3ub(239, 253, 95);
glVertex2f(225, 364);

//Red apple

glColor3ub(255,99,71);
glVertex2f(215, 364);
glColor3ub(255,69,0);
glVertex2f(205, 364);
glColor3ub(254,39,18);
glVertex2f(195, 364);

//green apple

glColor3ub(173,255,47);
glVertex2f(185, 364);
glColor3ub(206,255,0);
glVertex2f(166, 364);
glEnd();

glPointSize(5.5f);
glBegin(GL_POINTS);
glColor3ub(255, 159, 0);
glVertex2f(245, 373);
glColor3ub(255, 150, 0);
glVertex2f(255, 373);
glColor3ub(255, 168, 0);
glVertex2f(265, 373);
//lemon
glColor3ub(239, 253, 95);
glVertex2f(235, 373);
glColor3ub(255,225,53);
glVertex2f(225, 373);
glColor3ub(254,254,51);
glVertex2f(215, 373);

//green apple
glColor3ub(254,39,18);
glVertex2f(205, 373);
glColor3ub(255,8,0);
glVertex2f(197, 373);
glColor3ub(255,69,0);
glVertex2f(186, 373);

//green apple

glColor3ub(173,255,47);
glVertex2f(167, 373);
glColor3ub(191,255,0);
glVertex2f(158, 373);
glEnd();

//BOX

//Front
glBegin(GL_QUADS);
glColor3ub(212, 175, 55);
glVertex2f(109, 325);
glVertex2f(132, 319);
glVertex2f(156, 323);
glVertex2f(131, 329);
glEnd();

//left side
glBegin(GL_QUADS);
glColor3ub(170, 130, 35);
glVertex2f(109, 325);
glVertex2f(132, 319);
glVertex2f(132, 296);
glVertex2f(108, 301);
glEnd();

//right
glBegin(GL_QUADS);
glColor3ub(235, 195, 70);
glVertex2f(132, 319);
glVertex2f(156, 323);
glVertex2f(156, 300);
glVertex2f(132, 296);
glEnd();
//inside
glBegin(GL_QUADS);
glColor3ub(153,101,21);
glVertex2f(121, 325);
glVertex2f(131, 327);
glVertex2f(143, 324);
glVertex2f(131, 323);
glEnd();


//===================HOUSE 2 ======================
glBegin(GL_QUADS);
glColor3ub(183,135,39);
glVertex2f(1187,609);
glVertex2f(1183, 602);
glVertex2f(1237, 511);
glVertex2f(1242, 517);
glEnd();

glBegin(GL_QUADS);
glColor3ub(183,135,39);
glVertex2f(1183,602);
glVertex2f(1132, 514);
glVertex2f(1140, 510);
glVertex2f(1188, 593);
glEnd();

glBegin(GL_QUADS);
glColor3ub(183,135,39);
glVertex2f(1242,517);
glVertex2f(1287, 517);
glVertex2f(1291, 510);
glVertex2f(1238, 510);
glEnd();

glBegin(GL_QUADS);
glColor3ub(153,101,21);
glVertex2f(1187,609);
glVertex2f(1242, 517);
glVertex2f(1287, 517);
glVertex2f(1340, 600);
glEnd();

//body
glBegin(GL_POLYGON);
glColor3ub(245, 220, 170);
glVertex2f(1188, 593);
glVertex2f(1140, 510);
glVertex2f(1146, 428);
glVertex2f(1238, 428);
glVertex2f(1238, 510);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(220, 195, 145);
glVertex2f(1238, 510);
glVertex2f(1238, 428);
glVertex2f(1303, 428);
glVertex2f(1303,510);
glEnd();
// CHIMNEY

// Chimney body
glBegin(GL_QUADS);
glColor3ub(130, 75, 45);
glVertex2f(1286, 614);
glVertex2f(1299, 614);
glVertex2f(1298, 588);
glVertex2f(1286, 604);
glEnd();

glBegin(GL_QUADS);
glColor3ub(125, 72, 43);
glVertex2f(1299, 614);
glVertex2f(1312, 614);
glVertex2f(1312, 589);
glVertex2f(1298, 588);
glEnd();

// Chimney top
glBegin(GL_QUADS);
glColor3ub(100,65,23);
glVertex2f(1283, 620);
glVertex2f(1299, 621);
glVertex2f(1299, 614);
glVertex2f(1283, 614);
glEnd();

glBegin(GL_QUADS);
glColor3ub(101,67,33);
glVertex2f(1299, 621);
glVertex2f(1316, 620);
glVertex2f(1316, 614);
glVertex2f(1299, 614);
glEnd();

//================ SMOKE FROM CHIMNEY 2 ================

glPushMatrix();

glTranslatef(1299, 621 + HRsmoke1, 0);
glScalef(HRsmokeScale1, HRsmokeScale1, 1);

SmokeCircle(0, 0, 7, 190, 190, 190, HRsmokeOp1);

glPopMatrix();


glPushMatrix();

glTranslatef(1299, 631 + HRsmoke2, 0);
glScalef(HRsmokeScale2, HRsmokeScale2, 1);

SmokeCircle(0, 0, 7, 190, 190, 190, HRsmokeOp2);

glPopMatrix();

//DOOR

glBegin(GL_QUADS);
glColor3ub(152,116,86);
glVertex2f(1173, 500);
glVertex2f(1209, 500);
glVertex2f(1209, 493);
glVertex2f(1173, 493);
glEnd();

glBegin(GL_QUADS);
glColor3ub(120, 70, 30);
glVertex2f(1177, 493);
glVertex2f(1177, 428);
glVertex2f(1206, 428);
glVertex2f(1206, 493);
glEnd();

glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1187, 485);
glVertex2f(1192, 485);
glVertex2f(1192, 465);
glVertex2f(1187, 465);
glEnd();

glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1195, 485);
glVertex2f(1195, 465);
glVertex2f(1200, 465);
glVertex2f(1200, 485);
glEnd();

// SMALL WINDOW ABOVE DOOR

// Frame
glBegin(GL_QUADS);
glColor3ub(105, 65, 30);
glVertex2f(1182, 545);
glVertex2f(1203, 545);
glVertex2f(1203, 520);
glVertex2f(1182, 520);
glEnd();

// Top-left
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1185, 542);
glVertex2f(1192, 542);
glVertex2f(1192, 533);
glVertex2f(1185, 533);
glEnd();

// Top-right
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1194, 542);
glVertex2f(1200, 542);
glVertex2f(1200, 533);
glVertex2f(1194, 533);
glEnd();

// Bottom-left
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1185, 530);
glVertex2f(1192, 530);
glVertex2f(1192, 523);
glVertex2f(1185, 523);
glEnd();

// Bottom-right
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1194, 530);
glVertex2f(1200, 530);
glVertex2f(1200, 523);
glVertex2f(1194, 523);
glEnd();

// SIDE WINDOW

// Window frame
glBegin(GL_QUADS);
glColor3ub(105, 65, 30);
glVertex2f(1260, 491);
glVertex2f(1281, 490);
glVertex2f(1281, 463);
glVertex2f(1260, 463);
glEnd();
// Top-left glass
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1263, 487);
glVertex2f(1269, 487);
glVertex2f(1269, 477);
glVertex2f(1263, 477);
glEnd();

// Top-right glass
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1272, 487);
glVertex2f(1278, 487);
glVertex2f(1278, 477);
glVertex2f(1272, 477);
glEnd();

// Bottom-left glass
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1263, 474);
glVertex2f(1269, 474);
glVertex2f(1269, 466);
glVertex2f(1263, 466);
glEnd();

// Bottom-right glass
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1272, 474);
glVertex2f(1278, 474);
glVertex2f(1278, 466);
glVertex2f(1272, 466);
glEnd();

//Niche

glBegin(GL_QUADS);
glColor3ub(150,150,150);
glVertex2f(1137, 428);
glVertex2f(1138, 416);
glVertex2f(1238, 416);
glVertex2f(1238, 428);
glEnd();

glBegin(GL_QUADS);
glColor3ub(130,130,130);
glVertex2f(1238, 428);
glVertex2f(1238, 416);
glVertex2f(1303, 416);
glVertex2f(1303, 428);
glEnd();

//=============HOUSE 3===============
//CHIMNEY

// Chimney body
glBegin(GL_QUADS);
glColor3ub(130, 75, 45);
glVertex2f(1380, 590);
glVertex2f(1405, 590);
glVertex2f(1405, 630);
glVertex2f(1380, 630);

glEnd();

// Chimney top
glBegin(GL_QUADS);
glColor3ub(105, 60, 40);
glVertex2f(1377, 627);
glVertex2f(1408, 627);
glVertex2f(1408, 635);
glVertex2f(1377, 635);

glEnd();

//SMOKE FROM CHIMNEY

glPushMatrix();

glTranslatef(1392, 635 + HRsmoke1, 0);
glScalef(HRsmokeScale1, HRsmokeScale1, 1);

SmokeCircle(0, 0, 7, 190, 190, 190, HRsmokeOp1);

glPopMatrix();


glPushMatrix();

glTranslatef(1392, 645 + HRsmoke2, 0);
glScalef(HRsmokeScale2, HRsmokeScale2, 1);

SmokeCircle(0, 0, 7, 190, 190, 190, HRsmokeOp2);

glPopMatrix();

glBegin(GL_QUADS);
glColor3ub(190, 55, 35);
glVertex2f(1351, 617);
glVertex2f(1287, 517);
glVertex2f(1291, 511);
glVertex2f(1356, 611);
glEnd();

glBegin(GL_QUADS);
glColor3ub(190, 55, 35);
glVertex2f(1351, 617);
glVertex2f(1347, 611);
glVertex2f(1413, 507);
glVertex2f(1418, 516);
glEnd();
//Roof
glBegin(GL_QUADS);
glColor3ub(170, 55, 35);
glVertex2f(1351, 617);
glVertex2f(1497, 610);
glVertex2f(1574, 516);
glVertex2f(1418, 516);
glEnd();


//body
glBegin(GL_POLYGON);
glColor3ub(245, 220, 170);
glVertex2f(1351, 604);
glVertex2f(1300, 524);
glVertex2f(1300, 413);
glVertex2f(1415,413);
glVertex2f(1415, 516);
glEnd();

glBegin(GL_QUADS);
glColor3ub(220, 195, 145);
glVertex2f(1415, 516);
glVertex2f(1563, 508);
glVertex2f(1563, 413);
glVertex2f(1415, 413);
glEnd();

glBegin(GL_QUADS);
glColor3ub(190, 55, 35);
glVertex2f(1418, 516);
glVertex2f(1413, 507);
glVertex2f(1574, 507);
glVertex2f(1574, 516);
glEnd();
//Niche
glBegin(GL_QUADS);
glColor3ub(150,150,150);
glVertex2f(1295, 413);
glVertex2f(1295, 402);
glVertex2f(1414, 402);
glVertex2f(1415, 413);
glEnd();

// DOOR

// Door top shade
glBegin(GL_QUADS);
glColor3ub(152, 116, 86);
glVertex2f(1334, 497);
glVertex2f(1377, 497);
glVertex2f(1377, 487);
glVertex2f(1333, 487);
glEnd();

// Door body
glBegin(GL_QUADS);
glColor3ub(120, 70, 30);
glVertex2f(1338, 487);
glVertex2f(1338, 414);
glVertex2f(1372, 414);
glVertex2f(1372, 487);
glEnd();

// DOOR MIRROR

// LEFT MIRROR
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1346, 478);
glVertex2f(1352, 478);
glVertex2f(1352, 455);
glVertex2f(1346, 455);
glEnd();

// RIGHT MIRROR
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1355, 478);
glVertex2f(1361, 478);
glVertex2f(1361, 455);
glVertex2f(1355, 455);
glEnd();





//===================Hounse 4==========================


glBegin(GL_POLYGON);
glColor3ub(190, 55, 35);
glVertex2f(1476, 495);
glVertex2f(1558, 392);
glVertex2f(1550, 381);
glVertex2f(1476, 477);
glVertex2f(1404, 387);
glVertex2f(1396, 395);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(190, 55, 35);
glVertex2f(1558, 392);
glVertex2f(1672, 392);
glVertex2f(1671, 383);
glVertex2f(1550, 381);
glEnd();

//Roof
glBegin(GL_POLYGON);
glColor3ub(170, 55, 35);
glVertex2f(1476, 495);
glVertex2f(1645, 490);
glVertex2f(1672, 457);
glVertex2f(1672, 392);
glVertex2f(1558, 392);
glEnd();

//body
glBegin(GL_POLYGON);
glColor3ub(245, 220, 170);
glVertex2f(1476, 477);
glVertex2f(1414, 400);
glVertex2f(1414, 271);
glVertex2f(1549, 254);
glVertex2f(1550, 381);
glEnd();

glBegin(GL_QUADS);
glColor3ub(220, 195, 145);
glVertex2f(1550, 381);
glVertex2f(1671, 383);
glVertex2f(1671, 254);
glVertex2f(1549, 254);
glEnd();


// Door top shade
glBegin(GL_QUADS);
glColor3ub(152, 116, 86);
glVertex2f(1446, 376);
glVertex2f(1510, 376.);
glVertex2f(1510, 362);
glVertex2f(1446, 362);
glEnd();

// Door body
glBegin(GL_QUADS);
glColor3ub(120, 70, 30);
glVertex2f(1454, 362);
glVertex2f(1454, 266);
glVertex2f(1506, 259);
glVertex2f(1506, 362);
glEnd();

// LEFT MIRROR
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1471, 350);
glVertex2f(1479, 350);
glVertex2f(1479, 323);
glVertex2f(1471, 323);
glEnd();

// RIGHT MIRROR
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1482, 350);
glVertex2f(1490, 350);
glVertex2f(1490, 323);
glVertex2f(1482, 323);
glEnd();

// niche

// Front side
glBegin(GL_QUADS);
glColor3ub(150, 150, 150);
glVertex2f(1402, 272);
glVertex2f(1402,260);
glVertex2f(1559, 240);
glVertex2f(1549, 254);
glEnd();

// Side part
glBegin(GL_QUADS);
glColor3ub(130, 130, 130);
glVertex2f(1550, 254);
glVertex2f(1555, 241);
glVertex2f(1677, 241);
glVertex2f(1671, 254);
glEnd();

//================ SIDE WINDOW - HOUSE 4 ================



// Window frame
glBegin(GL_QUADS);
glColor3ub(105, 65, 30);
glVertex2f(1580, 350);
glVertex2f(1620, 350);
glVertex2f(1620, 305);
glVertex2f(1580, 305);
glEnd();

// Top-left glass
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1584, 346);
glVertex2f(1599, 346);
glVertex2f(1599, 329);
glVertex2f(1584, 329);
glEnd();

// Top-right glass
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1602, 346);
glVertex2f(1616, 346);
glVertex2f(1616, 329);
glVertex2f(1602, 329);
glEnd();

// Bottom-left glass
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1584, 325);
glVertex2f(1599, 325);
glVertex2f(1599, 309);
glVertex2f(1584, 309);
glEnd();

// Bottom-right glass
glBegin(GL_QUADS);
glColor3ub(80, 150, 190);
glVertex2f(1602, 325);
glVertex2f(1616, 325);
glVertex2f(1616, 309);
glVertex2f(1602, 309);
glEnd();

// ========================= Baloon +++++++++++++++++++
glPushMatrix();

glTranslatef(104+ HRballoonX, 756, 0);

glScalef(HRballoonScale, HRballoonScale, 1.0f);

glTranslatef(-104, -756, 0);

drawHotAirBalloon();

glPopMatrix();



//================ Fairies Wheel ================

// Wheel Center

float centerX = 364;
float centerY = 664;

// Start Wheel Rotation
glPushMatrix();


glTranslatef(centerX, centerY, 0);

glRotatef(wheelAngle, 0.0f, 0.0f, 1.0f);

glTranslatef(-centerX, -centerY, 0);

//================ Spokes ================

glColor3ub(60, 70, 70);
glLineWidth(3);

glBegin(GL_LINES);

for(int i = 0; i < 8; i++)
{
    float angle = 2.0f * PI * i / 8;

    glVertex2f(centerX, centerY);

    glVertex2f(
        centerX + 114 * cos(angle),
        centerY + 114 * sin(angle)
    );
}

glEnd();


//================ Outer Rim ================

glColor3ub(60, 70, 70);
glLineWidth(3.5f);

glBegin(GL_LINE_LOOP);

for(int i = 0; i < 360; i++)
{
    float angle = 2.0f * PI * i / 360;

    glVertex2f(
        centerX + 150.75f * cos(angle),
        centerY + 150.75f * sin(angle)
    );
}

glEnd();


//================ Inner Rim ================

glBegin(GL_LINE_LOOP);

for(int i = 0; i < 360; i++)
{
    float angle = 2.0f * PI * i / 360;

    glVertex2f(
        centerX + 114.75f * cos(angle),
        centerY + 114.75f * sin(angle)
    );
}

glEnd();



//================ CARTS ================
int cartColors[8][3] = {
     {0,130,0},
     {0,105,148},
    {196,30,58},
    {255, 191, 0},
    {0,130,0},
     {0,105,148},
    {196,30,58},
    {255, 191, 0}

};

for(int i = 0; i < 8; i++)
{
    float angle = 2.0f * PI * i / 8;

    float x = 364 + 150.75f * cos(angle);
    float y = 664 + 150.75f * sin(angle);

    glPushMatrix();

    glTranslatef(x, y, 0);
    glRotatef(-wheelAngle, 0.0f, 0.0f, 1.0f);

    drawCart(cartColors[i][0], cartColors[i][1], cartColors[i][2]);

    glPopMatrix();
}


// End Wheel Rotation
glPopMatrix();

//center
drawCircle(364, 664, 23.24, 255, 51, 51);
drawCircle(364, 664, 6.38, 102, 0, 51);

glLineWidth(4.5f);

    glBegin(GL_LINES);
    glColor3ub(70, 70, 70);
    glVertex2f(360, 641);
    glVertex2f(306, 444);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(70, 70, 70);
    glVertex2f(375, 643);
    glVertex2f(453, 444);
    glEnd();

    glBegin(GL_LINES);
    glColor3ub(70, 70, 70);
    glVertex2f(354, 643);
    glVertex2f(285, 444);
    glEnd();

//lapor er stand

//+++++  1   +++++++
glBegin(GL_QUADS);
glColor3ub(121, 67, 14);
glVertex2f(945, 245);
glVertex2f(957, 243);
glVertex2f(957, 80);
glVertex2f(945, 80);
glEnd();

glBegin(GL_QUADS);
glColor3ub(102, 51, 0);
glVertex2f(964, 84);
glVertex2f(964, 246);
glVertex2f(955, 243);
glVertex2f(955, 80);
glEnd();

glBegin(GL_QUADS);
glColor3ub(172, 120, 17);
glVertex2f(957, 243);
glVertex2f(945, 245);
glVertex2f(955, 248);
glVertex2f(965, 246);
glEnd();


//+++++  2    +++++++
glBegin(GL_QUADS);
glColor3ub(121, 67, 14);
glVertex2f(1300, 200);
glVertex2f(1314, 196);
glVertex2f(1314, 28);
glVertex2f(1300, 28);
glEnd();

glBegin(GL_QUADS);
glColor3ub(102, 51, 0);
glVertex2f(1314, 196);
glVertex2f(1324, 201);
glVertex2f(1324, 31);
glVertex2f(1314, 28);
glEnd();

glBegin(GL_QUADS);
glColor3ub(172, 120, 17);
glVertex2f(1300, 200);
glVertex2f(1312, 204);
glVertex2f(1324, 201);
glVertex2f(1314, 196);
glEnd();

//--------------Rossi----------------------
glLineWidth(3.0f);
glColor3ub(255, 255, 5);

glBegin(GL_LINE_STRIP);

glVertex2f(945, 227);
glVertex2f(954, 224);
glVertex2f(960, 225);
glVertex2f(989, 214);
glVertex2f(1050, 200);
glVertex2f(1082, 192);
glVertex2f(1148, 182);
glVertex2f(1204, 175);

glVertex2f(1262, 176);
glVertex2f(1299, 177);
glVertex2f(1314, 176);
glVertex2f(1324, 179);
glEnd();

//=============== Kapor 1 ==============

glBegin(GL_POLYGON);
glColor3ub(0,109,176);
glVertex2f(1058 + HRcloth1, 106);
glVertex2f(1057, 194);
glVertex2f(1050, 202);
glVertex2f(988, 216);
glVertex2f(988 + HRcloth1, 124);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(0,135,189);
glVertex2f(1048 + HRcloth1, 96);
glVertex2f(1057, 194);
glVertex2f(1050, 202);
glVertex2f(988, 216);
glVertex2f(988 + HRcloth1, 112);
glEnd();

glLineWidth(4.5f);

glBegin(GL_LINES);
glColor3ub(255,255,255);
glVertex2f(988 + HRcloth1, 139);
glVertex2f(1049 + HRcloth1, 123);
glEnd();

glBegin(GL_LINES);
glColor3ub(255,255,255);
glVertex2f(988 + HRcloth1, 126);
glVertex2f(1049 + HRcloth1, 111);
glEnd();

glBegin(GL_LINES);
glColor3ub(153,0,0);
glVertex2f(988, 222);
glVertex2f(990, 206);
glEnd();

glBegin(GL_LINES);
glColor3ub(153,0,0);
glVertex2f(1050, 208);
glVertex2f(1051, 193);
glEnd();

//=============== Kapor 2 ==============

glBegin(GL_POLYGON);
glColor3ub(244,196,48);
glVertex2f(1082, 192);
glVertex2f(1082 + HRcloth2, 104);
glVertex2f(1155 + HRcloth2, 90);
glVertex2f(1155, 180);
glVertex2f(1142, 185);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(255,220,0);
glVertex2f(1150, 180);
glVertex2f(1142, 185);
glVertex2f(1082, 192);
glVertex2f(1082 + HRcloth2, 89);
glVertex2f(1148 + HRcloth2, 77);
glEnd();

glLineWidth(4.5f);

glBegin(GL_LINES);
glColor3ub(255,255,255);
glVertex2f(1081 + HRcloth2, 116);
glVertex2f(1147 + HRcloth2, 103);
glEnd();

glBegin(GL_LINES);
glColor3ub(255,255,255);
glVertex2f(1081 + HRcloth2, 106);
glVertex2f(1146 + HRcloth2, 93);
glEnd();

glBegin(GL_LINES);
glColor3ub(153,0,0);
glVertex2f(1147, 193);
glVertex2f(1146, 176);
glEnd();

glBegin(GL_LINES);
glColor3ub(153,0,0);
glVertex2f(1086, 201);
glVertex2f(1087, 185);
glEnd();

//=============== Kapor 3 ==============

glBegin(GL_POLYGON);
glColor3ub(252,137,172);
glVertex2f(1204, 175);
glVertex2f(1204 - HRcloth3, 97);
glVertex2f(1273 - HRcloth3, 87);
glVertex2f(1262, 176);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(255,145,175);
glVertex2f(1262, 176);
glVertex2f(1204, 175);
glVertex2f(1204 - HRcloth3, 80);
glVertex2f(1262 - HRcloth3, 73);
glEnd();

glLineWidth(4.5f);

glBegin(GL_LINES);
glColor3ub(255,255,255);
glVertex2f(1263 - HRcloth3, 101);
glVertex2f(1204 - HRcloth3, 109);
glEnd();

glBegin(GL_LINES);
glColor3ub(255,255,255);
glVertex2f(1204 - HRcloth3, 98);
glVertex2f(1263 - HRcloth3, 89);
glEnd();

glBegin(GL_LINES);
glColor3ub(153,0,0);
glVertex2f(1206, 188);
glVertex2f(1207, 172);
glEnd();

glBegin(GL_LINES);
glColor3ub(153,0,0);
glVertex2f(1262, 186);
glVertex2f(1260, 171);
glEnd();

//=====================  Birds  ++++++++++++++++++++++
glPushMatrix();
glTranslatef(HRbirdsx, HRbirdsy, 0.0f);
glTranslatef(585, 700, 0.0f);
glScalef(HRbirdScale, HRbirdScale, 1.0f);
glTranslatef(-585, -700, 0.0f);

glColor3ub(30, 30, 30);
glLineWidth(3.0f);

// Bird 1
glBegin(GL_LINES);
glVertex2f(520, 700);
glVertex2f(535, 712);
glVertex2f(535, 712);
glVertex2f(550, 700);
glEnd();


// Bird 2
glBegin(GL_LINES);
glVertex2f(575, 735);
glVertex2f(590, 747);
glVertex2f(590, 747);
glVertex2f(605, 735);
glEnd();


// Bird 3
glBegin(GL_LINES);
glVertex2f(620, 695);
glVertex2f(635, 707);
glVertex2f(635, 707);
glVertex2f(650, 695);
glEnd();


// Bird 4
glBegin(GL_LINES);
glVertex2f(550, 660);
glVertex2f(565, 672);
glVertex2f(565, 672);
glVertex2f(580, 660);
glEnd();

glPopMatrix();

//+++++++++++++++++++ Corner TREE and Flowers+++++++++++++++++++++

drawFlower(1625, 90, 0.4f, 220, 40, 40);       // Red
drawFlower(1585,75 , 0.4f, 206, 147, 216);     // purple
drawFlower(1570,145, 0.4f, 255, 150, 20);      // Orange
drawFlower(1515, 95, 0.4f, 240, 98, 146);
drawNtree(1645, 224, 1.2);
drawNtree(1657, 68, 1.0);
drawNtree(1609, 87, 1.3);
drawNtree(1552, 58, 1.0);
drawNtree(1540, 120, 1.2);
drawNtree(1500, 91, 0.9);

drawNtree(1631, 12, 1.1);
drawNtree(1650, 138, 1.1);
drawNtree(1611, 177, 1.0);


//================ POND =================


//================ POND STONE BORDER =================
glPushMatrix();
glTranslatef(1210, 320, 0);
glScalef(1.88f, 0.7f, 1.0f);
drawCircle(0, 0, 103, 105, 105, 105);
glPopMatrix();

// Outer grass/soil edge
glPushMatrix();
glTranslatef(1210, 320, 0);
glScalef(1.75f, 0.62f, 1.0f);
drawCircle(0, 0, 100, 105, 125, 65);
glPopMatrix();

//================ WATER =================
glPushMatrix();
glTranslatef(1210, 320, 0);
glScalef(1.68f, 0.57f, 1.0f);
drawCircle(0, 0, 100, 35, 145, 195);
glPopMatrix();

// Inner water layer
glPushMatrix();
glTranslatef(1210, 322, 0);
glScalef(1.63f, 0.54f, 1.0f);
drawCircle(0, 0, 95, 45, 160, 205);
glPopMatrix();

//================ WATER HIGHLIGHTS =================

glPushMatrix();
glTranslatef(1165, 345, 0);
glScalef(1.1f, 0.16f, 1.0f);
drawCircle(0, 0, 28, 145, 220, 235);
glPopMatrix();


//================ WATER RIPPLES =================

glColor3ub(120, 205, 225);
glLineWidth(2.0f);

glPushMatrix();
glTranslatef(HRrippleX1, 0, 0);
glBegin(GL_LINE_STRIP);
glVertex2f(1110, 315);
glVertex2f(1130, 318);
glVertex2f(1150, 315);
glVertex2f(1170, 318);
glEnd();
glPopMatrix();

glPushMatrix();
glTranslatef(HRrippleX2, 0, 0);
glBegin(GL_LINE_STRIP);
glVertex2f(1260, 290);
glVertex2f(1280, 293);
glVertex2f(1300, 290);
glVertex2f(1320, 293);
glEnd();
glPopMatrix();

glPushMatrix();
glTranslatef(HRrippleX3, 0, 0);
glBegin(GL_LINE_STRIP);
glVertex2f(1280, 335);
glVertex2f(1300, 338);
glVertex2f(1320, 335);
glEnd();
glPopMatrix();

//================ LILY PADS =================

// Lily pad 1
glPushMatrix();
glTranslatef(1165, 300, 0);
glScalef(1.0f, 0.38f, 1.0f);
drawCircle(0, 0, 20, 45, 135, 45);
glPopMatrix();

// Lily pad 2
glPushMatrix();
glTranslatef(1250, 350, 0);
glScalef(1.0f, 0.38f, 1.0f);
drawCircle(0, 0, 17, 50, 145, 50);
glPopMatrix();

// Lily pad 3
glPushMatrix();
glTranslatef(1310, 305, 0);
glScalef(1.0f, 0.38f, 1.0f);
drawCircle(0, 0, 14, 55, 150, 55);
glPopMatrix();

// Lily pad 4
glPushMatrix();
glTranslatef(1210, 275, 0);
glScalef(1.0f, 0.38f, 1.0f);
drawCircle(0, 0, 13, 48, 140, 45);
glPopMatrix();

//================ LILY FLOWERS =================

drawFlower(1165, 303, 0.28f, 255, 255, 240);
drawFlower(1250, 353, 0.25f, 255, 120, 150);
drawFlower(1310, 308, 0.22f, 255, 230, 80);


//++++++++++++++++++++++++  Potaka  ++++++++++++++++++

//___________stand_____________

glBegin(GL_QUADS);
glColor3ub(218,165,32);
glVertex2f(330, 325);
glVertex2f(338,325);
glVertex2f(338, 445);
glVertex2f(330, 445);
glEnd();

glBegin(GL_QUADS);
glColor3ub(184,134,11);
glVertex2f(330, 325);
glVertex2f(333,325);
glVertex2f(333, 445);
glVertex2f(330, 445);
glEnd();

drawCircle(334, 451, 6, 183,135,39);

glBegin(GL_QUADS);
glColor3ub(183,135,39);
glVertex2f(320, 325);
glVertex2f(347, 325);
glVertex2f(347, 320);
glVertex2f(320, 320);
glEnd();


// +++++++++++outher side stand__________


glBegin(GL_QUADS);
glColor3ub(218,165,32);
glVertex2f(532, 443);
glVertex2f(528, 443);
glVertex2f(528, 375);
glVertex2f(532, 375);
glEnd();

glBegin(GL_QUADS);
glColor3ub(184,134,11);
glVertex2f(530, 443);
glVertex2f(528, 443);
glVertex2f(528, 375);
glVertex2f(530, 375);
glEnd();



drawCircle(530, 445, 4, 183,135,39);


// Rope

glLineWidth(1.5f);
glColor3ub(245,245,220);

glBegin(GL_LINE_STRIP);

glVertex2f(288, 431);
glVertex2f(307, 434);
glVertex2f(330, 445);
glVertex2f(338,445);
glVertex2f(378, 429);
glVertex2f(419, 423);
glVertex2f(463, 423);
glVertex2f(500, 431);
glVertex2f(529, 443);
glEnd();


//____________Flags_________
//____________Flags_________

glBegin(GL_TRIANGLES);  //1
glColor3ub(255,215,0);
glVertex2f(294.5 , 432.2);
glVertex2f(305.3, 434.1);
glVertex2f(305 + 3.0f*sin(HRflag + 0.0f), 418);
glEnd();

glBegin(GL_TRIANGLES);   //2
glColor3ub(135,206,250);
glVertex2f(312.3 , 436.6);
glVertex2f(324.8, 442.1);
glVertex2f(325 + 3.0f*sin(HRflag + 0.4f), 421);
glEnd();

glBegin(GL_TRIANGLES);   //3
glColor3ub(255,140,0);
glVertex2f(347.2 , 441.6);
glVertex2f(363.6, 435.5);
glVertex2f(348 + 3.0f*sin(HRflag + 0.8f), 415);
glEnd();

glBegin(GL_TRIANGLES);   //4
glColor3ub(135,206,250);
glVertex2f(365, 435);
glVertex2f(378.5,430);
glVertex2f(363 + 3.0f*sin(HRflag + 1.2f), 411);
glEnd();

glBegin(GL_TRIANGLES);   //5
glColor3ub(255,215,0);
glVertex2f(382.3, 429.3);
glVertex2f(400.8,426.4);
glVertex2f(387 + 3.0f*sin(HRflag + 1.6f), 402);
glEnd();

glBegin(GL_TRIANGLES);   //6
glColor3ub(255,99,71);
glVertex2f(400.8,426.4);
glVertex2f(416, 423.9);
glVertex2f(405 + 3.0f*sin(HRflag + 2.0f), 403);
glEnd();

glBegin(GL_TRIANGLES);   //7
glColor3ub(128,218,235);
glVertex2f(419,423);
glVertex2f(435,423.5);
glVertex2f(426 + 3.0f*sin(HRflag + 2.4f), 403);
glEnd();

glBegin(GL_TRIANGLES);   //8
glColor3ub(255,140,0);
glVertex2f(437.7 , 423.4);
glVertex2f(453.8, 423.4);
glVertex2f(445 + 3.0f*sin(HRflag + 2.8f), 400);
glEnd();

glBegin(GL_TRIANGLES);   //9
glColor3ub(255,215,0);
glVertex2f(453.8 , 423.4);
glVertex2f(463.8, 423.5);
glVertex2f(460 + 3.0f*sin(HRflag + 3.2f), 408);
glEnd();

glBegin(GL_TRIANGLES);   //10
glColor3ub(135,206,250);
glVertex2f(465.1 , 423.7);
glVertex2f(479.7, 426.8);
glVertex2f(473 + 3.0f*sin(HRflag + 3.6f), 403);
glEnd();

glBegin(GL_TRIANGLES);   //11
glColor3ub(255,99,71);
glVertex2f(481.1 , 427.1);
glVertex2f(495, 430);
glVertex2f(493 + 3.0f*sin(HRflag + 4.0f), 406);
glEnd();

glBegin(GL_TRIANGLES);   //12
glColor3ub(255,215,0);
glVertex2f(496.5 , 429.9);
glVertex2f(509.1, 434.7);
glVertex2f(507 + 3.0f*sin(HRflag + 4.4f), 411);
glEnd();

glBegin(GL_TRIANGLES);   //13
glColor3ub(255,140,0);
glVertex2f(509.1 , 434.7);
glVertex2f(522.2, 440.2);
glVertex2f(518 + 3.0f*sin(HRflag + 4.8f), 417);
glEnd();


//=====================khuti=============================

glBegin(GL_QUADS);
glColor3ub(218,165,32);
glVertex2f(170, 61);
glVertex2f(182, 51);
glVertex2f(182, 280);
glVertex2f(170, 282);
glEnd();

glBegin(GL_QUADS);
glColor3ub(184,134,11);
glVertex2f(182, 51);
glVertex2f(195, 61);
glVertex2f(195, 280);
glVertex2f(182, 280);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(229,183,59);
glVertex2f(140, 260);
glVertex2f(244, 260);
glVertex2f(264, 244);
glVertex2f(244, 225);
glVertex2f(138, 225);
glVertex2f(122, 244);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(179,138,23);
glVertex2f(170, 216);
glVertex2f(142, 216);
glVertex2f(125, 200);
glVertex2f(142, 177);
glVertex2f(170, 177);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(229,183,59);
glVertex2f(163, 208);
glVertex2f(247, 208);
glVertex2f(267, 187);
glVertex2f(246, 170);
glVertex2f(163, 170);
glEnd();

glPointSize(3.1f);
glBegin(GL_POINTS);
glColor3ub(96, 96, 96);
glVertex2f(180, 183);
glVertex2f(180, 200);
glVertex2f(180, 235);
glVertex2f(180, 252);
glEnd();


//_____________________Grass_____________________________

drawGrassTuft(167, 51, 1.2f);
drawGrassTuft(195, 48, 1.1f);
drawGrassTuft(52, 37, 1.0f);
drawGrassTuft(70, 140, 1.2f);
drawGrassTuft(227,107, 0.8f);
drawGrassTuft(375, 71, 1.1f);
drawGrassTuft(49,263, 1.0f);
drawGrassTuft(54,413, 0.8f);
drawGrassTuft(554,108, 0.9f);
drawGrassTuft(678,322, 0.7f);
drawGrassTuft(477,268, 1.0f);
drawGrassTuft(514,339, 0.8f);
drawGrassTuft(357,304, 0.9f);
drawGrassTuft(587,420, 0.8f);

drawGrassTuft(54,413, 0.8f);
drawGrassTuft(528, 375,0.5f);


drawGrassTuft(973,329, 0.9f);
drawGrassTuft(64, 140, 1.1f);
drawGrassTuft(859,190, 1.0f);
drawGrassTuft(1057, 244, 0.9f);
drawGrassTuft(1366,236, 0.8f);
drawGrassTuft(1451, 167, 1.1f);
drawGrassTuft(1514,27, 1.0f);
drawGrassTuft(1009,40, 1.1f);
drawGrassTuft(1217,27, 1.0f);
drawGrassTuft(862, 394,0.8f);
drawGrassTuft(1400,100, 0.8f);
drawGrassTuft(943,80, 0.8f);



    // ---- NEW: farmers, cows and goats on top of the village ----
    drawVillageActors();
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    if(sceneId == SC_VILLAGE)      drawVillageScene();
    else if(sceneId == SC_FIELD)   drawFieldScene();
    else                           drawMarketScene();

    drawCaption();
    drawFade();
    glutSwapBuffers();
}


void keyboard(unsigned char key, int x, int y)
{
    switch(key)
    {

            case 'p':
                    HRballoonMove = 1;
                    break;

            case 'P':
                HRballoonMove = 0;
                break;

            case 'Q':
                 HRkiteMove = 0;
                 break;

            case 'q':
                HRkiteMove = 1;
                break;

                case 'R':
                HRwheelRotate = 0;
                break;

            case 'r':
                HRwheelRotate = 1;
                break;

            case 'S':
                HRisMoving = 0;
                break;

             case 's':
                HRisMoving = 1;
                break;

            case 'n':
            case 'N':
                resetStory();
                break;

            case 'T':
                SafePlaySound(NULL, NULL, 0);
                break;

            case 't':
                SafePlaySound("village.wav", NULL, SND_FILENAME | SND_ASYNC | SND_LOOP);
                break;


    }

    glutPostRedisplay();
}


void update(int value)
{

//+++++++++++++++++++++ Nagordola ANIMATION++++++++++++++++++++

    if(HRisMoving)
    {
        if(HRwheelRotate)
        {
            wheelAngle = wheelAngle + 0.1f;

            if(wheelAngle >= 360.0f)
            {
                wheelAngle = wheelAngle - 360.0f;
            }
        }



//+++++++++++++++++++++ Cloud ANIMATION++++++++++++++++++++


        HRcloud1 += 0.23f;
        HRcloud2 += 0.22f;
        HRcloud3 += 0.20f;
        HRcloud4 += 0.25f;


        if(70+  HRcloud1 > 1672)
        {
            HRcloud1 = -262;
        }


        if(520 + HRcloud2 > 1672)
        {
            HRcloud2 = -712;
        }


        if(1020 + HRcloud3 > 1672)
        {
            HRcloud3 = -1212;
        }

        if(1400 + HRcloud4 > 1672)
        {
            HRcloud4 = -1592;
        }

        if(HRkiteMove)
        {
            HRkitex = HRkitex + 0.4f;
            HRkitey = HRkitey + 0.11f;
        }

        if (HRballoonMove)
        {
            HRballoonX = HRballoonX + 1.4f;
            HRballoonScale = HRballoonScale - 0.00045f;
        }


//+++++++++++++++++++++ BIRDS ANIMATION++++++++++++++++++++

        HRbirdsx = HRbirdsx + 0.55f;

        HRbirdsy = HRbirdsy + 0.383f;

        HRbirdScale = HRbirdScale - 0.001f;


//+++++++++++++++++++++ SMOKE ANIMATION++++++++++++++++++++

            HRsmoke1 += 0.45f;

            if(HRsmoke1 >= 32)
            {
                HRsmoke1 = 0;
                HRsmokeOp1 = 1.0f;
                HRsmokeScale1 = 1.0f;
            }
            else
            {
                HRsmokeOp1 -= 0.014f;
                HRsmokeScale1 += 0.045f;
            }


            HRsmoke2 += 0.45f;

            if(HRsmoke2 >= 32)
            {
                HRsmoke2 = -15;
                HRsmokeOp2 = 1.0f;
                HRsmokeScale2 = 1.0f;
            }
            else if(HRsmoke2 >= 0)
            {
                HRsmokeOp2 -= 0.014f;
                HRsmokeScale2 += 0.045f;
            }

// ++++++++++++++ CLoths Animation +++++++++++++++++++


        HRcloth1 = 5.0f * sin(HRflag);
        HRcloth2 = 5.0f * sin(HRflag + 1.5f);
        HRcloth3 = 5.0f * sin(HRflag + 3.0f);

//+++++++++++++++++WATER RIPPLE ANIMATION  +++++++++++++++++


        HRrippleX1 += 0.1f;
        if(1170 + HRrippleX1 > 1378)
        {
            HRrippleX1 = 1042 - 1110;
        }

        HRrippleX2 += 0.1f;
        if(1320 + HRrippleX2 > 1355)
        {
            HRrippleX2 = 1065 - 1260;
        }

        HRrippleX3 += 0.1f;
        if(1320 + HRrippleX3 > 1371)
        {
            HRrippleX3 = 1049 - 1280;
        }

// ++++++++++  FLags animation+++++++++

        HRflag = HRflag + 0.05f;

// ++++++++++ FARMERS / COWS / GOATS STORY ++++++++++
        storyUpdate();




    }

        glutPostRedisplay();

        glutTimerFunc(16, update, 0);

}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(1672, 941);
    glutCreateWindow("Village and Town Scenario");
    init();
    resetStory();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
