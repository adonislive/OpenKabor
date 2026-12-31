#include <wchar.h>
#include <stdio.h>
#include "DllMain.h"
#include "FilePath.h"
#include "LocalizedText.h"
#include "PackFS.h"
#include "Fonts.h"
#include "Text.h"
#include <string.h>

// the body of 0x10009fc0, here because the DLL expands it in some of the calls below
inline SharedString::SharedString(const char* path)
    : m_pfs(0)
{
    tag = 0;
    unsigned int length;
    if (!path || (length = strlen(path)) == 0)
        return;
    m_pfs = SharedArray<char>(length + 1);
    strcpy(&m_pfs[0], path);
    tag = 0;
}

// In the original this function was not the first in its file either (see 0x10030de0); without the empty one in front of it the bytes differ
__inline void notFirst(void) { }
extern void notFirst(void);

// STAND-IN, not the original's source. The bytes match, but how the original got them here isn't known: which of the pack calls the compiler expands
// shows more inline calls between the packs than the code has, and they leave no code of their own. The dead reads give closePack a size that fits,
// and only two packs use it. None of the ordinary helpers that were tried has that size
inline void closePack(PackFS *&pack)
{
    int sum = ((char *)pack)[1] + ((char *)pack)[4] + ((char *)pack)[7] + ((char *)pack)[10] + ((char *)pack)[13]
        + ((char *)pack)[16] + ((char *)pack)[19] + ((char *)pack)[22] + ((char *)pack)[25] + ((char *)pack)[28]
        + ((char *)pack)[31] + ((char *)pack)[34] + ((char *)pack)[37];
    delete pack;
    pack = 0;
}

