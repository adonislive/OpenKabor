#include "EQPlayer.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
#include <string.h>  // strcpy, strlen, _stricmp (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include "CDisplay.h"
// 0x00559f7a ExecuteEverQuest

struct CritSec { int f0, f1, f2, f3, f4, f5; };

extern "C" const struct _GUID IID_IDirectInput8A;  // 0x005ea97c -- dxguid.lib's (data H)
extern "C" int g_0x00807dd4;  // hInstance
extern "C" int g_0x00807e6c;  // hWnd
extern int  g_0x007f95bc;      // CampToDesktop
extern "C" int g_0x00798528;  // InWorldBool
extern "C" int g_0x00809464;  // numargs
extern int  g_0x00798ae0;      // SkyLayers
extern "C" int g_0x00799770;  // languageId

extern "C" {
// fdebug strings + misc data (all EXTERN -- opaque to optimizer)
extern int  g_0x00807e04;      // hWnd2
extern char g_0x00798324[0x80];   // loginName
extern char g_0x007983a4[0x80];   // password
extern char g_0x007984a4[0x80];   // charName
extern char g_0x00806410[0x80];
extern char g_0x00806510[0x80];
extern char g_0x00806610[0x80];
extern char g_0x00806810[0x80];
extern char g_0x00806910[0x80];
extern CritSec g_0x007914b8;   // CRITICAL_SECTION 1 (24 bytes)
extern CritSec g_0x0078bd00;   // CRITICAL_SECTION 2 (24 bytes)
extern CritSec g_0x00795400;   // CRITICAL_SECTION 3 (24 bytes)
extern char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h, char[64])
extern char g_0x008090c4[0x80];   // lpFileName
extern int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
}

// COM device interface (DirectInputDevice8) -- Unacquire at vtable+0x1c (index 7)
struct IDID {
    virtual int __stdcall f0();
    virtual int __stdcall f1();
    virtual int __stdcall f2();
    virtual int __stdcall f3();
    virtual int __stdcall f4();
    virtual int __stdcall f5();
    virtual int __stdcall f6();
    virtual int __stdcall Unacquire();   // +0x1c
};
extern "C" IDID* g_0x008092e0;   // keyboard device; kept on its stand-in on purpose: the SDK type (IDirectInputDevice8A*, src/include/dinput.h) needs windows.h, whose prototypes clash with this file's own int-typed Win32 prototypes (the game's link names take these handles as int); measured
extern "C" IDID* g_0x008092e4;   // mouse device; kept on its stand-in on purpose: the SDK type (IDirectInputDevice8A*, src/include/dinput.h) needs windows.h, whose prototypes clash with this file's own int-typed Win32 prototypes (the game's link names take these handles as int); measured

// COM IDirectInput8 -- Release at vtable+0x8 (index 2)
struct IDInput {
    virtual int __stdcall g0();
    virtual int __stdcall g1();
    virtual int __stdcall Release();   // +0x8
};
extern "C" IDInput* g_0x008092dc;   // DirectInputRoot; kept on its stand-in on purpose: the SDK type (IDirectInput8A*, src/include/dinput.h) needs windows.h, whose prototypes clash with this file's own int-typed Win32 prototypes (the game's link names take these handles as int); measured

// Left on purpose (measured): not a view of the CDisplay -- nothing calls through it. Its empty body below is emitted
// into this object; removed (struct and body), the build goes 0 of 4.
struct CDisplay_l {
    void CDisplay_SetSkyLayer(int index);   // 0x004b17fa member function
};

// CEverQuest_l -- size 0x399b8, ChatServerName at +0, GameState at +0x5a8
#include "CEverQuest.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)

#include "EQMisc.h"   // tp_coords, teleport_table, num_tp_coords

// ---- function externs ----
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" int  __stdcall DirectInput8Create(int,int,void*,void*,int);  // 0x0056cfea _DirectInput8Create@20 (library_names.h:162; DINPUT8 linker stub; this file's parameter types kept)
int __cdecl initializeDirectInputKeyboard(struct HWND__* hwnd);   // definer's C++ declaration; 0x0055b7bc
int __cdecl initializeDirectInputMouse(void* hwnd);   // initializeDirectInputMouse -- the definer's C++ declaration (HWND = void* there) // 0x0055b60c
// fast_malloc_init 0x00561030 (rdplib.h)
void default_key_bindings();                            // 0x0055a83b
extern "C" void InitializeVoiceRecognitionSystem(int);              // 0x00558052
extern "C" void stopVoiceRecognitionMicrophone();             // 0x005582a2
// 0x0053c664 DoLogin is a MEMBER of CEverQuest_l (ECX=this) -- declared in the struct
void __cdecl net_shutdown(struct connection_t* conn);   // definer's C++ declaration; 0x0054d0d8
// fast_malloc_destroy 0x00561150 (rdplib.h)
void __cdecl ShutdownVoiceRecognitionSystem();   // definer's C++ declaration; 0x005580f6
int __stdcall MainThread(void* lpParameter);   // definer's C++ declaration; 0x005589d1
void __cdecl EventThread(void*);   // definer's C++ declaration; 0x00558d39
void KillMouse();                            // 0x0055b79a
extern "C" void ReleaseDirectInputKeyboard();                            // 0x0055b925; ReleaseDirectInputKeyboard

