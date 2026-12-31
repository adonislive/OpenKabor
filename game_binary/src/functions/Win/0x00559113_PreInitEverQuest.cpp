#include "SoundManager.h"
// 0x00559113 PreInitEverQuest

#include <sys/types.h>  // for <sys/stat.h>
#include <sys/stat.h>  // _stat (the real C runtime header)
#include <string.h>  // _stricmp, _strlwr, memset, strcat, strstr, _strnicmp, strcpy, strlen, strncpy (the real C runtime header)
#include <stdio.h>  // _unlink, fclose, fopen, fprintf, sscanf, sprintf (the real C runtime header)
#include <stdlib.h>  // exit (the real C runtime header)
#include "EQMisc.h"   // g_bNewUI
#include "EQGfx_Dx8.h"   // t3dEnumDevices
// Left on purpose (measured): 4 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char string_Solo[];   // 0x00607480
extern "C" {
// --- string / rdata constants ---












char g_0x005fb6b4[];
char g_0x0063bee8[]; char g_0x0063bef0[];

// --- data buffers (indexable) ---
 char g_0x00807e4c[]; char g_0x008090c4[]; extern char g_0x00807e70[];
char g_0x00807ae8[]; char g_0x00807418[]; char g_0x00806410[][0x100]; char g_0x00807b08[];
char g_0x00806410[][0x100];  // its loop (line 437) now uses the literal address 0x00806410
char g_0x00806410[][0x100];  // its loop (line 356) now uses the literal address 0x00806410
 char g_0x00807d48[]; char g_0x008079a4[]; char g_0x00807d88[]; extern char g_0x00808e90[];
char g_0x00798320[];
char g_0x00806510[]; char g_0x00806610[]; char g_0x00806710[]; char g_0x00806810[];
char g_0x00806910[]; char g_0x00806a10[]; char g_0x00806b10[];

// --- scalar globals ---
#pragma bss_seg(".datz$00809464")
extern "C" { int g_0x00809464; }   // 0x00809464 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00809468")
extern "C" { int g_0x00809468; }   // 0x00809468 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0080946c")
extern "C" { int g_0x0080946c; }   // 0x0080946c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0080945c")
extern "C" { int g_0x0080945c; }   // 0x0080945c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00809460")
extern "C" { int g_0x00809460; }   // 0x00809460 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00799770")
extern "C" { int g_0x00799770; }   // 0x00799770 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0063b7c4")
extern "C" { int g_0x0063b7c4; }   // 0x0063b7c4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00807e04")
extern "C" { int g_0x00807e04; }   // 0x00807e04 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00807e6c")
extern "C" { int g_0x00807e6c; }   // 0x00807e6c zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00807dd4")
extern "C" { int g_0x00807dd4; }   // 0x00807dd4 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00807818")
extern "C" { int g_0x00807818; }   // 0x00807818 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$0080781c")
extern "C" { int g_0x0080781c; }   // 0x0080781c zero-fill: placed by its section name
#pragma bss_seg()
 __declspec(selectany) int g_0x00622f28 = 0x7;
#pragma bss_seg(".datz$00807820")
extern "C" { int g_0x00807820; }   // 0x00807820 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798528")
extern "C" { int g_0x00798528; }   // 0x00798528 zero-fill: placed by its section name
#pragma bss_seg()
#pragma bss_seg(".datz$00798524")
extern "C" { int g_0x00798524; }   // 0x00798524 zero-fill: placed by its section name
#pragma bss_seg()
extern unsigned char g_0x008092d8;   // g_bNewUI: defined in CEverQuest_data.cpp

// --- IAT function pointers (stdcall) ---
__declspec(dllimport) char* __stdcall GetCommandLineA(); // 0x005e3144 GetCommandLineA
__declspec(dllimport) unsigned long __stdcall GetModuleFileNameA(void*, char*, unsigned long); // 0x005e3148 GetModuleFileNameA
__declspec(dllimport) int __stdcall MessageBoxA(void*, const char*, const char*, unsigned int); // 0x005e3284 MessageBoxA
__declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, unsigned long, const char*); // 0x005e3218 GetPrivateProfileStringA
__declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*); // 0x005e3224 WritePrivateProfileStringA
__declspec(dllimport) void* __stdcall LoadCursorA(void*, const char*); // 0x005e3254 LoadCursorA
__declspec(dllimport) void* __stdcall GetStockObject(int); // 0x005e3018 GetStockObject
__declspec(dllimport) unsigned short __stdcall RegisterClassA(void*); // 0x005e3258 RegisterClassA
__declspec(dllimport) void* __stdcall CreateWindowExA(int, const char*, const char*, int, int, int, int, int, void*, void*, int, void*); // 0x005e325c CreateWindowExA
__declspec(dllimport) void* __stdcall SetFocus(void*); // 0x005e3270 SetFocus
__declspec(dllimport) void* __stdcall SetCapture(void*); // 0x005e3260 SetCapture
__declspec(dllimport) int __stdcall ShowWindow(void*, int); // 0x005e3278 ShowWindow
__declspec(dllimport) int __stdcall UpdateWindow(void*); // 0x005e327c UpdateWindow
#pragma bss_seg(".datz$007f9980")
int (__cdecl *g_0x007f9980)(void*, int);   // t3dEnumDevices: this file's placement definition of the pointer
#pragma bss_seg()

