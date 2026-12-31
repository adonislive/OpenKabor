#include <stdlib.h>
#include <wchar.h>
#include "DllMain.h"
#include "Comms.h"
#include "FilePath.h"
#include "LocalizedText.h"
#include "PackFS.h"
#include "Fonts.h"

// the body of 0x10023560, an inline function in the DLL too: it isn't expanded below, but it changes how many of the pack calls are.
// For the link: this object gets its own copy of it; 0x10023560's file has it inline too, so the linker merges them
inline void __cdecl cleanupGraphicsAndWindow(bool destroyWindow)
{
    if (primarySurface)   // 0x101c06b0
        primarySurface->Release();   // 0x101c06b0
    if (directDraw) {   // 0x101c06ac
        directDraw->SetCooperativeLevel(frontendWindow, DDSCL_NORMAL);   // 0x101c06ac, 0x101c06b4
        directDraw->Release();   // 0x101c06ac
    }
    keyboard.close();   // 0x1007fe58
    if (destroyWindow && frontendWindow)   // 0x101c06b4
        DestroyWindow(frontendWindow);   // 0x101c06b4
}

// 0x100235c0 -- closes the connection and the pack files, releases the screen and the keyboard, destroys the DLL's window if asked to, and writes
// eqfecfg.cfg. When there is an error text in fatalErrorText it shows that and ends the program
// The two ways of testing the packs give the same code but weigh differently, and that decides which calls are expanded: any 3 to 17
// tests with != 0 match. That the numbered packs have it and the language packs don't is a guess.
void __cdecl cleanupGameResources(bool destroyWindow)
{
    if (frontendWindow)   // 0x101c06b4
        SetWindowLongA(frontendWindow, GWL_WNDPROC, (LONG)DefWindowProcA);   // 0x101c06b4
    closeNetworkLibrary();
    gfx_end();
    if (eqfeart1Pack != 0) {   // 0x101c06c0
        eqfeart1Pack->removeFileSystem("eqfeart1.pak");   // 0x101c06c0
        delete eqfeart1Pack;   // 0x101c06c0
    }
    if (eqfeart2Pack != 0) {   // 0x101c06c4
        eqfeart2Pack->removeFileSystem("eqfeart2.pak");   // 0x101c06c4
        delete eqfeart2Pack;   // 0x101c06c4
    }
    if (eqfeart3Pack != 0) {   // 0x101c06c8
        eqfeart3Pack->removeFileSystem("eqfeart3.pak");   // 0x101c06c8
        delete eqfeart3Pack;   // 0x101c06c8
    }
    if (eqfeart4Pack != 0) {   // 0x101c06cc
        eqfeart4Pack->removeFileSystem("eqfeart4.pak");   // 0x101c06cc
        delete eqfeart4Pack;   // 0x101c06cc
    }
    if (eqfeart5Pack != 0) {   // 0x101c06d0
        eqfeart5Pack->removeFileSystem("eqfeart5.pak");   // 0x101c06d0
        delete eqfeart5Pack;   // 0x101c06d0
    }
    if (eqfeart6Pack != 0) {   // 0x101c06d4
        eqfeart6Pack->removeFileSystem("eqfeart6.pak");   // 0x101c06d4
        delete eqfeart6Pack;   // 0x101c06d4
    }
    if (eqfeart7Pack != 0) {   // 0x101c06d8
        eqfeart7Pack->removeFileSystem("eqfeart7.pak");   // 0x101c06d8
        delete eqfeart7Pack;   // 0x101c06d8
    }
    if (eqfeart8Pack != 0) {   // 0x101c06dc
        eqfeart8Pack->removeFileSystem("eqfeart8.pak");   // 0x101c06dc
        delete eqfeart8Pack;   // 0x101c06dc
    }
    if (eqfeart9Pack != 0) {   // 0x101c06e0
        eqfeart9Pack->removeFileSystem("eqfeart9.pak");   // 0x101c06e0
        delete eqfeart9Pack;   // 0x101c06e0
    }
    if (eqfeart10Pack != 0) {   // 0x101c06e4
        eqfeart10Pack->removeFileSystem("eqfeart10.pak");   // 0x101c06e4
        delete eqfeart10Pack;   // 0x101c06e4
    }
    if (eqfeart11Pack != 0) {   // 0x101c06e8
        eqfeart11Pack->removeFileSystem("eqfeart11.pak");   // 0x101c06e8
        delete eqfeart11Pack;   // 0x101c06e8
    }
    if (eqfeartFrenchPack) {   // 0x101c06ec
        eqfeartFrenchPack->removeFileSystem("eqfeart_french.pak");   // 0x101c06ec
        delete eqfeartFrenchPack;   // 0x101c06ec
    }
    if (eqfeartGermanPack) {   // 0x101c06f0
        eqfeartGermanPack->removeFileSystem("eqfeart_german.pak");   // 0x101c06f0
        delete eqfeartGermanPack;   // 0x101c06f0
    }
    if (eqfeartJapanesePack) {   // 0x101c06f4
        eqfeartJapanesePack->removeFileSystem("eqfeart_japanese.pak");   // 0x101c06f4
        delete eqfeartJapanesePack;   // 0x101c06f4
    }
    if (eqfeartKoreanPack) {   // 0x101c06f8
        eqfeartKoreanPack->removeFileSystem("eqfeart_korean.pak");   // 0x101c06f8
        delete eqfeartKoreanPack;   // 0x101c06f8
    }
    if (eqfeartFrench2Pack) {   // 0x101c06fc
        eqfeartFrench2Pack->removeFileSystem("eqfeart_french2.pak");   // 0x101c06fc
        delete eqfeartFrench2Pack;   // 0x101c06fc
    }
    if (eqfeartGerman2Pack) {   // 0x101c0700
        eqfeartGerman2Pack->removeFileSystem("eqfeart_german2.pak");   // 0x101c0700
        delete eqfeartGerman2Pack;   // 0x101c0700
    }
    if (eqfeartJapanese2Pack) {   // 0x101c0704
        eqfeartJapanese2Pack->removeFileSystem("eqfeart_japanese2.pak");   // 0x101c0704
        delete eqfeartJapanese2Pack;   // 0x101c0704
    }
    if (eqfeartKorean2Pack) {   // 0x101c0708
        eqfeartKorean2Pack->removeFileSystem("eqfeart_korean2.pak");   // 0x101c0708
        delete eqfeartKorean2Pack;   // 0x101c0708
    }
    cleanupGraphicsAndWindow(destroyWindow);
    getConfigFileReader(false, "eqfecfg.cfg");   // writes the file and frees the reader
    if (wcslen(fatalErrorText)) {   // 0x101c0710
        MessageBeep(MB_ICONHAND);
        MessageBoxW(0, fatalErrorText, eqText.strings[FAILSTRING_ERROR], MB_ICONHAND);   // 0x101c0710, 0x1007ff60
        exit(0);
    }
    fontmanager_destroy();
}
