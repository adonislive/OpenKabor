#include "CDisplay.h"
#include "CXStr.h"

#include "CTimeLeftWnd.h"

// 0x00437e49
int CTimeLeftWnd::OnProcessFrame()   // 0x00437e49, vtable slot 43
{
    if (Active != 0)
    {
        int timer = g_pDisplay->GameTimeMs;
        int* pStartTime = &StartTime;
        int elapsed = timer - *pStartTime;

        if (elapsed >= 0x1f4)
        {
            *pStartTime = timer;

            int remaining = (EndTime - timer) / 1000;
            if (remaining < 0)
                remaining = 0;

            int hours = remaining / 3600;
            int minutes = remaining / 60 % 60;
            int seconds = remaining % 60;

            ((CXStr*)(&TimeStr))->PrintString("%d:%02d:%02d", hours, minutes, seconds); // 0x00578110; 0x005fe728

            if (hours >= 1 || minutes >= 30) {
                Color = (int)0xFF00FF00;
            } else if (minutes >= 1) {
                Color = (int)0xFFFFFF00;
            } else {
                Color = (int)0xFFFF0000;
            }
        }
    }
    return 0;
}
