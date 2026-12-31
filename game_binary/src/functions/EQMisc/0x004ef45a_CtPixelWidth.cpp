
// 0x004ef45a CtPixelWidth

#include <string.h>  // strlen (the real C runtime header)
extern "C" int g_0x0080944c;  // font width table pointer

// 0x004ef45a
int CtPixelWidth(char* str)   // 0x004ef45a (was extern "C" g_0x004ef45a, now the Mac / PPC name, C++ linkage)
{
    int total = 0;
    int len = strlen(str);  // 0x005c69d0
    for (int i = 0; i < len; i++) {
        total += ((int*)(*(int*)&g_0x0080944c))[(signed char)str[i]];
    }
    return total;
}
