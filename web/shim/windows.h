#ifndef WEB_SHIM_WINDOWS_H
#define WEB_SHIM_WINDOWS_H

/* Minimal Windows API shim so the desktop source compiles with Emscripten. */
typedef int BOOL;
typedef const char* LPCSTR;
typedef void* HMODULE;
typedef unsigned long DWORD;

#ifndef FALSE
#define FALSE 0
#endif
#ifndef TRUE
#define TRUE 1
#endif
#ifndef WINAPI
#define WINAPI
#endif

static HMODULE LoadLibraryA(LPCSTR name) { (void)name; return 0; }
static void* GetProcAddress(HMODULE mod, LPCSTR name) { (void)mod; (void)name; return 0; }

#endif
