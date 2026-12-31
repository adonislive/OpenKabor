extern char g_0x00809f6c;
// 0x0059db70 CursorDrag_AtexitDestructor: destroys g_CursorDrag (~CTextureAnimation 0x00595ae0) once, by mask 2 of the flag byte g_0x00809f6c
#pragma optimize("t", on)


#include "CTextureAnimation.h"   // the real dtor ??1CTextureAnimation@@UAE@XZ 0x00595ae0
extern "C" CTextureAnimation g_CursorDrag;   // 0x00809f20; the cursor animation (CXWndManager_data.cpp)
void CursorDrag_AtexitDestructor()   // 0x0059db70
{
    if ((g_0x00809f6c & 2) == 0) {
        g_0x00809f6c |= 2;
        g_CursorDrag.CTextureAnimation::~CTextureAnimation(); // 0x00809f20; 0x00595ae0
    }
}