// ---- win32 IAT imports (CALL [__imp__name], CSE-able across calls) ----
extern "C" __declspec(dllimport) int  __stdcall SetForegroundWindow(int);   // 0x005e3250 SetForegroundWindow
extern "C" __declspec(dllimport) int  __stdcall SetFocus(int);   // 0x005e3270 SetFocus
extern "C" __declspec(dllimport) int  __stdcall SetCapture(int);   // 0x005e3260 SetCapture
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(CritSec*); // 0x005e31f8 InitializeCriticalSection
extern "C" __declspec(dllimport) void __stdcall GetStartupInfoA(void*); // 0x005e31fc GetStartupInfoA
extern "C" __declspec(dllimport) int  __stdcall OpenFile(const char*, void*, int);  // 0x005e3220 OpenFile
extern "C" __declspec(dllimport) int  __stdcall CloseHandle(int);   // 0x005e3214 CloseHandle
extern "C" __declspec(dllimport) int  __stdcall CreateThread(int,int,int(__stdcall*)(int),int,int,int*);  // 0x005e30f8 CreateThread
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(CritSec*); // 0x005e3104 DeleteCriticalSection

void CDisplay_l::CDisplay_SetSkyLayer(int index) {}   // left on purpose: see the label at struct CDisplay_l

int ExecuteEverQuest(struct HINSTANCE__* hInstance, struct HINSTANCE__*, char*, int)   // 0x00559f7a; WinMain passes hInstance
   // 3 unused trailing parameter(s): every caller passes 4 (cdecl, caller cleans up) -
{
    int mainThreadHandle = 0;
    int mainThreadId;

    fdebug("Execute point A...");   // 0x00564b10; 0x006263b4

    int initResult = DirectInput8Create(g_hInstance, 0x800, (void*)&IID_IDirectInput8A, &g_DI8Main, 0);  // 0x00807dd4; 0x008092dc; 0x0056cfea
    if (initResult < 0) {
        fdebug("Failed DirectInputCreate!\n");   // 0x00564b10; 0x00626398
        return -1;
    }

    initializeDirectInputKeyboard((struct HWND__*)g_0x00807e6c);   // 0x0055b7bc
    ((void (__cdecl*)(int))initializeDirectInputMouse)(g_0x00807e6c);   // 0x0055b60c (called in this file's own void (int) form)
    SetForegroundWindow(g_0x00807e6c); // 0x005e3250
    SetFocus(g_0x00807e6c); // 0x005e3270
    SetCapture(g_0x00807e6c); // 0x005e3260
    g_DI8Keyboard->Unacquire();   // 0x008092e0
    g_DI8Mouse->Unacquire();   // 0x008092e4
    g_0x007f95bc = 0;
    fdebug("B...");   // 0x00564b10; 0x00626390
    fast_malloc_init(8000);

    tp_coords* p = teleport_table;
    do {
        p->index = -1;
        ++p;
    } while ((int)p < (int)&teleport_table[256]);

    if (g_0x00798528 == 0 && g_0x00809464 >= 3) {
        strcpy(g_0x00798324, g_0x00806410);  // 0x005c63c0
        strcpy(g_0x007983a4, g_0x00806510);  // 0x005c63c0
        strcpy(g_ServerHost, g_0x00806610);  // 0x00798424; 0x005c63c0
        strcpy(g_0x007984a4, g_0x00806810);  // 0x005c63c0
        if (strlen(g_0x007984a4) < 0x19)  // 0x005c69d0
            g_0x007984a4[0] = 0;
        if (g_0x00809464 >= 6)
            g_0x00798528 = atoi(g_0x00806910);  // 0x005c67f6
    }

    if (_stricmp(g_0x00798324, "login") == 0)  // 0x005ca3d0; 0x00626290
        g_0x00798324[0] = 0;
    if (_stricmp(g_0x007983a4, "password") == 0)  // 0x005ca3d0; 0x00626284
        g_0x007983a4[0] = 0;

    g_mouse_screen_res_x = 0x280;
    g_mouse_screen_res_y = 0x1e0;
    default_key_bindings();   // 0x0055a83b
    InitializeCriticalSection(&g_0x007914b8); // 0x005e31f8
    InitializeCriticalSection(&g_0x0078bd00); // 0x005e31f8
    InitializeCriticalSection(&g_0x00795400); // 0x005e31f8
    fdebug("C...");   // 0x00564b10; 0x00626388
    fdebug("Done.\n");   // 0x00564b10; 0x00626380

    g_pEverQuest = new CEverQuest(   /* 0x005264cf */ (HWND__*)g_0x00807e6c);
    int gameInitStatus;

    if (g_pEverQuest->AbortRequested == 1) {
        fdebug("Error: EverQuest initialization error.\n");   // 0x00564b10; 0x00626358
    } else if (g_pEverQuest != 0 && g_Voice != 0) {
        InitializeVoiceRecognitionSystem(g_0x00807e04);   // 0x00558052
        stopVoiceRecognitionMicrophone();   // 0x005582a2
        SetForegroundWindow(g_0x00807e6c); // 0x005e3250
        SetFocus(g_0x00807e6c); // 0x005e3270
        if (g_DI8Keyboard != 0)   // 0x008092e0
            g_DI8Keyboard->Unacquire();   // 0x008092e0
        if (g_DI8Mouse != 0)   // 0x008092e4
            g_DI8Mouse->Unacquire();   // 0x008092e4
    }

    switch (g_Sky) {   // 0x00798ae0
    case 0:
        g_pDisplay->SkyMode = 0;
        break;
    case 1:
        g_pDisplay->SkyMode = g_ZoneInfo.SkyType;   // 0x0079895E
        g_pDisplay->SetSkyLayer(0); // 0x004b17fa
        break;
    case 2:
        g_pDisplay->SkyMode = g_ZoneInfo.SkyType;   // 0x0079895E
        g_pDisplay->SetSkyLayer(1); // 0x004b17fa
        break;
    }

    int groupIndex = 0;
    do {
        // Left on purpose (measured): the three clears go through qualified casts, which keep them as three separate stores
        // in this order; written plainly, the code differs.
        *(volatile char*)&g_GroupIsValidList[groupIndex] = 0;
        *(volatile char*)&g_GroupNames[groupIndex][0] = 0;   // 0x007912b5
        *(volatile int*)&g_GroupMembers[groupIndex] = 0;
        groupIndex++;
    } while (groupIndex < 5);
    g_GroupLeader[0] = 0;

    char startupInfo[0x44];
    char ofstruct[0x88];
    GetStartupInfoA(&startupInfo); // 0x005e31fc
    int fileHandle = OpenFile(g_0x008090c4, &ofstruct, 2); // 0x005e3220
    if (fileHandle != -1) {
        fdebug("Error: unable to open file!\n");   // 0x00564b10; 0x00626338
        CloseHandle(fileHandle); // 0x005e3214
        g_pEverQuest->AbortRequested = 1;
    }

    if (g_pEverQuest != 0) {
        if (g_pEverQuest->AbortRequested == 0)
            gameInitStatus = g_pEverQuest->DoLogin(g_0x00807e04, (int)hInstance); // 0x0053c664
        else
            gameInitStatus = -1;
        if (g_pEverQuest->AbortRequested == 1) {
            if (g_pEverQuest != 0)
                delete g_pEverQuest;
            g_pEverQuest = 0;
            if (g_world != 0) {
                net_shutdown((connection_t*)(g_world));   // 0x0054d0d8
                g_world = 0;
            }
            fast_malloc_destroy();
            DeleteCriticalSection(&g_0x007914b8); // 0x005e3104
            DeleteCriticalSection(&g_0x0078bd00); // 0x005e3104
            DeleteCriticalSection(&g_0x00795400); // 0x005e3104
            ShutdownVoiceRecognitionSystem();   // 0x005580f6
            return gameInitStatus;
        }
        if (g_LocaleIndex == 0) {
            mainThreadHandle = CreateThread(0, 0x10000, (int (__stdcall*)(int))(&MainThread), 0, 0, &mainThreadId); // 0x005589d1; 0x005e30f8; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        }
        if (g_LocaleIndex != 0) {
            MainThread(0);   // 0x005589d1
        } else {
            EventThread(0);   // 0x00558d39
        }
    }

    ShutdownVoiceRecognitionSystem();   // 0x005580f6
    if (g_world != 0) {
        net_shutdown((connection_t*)(g_world));   // 0x0054d0d8
        g_world = 0;
    }
    fast_malloc_destroy();
    KillMouse();   // 0x0055b79a
    ReleaseDirectInputKeyboard();   // 0x0055b925
    if (g_DI8Main != 0) {   // 0x008092dc
        g_DI8Main->Release();   // 0x008092dc
        g_DI8Main = 0;   // 0x008092dc
    }
    if (mainThreadHandle != 0)
        CloseHandle(mainThreadHandle); // 0x005e3214
    return 1;
}
