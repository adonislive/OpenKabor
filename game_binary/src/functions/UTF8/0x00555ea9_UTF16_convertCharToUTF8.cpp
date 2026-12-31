
// 0x00555ea9 UTF16_convertCharToUTF8 (Mac, PPC)
// C linkage, so callers' own declarations may differ: UTF8_strupr 0x0055605b's, UTF8_strlwr 0x005560ad's and
// EQUtil_FormatCharacterName 0x00522341's are (int, char*, int).
extern "C" int __cdecl UTF16_convertCharToUTF8(unsigned short c, char* buf, int bufSize)   // 0x00555ea9
{
    int result = 0;

    if (c <= 0x80) {
        if (bufSize >= 1) {
            buf[0] = (unsigned char)c;
            result = 1;
        }
    } else if (c <= 0x7FF) {
        if (bufSize >= 2) {
            buf[0] = (unsigned char)(((c >> 6) & 0x1F) - 0x40);
            buf[1] = (unsigned char)((c & 0x3F) + 0x80);
            result = 2;
        }
    } else {
        if (bufSize >= 3) {
            buf[0] = (unsigned char)(((c >> 12) & 0x0F) - 0x20);
            buf[1] = (unsigned char)(((c >> 6) & 0x3F) + 0x80);
            buf[2] = (unsigned char)((c & 0x3F) + 0x80);
            result = 3;
        }
    }

    return result;
}
