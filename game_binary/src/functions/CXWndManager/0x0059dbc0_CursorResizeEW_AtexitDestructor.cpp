extern char g_0x00809f6c;
// 0x0059dbc0 CursorResizeEW_AtexitDestructor: destroys g_CursorResizeEW (~CTextureAnimation 0x00595ae0) once, by mask 4 of the flag byte g_0x00809f6c
#pragma optimize("t", on)


#include "CTextureAnimation.h"   // the real dtor ??1CTextureAnimation@@UAE@XZ 0x00595ae0
extern "C" CTextureAnimation g_CursorResizeEW;   // 0x00809ed0; the cursor animation (CXWndManager_data.cpp)
void CursorResizeEW_AtexitDestructor()   // 0x0059dbc0
{
    if ((g_0x00809f6c & 4) == 0) {
        g_0x00809f6c |= 4;
        g_CursorResizeEW.CTextureAnimation::~CTextureAnimation(); // 0x00809ed0; 0x00595ae0
    }
}
