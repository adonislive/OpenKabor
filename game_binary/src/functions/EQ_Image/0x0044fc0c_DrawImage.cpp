// COMPILE_FLAGS: /O1

extern "C" int* g_0x0079541c;  // imageTable[3002]

#include "EQ_Image.h"
// 0x0044fc0c DrawImage
void DrawImage(tagRECT* rect, int imageIndex)   // 0x0044fc0c (was extern "C" g_0x0044fc0c(int*, int), now C++ linkage)
{
    int defaultIdx = 0x1f4;
    if (imageIndex < 0 || imageIndex >= 0xbba) {
        imageIndex = defaultIdx;
    }
    if (((int*)&g_0x0079541c)[imageIndex] == 0) {
        imageIndex = defaultIdx;
    }
    EQ_Image* img = (EQ_Image*)((int*)&g_0x0079541c)[imageIndex];
    img->draw(rect, 1);   // 0x0044fc9b
}
