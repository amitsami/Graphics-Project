// Browser shims for Emscripten.
//
// 1. Bitmap text (glutBitmapCharacter / glutBitmapLength) using a 5x7 font.
// 2. A small immediate-mode layer: Emscripten's legacy GL emulation breaks
//    when glColor* is called inside glBegin/glEnd, and it does not support
//    GL_POLYGON. We buffer the vertices and replay each shape with one
//    color set before glBegin, and triangulate polygons with ear clipping.
#include <GL/gl.h>
#include <GL/glut.h>
#include <string.h>
#include <vector>
#include <algorithm>

/* pre.h is force-included for every translation unit, so undo its macros here. */
#undef glRasterPos2f
#undef glColor3ub
#undef glColor4f
#undef glBegin
#undef glEnd
#undef glVertex2f

/* GLUT bitmap font handles that the emscripten header refers to. */
extern "C" {
void* glutBitmapTimesRoman24 = (void*)0x0005;
void* glutBitmapHelvetica18 = (void*)0x0008;
}

static GLfloat gRasterX = 0.0f;
static GLfloat gRasterY = 0.0f;
static GLubyte gColR = 255, gColG = 255, gColB = 255;

/* ---- current color ----------------------------------------------------- */
static float gCurR = 1.0f, gCurG = 1.0f, gCurB = 1.0f, gCurA = 1.0f;

extern "C" void web_glRasterPos2f(GLfloat x, GLfloat y)
{
    gRasterX = x;
    gRasterY = y;
}

extern "C" void web_glColor3ub(GLubyte r, GLubyte g, GLubyte b)
{
    gColR = r; gColG = g; gColB = b;
    gCurR = r / 255.0f; gCurG = g / 255.0f; gCurB = b / 255.0f; gCurA = 1.0f;
    glColor3ub(r, g, b);
}

extern "C" void web_glColor4f(GLfloat r, GLfloat g, GLfloat b, GLfloat a)
{
    gCurR = r; gCurG = g; gCurB = b; gCurA = a;
    glColor4f(r, g, b, a);
}

/* ---- immediate mode buffer -------------------------------------------- */
struct IVert
{
    float x, y;
    unsigned char r, g, b, a;
};

#define MAX_VERTS 8192
static IVert gVerts[MAX_VERTS];
static int gVertCount = 0;
static int gBeginMode = 0;
static bool gInBegin = false;

struct Tri
{
    float x0, y0, x1, y1, x2, y2;
    unsigned int key;
};

static unsigned int packColor(int r, int g, int b, int a)
{
    if(r < 0) r = 0; if(r > 255) r = 255;
    if(g < 0) g = 0; if(g > 255) g = 255;
    if(b < 0) b = 0; if(b > 255) b = 255;
    if(a < 0) a = 0; if(a > 255) a = 255;
    return ((unsigned int)r << 24) | ((unsigned int)g << 16) | ((unsigned int)b << 8) | (unsigned int)a;
}

static void addTri(std::vector<Tri>& tris, const IVert& a, const IVert& b, const IVert& c)
{
    Tri t;
    t.x0 = a.x; t.y0 = a.y;
    t.x1 = b.x; t.y1 = b.y;
    t.x2 = c.x; t.y2 = c.y;
    /* average color of the three corners */
    int r = (a.r + b.r + c.r) / 3;
    int g = (a.g + b.g + c.g) / 3;
    int bl = (a.b + b.b + c.b) / 3;
    int al = (a.a + b.a + c.a) / 3;
    t.key = packColor(r, g, bl, al);
    tris.push_back(t);
}

static bool triCmp(const Tri& a, const Tri& b) { return a.key < b.key; }

