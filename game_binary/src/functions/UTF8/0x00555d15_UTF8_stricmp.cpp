
// 0x00555d15 UTF8_stricmp (Mac, PPC)
// Source shape: diff is tested at the top of the loop (`while (diff == 0)`), so its 0 is read before the body and the
// xor ebx,ebx stays (`diff |= ...` then compiles to or ebx,eax). One return point with the inline compare
// (`diff |= (*s1 != *s2); break;`) gives the loop's end and the strings' end one epilogue.
extern "C" int __cdecl UTF8_chricmp(char* s1, char* s2);   // 0x00555c4a
extern "C" int __cdecl UTF8_charSize(char* s);   // 0x00555a2a

extern "C" int __cdecl UTF8_stricmp(char* s1, char* s2)   // 0x00555d15
{
    int diff = 0;
    while (diff == 0) {
        diff |= UTF8_chricmp(s1, s2);   // 0x00555c4a
        if (*s1 == 0 || *s2 == 0) {
            diff |= (*s1 != *s2);
            break;
        }
        s1 += UTF8_charSize(s1);   // 0x00555a2a
        s2 += UTF8_charSize(s2);   // 0x00555a2a
    }
    return diff;
}
