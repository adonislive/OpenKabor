// 0x005560ad UTF8_strlwr
int __cdecl UTF8_convertCharToUTF16(char* utf8, unsigned short* utf16);   // definer's C++ declaration; 0x00555e08
extern "C" unsigned short __cdecl towlower(unsigned short);  // 0x005ca4c1 _towlower (the library_names.h prototype, wchar_t = unsigned short)
extern "C" int __cdecl UTF16_convertCharToUTF8(int c, char* dst, int remaining);   // 0x00555ea9
#pragma optimize("y", off)
extern "C" void __cdecl UTF8_strlwr(char* src, char* dst, int maxLen) {   // 0x005560ad
    int totalWritten = 0;
    while(*src) {
        int wideChar;
        int srcBytes = UTF8_convertCharToUTF16(src, (unsigned short*)(&wideChar));   // 0x00555e08
        wideChar = ((int (__cdecl*)(int))towlower)(wideChar);  // 0x005ca4c1; the stand-in's int (int) kept; cast kept on purpose (measured): without it the code differs
        int written = UTF16_convertCharToUTF8(wideChar, dst, maxLen - totalWritten - 1);   // 0x00555ea9
        if(!written) break;
        dst += written;
        totalWritten += written;
        src += srcBytes;
    }
    *dst = 0;
}
#pragma optimize("", on)
