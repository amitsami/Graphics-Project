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

static void drawBasketProduce(float x, float y, int kind)
{

    quadc(190, 140, 60, x - 32, y + 20, x + 32, y + 20, x + 26, y, x - 26, y);
    quadc(160, 112, 40, x - 30, y + 12, x + 30, y + 12, x + 29, y + 9, x - 29, y + 9);
    if(kind == 0)
    {
        drawCircle(x - 17, y + 24, 9, 220, 45, 40); drawCircle(x, y + 27, 9, 230, 55, 45);
        drawCircle(x + 17, y + 24, 9, 215, 40, 35); drawCircle(x - 8, y + 34, 9, 225, 50, 42);
        drawCircle(x + 9, y + 35, 9, 220, 45, 40);  drawCircle(x, y + 42, 8, 230, 60, 48);
    }
    else if(kind == 1)
    {
        drawCircle(x - 16, y + 26, 11, 50, 150, 50); drawCircle(x + 14, y + 27, 11, 60, 165, 55);
        drawCircle(x - 4, y + 36, 12, 70, 175, 60);  drawCircle(x + 6, y + 44, 9, 55, 155, 50);
        drawCircle(x - 14, y + 40, 8, 80, 185, 70);
    }
    else if(kind == 2)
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

    quadc(110, 70, 35, cx - 156, 70, cx - 144, 70, cx - 144, 340, cx - 156, 340);
    quadc(110, 70, 35, cx + 144, 70, cx + 156, 70, cx + 156, 340, cx + 144, 340);
}

static void drawStallFront(float cx, int kind, const char* label)
{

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

    quadc(255, 250, 235, cx - 58, 300, cx + 58, 300, cx + 58, 326, cx - 58, 326);
    float tw = textWidth(label, GLUT_BITMAP_HELVETICA_18);
    drawText(cx - tw * 0.5f, 307, label, GLUT_BITMAP_HELVETICA_18, 70, 40, 20);

    quadc(140, 90, 45, cx - 140, 90, cx + 140, 90, cx + 140, 160, cx - 140, 160);
    for(int i = 1; i < 6; i++)
        quadc(110, 68, 32, cx - 140 + i * 46.6f, 90, cx - 139 + i * 46.6f, 90, cx - 139 + i * 46.6f, 160, cx - 140 + i * 46.6f, 160);
    quadc(175, 120, 62, cx - 150, 160, cx + 150, 160, cx + 140, 174, cx - 140, 174);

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

        for(int i = 0; i < 5; i++)
            limb(cx - 110 + i * 6, 238, 34, 7, -28 + i * 14, 250, 215, 50);
        drawBasketProduce(cx - 20, 172, 0);

        for(int i = 0; i < 4; i++) drawCircle(cx - 22 + i * 13, 212, 9, 255, 150, 30);
        drawEllipse(cx + 50, 190, 14, 10, 240, 195, 50);
        drawEllipse(cx + 76, 190, 14, 10, 235, 170, 40);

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

    skyQuad(941, 400, 255, 170, 100, 255, 215, 150);
    drawCircle(1250, 440, 58, 255, 235, 170);
    drawCircle(1250, 430, 36, 255, 150, 40);

    tri(140, 120, 165, 0, 400, 240, 520, 480, 400);
    tri(160, 140, 185, 350, 400, 640, 560, 980, 400);
    tri(140, 120, 165, 880, 400, 1180, 540, 1500, 400);
    tri(160, 140, 185, 1350, 400, 1560, 500, 1700, 400);

    drawClouds();

    quadc(205, 165, 108, 0, 0, 1672, 0, 1672, 400, 0, 400);
    for(int i = 0; i < 34; i++)
        drawEllipse((float)((i * 263) % 1672), (float)((i * 127) % 330 + 10), 40 + (i % 5) * 12, 6 + (i % 3) * 2, 218, 180, 125);

    for(int i = 0; i < 29; i++)
        drawTree(i * 60.0f + (float)((i * 29) % 17), 392 + (i % 2) * 4, 0.40f + 0.06f * (i % 4));
    drawHut(120, 388, 0.9f);
    drawHut(1000, 388, 0.7f);
    drawHut(1580, 388, 1.0f);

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

    for(int i = 0; i < 3; i++) drawFarmer(bystanders[i]);

    drawStallBack(300, 0);
    drawStallBack(740, 1);
    drawStallBack(1180, 2);
    drawFarmer(vendors[0]);
    drawFarmer(vendors[1]);
    drawFarmer(vendors[2]);
    drawStallFront(300, 0, "VEGETABLES");
    drawStallFront(740, 1, "FISH");
    drawStallFront(1180, 2, "FRUITS");

    drawFarmer(farmerB);
    drawFarmer(farmerA);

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
static void startFadeTo(int p) { if(p == PH_VILLAGE_BACK) { resetStory(); return; } pendingPhase = p; fadeState = 1; }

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
    enterPhase(PH_MARKET_IN);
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

    drawMarketScene();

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
    glutCreateWindow("Village Market");
    init();
    resetStory();
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}
