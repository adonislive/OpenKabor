#include <stdio.h>  // fclose, fopen, sprintf (the real C runtime header)
#include "EQGfx_Dx8.h"   // t3dScreenCapture


// 0x004aa6d1 CaptureScreenshot
#pragma optimize("y", off)
void __cdecl CaptureScreenshot()   // 0x004aa6d1
{
    char buf[80];
    int n = 0;
    sprintf(buf, "EQ%06d.bmp", n);  // 0x005c5f6c; 0x00604d84
    do {
        int f = ((int)fopen(buf, "rb"));  // 0x005c7486; 0x005fd168
        if (!f)
            break;
        fclose((FILE *)(f));  // 0x005c72c1
        n++;
        sprintf(buf, "EQ%06d.bmp", n);  // 0x005c5f6c; 0x00604d84
    } while (1);
    t3dScreenCapture(buf);   // 0x007f9ab0
}
#pragma optimize("", on)
