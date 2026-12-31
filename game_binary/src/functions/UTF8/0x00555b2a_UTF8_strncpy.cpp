
// 0x00555b2a UTF8_strncpy (Mac, PPC)
// Source shape: a for loop, with the int-cast subtraction written out at each use.

extern "C" unsigned int __cdecl strlen(const char*);  // 0x005c69d0 _strlen (the library_names.h prototype)
extern "C" void* __cdecl memcpy(void*, const void*, int);

void* __cdecl UTF8_strncpy(char* dest, char* src, int maxLen)   // 0x00555b2a
{
    int len = strlen(src);  // 0x005c69d0
    if (len < maxLen) {
        memcpy(dest, src, len + 1);
    } else {
        unsigned char* p;
        for (p = (unsigned char*)(src + maxLen - 1); (*p & 0xC0) == 0x80; p--) {
        }
        memcpy(dest, src, (int)p - (int)src);
        *(char*)(((int)p - (int)src) + (int)dest) = 0;
    }
    return dest;
}
