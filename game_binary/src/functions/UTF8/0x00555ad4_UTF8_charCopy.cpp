
// 0x00555ad4 UTF8_charCopy (Mac, PPC; our earlier file name CopyUTF8Character)
// C linkage, so callers' own declarations may differ: CBookWnd::ProcessText 0x0040887f's is (char*, const char*).
extern "C" int __cdecl UTF8_charSize(char*);   // 0x00555a2a
extern "C" int __cdecl UTF8_charCopy(char* dest, char* src) {   // 0x00555ad4
    int len = UTF8_charSize(src);   // 0x00555a2a
    if (len) {
        int i = len;
        while (i--) { *dest++ = *src++; }
    }
    return len;
}
