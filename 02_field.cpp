#include<windows.h>
#include <GL/glut.h>
#define PI 3.1416
#include<math.h>
#include <mmsystem.h>
#include <stdlib.h>
#include <stdio.h>

typedef BOOL (WINAPI *PlaySoundA_t)(LPCSTR, HMODULE, DWORD);
static BOOL SafePlaySound(LPCSTR name, HMODULE hmod, DWORD flags)
{
    static HMODULE lib = LoadLibraryA("winmm.dll");
    static PlaySoundA_t fn = lib ? (PlaySoundA_t)(void*)GetProcAddress(lib, "PlaySoundA") : NULL;
    return fn ? fn(name, hmod, flags) : FALSE;
}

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

void drawTree(GLfloat x, GLfloat y, GLfloat scale)
{
    glPushMatrix();

    glTranslatef(x, y, 0);
    glScalef(scale, scale, 1);

    glBegin(GL_QUADS);
    glColor3ub(105, 65, 30);
    glVertex2f(45, 0);
    glVertex2f(65, 0);
    glVertex2f(65, 75);
    glVertex2f(45, 75);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3ub(35, 115, 40);
    glVertex2f(0, 45);
    glVertex2f(110, 45);
    glVertex2f(55, 130);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3ub(40, 130, 45);
    glVertex2f(10, 90);
    glVertex2f(100, 90);
    glVertex2f(55, 170);
    glEnd();

    glBegin(GL_TRIANGLES);
    glColor3ub(45, 145, 50);
    glVertex2f(20, 135);
    glVertex2f(90, 135);
    glVertex2f(55, 205);
    glEnd();

    glPopMatrix();
}

#define SC_VILLAGE 0
#define SC_FIELD   1
#define SC_MARKET  2

enum { PH_HOME_WAIT = 0, PH_VILLAGE_OUT, PH_FIELD_IN, PH_FIELD_WORK, PH_FIELD_OUT,
       PH_MARKET_IN, PH_MARKET_BUY, PH_MARKET_OUT, PH_VILLAGE_BACK, PH_HOME_END };