// --- direct callees ---

int  copyFileWithRetry(char*, char*, char*);   // 0x004f2b2e; copyFileWithRetry

__declspec(noreturn) void exit(int);  // 0x005c8e8b; exit

int  __stdcall WSAStartup(int, void*);   // 0x0056cfa2 _WSAStartup@8 (library_names.h:150; WSOCK32 linker stub; this file's types kept, inside its extern "C" block)
void initializeRandomNumberGenerator();                       // 0x004f35e5; initializeRandomNumberGenerator
void LoadConfigurationData();                       // 0x00559075; LoadConfigurationData

}
int GetEQClientIniFlag(char*, char*, char*);   // 0x0055b947 (C++ linkage, as Mac's; outside the extern "C" block)
void __cdecl initializeClientValidationString();   // definer's C++ declaration; 0x005588b7
int __stdcall EverQuest_wndproc(struct HWND__* hWnd, unsigned int message, unsigned int wParam, long lParam);   // definer's C++ declaration; 0x0055a4f4
int __cdecl calculateFileCRC32(char* filePath, int* crcResult);   // definer's C++ declaration; 0x004f2c6d
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

struct StatBuf { int st_dev, st_ino_mode, st_nlink_uid, st_gid_pad, st_rdev, st_size, st_atime, st_mtime, st_ctime; };

struct WNDCLASSA_ {
    unsigned int style;
    void* lpfnWndProc;
    int cbClsExtra;
    int cbWndExtra;
    void* hInstance;
    void* hIcon;
    void* hCursor;
    void* hbrBackground;
    const char* lpszMenuName;
    const char* lpszClassName;
};

#pragma optimize("y", off)

