#ifdef __EMSCRIPTEN__
#include <GL/glut.h>

extern "C" {
void web_glRasterPos2f(GLfloat x, GLfloat y);
void web_glColor3ub(GLubyte r, GLubyte g, GLubyte b);
void web_glColor4f(GLfloat r, GLfloat g, GLfloat b, GLfloat a);
void web_glBegin(GLenum mode);
void web_glEnd(void);
void web_glVertex2f(GLfloat x, GLfloat y);
}

/* Route immediate-mode calls through web_shim.cpp. */
#define glRasterPos2f web_glRasterPos2f
#define glColor3ub web_glColor3ub
#define glColor4f web_glColor4f
#define glBegin web_glBegin
#define glEnd web_glEnd
#define glVertex2f web_glVertex2f
#endif