int   sceneId      = SC_VILLAGE;
int   phase        = PH_HOME_WAIT;
float phaseT       = 0;
float workProgress = 0;
float fadeA        = 0;
int   fadeState    = 0;
int   pendingPhase = 0;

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

    const int skR = 168, skG = 115, skB = 74;
    const int fsR = 138, fsG = 92,  fsB = 58;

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

    drawEllipseA(0, 0, 26, 5, 0, 0, 0, 0.28f);

    float a1, a2, ex, ey, hx, hy;

    ik2(0, hipY, f2x, f2y, 22, 22, -1, &a1, &a2, &ex, &ey);
    limb2(0, hipY, 22, 22, 9, 7.5f, a1, a2, fsR, fsG, fsB, fsR, fsG, fsB);
    drawEllipse(ex + 3, ey + 1.5f, 6.5f, 3.0f, 45, 32, 22);

    ik2(0, hipY, f1x, f1y, 22, 22, -1, &a1, &a2, &ex, &ey);
    limb2(0, hipY, 22, 22, 9, 7.5f, a1, a2, skR, skG, skB, skR, skG, skB);
    drawEllipse(ex + 3, ey + 1.5f, 6.5f, 3.0f, 55, 40, 28);

    int sr, sg, sb;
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

    glPushMatrix();
    glTranslatef(0, hipY, 0);
    glRotatef(-lean, 0, 0, 1);

    int shR, shG, shB;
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

    float nX, nY, fX, fY;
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

    float tfx, tfy;
    w2f(fX, fY, hipY, lean, &tfx, &tfy);
    ik2(0, 32, tfx, tfy, 16, 15, +1, &a1, &a2, &hx, &hy);
    limb2(0, 32, 16, 15, 6.5f, 5.5f, a1, a2, slR, slG, slB, fsR, fsG, fsB);
    if(hoeCarry)             hoe(hx, hy, 150.0f + lean, +1);
    else if(T == 0 && working) hoe(hx, hy, lerpf(135, -38, e) + lean, -1);

    quadc(shR, shG, shB, -9, 0, 9, 0, 10.5f, 33, -10.5f, 33);
    if(T == 0)  quadc(200, 55, 55, -10, 33, -3, 33, 9, 17, 2, 17);
    if(female)  quadc(sr, sg, sb, -10, 33, -3, 33, 9, 3, 1, 3);
    quadc(skR, skG, skB, -2, 33, 4.5f, 33, 4.5f, 39, -2, 39);

    drawCircle(-1.5f, 49.5f, 9.6f, 20, 15, 12);
    drawCircle(2.5f, 47.0f, 8.6f, skR, skG, skB);
    drawCircle(-1.5f, 46.0f, 2.2f, fsR, fsG, fsB);
    drawCircle(7.2f, 48.5f, 1.3f, 15, 10, 8);
    tri(150, 100, 62, 10.5f, 46.5f, 10.8f, 43.2f, 13.2f, 44.8f);
    if(!female) quadc(25, 18, 12, 6, 42.3f, 11, 42.3f, 11, 43.8f, 6, 43.8f);

    if(T == 0)
    {
        drawEllipse(2, 56.5f, 17, 3.4f, 225, 190, 95);
        drawEllipse(2, 58.5f, 9.5f, 6.5f, 238, 205, 110);
        quadc(170, 60, 40, -6.5f, 57, 10.5f, 57, 10.3f, 59, -6.3f, 59);
    }
    else if(T == 2) drawEllipse(2, 56.5f, 9, 4.5f, 190, 50, 50);
    else if(T == 3) drawEllipse(2, 56, 8, 4.2f, 248, 248, 248);
    else if(female) drawEllipse(0.5f, 50, 11, 9.8f, sr, sg, sb);

    if(female && T == 1)
    {
        drawCircle(2, 47, 8.4f, skR, skG, skB);
        drawCircle(7.2f, 48.5f, 1.3f, 15, 10, 8);
        tri(150, 100, 62, 10.5f, 46.5f, 10.8f, 43.2f, 13.2f, 44.8f);
    }
    if(female && T == 4)
    {
        drawCircle(2, 47, 8.4f, skR, skG, skB);
        drawCircle(7.2f, 48.5f, 1.3f, 15, 10, 8);
        tri(150, 100, 62, 10.5f, 46.5f, 10.8f, 43.2f, 13.2f, 44.8f);
    }

    if(basketHead)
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

    float tnx, tny;
    w2f(nX, nY, hipY, lean, &tnx, &tny);
    ik2(0, 32, tnx, tny, 16, 15, +1, &a1, &a2, &hx, &hy);
    limb2(0, 32, 16, 15, 6.5f, 5.5f, a1, a2, shR, shG, shB, skR, skG, skB);

    glPopMatrix();

    if(f.bag > 0 && !working) drawBag(10, hipY - 3, f.bag);

    glPopMatrix();
}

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
    int mr = 245, mg = 240, mb = 232;
    int pr = 60,  pg = 45,  pb = 40;
    if(variant == 1) { mr = 160; mg = 100; mb = 58; pr = 120; pg = 70; pb = 38; }

    float sw = 14.0f * amp * sin(ph);

    drawEllipseA(0, 0, 46, 6, 0, 0, 0, 0.25f);

    legHoof(-16, 34, 32, 8, -sw, mr - 45, mg - 45, mb - 45);
    legHoof(15, 34, 32, 8, sw, mr - 45, mg - 45, mb - 45);

    float tsw = 10.0f * sin(tailPh);
    limb(-40, 56, 28, 3.2f, 8 + tsw, pr + 10, pg + 10, pb + 10);
    drawEllipse(-40 + 28 * sin((8 + tsw) * PI / 180.0f) - 1, 56 - 28 * cos((8 + tsw) * PI / 180.0f), 3.6f, 5.5f, 40, 30, 28);

    drawEllipse(0, 46, 42, 20, mr, mg, mb);
    drawEllipse(19, 66, 10, 8, mr, mg, mb);
    drawEllipse(-14, 52, 13, 10, pr, pg, pb);
    drawEllipse(16, 40, 11, 8, pr, pg, pb);
    drawEllipse(2, 62, 8, 4.5f, pr, pg, pb);
    drawEllipse(-12, 29, 7, 5, 235, 170, 170);

    legHoof(-26, 34, 32, 8.5f, sw, mr - 15, mg - 15, mb - 15);
    legHoof(25, 34, 32, 8.5f, -sw, mr - 15, mg - 15, mb - 15);

    float hxp = lerpf(52, 60, graze), hyp = lerpf(62, 20, graze);
    quadc(mr, mg, mb, 28, 70, 34, 38, hxp - 6, hyp - 9, hxp - 8, hyp + 8);
    glPushMatrix();
    glTranslatef(hxp, hyp, 0);
    glRotatef(-lerpf(8, 62, graze), 0, 0, 1);
    drawEllipse(0, 0, 14, 8.6f, mr - 20, mg - 20, mb - 20);
    drawEllipse(11, -1.5f, 6.5f, 6.5f, 232, 172, 160);
    drawCircle(14, 0.5f, 1.4f, 80, 40, 40);
    drawCircle(3, 3.5f, 1.8f, 15, 10, 8);
    drawEllipse(-6, 6, 6, 3, mr - 30, mg - 30, mb - 30);
    tri(235, 225, 190, -2, 7, 3, 7, -1, 16);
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
    drawEllipse(-4, -1.5f, 5, 2.2f, pr, pg, pb);
    tri(70, 55, 40, -3, 4, 0.5f, 4, -9, 13);
    tri(240, 240, 235, 5, -4, 2, -4, 3.5f, -11);
    glPopMatrix();
}

