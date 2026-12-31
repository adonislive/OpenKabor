// 0x004a9756 CDisplay::LoadOverlay
// member function (ECX=this), 3 stack args (overlayName, bitmapFilename, active); only bitmapFilename used. RET 0xc.

#include <string.h>  // strcmp, _stricmp (the real C runtime header)
#include <stdlib.h>  // exit (the real C runtime header)
#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // t3dDefineBMInfo, t3dOverlayOpen
extern "C" char strings_ERRORFailedToOpenEx[];   // 0x00604d10
extern char strings_Bmaster1Bmp[];   // 0x00600f9c
extern char strings_EqploadBmp[];   // 0x005ffee4
typedef int (__cdecl *DefineBMFn)(int dev, char* a, char* b, int info);
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
extern "C" __declspec(noreturn) void exit(int);  // 0x005c8e8b; exit (noreturn)



// 0x004a9756
int CDisplay::LoadOverlay(char* overlayName, char* bitmapFilename, int active)
{
    char* fn = bitmapFilename;

    if (World == 0 || DirectDrawInitialized == 0)
        return 0;

    if (strcmp(fn, "DragItem04.bmp") == 0) {  // 0x005c6940; DragItem04.bmp; 0x005fecb4
        LastBMInfo = t3dDefineBMInfo(World, fn, fn, BmpWad[1]);   // 0x007f9938
        if (LastBMInfo == 0) { fdebug(strings_ERRORFailedToOpenEx + 60, fn); exit(1); }  // 0x00564b10; 0x005c8e8b; 0x00604d4c
    }
    else if (_stricmp(fn, "eqkload.bmp") == 0) {  // 0x005ca3d0; eqkload.bmp; 0x005ffec0
        LastBMInfo = t3dDefineBMInfo(World, fn, fn, BmpWad[3]);   // 0x007f9938
        if (LastBMInfo == 0) { fdebug(strings_ERRORFailedToOpenEx + 60, fn); exit(1); }  // 0x00564b10; 0x005c8e8b; 0x00604d4c
    }
    else if (_stricmp(fn, "eqvload.bmp") == 0) {  // 0x005ca3d0; eqvload.bmp; 0x005ffecc
        LastBMInfo = t3dDefineBMInfo(World, fn, fn, BmpWad[4]);   // 0x007f9938
        if (LastBMInfo == 0) { fdebug(strings_ERRORFailedToOpenEx + 60, fn); exit(1); }  // 0x00564b10; 0x005c8e8b; 0x00604d4c
    }
    else if (_stricmp(fn, "eqlload.bmp") == 0) {  // 0x005ca3d0; eqlload.bmp; 0x005ffed8
        DefineBMFn pfn = t3dDefineBMInfo;   // 0x007f9938
        LastBMInfo = pfn(World, fn, fn, BmpWad[6]);
        if (LastBMInfo == 0) {
            LastBMInfo = pfn(World, fn, fn, BmpWad[5]);
            if (LastBMInfo == 0) fdebug(strings_ERRORFailedToOpenEx + 32, fn);   // 0x00564b10; 0x00604d30
        }
    }
    else if (_stricmp(fn, strings_EqploadBmp) == 0) {  // 0x005ca3d0; eqpload.bmp; 0x005ffee4
        LastBMInfo = t3dDefineBMInfo(World, fn, fn, BmpWad[7]);   // 0x007f9938
        if (LastBMInfo == 0) fdebug(strings_ERRORFailedToOpenEx + 32, fn);   // 0x00564b10; 0x00604d30
    }
    else if (_stricmp(fn, "ccreate1b.bmp") == 0) {  // 0x005ca3d0; ccreate1b.bmp; 0x005feb50
        LastBMInfo = t3dDefineBMInfo(World, fn, fn, BmpWad[2]);   // 0x007f9938
        if (LastBMInfo == 0) { fdebug(strings_ERRORFailedToOpenEx + 60, fn); exit(1); }  // 0x00564b10; 0x005c8e8b; 0x00604d4c
    }
    else if (_stricmp(fn, "ccreate2dialoga.bmp") == 0) {  // 0x005ca3d0; ccreate2dialoga.bmp; 0x005febf8
        LastBMInfo = t3dDefineBMInfo(World, fn, fn, BmpWad[2]);   // 0x007f9938
        if (LastBMInfo == 0) { fdebug(strings_ERRORFailedToOpenEx + 60, fn); exit(1); }  // 0x00564b10; 0x005c8e8b; 0x00604d4c
    }
    else if (_stricmp(fn, "ccreate1l.bmp") == 0) {  // 0x005ca3d0; ccreate1l.bmp; 0x005feb60
        LastBMInfo = t3dDefineBMInfo(World, fn, fn, BmpWad[5]);   // 0x007f9938
        if (LastBMInfo == 0) { fdebug(strings_ERRORFailedToOpenEx + 60, fn); exit(1); }  // 0x00564b10; 0x005c8e8b; 0x00604d4c
    }
    else if (_stricmp(fn, "ccreate2dialogl.bmp") == 0) {  // 0x005ca3d0; ccreate2dialogl.bmp; 0x005fec0c
        LastBMInfo = t3dDefineBMInfo(World, fn, fn, BmpWad[5]);   // 0x007f9938
        if (LastBMInfo == 0) { fdebug(strings_ERRORFailedToOpenEx + 60, fn); exit(1); }  // 0x00564b10; 0x005c8e8b; 0x00604d4c
    }
    else if (_stricmp(fn, "locnewb.bmp") == 0) {  // 0x005ca3d0; locnewb.bmp; 0x005fec3c
        LastBMInfo = t3dDefineBMInfo(World, fn, fn, BmpWad[2]);   // 0x007f9938
        if (LastBMInfo == 0) { fdebug(strings_ERRORFailedToOpenEx + 60, fn); exit(1); }  // 0x00564b10; 0x005c8e8b; 0x00604d4c
    }
    else if (_stricmp(fn, "locnewr.bmp") == 0) {  // 0x005ca3d0; locnewr.bmp; 0x005fec6c
        LastBMInfo = t3dDefineBMInfo(World, fn, fn, BmpWad[2]);   // 0x007f9938
        if (LastBMInfo == 0) { fdebug(strings_ERRORFailedToOpenEx + 60, fn); exit(1); }  // 0x00564b10; 0x005c8e8b; 0x00604d4c
    }
    else if (_stricmp(fn, "locnewy.bmp") == 0) {  // 0x005ca3d0; locnewy.bmp; 0x005fec54
        LastBMInfo = t3dDefineBMInfo(World, fn, fn, BmpWad[2]);   // 0x007f9938
        if (LastBMInfo == 0) { fdebug(strings_ERRORFailedToOpenEx + 60, fn); exit(1); }  // 0x00564b10; 0x005c8e8b; 0x00604d4c
    }
    else if (_stricmp(fn, strings_Bmaster1Bmp) == 0) {  // 0x005ca3d0; bmaster1.bmp; 0x00600f9c
        LastBMInfo = t3dDefineBMInfo(World, fn, fn, BmpWad[6]);   // 0x007f9938
        if (LastBMInfo == 0) fdebug(strings_ERRORFailedToOpenEx + 32, fn);   // 0x00564b10; 0x00604d30
    }
    else {
        DefineBMFn pfn = t3dDefineBMInfo;   // 0x007f9938
        if (BmpWad[2] != 0 &&
            (_stricmp(fn, strings_Bmaster1Bmp + 28) == 0 ||  // 0x005ca3d0; main2.bmp; 0x00600fb8
             _stricmp(fn, strings_Bmaster1Bmp + 16) == 0 ||  // 0x005ca3d0; main3.bmp; 0x00600fac
             _stricmp(fn, "optionscr1.bmp") == 0)) {  // 0x005ca3d0; optionscr1.bmp; 0x00600eec
            LastBMInfo = pfn(World, fn, fn, BmpWad[2]);
            if (LastBMInfo != 0) goto open;
        }
        LastBMInfo = pfn(World, fn, fn, BmpWad[0]);
        if (LastBMInfo == 0) { fdebug(strings_ERRORFailedToOpenEx + 60, fn); exit(1); }  // 0x00564b10; 0x005c8e8b; 0x00604d4c
    }

open:
    {
        int r = t3dOverlayOpen(World, *(int*)LastBMInfo, 1);   // 0x007f9a94
        if (r != 0) return r;
    }
    fdebug(strings_ERRORFailedToOpenEx, fn);   // 0x00564b10; 0x00604d10
    exit(1);  // 0x005c8e8b
    return 0;
}
