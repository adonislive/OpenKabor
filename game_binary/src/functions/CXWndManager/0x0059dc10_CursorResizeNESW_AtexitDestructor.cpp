extern char g_0x00809f6c;
// 0x0059dc10 CursorResizeNESW_AtexitDestructor: destroys g_CursorResizeNESW (~CTextureAnimation 0x00595ae0) once, by mask 8 of the flag byte g_0x00809f6c
#pragma optimize("t", on)


#include "CTextureAnimation.h"   // the real dtor ??1CTextureAnimation@@UAE@XZ 0x00595ae0
extern "C" CTextureAnimation g_CursorResizeNESW;   // 0x00809e80; the cursor animation (CXWndManager_data.cpp)
void CursorResizeNESW_AtexitDestructor()   // 0x0059dc10
{
    if ((g_0x00809f6c & 8) == 0) {
        g_0x00809f6c |= 8;
        g_CursorResizeNESW.CTextureAnimation::~CTextureAnimation(); // 0x00809e80; 0x00595ae0
    }
}