struct Animal
{
    float x, y, minX, maxX, speed, scale, phase, timer;
    int   dir, type, state, variant;
    float graze, tailPh;
};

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

static float vscale(float y)
{
    float t = (430.0f - y) / 430.0f;
    t = clampf(t, 0.0f, 1.12f);
    return 0.44f + 0.86f * t;
}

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

    skyQuad(941, 330,
            (int)lerpf(255, 80, k),  (int)lerpf(170, 160, k), (int)lerpf(100, 235, k),
            (int)lerpf(220, 200, k), (int)lerpf(110, 232, k), (int)lerpf(55, 250, k));

    float sx = lerpf(220, 1450, p);
    float sy = 365 + 400 * sin(PI * p);
    drawCircle(sx, sy, 62, (int)lerpf(255, 255, k), (int)lerpf(235, 250, k), (int)lerpf(170, 205, k));
    drawCircle(sx, sy, 40, 255, (int)lerpf(150, 215, k), (int)lerpf(40, 80, k));

    tri(135, 125, 165, 0, 330, 190, 470, 400, 330);
    tri(155, 145, 185, 300, 330, 560, 520, 900, 330);
    tri(135, 125, 165, 800, 330, 1100, 480, 1450, 330);
    tri(155, 145, 185, 1280, 330, 1560, 440, 1700, 330);

    drawClouds();
    drawBirds(690);

    quadc(95, 155, 45, 0, 0, 1672, 0, 1672, 332, 0, 332);
    quadc(120, 172, 62, 0, 295, 1672, 295, 1672, 332, 0, 332);

    for(int i = 0; i < 30; i++)
        drawTree(i * 58.0f + (float)((i * 37) % 23), 318 + (i % 3) * 5, 0.36f + 0.05f * (i % 4));

    drawHut(1500, 306, 1.05f);
    drawHut(1330, 308, 0.8f);

    drawTree(-20, 296, 1.5f);
    drawTree(115, 302, 1.0f);

    quadc(208, 168, 102, 0, 0, 1672, 0, 1672, 40, 0, 40);
    quadc(185, 145, 85, 0, 36, 1672, 36, 1672, 41, 0, 41);

    quadc(150, 110, 60, 224, 42, 1672, 42, 1672, 306, 224, 306);
    quadc(112, 72, 38, 230, 48, 1672, 48, 1672, 300, 230, 300);
    for(int i = 0; i < 8; i++)
    {
        float yy = 62 + i * 31;
        quadc(104, 66, 34, 230, yy, 1672, yy, 1672, yy + 5, 230, yy + 5);
    }

    quadc(92, 58, 30, 230, 280, 1672, 280, 1672, 290, 230, 290);
    drawCropRow(286, 0.62f);
    quadc(92, 58, 30, 230, 242, 1672, 242, 1672, 252, 230, 252);
    drawCropRow(248, 0.78f);
    quadc(92, 58, 30, 230, 200, 1672, 200, 1672, 210, 230, 210);
    drawCropRow(206, 0.95f);
    drawScarecrow(1180, 214);

    for(int i = 0; i < 4; i++) drawAnimal(fieldAnimals[i]);

    quadc(126, 84, 46, 230, 122, 1672, 122, 1672, 160, 230, 160);
    {
        float startX = 520 + 38 * farmerB.scale;
        float endX = farmerB.x + 38 * farmerB.scale;
        if(phase < PH_FIELD_WORK) endX = startX - 1;
        if(phase > PH_FIELD_WORK) endX = 1260 + 38 * farmerB.scale;
        for(float x = startX; x <= endX; x += 34) drawSeedling(x, 140);
    }
    drawFarmer(farmerB);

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

static void resetAmbient()
{
    HRkitex = 0; HRkitey = 0; HRkiteScale = 1;
    HRballoonX = 0; HRballoonScale = 1;
    HRbirdsx = 0; HRbirdsy = 0; HRbirdScale = 1;
}

void resetStory();
static void startFadeTo(int p) { if(p == PH_MARKET_IN) { resetStory(); return; } pendingPhase = p; fadeState = 1; }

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
    enterPhase(PH_FIELD_IN);
}

void storyUpdate()
{
    updateAnimals(villageAnimals, 6);
    updateAnimals(fieldAnimals, 4);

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
        if(dA) farmerA.visible = 0;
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

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    drawFieldScene();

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

    if(HRisMoving)
    {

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

        HRbirdsx = HRbirdsx + 0.55f;

        HRbirdsy = HRbirdsy + 0.383f;

        HRbirdScale = HRbirdScale - 0.001f;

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

        HRcloth1 = 5.0f * sin(HRflag);
        HRcloth2 = 5.0f * sin(HRflag + 1.5f);
        HRcloth3 = 5.0f * sin(HRflag + 3.0f);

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

        HRflag = HRflag + 0.05f;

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
    glutCreateWindow("Farming Field");
    init();
    resetStory();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
