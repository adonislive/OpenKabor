
// 0x00555db4 UTF8_strnicmp
// for loop: entry test on i, body-top has diff check.

extern "C" int __cdecl UTF8_chricmp(char* s1, char* s2);  // 0x00555c4a
extern "C" int __cdecl UTF8_charSize(char* s);             // 0x00555a2a; UTF8_charSize

extern "C" int __cdecl UTF8_strnicmp(char* s1, char* s2, int n)   // 0x00555db4
{
    int diff = 0;
    int i;
    for (i = 0; i < n; i++) {
        if (diff != 0) break;
        diff = UTF8_chricmp(s1, s2);   // 0x00555c4a
        if (*s1 == 0) break;
        if (*s2 == 0) break;
        s1 += UTF8_charSize(s1);   // 0x00555a2a
        s2 += UTF8_charSize(s2);   // 0x00555a2a
    }
    return diff;
}