int PreInitEverQuest(char* commandLine, struct HINSTANCE__* hInstance)   // 0x00559113
{
    char wsaData[0x190];
    char iniBuffer[0x80];
    char messageBuffer[0x100];
    char errorBuffer[0x100];
    char patchFileName[0x20];
    struct { StatBuf fs; char ef[0x20]; } fg;
    WNDCLASSA_ windowClass;
    int sc_lr;
    int* sc_lt;
    int sc_ai;
    unsigned int sc_tc;
    unsigned int sc_src;
    char* arg;
    char initFlag;

    initFlag = 0;
    fdebug("Init point a.\n");   // 0x00564b10; 0x0062623c
    _unlink("memory.txt");  // 0x005ca2a7; 0x0062597c
    errorBuffer[0] = 0;
    copyFileWithRetry("mssb16.tsk", "eq.tmp", errorBuffer);   // 0x004f2b2e; 0x00611810; 0x00626234
    if (_stat("dbg.txt", (struct _stat *)(&fg.fs)) == 0 && fg.fs.st_size > 0x186a0)  // 0x005c99a7; 0x0062622c
        _unlink("dbg.txt");  // 0x005ca2a7; 0x0062622c
    if (_stat("texture.txt", (struct _stat *)(&fg.fs)) == 0 && fg.fs.st_size > 0x2710)  // 0x005c99a7; 0x00626220
        _unlink("texture.txt");  // 0x005ca2a7; 0x00626220
    if (_stat("texturedump.txt", (struct _stat *)(&fg.fs)) == 0 && fg.fs.st_size > 0x2710)  // 0x005c99a7; 0x00626210
        _unlink("texturedump.txt");  // 0x005ca2a7; 0x00626210
    memset(g_0x00807418, 0, (size_t)(0x9b8));  // 0x005c6810

    char* cmdLineStr = GetCommandLineA(); // 0x005e3144
    int ci = 0;
    do {
        g_0x00807e70[ci] = (char)(ci + 'A');
        g_0x00807e4c[ci] = (char)(ci + '0');
        ci++;
    } while (ci < 0x1e);

    g_0x00809464 = sscanf(cmdLineStr, "%s ", g_0x008090c4);  // 0x005c6729; 0x0060c8e8
    if (GetModuleFileNameA(0, g_0x008090c4, 0x200) == 0) // 0x005e3148
        fdebug("ERROR: Unable to get filename.\n");   // 0x00564b10; 0x006261f0
    fdebug("Init point b.\n");   // 0x00564b10; 0x006261e0

    int len = strlen(g_0x008090c4);  // 0x005c69d0
    int start = 0;
    while (--len > 0) {
        char c = g_0x008090c4[len];
        if (c == '_') { start = len + 1; break; }
        if (c == '\\') { start = len + 1; break; }
    }
    strcpy(g_0x00807ae8, &g_0x008090c4[start]);  // 0x005c63c0
    _strlwr(g_0x00807ae8);  // 0x005c9da4
    if (strstr(g_0x00807ae8, "test") != 0) {  // 0x005c7100; 0x006261d8
        strcpy(g_0x00807ae8, "test");  // 0x005c63c0; 0x006261d8
        strcpy(patchFileName, "testp.dat");  // 0x005c63c0; 0x006261cc
        strcpy(fg.ef, "testEverquest.exe");  // 0x005c63c0; 0x006261b8
    } else {
        strcpy(patchFileName, "p.dat");  // 0x005c63c0; 0x006261b0
        strcpy(fg.ef, "Everquest.exe");  // 0x005c63c0; 0x006261a0
    }
    sprintf(messageBuffer, "Patch program updated, please restart %s.", fg.ef);  // 0x005c5f6c; 0x00626174
    fdebug("Init point c.\n");   // 0x00564b10; 0x00626164

    if (calculateFileCRC32(patchFileName, (int*)(&sc_src)) != -1 &&   // 0x004f2c6d
        (calculateFileCRC32(fg.ef, (int*)(&sc_tc)) == -1 || sc_src != sc_tc)) {   // 0x004f2c6d
        errorBuffer[0] = 0;
        int r = copyFileWithRetry(patchFileName, fg.ef, errorBuffer);   // 0x004f2b2e
        if (r == -1)
            MessageBoxA(0, errorBuffer, "EverQuest", 0x40000); // 0x005e3284; 0x0060c7ac
        else
            MessageBoxA(0, messageBuffer, "EverQuest", 0x40000); // 0x005e3284; 0x0060c7ac
        exit(0);  // 0x005c8e8b
    }

    sprintf(messageBuffer, "Optional Patch program updated, please restart %s.", fg.ef);  // 0x005c5f6c; 0x00626130
    if (calculateFileCRC32("optp.dat", (int*)(&sc_src)) != -1 &&   // 0x004f2c6d; 0x00626124
        (calculateFileCRC32("OptPatch.exe", (int*)(&sc_tc)) == -1 || sc_src != sc_tc)) {   // 0x004f2c6d; 0x00626114
        errorBuffer[0] = 0;
        int r = copyFileWithRetry("optp.dat", "OptPatch.exe", errorBuffer);   // 0x004f2b2e; 0x00626124; 0x00626114
        if (r == -1)
            MessageBoxA(0, errorBuffer, "EverQuest", 0x40000); // 0x005e3284; 0x0060c7ac
        else
            MessageBoxA(0, messageBuffer, "EverQuest", 0x40000); // 0x005e3284; 0x0060c7ac
        exit(0);  // 0x005c8e8b
    }

    fdebug("Init point d.\n");   // 0x00564b10; 0x00626104
    sprintf(messageBuffer, "Kunark Patch program updated, please restart %s.", fg.ef);  // 0x005c5f6c; 0x006260d0
    if (calculateFileCRC32("kp.dat", (int*)(&sc_src)) != -1 &&   // 0x004f2c6d; 0x006260c8
        (calculateFileCRC32("kpatch.exe", (int*)(&sc_tc)) == -1 || sc_src != sc_tc)) {   // 0x004f2c6d; 0x006260bc
        errorBuffer[0] = 0;
        int r = copyFileWithRetry("kp.dat", "kpatch.exe", errorBuffer);   // 0x004f2b2e; 0x006260c8; 0x006260bc
        if (r == -1)
            MessageBoxA(0, errorBuffer, "EverQuest", 0x40000); // 0x005e3284; 0x0060c7ac
        else
            MessageBoxA(0, messageBuffer, "EverQuest", 0x40000); // 0x005e3284; 0x0060c7ac
        exit(0);  // 0x005c8e8b
    }

    fdebug("Init point d1.\n");   // 0x00564b10; 0x006260ac
    errorBuffer[0] = 0;
    copyFileWithRetry("defaults.dat", "defaults.eal", errorBuffer);   // 0x004f2b2e; 0x0062608c; 0x0062609c
    fdebug("Init point d2.\n");   // 0x00564b10; 0x0062607c

    int pathOffset = 0;
    int plen = strlen(g_0x008090c4);  // 0x005c69d0
    if (g_0x008090c4[0] == '"') {
        int j = 0;
        if (plen > 0) {
            do {
                g_0x008090c4[j] = g_0x008090c4[j + 1];
                j++;
            } while (j < plen);
        }
        plen--;
    }
    if (plen > 0) {
        if (g_0x008090c4[plen - 1] == '\\') { g_0x008090c4[plen - 1] = 0; plen--; }
        if (plen > 0) {
            if (g_0x008090c4[plen - 1] == '"') { g_0x008090c4[plen - 1] = 0; plen--; }
            if (plen > 0) {
                do {
                    plen--;
                    if (plen <= 0) break;
                    if (g_0x008090c4[plen] == '\\') { pathOffset = plen + 1; break; }
                } while (1);
            }
        }
    }
    fdebug("Init point e.\n");   // 0x00564b10; 0x0062606c
    initializeClientValidationString();   // 0x005588b7
    if (_strnicmp(g_0x00807ae8, "test", 4) == 0)  // 0x005d6660; 0x006261d8
        pathOffset += 4;

    int k = 0;
    int vlen = strlen(g_0x00808e90);  // 0x005c69d0
    if (vlen > 0) {
        do {
            if (g_0x00808e90[k] == 'P') g_0x00808e90[k] = '.';
            else g_0x00808e90[k] = g_0x00808e90[k] + 0x11;
            k++;
            vlen = strlen(g_0x00808e90);  // 0x005c69d0
        } while (k < vlen);
    }

    if (g_0x00809464 != 1 ||
        _stricmp(g_0x00808e90, &g_0x008090c4[pathOffset]) != 0)  // 0x005ca3d0
        goto illegal_client;

    fdebug("Init point f.\n");   // 0x00564b10; 0x0062605c
    union { int (SoundManager::*m)(); int (__cdecl* f)(); } rt;   // 0x0054f548: the member, called as before (no ECX set)
    rt.m = &SoundManager::ReturnTrueOr1;
    if (rt.f() == 0) {
        fdebug("You are using an incorrect version of winsock.\n");   // 0x00564b10; 0x0062602c
        exit(0);  // 0x005c8e8b
    }

    g_0x00809468 = (GetEQClientIniFlag(g_0x005fb6b4, "Sound", "TRUE") == 0);   // 0x0055b947; 0x00626024; 0x00603d60
    {
    arg = g_0x00806410[0];
    g_0x00809464 = sscanf(commandLine, "%s %s %s %s %s %s %s %s",  // 0x005c6729; 0x0062600c
        arg, g_0x00806510, g_0x00806610, g_0x00806710,
        g_0x00806810, g_0x00806910, g_0x00806a10, g_0x00806b10);
    if (g_0x00809464 > 0) {
        char* cat = g_0x00807b08;
        memset(cat, 0, (size_t)(0x1c0));  // 0x005c6810
        sc_ai = 0;
        if (sc_ai < g_0x00809464) {
            while (sc_ai < g_0x00809464) {
                if ((unsigned)(strlen(arg) + 2 + strlen(cat)) < 0x1c0) {  // 0x005c69d0
                    strcat(cat, arg);  // 0x005c63d0
                    strcat(cat, " ");  // 0x005c63d0; 0x005fbefc
                }
                if (_strnicmp(arg, "nosou", 5) == 0) {  // 0x005d6660; 0x00626004
                    g_0x00809468 = 1;
                    if (sc_ai >= 0) {
                        if (sc_ai < g_0x00809464) {
                            do {
                                strcpy(((char(*)[0x100])0x00806410)[sc_ai], ((char(*)[0x100])0x00806410)[sc_ai + 1]);  // 0x005c63c0; literal address on purpose: written through g_0x00806410, the function's code changes
                                sc_ai++;
                            } while (sc_ai < g_0x00809464);
                        }
                        g_0x00809464--;
                    }
                    break;
                }
                if (_strnicmp(arg, "patchme", 7) == 0) {  // 0x005d6660; 0x00625ffc
                    initFlag = 1;
                } else if (_strnicmp(arg, "/ticket:", 8) == 0) {  // 0x005d6660; 0x00625ff0
                        strncpy(g_0x00807d48, arg + 8, 0x3f);  // 0x005c6f90
                        if (g_0x00807d48[strlen(g_0x00807d48) - 1] == '"')  // 0x005c69d0
                            g_0x00807d48[strlen(g_0x00807d48) - 1] = 0;  // 0x005c69d0
                    } else if (_strnicmp(arg, "/server:", 8) == 0) {  // 0x005d6660; 0x00625fe4
                        strncpy(g_0x008079a4, arg + 8, 0x7f);  // 0x005c6f90
                    } else if (_strnicmp(arg, "/name:", 6) == 0) {  // 0x005d6660; 0x00625fdc
                        strncpy(g_0x00807d88, arg + 6, 0x3f);  // 0x005c6f90
                    } else if (_strnicmp(arg, "/locale:", 8) == 0) {  // 0x005d6660; 0x00625fd0
                        strncpy((char*)&commandLine, arg + 8, 3);  // 0x005c6f90
                        int cnt = g_0x00622f28;
                        int idx = 0;
                        sc_lr = idx;
                        while (idx < cnt) {
                            if (_strnicmp((char*)&commandLine, g_Locales[idx], 2) == 0) {  // 0x005d6660
                                sc_lr = idx;
                                break;
                            }
                            idx++;
                        }
                        g_LocaleIndex = sc_lr;
                }
                sc_ai++;
                arg += 0x100;
            }
        }
    }
    }

    if (g_LocaleIndex != 0) {
        g_bNewUI = 1;
        WritePrivateProfileStringA(g_0x005fb6b4, "NewUI", "TRUE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060db1c; 0x00603d60
    } else {
        GetPrivateProfileStringA(g_0x005fb6b4, "NewUI", "true", iniBuffer, 0x80, ".\\eqclient.ini"); // 0x005e3218; 0x005fb6d8; 0x0060db1c; 0x005fb6d0
        if (_stricmp(iniBuffer, "true") == 0) {  // 0x005ca3d0; 0x005fb6d0
            g_bNewUI = 1;
            WritePrivateProfileStringA(g_0x005fb6b4, "NewUI", "TRUE", ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060db1c; 0x00603d60
        } else {
            g_bNewUI = 0;
        }
    }
    if (initFlag == 0) {
        MessageBoxA(0, "Please run EverQuest.exe", "EverQuest", 0x40000); // 0x005e3284; 0x00625fb4; 0x0060c7ac
        exit(0);  // 0x005c8e8b
    }

    if (_stat("nosound.txt", (struct _stat *)(&fg.fs)) == 0)  // 0x005c99a7; 0x00625fa8
        g_0x00809468 = 1;
    if (_stat("noreverb.txt", (struct _stat *)(&fg.fs)) == 0)  // 0x005c99a7; 0x00625f98
        g_0x0080946c = 1;

    {
    int n2 = g_0x00809464;
    if (n2 > 0) {
        int i2;
        for (i2 = 0; i2 < g_0x00809464; i2++) {
                if (_strnicmp(g_0x00806410[i2], string_Solo, 4) == 0)  // 0x005d6660; 0x00607480
                    goto found_a2;
                if (_stricmp(g_0x00806410[i2], "tutorial") == 0)  // 0x005ca3d0; 0x0061075c
                    goto found_b2;
        }
        goto done2;
found_a2:
            g_0x0080945c = 1;
            goto shared2;
found_b2:
            g_0x00809460 = 1;
shared2:
            if (i2 >= 0) {
                if (i2 < g_0x00809464) {
                    do {
                        strcpy(((char(*)[0x100])0x00806410)[i2], ((char(*)[0x100])0x00806410)[i2 + 1]);  // 0x005c63c0; literal address on purpose: written through g_0x00806410, the function's code changes
                        i2++;
                    } while (i2 < g_0x00809464);
                }
                g_0x00809464--;
            }
done2: ;
    }
    }

    fdebug("Init point g.\n");   // 0x00564b10; 0x00625f88
    if (WSAStartup(0x101, wsaData) != 0) {   // 0x0056cfa2
        MessageBoxA(0, "Unable to initialize WinSock", "EverQuest", 0x40000); // 0x005e3284; 0x00625f68; 0x0060c7ac
        exit(0);  // 0x005c8e8b
    }
    fdebug("Init point h.\n");   // 0x00564b10; 0x00625f58
    g_0x0063b7c4 = t3dEnumDevices(g_0x0063bee8, (int)hInstance);   // 0x007f9980
    if (g_0x0063b7c4 == 0) {
        MessageBoxA(0, "No 3D devices found", "EverQuest", 0x40000); // 0x005e3284; 0x00625f44; 0x0060c7ac
        exit(0);  // 0x005c8e8b
    }
    fdebug("Init point i.\n");   // 0x00564b10; 0x00625f34
    initializeRandomNumberGenerator();   // 0x004f35e5
    LoadConfigurationData();   // 0x00559075

    windowClass.style = 3;
    windowClass.lpfnWndProc = (void*)EverQuest_wndproc;   // 0x0055a4f4
    windowClass.cbClsExtra = 0;
    windowClass.cbWndExtra = 0;
    windowClass.hInstance = hInstance;
    windowClass.hIcon = 0;
    windowClass.hCursor = LoadCursorA(0, (const char*)0x7f00); // 0x005e3254
    windowClass.hbrBackground = GetStockObject(4); // 0x005e3018
    windowClass.lpszMenuName = 0;
    windowClass.lpszClassName = "_EverQuestwndclass";   // 0x00625f20
    if (RegisterClassA(&windowClass) == 0) // 0x005e3258
        exit(0);  // 0x005c8e8b

    fdebug("Init point j.\n");   // 0x00564b10; 0x00625f10
    g_0x00807e04 = (int)CreateWindowExA(8, "_EverQuestwndclass", "EverQuest", 0x91000000, // 0x005e325c; 0x00625f20; 0x0060c7ac
        0, 0, 0x64, 0x28, 0, 0, (int)hInstance, 0);
    if (g_0x00807e04 == 0)
        exit(0);  // 0x005c8e8b

    g_0x00807e6c = g_0x00807e04;
    g_hInstance = (int)hInstance;   // 0x00807dd4
    fdebug("Init point k.\n");   // 0x00564b10; 0x00625f00
    SetFocus((void*)g_0x00807e04); // 0x005e3270
    SetCapture((void*)g_0x00807e04); // 0x005e3260
    memset(g_0x00798320, 0, (size_t)(0x20c));  // 0x005c6810
    g_0x00807818 = g_0x0063b7c4;
    g_0x00798528 = 0;
    g_0x00798524 = 0x2328;
    g_0x0080781c = g_0x00807e6c;
    g_0x00807820 = 1;
    {
        char* dst = g_0x00807418;
        char* src = g_0x0063bef0;
        do {
            strcpy(dst, src);  // 0x005c63c0
            src += 0x14c;
            dst += 0x40;
        } while ((int)src < (int)(g_0x0063bef0 + 16 * 0x14c));   // 0x0063d3b0
    }
    ShowWindow((void*)g_0x00807e04, 3); // 0x005e3278
    UpdateWindow((void*)g_0x00807e04); // 0x005e327c
    fdebug("Init done.\n");   // 0x00564b10; 0x00625ef4
    return 1;

illegal_client:
    {
        int logFile = ((int)fopen("ILLEGAL.TXT", "wt"));  // 0x005c7486; 0x00625ee8; 0x005fe6d4
        if (logFile != 0) {
            fprintf((FILE *)(logFile), "You have an illegal client filename %s (fndi = %d, n = %d, %s)\n", &g_0x008090c4[pathOffset], pathOffset, g_0x00809464, g_0x00808e90);  // 0x005c7a06; 0x00625ea8
            fclose((FILE *)(logFile));  // 0x005c72c1
        }
        exit(0);  // 0x005c8e8b
    }
}
