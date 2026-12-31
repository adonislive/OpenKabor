extern char g_0x00809f6c;
// 0x0059dc60 CursorResizeNS_AtexitDestructor: destroys g_CursorResizeNS (~CTextureAnimation 0x00595ae0) once, by mask 0x10 of the flag byte g_0x00809f6c
#pragma optimize("t", on)


#include "CTextureAnimation.h"   // the real dtor ??1CTextureAnimation@@UAE@XZ 0x00595ae0
extern "C" CTextureAnimation g_CursorResizeNS;   // 0x00809e30; the cursor animation (CXWndManager_data.cpp)
void CursorResizeNS_AtexitDestructor()   // 0x0059dc60
{
    if ((g_0x00809f6c & 0x10) == 0) {
        g_0x00809f6c |= 0x10;
        g_CursorResizeNS.CTextureAnimation::~CTextureAnimation(); // 0x00809e30; 0x00595ae0
    }
}
