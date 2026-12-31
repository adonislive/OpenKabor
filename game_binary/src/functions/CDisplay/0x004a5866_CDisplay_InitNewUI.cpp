#include "CEverQuest.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strlen, _stricmp (the real C runtime header)
#include <stdlib.h>  // exit (the real C runtime header)
#include "CTextureAnimation.h"
#include "CTextureFont.h"   // the 7 fonts
#include "CIMEManager.h"
// 0x004a5866 CDisplay_InitNewUI  -- member fn (ECX=this), __EH_prolog SEH

// ---- data / string globals ----
#include "CDisplay.h"
#include "CEQSuiteTextureLoader.h"   // g_DrawHandler's members
extern "C" char g_0x0063b3c4[];   // gstrUILoadMessage
extern "C" CEQSuiteTextureLoader g_0x00630398;
extern "C" char g_0x0063d3c0[];   // gUIPath
extern "C" char g_0x005fb6b4[];   // 0x005fb6d8

extern "C" char g_0x0060449c[];



// ---- free functions ----
extern "C" void  InitUILogging();                       // 0x00435e5f; InitUILogging
extern "C" void  LogUIError(char*);                  // 0x00435eae; LogUIError
extern "C" int   LoadStringFromUIIniFile(char*, char*, char*, char*, int); // 0x00437542; LoadStringFromUIIniFile
void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa
void  KillMouse();                       // 0x0055b79a
extern "C" __declspec(noreturn) void exit(int);  // 0x005c8e8b; exit (noreturn)

// ---- imports (called through IAT pointers) ----
extern "C" __declspec(dllimport) int __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, int, const char*); // 0x005e3218 GetPrivateProfileStringA
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);              // 0x005e3224 WritePrivateProfileStringA
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(int);                     // 0x005e3280 DestroyWindow
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(int, char*, char*, int);  // 0x005e3284 MessageBoxA
extern "C" int g_0x00799770;  // ime enable flag
extern "C" int g_0x00807e6c;  // global_win

// ---- CXStr ----
#include "CXStr.h"

// ---- CSidlManager ----
#include "CSidlManager.h"   // LoadSidl 0x005992c0

// ---- CXWndManager ----
#include "CXWndManager.h"

// ---- the 7 fonts: CTextureFont (CTextureFont.h, included at the top -- was the local
// Font with the vtable stored as the literal constant 0x005e4c40). This file's object also holds the compiler's
// ??_7CTextureFont@@6B@ and its /O1 scalar deleting dtor: 0x0041953a = ??_GCTextureFont@@UAEPAXI@Z (compiler_generated.txt).

// ---- global objects ----
#include "CXWndDrawTemplate.h"
extern "C" CTextureAnimation g_DefaultCursor, g_CursorResizeEW, g_CursorResizeNS, g_CursorResizeNESW, g_CursorResizeNWSE, g_CursorDrag;   // 0x00809de0; 0x00809e30; 0x00809e80; 0x00809ed0; 0x00809f20; 0x00809f70; the cursor animations (were typed as the empty AnimSlot)


// ---- CDisplay ----


