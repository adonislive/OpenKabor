
// 0x00555c4a UTF8_chricmp (PPC; our earlier file name UTF8_compareChars)
// Source shape: the sixth byte's test has the same pointer-increment form as the first five.

extern "C" int __cdecl UTF8_charSize(char* s);  // 0x00555a2a

extern "C" int __cdecl UTF8_chricmp(char* s1, char* s2)   // 0x00555c4a
{
    int diff;
    if ((s1[0] & 0x80) == 0) {
        diff = ((s1[0] ^ s2[0]) & 0xDF) != 0;
        goto end;
    }
    {
        int size1 = UTF8_charSize(s1);   // 0x00555a2a
        int size2 = UTF8_charSize(s2);   // 0x00555a2a
        diff = (size1 != size2);
        diff |= (*s1++ != *s2++);
        if (size1 > 1) diff |= (*s1++ != *s2++);
        if (size1 > 2) diff |= (*s1++ != *s2++);
        if (size1 > 3) diff |= (*s1++ != *s2++);
        if (size1 > 4) diff |= (*s1++ != *s2++);
        if (size1 > 5) diff |= (*s1++ != *s2++);
    }
end:
    return diff;
}
