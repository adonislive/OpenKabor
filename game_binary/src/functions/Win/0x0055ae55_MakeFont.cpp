
// 0x0055ae55 MakeFont

#include <string.h>  // memset (the real C runtime header)
extern "C" char g_0x00807e10[];   // 0x00807e10, its own symbol
extern "C" char g_0x00807e20[];   // 0x00807e20, its own symbol
extern "C" char g_0x00807e2c[];   // 0x00807e2c, its own symbol
extern char g_0x00807e08;   // 0x00807e08 (the block; uses below at offsets into it)
extern "C" char string_ERRORUNABLETOCREATEFONTFOR[];   // 0x006263c8
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

extern "C" __declspec(dllimport) int __stdcall lstrcpyA(char*, const char*);  // 0x005e3170 lstrcpyA
extern "C" __declspec(dllimport) int __stdcall CreateFontIndirectA(void*);  // 0x005e300c CreateFontIndirectA

int __cdecl MakeFont(long fontSize, long fontWeight, char* fontFaceName)   // 0x0055ae55
{
    memset((void*)g_0x00807e10, 0, 0x3c);  // 0x005c6810; 0x00807e10
    *(int*)g_0x00807e10 = fontSize;   // 0x00807e10
    *(int*)g_0x00807e20 = fontWeight;   // 0x00807e20
    *(char*)((char*)&g_0x00807e08 + 34) = 3;   // 0x00807e2a
    *(char*)((char*)&g_0x00807e08 + 31) = 1;   // 0x00807e27
    lstrcpyA((char*)g_0x00807e2c, fontFaceName); // 0x005e3170; 0x00807e2c
    int result = CreateFontIndirectA((void*)g_0x00807e10); // 0x005e300c; 0x00807e10
    if (result == 0) {
        fdebug(string_ERRORUNABLETOCREATEFONTFOR, fontFaceName, fontSize, fontWeight);   // 0x00564b10; 0x006263c8
    }
    return result;
}