static void emitTris(std::vector<Tri>& tris)
{
    if(tris.empty()) return;
    std::sort(tris.begin(), tris.end(), triCmp);
    size_t i = 0;
    while(i < tris.size())
    {
        unsigned int key = tris[i].key;
        size_t j = i;
        while(j < tris.size() && tris[j].key == key) j++;

        int r = (key >> 24) & 255;
        int g = (key >> 16) & 255;
        int b = (key >> 8) & 255;
        int a = key & 255;

        if(a < 250)
        {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glColor4f(r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f);
        }
        else
        {
            glColor4f(r / 255.0f, g / 255.0f, b / 255.0f, 1.0f);
        }
        glBegin(GL_TRIANGLES);
        for(size_t k = i; k < j; k++)
        {
            glVertex2f(tris[k].x0, tris[k].y0);
            glVertex2f(tris[k].x1, tris[k].y1);
            glVertex2f(tris[k].x2, tris[k].y2);
        }
        glEnd();
        if(a < 250) glDisable(GL_BLEND);
        i = j;
    }
}

/* Ear clipping for GL_POLYGON (2D, simple polygons, CW or CCW). */
static float polyArea2(const IVert* p, int n)
{
    float s = 0;
    for(int i = 0; i < n; i++)
    {
        int j = (i + 1) % n;
        s += p[i].x * p[j].y - p[j].x * p[i].y;
    }
    return s;
}