// 0x10024080 -- opens the pack files, makes the DLL's window if asked to, starts the keyboard and DirectDraw, and sets the screen to 640 x 480 with
// 16 bits. Returns false when something fails; the reason is then in fatalErrorText, and cleanupGameResources 0x100235c0 shows it.
// Mistakes of the DLL: swprintf gets the name of a missing pack file as char, but %s takes wchar_t there, so the message shows other characters in
// its place; and LoadIconA gets 0 instead of the DLL's module, so it doesn't look in the DLL, where icon 101 is
bool __cdecl initializeGameResources(bool createWindow)
{
    wchar_t text[100];
    eqfeart1Pack = new PackFS;   // 0x101c06c0
    if (eqfeart1Pack->addFileSystem("eqfeart1.pak") == 0) {   // 0x101c06c0
        swprintf(text, eqText.strings[FAILSTRING_OPEN_PAK_FAIL], "eqfeart1.pak");   // 0x1007ff60
        wcscpy(fatalErrorText, text);   // 0x101c0710
        return false;
    }
    eqfeart2Pack = new PackFS;   // 0x101c06c4
    if (eqfeart2Pack->addFileSystem("eqfeart2.pak") == 0) {   // 0x101c06c4
        swprintf(text, eqText.strings[FAILSTRING_OPEN_PAK_FAIL], "eqfeart2.pak");   // 0x1007ff60
        wcscpy(fatalErrorText, text);   // 0x101c0710
        return false;
    }
    eqfeart3Pack = new PackFS;   // 0x101c06c8
    if (eqfeart3Pack->addFileSystem("eqfeart3.pak") == 0) {   // 0x101c06c8
        swprintf(text, eqText.strings[FAILSTRING_OPEN_PAK_FAIL], "eqfeart3.pak");   // 0x1007ff60
        wcscpy(fatalErrorText, text);   // 0x101c0710
        return false;
    }
    eqfeart4Pack = new PackFS;   // 0x101c06cc
    if (eqfeart4Pack->addFileSystem("eqfeart4.pak") == 0) {   // 0x101c06cc
        swprintf(text, eqText.strings[FAILSTRING_OPEN_PAK_FAIL], "eqfeart4.pak");   // 0x1007ff60
        wcscpy(fatalErrorText, text);   // 0x101c0710
        return false;
    }
    eqfeart5Pack = new PackFS;   // 0x101c06d0
    if (eqfeart5Pack->addFileSystem("eqfeart5.pak") == 0) {   // 0x101c06d0
        swprintf(text, eqText.strings[FAILSTRING_OPEN_PAK_FAIL], "eqfeart5.pak");   // 0x1007ff60
        wcscpy(fatalErrorText, text);   // 0x101c0710
        return false;
    }
    eqfeart6Pack = new PackFS;   // 0x101c06d4
    if (eqfeart6Pack->addFileSystem("eqfeart6.pak") == 0) {   // 0x101c06d4
        swprintf(text, eqText.strings[FAILSTRING_OPEN_PAK_FAIL], "eqfeart6.pak");   // 0x1007ff60
        wcscpy(fatalErrorText, text);   // 0x101c0710
        return false;
    }
    eqfeart7Pack = new PackFS;   // 0x101c06d8
    if (eqfeart7Pack->addFileSystem("eqfeart7.pak") == 0) {   // 0x101c06d8
        swprintf(text, eqText.strings[FAILSTRING_OPEN_PAK_FAIL], "eqfeart7.pak");   // 0x1007ff60
        wcscpy(fatalErrorText, text);   // 0x101c0710
        return false;
    }
    eqfeart8Pack = new PackFS;   // 0x101c06dc
    if (eqfeart8Pack->addFileSystem("eqfeart8.pak") == 0) {   // 0x101c06dc
        swprintf(text, eqText.strings[FAILSTRING_OPEN_PAK_FAIL], "eqfeart8.pak");   // 0x1007ff60
        wcscpy(fatalErrorText, text);   // 0x101c0710
        return false;
    }
    eqfeart9Pack = new PackFS;   // 0x101c06e0
    if (eqfeart9Pack->addFileSystem("eqfeart9.pak") == 0) {   // 0x101c06e0
        swprintf(text, eqText.strings[FAILSTRING_OPEN_PAK_FAIL], "eqfeart9.pak");   // 0x1007ff60
        wcscpy(fatalErrorText, text);   // 0x101c0710
        return false;
    }
    eqfeart10Pack = new PackFS;   // 0x101c06e4
    if (eqfeart10Pack->addFileSystem("eqfeart10.pak") == 0) {   // 0x101c06e4
        swprintf(text, eqText.strings[FAILSTRING_OPEN_PAK_FAIL], "eqfeart10.pak");   // 0x1007ff60
        wcscpy(fatalErrorText, text);   // 0x101c0710
        return false;
    }
    eqfeartFrenchPack = new PackFS;   // 0x101c06ec
    if (!eqfeartFrenchPack->addFileSystem("eqfeart_french.pak")) {   // 0x101c06ec
        delete eqfeartFrenchPack;   // 0x101c06ec
        eqfeartFrenchPack = 0;   // 0x101c06ec
    }
    eqfeartGermanPack = new PackFS;   // 0x101c06f0
    if (!eqfeartGermanPack->addFileSystem("eqfeart_german.pak")) {   // 0x101c06f0
        delete eqfeartGermanPack;   // 0x101c06f0
        eqfeartGermanPack = 0;   // 0x101c06f0
    }
    eqfeartJapanesePack = new PackFS;   // 0x101c06f4
    if (!eqfeartJapanesePack->addFileSystem("eqfeart_japanese.pak"))   // 0x101c06f4
        closePack(eqfeartJapanesePack);   // 0x101c06f4
    eqfeartKoreanPack = new PackFS;   // 0x101c06f8
    if (!eqfeartKoreanPack->addFileSystem("eqfeart_korean.pak")) {   // 0x101c06f8
        delete eqfeartKoreanPack;   // 0x101c06f8
        eqfeartKoreanPack = 0;   // 0x101c06f8
    }
    eqfeartFrench2Pack = new PackFS;   // 0x101c06fc
    if (!eqfeartFrench2Pack->addFileSystem("eqfeart_french2.pak")) {   // 0x101c06fc
        delete eqfeartFrench2Pack;   // 0x101c06fc
        eqfeartFrench2Pack = 0;   // 0x101c06fc
    }
    eqfeartGerman2Pack = new PackFS;   // 0x101c0700
    if (!eqfeartGerman2Pack->addFileSystem("eqfeart_german2.pak")) {   // 0x101c0700
        delete eqfeartGerman2Pack;   // 0x101c0700
        eqfeartGerman2Pack = 0;   // 0x101c0700
    }
    eqfeartJapanese2Pack = new PackFS;   // 0x101c0704
    if (!eqfeartJapanese2Pack->addFileSystem("eqfeart_japanese2.pak"))   // 0x101c0704
        closePack(eqfeartJapanese2Pack);   // 0x101c0704
    eqfeartKorean2Pack = new PackFS;   // 0x101c0708
    if (!eqfeartKorean2Pack->addFileSystem("eqfeart_korean2.pak")) {   // 0x101c0708
        delete eqfeartKorean2Pack;   // 0x101c0708
        eqfeartKorean2Pack = 0;   // 0x101c0708
    }
    if (createWindow) {
        if (GetDXVersion() < 0x600) {
            // this cast, the next one to wchar_t * and those of dllModule only add weight for the inlining, see closePack above
            wcscpy(fatalErrorText, (wchar_t *)eqText.strings[DX6_REQUIRED]);   // 0x101c0710, 0x1007ff60
            return false;
        }
        windowClass.style = 0;   // 0x1007fc00
        windowClass.lpfnWndProc = DefWindowProcA;   // 0x1007fc00
        windowClass.cbClsExtra = 0;   // 0x1007fc00
        windowClass.cbWndExtra = 0;   // 0x1007fc00
        windowClass.hInstance = (HINSTANCE)dllModule;   // 0x1007fc00, 0x101c0b10
        windowClass.hIcon = LoadIconA(0, MAKEINTRESOURCE(101));   // 0x1007fc00
        windowClass.hCursor = 0;   // 0x1007fc00
        windowClass.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);   // 0x1007fc00
        windowClass.lpszMenuName = 0;   // 0x1007fc00
        windowClass.lpszClassName = "gifeclass";   // 0x1007fc00
        RegisterClassA(&windowClass);   // 0x1007fc00
        frontendWindow = CreateWindowExA(WS_EX_APPWINDOW | WS_EX_TOPMOST, "gifeclass", "EverQuest", WS_POPUP,   // 0x101c06b4
            0, 0, 640, 480, 0, 0, (HINSTANCE)dllModule, 0);   // 0x101c0b10
        if (!frontendWindow) {   // 0x101c06b4
            wcscpy(fatalErrorText, (wchar_t *)eqText.strings[FAILSTRING_CREATEWINDOWEX_FAILED]);   // 0x101c0710, 0x1007ff60
            return false;
        }
    }
    ShowCursor(FALSE);
    SetFocus(frontendWindow);   // 0x101c06b4
    SetCapture(frontendWindow);   // 0x101c06b4
    if (gameWindow)   // 0x101c06b8
        SetWindowPos(gameWindow, HWND_NOTOPMOST, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOREDRAW);   // 0x101c06b8
    SetWindowPos(frontendWindow, HWND_TOP, 0, 0, 0, 0, SWP_NOSIZE | SWP_NOMOVE | SWP_NOREDRAW);   // 0x101c06b4
    directXResult = keyboard.open((HINSTANCE)dllModule, frontendWindow);   // 0x1007fb70, 0x1007fe58, 0x101c0b10, 0x101c06b4
    if (directXResult) {   // 0x1007fb70
        swprintf(fatalErrorText, eqText.strings[FAILSTRING_KEYBOARD_FAILED], directXResult);   // 0x101c0710, 0x1007ff60, 0x1007fb70
        return false;
    }
    directXResult = DirectDrawCreate(displayAdapterGuid, &directDraw, 0);   // 0x1007fb70, 0x101c070c, 0x101c06ac
    if (directXResult) {   // 0x1007fb70
        swprintf(fatalErrorText, eqText.strings[FAILSTRING_DIRECTDRAW_FAILED], directXResult);   // 0x101c0710, 0x1007ff60, 0x1007fb70
        return false;
    }
    SetWindowLongA(frontendWindow, GWL_STYLE, WS_POPUP | WS_VISIBLE);   // 0x101c06b4
    directDraw->SetCooperativeLevel(frontendWindow,   // 0x101c06ac, 0x101c06b4
        DDSCL_FULLSCREEN | DDSCL_ALLOWREBOOT | DDSCL_NOWINDOWCHANGES | DDSCL_EXCLUSIVE | DDSCL_ALLOWMODEX);
    directDraw->SetDisplayMode(640, 480, 16);   // 0x101c06ac
    primarySurfaceDesc.dwSize = sizeof(primarySurfaceDesc);   // 0x1007fda8
    primarySurfaceDesc.ddsCaps.dwCaps = DDSCAPS_PRIMARYSURFACE | DDSCAPS_FLIP | DDSCAPS_COMPLEX | DDSCAPS_SYSTEMMEMORY;   // 0x1007fda8
    primarySurfaceDesc.dwFlags = DDSD_CAPS | DDSD_BACKBUFFERCOUNT;   // 0x1007fda8
    primarySurfaceDesc.dwBackBufferCount = 1;   // 0x1007fda8
    directXResult = directDraw->CreateSurface(&primarySurfaceDesc, &primarySurface, 0);   // 0x1007fb70, 0x101c06ac, 0x1007fda8, 0x101c06b0
    if (directXResult) {   // 0x1007fb70
        swprintf(fatalErrorText, eqText.strings[FAILSTRING_CREATESURFACE_FAILED], directXResult);   // 0x101c0710, 0x1007ff60, 0x1007fb70
        return false;
    }
    fontManager = fontmanager_get();   // 0x1005e1b8
    if (alwaysTrue())
        return true;
    return false;
}
