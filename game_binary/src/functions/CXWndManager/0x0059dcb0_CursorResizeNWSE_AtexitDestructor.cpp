extern char g_0x00809f6c;
// 0x0059dcb0 CursorResizeNWSE_AtexitDestructor: destroys g_CursorResizeNWSE (~CTextureAnimation 0x00595ae0) once, by mask 0x20 of the flag byte g_0x00809f6c
#pragma optimize("t", on)


#include "CTextureAnimation.h"   // the real dtor ??1CTextureAnimation@@UAE@XZ 0x00595ae0
extern "C" CTextureAnimation g_CursorResizeNWSE;   // 0x00809de0; the cursor animation (CXWndManager_data.cpp)
void CursorResizeNWSE_AtexitDestructor()   // 0x0059dcb0
{
    if ((g_0x00809f6c & 0x20) == 0) {
        g_0x00809f6c |= 0x20;
        g_CursorResizeNWSE.CTextureAnimation::~CTextureAnimation(); // 0x00809de0; 0x00595ae0
    }
}