static float cross2(const IVert& a, const IVert& b, const IVert& c)
{
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

static bool pointInTri(const IVert& p, const IVert& a, const IVert& b, const IVert& c)
{
    float d1 = cross2(a, b, p);
    float d2 = cross2(b, c, p);
    float d3 = cross2(c, a, p);
    bool neg = (d1 < -1e-5f) || (d2 < -1e-5f) || (d3 < -1e-5f);
    bool pos = (d1 > 1e-5f) || (d2 > 1e-5f) || (d3 > 1e-5f);
    return !(neg && pos);
}

static void addPolygonTris(std::vector<Tri>& tris, IVert* v, int n)
{
    if(n < 3) return;
    if(polyArea2(v, n) < 0)
    {
        for(int i = 0; i < n / 2; i++)
        {
            IVert t = v[i]; v[i] = v[n - 1 - i]; v[n - 1 - i] = t;
        }
    }
    int idx[256];
    if(n > 256) n = 256;
    for(int i = 0; i < n; i++) idx[i] = i;
    int m = n;
    int guard = 0;
    while(m > 3 && guard < 1024)
    {
        guard++;
        bool earFound = false;
        for(int i = 0; i < m; i++)
        {
            int ip = idx[(i + m - 1) % m];
            int ic = idx[i];
            int in = idx[(i + 1) % m];
            const IVert& a = v[ip];
            const IVert& b = v[ic];
            const IVert& c = v[in];
            if(cross2(a, b, c) <= 1e-6f) continue;
            bool inside = false;
            for(int k = 0; k < m; k++)
            {
                int ik = idx[k];
                if(ik == ip || ik == ic || ik == in) continue;
                if(pointInTri(v[ik], a, b, c)) { inside = true; break; }
            }
            if(inside) continue;
            addTri(tris, a, b, c);
            for(int k = i; k < m - 1; k++) idx[k] = idx[k + 1];
            m--;
            earFound = true;
            break;
        }
        if(!earFound)
        {
            for(int i = 1; i + 1 < m; i++)
                addTri(tris, v[idx[0]], v[idx[i]], v[idx[i + 1]]);
            m = 0;
            break;
        }
    }
    if(m == 3) addTri(tris, v[idx[0]], v[idx[1]], v[idx[2]]);
}

static void flushVertices(int mode, IVert* v, int n)
{
    if(n <= 0) return;
    switch(mode)
    {
    case GL_POINTS:
    {
        /* group points by color so each point keeps its own color */
        for(int i = 0; i < n; i++)
        {
            glColor4f(v[i].r / 255.0f, v[i].g / 255.0f, v[i].b / 255.0f, v[i].a / 255.0f);
            glBegin(GL_POINTS);
            glVertex2f(v[i].x, v[i].y);
            glEnd();
        }
        break;
    }
    case GL_LINES:
    {
        int i = 0;
        while(i + 1 < n)
        {
            int j = i + 2;
            /* batch consecutive lines that share the same color */
            while(j + 1 < n && v[j].r == v[i].r && v[j].g == v[i].g &&
                  v[j].b == v[i].b && v[j].a == v[i].a)
                j += 2;
            glColor4f(v[i].r / 255.0f, v[i].g / 255.0f, v[i].b / 255.0f, v[i].a / 255.0f);
            glBegin(GL_LINES);
            for(int k = i; k < j; k++) glVertex2f(v[k].x, v[k].y);
            glEnd();
            i = j;
        }
        break;
    }
    case GL_LINE_STRIP:
    case GL_LINE_LOOP:
    {
        glColor4f(v[0].r / 255.0f, v[0].g / 255.0f, v[0].b / 255.0f, v[0].a / 255.0f);
        glBegin(mode);
        for(int k = 0; k < n; k++) glVertex2f(v[k].x, v[k].y);
        glEnd();
        break;
    }
    case GL_TRIANGLES:
    case GL_QUADS:
    case GL_TRIANGLE_FAN:
    case GL_TRIANGLE_STRIP:
    case GL_POLYGON:
    {
        std::vector<Tri> tris;
        tris.reserve(n * 2);
        if(mode == GL_TRIANGLES)
        {
            for(int i = 0; i + 2 < n; i += 3) addTri(tris, v[i], v[i + 1], v[i + 2]);
        }
        else if(mode == GL_QUADS)
        {
            for(int i = 0; i + 3 < n; i += 4)
            {
                addTri(tris, v[i], v[i + 1], v[i + 2]);
                addTri(tris, v[i], v[i + 2], v[i + 3]);
            }
        }
        else if(mode == GL_TRIANGLE_FAN)
        {
            for(int i = 1; i + 1 < n; i++) addTri(tris, v[0], v[i], v[i + 1]);
        }
        else if(mode == GL_TRIANGLE_STRIP)
        {
            for(int i = 0; i + 2 < n; i++)
            {
                if(i % 2 == 0) addTri(tris, v[i], v[i + 1], v[i + 2]);
                else          addTri(tris, v[i + 1], v[i], v[i + 2]);
            }
        }
        else
        {
            addPolygonTris(tris, v, n);
        }
        emitTris(tris);
        break;
    }
    default:
        break;
    }
}

extern "C" void web_glBegin(GLenum mode)
{
    gBeginMode = mode;
    gVertCount = 0;
    gInBegin = true;
}

extern "C" void web_glVertex2f(GLfloat x, GLfloat y)
{
    if(!gInBegin) { glVertex2f(x, y); return; }
    if(gVertCount >= MAX_VERTS) return;
    IVert& v = gVerts[gVertCount++];
    v.x = x; v.y = y;
    v.r = (unsigned char)(gCurR * 255.0f + 0.5f);
    v.g = (unsigned char)(gCurG * 255.0f + 0.5f);
    v.b = (unsigned char)(gCurB * 255.0f + 0.5f);
    v.a = (unsigned char)(gCurA * 255.0f + 0.5f);
}

extern "C" void web_glEnd(void)
{
    if(!gInBegin) { glEnd(); return; }
    gInBegin = false;
    flushVertices(gBeginMode, gVerts, gVertCount);
    gVertCount = 0;
}

/* ---- 5x7 bitmap text --------------------------------------------------- */
static const unsigned char FONT5X7[95][5] = {
    {0x00,0x00,0x00,0x00,0x00}, // ' '
    {0x00,0x00,0x5F,0x00,0x00}, // '!'
    {0x00,0x07,0x00,0x07,0x00}, // '"'
    {0x14,0x7F,0x14,0x7F,0x14}, // '#'
    {0x24,0x2A,0x7F,0x2A,0x12}, // '$'
    {0x23,0x13,0x08,0x64,0x62}, // '%'
    {0x36,0x49,0x55,0x22,0x50}, // '&'
    {0x00,0x05,0x03,0x00,0x00}, // '\''
    {0x00,0x1C,0x22,0x41,0x00}, // '('
    {0x00,0x41,0x22,0x1C,0x00}, // ')'
    {0x14,0x08,0x3E,0x08,0x14}, // '*'
    {0x08,0x08,0x3E,0x08,0x08}, // '+'
    {0x00,0x50,0x30,0x00,0x00}, // ','
    {0x08,0x08,0x08,0x08,0x08}, // '-'
    {0x00,0x60,0x60,0x00,0x00}, // '.'
    {0x20,0x10,0x08,0x04,0x02}, // '/'
    {0x3E,0x51,0x49,0x45,0x3E}, // '0'
    {0x00,0x42,0x7F,0x40,0x00}, // '1'
    {0x42,0x61,0x51,0x49,0x46}, // '2'
    {0x21,0x41,0x45,0x4B,0x31}, // '3'
    {0x18,0x14,0x12,0x7F,0x10}, // '4'
    {0x27,0x45,0x45,0x45,0x39}, // '5'
    {0x3C,0x4A,0x49,0x49,0x30}, // '6'
    {0x01,0x71,0x09,0x05,0x03}, // '7'
    {0x36,0x49,0x49,0x49,0x36}, // '8'
    {0x06,0x49,0x49,0x29,0x1E}, // '9'
    {0x00,0x36,0x36,0x00,0x00}, // ':'
    {0x00,0x56,0x36,0x00,0x00}, // ';'
    {0x08,0x14,0x22,0x41,0x00}, // '<'
    {0x14,0x14,0x14,0x14,0x14}, // '='
    {0x00,0x41,0x22,0x14,0x08}, // '>'
    {0x02,0x01,0x51,0x09,0x06}, // '?'
    {0x32,0x49,0x79,0x41,0x3E}, // '@'
    {0x7E,0x11,0x11,0x11,0x7E}, // 'A'
    {0x7F,0x49,0x49,0x49,0x36}, // 'B'
    {0x3E,0x41,0x41,0x41,0x22}, // 'C'
    {0x7F,0x41,0x41,0x22,0x1C}, // 'D'
    {0x7F,0x49,0x49,0x49,0x41}, // 'E'
    {0x7F,0x09,0x09,0x09,0x01}, // 'F'
    {0x3E,0x41,0x49,0x49,0x7A}, // 'G'
    {0x7F,0x08,0x08,0x08,0x7F}, // 'H'
    {0x00,0x41,0x7F,0x41,0x00}, // 'I'
    {0x20,0x40,0x41,0x3F,0x01}, // 'J'
    {0x7F,0x08,0x14,0x22,0x41}, // 'K'
    {0x7F,0x40,0x40,0x40,0x40}, // 'L'
    {0x7F,0x02,0x0C,0x02,0x7F}, // 'M'
    {0x7F,0x04,0x08,0x10,0x7F}, // 'N'
    {0x3E,0x41,0x41,0x41,0x3E}, // 'O'
    {0x7F,0x09,0x09,0x09,0x06}, // 'P'
    {0x3E,0x41,0x51,0x21,0x5E}, // 'Q'
    {0x7F,0x09,0x19,0x29,0x46}, // 'R'
    {0x46,0x49,0x49,0x49,0x31}, // 'S'
    {0x01,0x01,0x7F,0x01,0x01}, // 'T'
    {0x3F,0x40,0x40,0x40,0x3F}, // 'U'
    {0x1F,0x20,0x40,0x20,0x1F}, // 'V'
    {0x3F,0x40,0x38,0x40,0x3F}, // 'W'
    {0x63,0x14,0x08,0x14,0x63}, // 'X'
    {0x07,0x08,0x70,0x08,0x07}, // 'Y'
    {0x61,0x51,0x49,0x45,0x43}, // 'Z'
    {0x00,0x7F,0x41,0x41,0x00}, // '['
    {0x02,0x04,0x08,0x10,0x20}, // '\\'
    {0x00,0x41,0x41,0x7F,0x00}, // ']'
    {0x04,0x02,0x01,0x02,0x04}, // '^'
    {0x40,0x40,0x40,0x40,0x40}, // '_'
    {0x00,0x01,0x02,0x04,0x00}, // '`'
    {0x20,0x54,0x54,0x54,0x78}, // 'a'
    {0x7F,0x48,0x44,0x44,0x38}, // 'b'
    {0x38,0x44,0x44,0x44,0x20}, // 'c'
    {0x38,0x44,0x44,0x48,0x7F}, // 'd'
    {0x38,0x54,0x54,0x54,0x18}, // 'e'
    {0x08,0x7E,0x09,0x01,0x02}, // 'f'
    {0x0C,0x52,0x52,0x52,0x3E}, // 'g'
    {0x7F,0x08,0x04,0x04,0x78}, // 'h'
    {0x00,0x44,0x7D,0x40,0x00}, // 'i'
    {0x20,0x40,0x44,0x3D,0x00}, // 'j'
    {0x7F,0x10,0x28,0x44,0x00}, // 'k'
    {0x00,0x41,0x7F,0x40,0x00}, // 'l'
    {0x7C,0x04,0x18,0x04,0x78}, // 'm'
    {0x7C,0x08,0x04,0x04,0x78}, // 'n'
    {0x38,0x44,0x44,0x44,0x38}, // 'o'
    {0x7C,0x14,0x14,0x14,0x08}, // 'p'
    {0x08,0x14,0x14,0x18,0x7C}, // 'q'
    {0x7C,0x08,0x04,0x04,0x08}, // 'r'
    {0x48,0x54,0x54,0x54,0x20}, // 's'
    {0x04,0x3F,0x44,0x40,0x20}, // 't'
    {0x3C,0x40,0x40,0x20,0x7C}, // 'u'
    {0x1C,0x20,0x40,0x20,0x1C}, // 'v'
    {0x3C,0x40,0x30,0x40,0x3C}, // 'w'
    {0x44,0x28,0x10,0x28,0x44}, // 'x'
    {0x0C,0x50,0x50,0x50,0x3C}, // 'y'
    {0x44,0x64,0x54,0x4C,0x44}, // 'z'
    {0x00,0x08,0x36,0x41,0x00}, // '{'
    {0x00,0x00,0x7F,0x00,0x00}, // '|'
    {0x00,0x41,0x36,0x08,0x00}, // '}'
    {0x08,0x04,0x08,0x10,0x08}, // '~'
};

static float fontScale(void* font)
{
    /* GLUT_BITMAP_TIMES_ROMAN_24 vs HELVETICA_18 */
    if(font == GLUT_BITMAP_TIMES_ROMAN_24) return 2.8f;
    return 2.0f;
}

extern "C" void glutBitmapCharacter(void* font, int character)
{
    float sc = fontScale(font);
    float adv = 6.0f * sc;
    if(character == ' ' || character < 32 || character > 126)
    {
        gRasterX += adv;
        return;
    }
    const unsigned char* g = FONT5X7[character - 32];
    glColor3ub(gColR, gColG, gColB);
    glBegin(GL_QUADS);
    for(int col = 0; col < 5; col++)
    {
        unsigned char bits = g[col];
        for(int row = 0; row < 7; row++)
        {
            if(bits & (1 << row))
            {
                float x0 = gRasterX + col * sc;
                /* bitmap row 0 is the top row, GL y goes up, so flip the row */
                float y0 = gRasterY + (6 - row) * sc;
                glVertex2f(x0, y0);
                glVertex2f(x0 + sc, y0);
                glVertex2f(x0 + sc, y0 + sc);
                glVertex2f(x0, y0 + sc);
            }
        }
    }
    glEnd();
    gRasterX += adv;
}

extern "C" int glutBitmapLength(void* font, const unsigned char* string)
{
    return (int)(strlen((const char*)string) * 6.0f * fontScale(font));
}
