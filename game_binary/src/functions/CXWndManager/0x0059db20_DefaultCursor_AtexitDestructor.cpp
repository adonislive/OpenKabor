extern char g_0x00809f6c;
// 0x0059db20 DefaultCursor_AtexitDestructor: destroys g_DefaultCursor (~CTextureAnimation 0x00595ae0) once, by mask 1 of the flag byte g_0x00809f6c

#pragma optimize("t", on)


#include "CTextureAnimation.h"   // the real dtor ??1CTextureAnimation@@UAE@XZ 0x00595ae0
extern "C" CTextureAnimation g_DefaultCursor;   // 0x00809f70; the cursor animation (CXWndManager_data.cpp)
void DefaultCursor_AtexitDestructor()   // 0x0059db20
{
    if ((g_0x00809f6c & 1) == 0) {
        g_0x00809f6c |= 1;
        g_DefaultCursor.CTextureAnimation::~CTextureAnimation(); // 0x00809f70; 0x00595ae0
    }
}