#include "EQMisc.h"   // DoesFileExist 0x004f2aa1
#include "EQGfx_Dx8.h"   // t3dReleaseDevice
// 0x004a5866
void CDisplay::InitNewUI()
{
    char buf1[512];
    char buf2[512];
    char buf3[1024];

    g_0x0063b3c4[0] = 0;
    g_DrawHandler.World = World;   // 0x0063039c
    g_DrawHandler.Unknown0x00 = 0;   // 0x00630398

    g_pCXWndManager = new CXWndManager(0);   // 0x00809db4
    g_pCXWndManager->ScreenWidth = g_mouse_screen_res_x;   // 0x00809db4
    g_pCXWndManager->ScreenHeight = g_mouse_screen_res_y;   // 0x00809db4
    g_pCXWndManager->MouseIsRelative = 0;   // 0x00809db4

    g_pImeManager = 0;   // 0x00809dc0
    if (g_LocaleIndex) {
        g_pImeManager = new CIMEManager((HWND__*)g_0x00807e6c);   // 0x00809dc0; 0x005a8530 (was new CIMEManager_l(int), then the stand-in CIMEMgr2 until)
    }

    for (int i = 0; i < 7; i++) {
        g_pCXWndManager->AddFont(new CTextureFont(i));   // 0x00809db4; 0x005a0e10
    }

    {
        CXWndManager* wm = g_pCXWndManager;   // 0x00809db4
        CTextureFont** const* slot = &wm->Fonts.data;   // left on purpose: Fonts.data read through this pointer local; reading wm->Fonts.data directly (with or without a local) changes the code (measured)
        CTextureFont** fontPtr;
        if (wm->Fonts.count > 2 && *slot)
            fontPtr = *slot + 2;
        else
            fontPtr = *slot;
        wm->SetSystemFont(*fontPtr);   // 0x005a1030
    }

    InitUILogging();   // 0x00435e5f

    if (g_pCharInfo == 0) {
        GetPrivateProfileStringA(g_0x005fb6b4, "UISkin", "Default", buf1, 0x1ff, ".\\eqclient.ini"); // 0x005e3218; 0x005fb6d8; 0x006044d0; 0x006044c8
        WritePrivateProfileStringA(g_0x005fb6b4, "UISkin", buf1, ".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x006044d0
    } else {
        LoadStringFromUIIniFile("Main", "UISkin", "Default", buf1, 0x1ff);  // 0x00437542; 0x006044c0; 0x006044d0; 0x006044c8
        SaveToUIIniFile("Main", "UISkin", buf1);  // 0x004374fa; 0x006044c0; 0x006044d0
    }

    int len = strlen(buf1);  // 0x005c69d0
    if (buf1[len - 1] != 0x5c) {
        buf1[len] = 0x5c;
        buf1[len + 1] = 0;
    }

    sprintf(g_0x0063d3c0, "UIFiles\\%s", buf1);  // 0x005c5f6c; 0x006044b4
    strcpy(buf2, "EQUI_GUIDE.xml");  // 0x005c63c0; 0x006044a4
    sprintf(buf3, g_0x0060449c, "UIFiles\\Default\\", buf2);  // 0x005c5f6c; 0x00602370

    if (g_pSelf && (char)g_pSelf->IsGameMaster && DoesFileExist((const char*)(buf3))) {
        g_pEverQuest->NewUIReady = 1;
    } else {
        strcpy(buf2, "EQUI.xml");  // 0x005c63c0; 0x00604490
    }

    g_pSidlManager->LoadSidl(CXStr(g_0x0063d3c0), CXStr("UIFiles\\Default\\"), CXStr(buf2));   // 0x00809dbc; 0x005992c0; 0x00602370

    CXStr schema1 = g_pSidlManager->GetParsingErrorMsg();   // 0x00809dbc; 0x0059b1f0
    int t1 = schema1.rep ? *(int*)(schema1.rep + 8) : 0;
    if (t1) {
        LogUIError(schema1.operator char*());   // 0x00435eae
        if (_stricmp(buf1, "Default\\") != 0) {  // 0x005ca3d0; 0x00604484
            sprintf(g_0x0063b3c4, "Error loading skin \"%s\", attempting to load default.", buf1);  // 0x005c5f6c; 0x0060444c
            LogUIError("Error loading skin: loading default skin instead.");   // 0x00435eae; 0x00604418
            g_pSidlManager->DeleteContents();   // 0x00809dbc
            g_pSidlManager->LoadSidl(CXStr("UIFiles\\Default\\"), CXStr("UIFiles\\Default\\"), CXStr(buf2));   // 0x00809dbc; 0x005992c0; 0x00602370
            CXStr schema2 = g_pSidlManager->GetParsingErrorMsg();   // 0x00809dbc; 0x0059b1f0
            int t2 = schema2.rep ? *(int*)(schema2.rep + 8) : 0;
            if (t2) {
                LogUIError(schema2.operator char*());   // 0x00435eae
                CXWndManager* wm = g_pCXWndManager;   // 0x00809db4
                delete wm;   // scalar deleting dtor 0x0059de60 (vtable slot 0)
                g_pCXWndManager = 0;   // 0x00809db4
                CIMEManager* ime = g_pImeManager;   // 0x00809dc0
                if (ime) { ime->~CIMEManager(); ::operator delete(ime); }  // 0x005c63b3; 0x005a8630
                g_pImeManager = 0;   // 0x00809dc0
                t3dReleaseDevice();   // 0x007f9aa4
                KillMouse();   // 0x0055b79a
                DestroyWindow(Hwnd); // 0x005e3280
                MessageBoxA(0, "Error in your GUI XML files.  Check UIErrors.txt.", "Error in XML", 0); // 0x005e3284; 0x006043d4; 0x00604408
                exit(0);  // 0x005c8e8b
            }
            strcpy(g_0x0063d3c0, "UIFiles\\Default\\");  // 0x005c63c0; 0x00602370
        }
    }

    { CXWndDrawTemplate* t = g_pSidlManager->FindDrawTemplate(CXStr("WDT_Def")); if (t) g_DefaultWindowDrawTemplate = *t; }   // 0x00809dbc; 0x004a5db8; 0x006043cc
    { int a = (int)(g_pSidlManager->FindAnimation(CXStr("A_DefaultCursor"))); if (a) (&(&g_DefaultCursor)->operator=(*(CTextureAnimation*)(a))); } // 0x00809f70; 0x00809dbc; 0x00404079; 0x006043bc
    { int a = (int)(g_pSidlManager->FindAnimation(CXStr("A_CursorResizeEW"))); if (a) (&(&g_CursorResizeEW)->operator=(*(CTextureAnimation*)(a))); } // 0x00809ed0; 0x00809dbc; 0x00404079; 0x006043a8
    { int a = (int)(g_pSidlManager->FindAnimation(CXStr("A_CursorResizeNS"))); if (a) (&(&g_CursorResizeNS)->operator=(*(CTextureAnimation*)(a))); } // 0x00809e30; 0x00809dbc; 0x00404079; 0x00604394
    { int a = (int)(g_pSidlManager->FindAnimation(CXStr("A_CursorResizeNESW"))); if (a) (&(&g_CursorResizeNESW)->operator=(*(CTextureAnimation*)(a))); } // 0x00809e80; 0x00809dbc; 0x00404079; 0x00604380
    { int a = (int)(g_pSidlManager->FindAnimation(CXStr("A_CursorResizeNWSE"))); if (a) (&(&g_CursorResizeNWSE)->operator=(*(CTextureAnimation*)(a))); } // 0x00809de0; 0x00809dbc; 0x00404079; 0x0060436c
    { int a = (int)(g_pSidlManager->FindAnimation(CXStr("A_CursorDrag"))); if (a) (&(&g_CursorDrag)->operator=(*(CTextureAnimation*)(a))); } // 0x00809f20; 0x00809dbc; 0x00404079; 0x0060435c
}
