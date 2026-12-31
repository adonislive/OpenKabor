
// 0x00555d60 UTF8_strncmp (Mac, PPC; our earlier file name compareUTF8StringsLimited)
// The same code as UTF8_strnicmp 0x00555db4; only the inner call differs.

extern "C" int __cdecl UTF8_chrcmp(char* s1, char* s2);  // 0x00555b80
extern "C" int __cdecl UTF8_charSize(char* s);             // 0x00555a2a; UTF8_charSize

extern "C" int __cdecl UTF8_strncmp(char* s1, char* s2, int n)   // 0x00555d60
{
    int diff = 0;
    int i;
    for (i = 0; i < n; i++) {
        if (diff != 0) break;
        diff = UTF8_chrcmp(s1, s2);   // 0x00555b80
        if (*s1 == 0) break;
        if (*s2 == 0) break;
        s1 += UTF8_charSize(s1);   // 0x00555a2a
        s2 += UTF8_charSize(s2);   // 0x00555a2a
    }
    return diff;
}
