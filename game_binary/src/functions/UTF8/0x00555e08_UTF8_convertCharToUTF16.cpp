
// 0x00555e08 UTF8_convertCharToUTF16
extern "C" int __cdecl UTF8_charSize(char* utf8);   // 0x00555a2a

int __cdecl UTF8_convertCharToUTF16(char* utf8, unsigned short* utf16)   // 0x00555e08
{
    int n;
    short s;
    unsigned char b;

    n = UTF8_charSize(utf8);   // 0x00555a2a
    if (n == 1) {
        s = (short)(char)*utf8;
    } else if (n == 2) {
        b = utf8[1];
        s = (short)((short)(char)(*utf8 & 0x1f) << 6);
        s = (short)(s + (short)(char)(b & 0x3f));
    } else if (n == 3) {
        s = (short)((short)(char)(*utf8 & 0xf) << 6);
        s = (short)(s + (short)(char)(utf8[1] & 0x3f));
        b = utf8[2];
        s = (short)(s << 6);
        s = (short)(s + (short)(char)(b & 0x3f));
    } else {
        return n;
    }
    *utf16 = s;
    return n;
}
