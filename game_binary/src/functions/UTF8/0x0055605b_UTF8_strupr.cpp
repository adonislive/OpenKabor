// 0x0055605b UTF8_strupr (Mac, PPC; our earlier name EQUtil_FormatCharNameToUppercase): upper-cases a UTF8 string; the pair of UTF8_strlwr 0x005560ad
int __cdecl UTF8_convertCharToUTF16(char* utf8, unsigned short* utf16);   // definer's C++ declaration; 0x00555e08
extern "C" unsigned short __cdecl towupper(unsigned short);  // 0x005c77a2 _towupper (the library_names.h prototype, wchar_t = unsigned short)
extern "C" int __cdecl UTF16_convertCharToUTF8(int, char*, int);   // 0x00555ea9
#pragma optimize("y", off)
extern "C" void __cdecl UTF8_strupr(char* src, char* dest, int bufSize) {   // 0x0055605b
    char* s = src;
    int destLen = 0;
    while(*s) {
        int srcSz = UTF8_convertCharToUTF16(s, (unsigned short*)&src);   // 0x00555e08
        src = (char*)((int (__cdecl*)(int))towupper)((int)src);  // 0x005c77a2; the stand-in's int (int) kept; cast kept on purpose (measured): without it the code differs
        int destSz = UTF16_convertCharToUTF8((int)src, dest, bufSize - destLen - 1);   // 0x00555ea9
        if(!destSz) break;
        dest += destSz;
        destLen += destSz;
        s += srcSz;
    }
    *dest = 0;
}
#pragma optimize("", on)
