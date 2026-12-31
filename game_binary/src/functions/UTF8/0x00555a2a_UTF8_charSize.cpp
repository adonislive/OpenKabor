
// 0x00555a2a UTF8_charSize (Mac, PPC)
// cdecl, 1 arg. ASCII returns 1, else lookup table with MOVSX.
// SHR EAX,2 then AND EAX,0xf = (c>>2)&0xf
// MOVSX from byte ptr [table + EAX]
extern "C" signed char g_0x00624528[];

extern "C" int __cdecl UTF8_charSize(char* p)   // 0x00555a2a
{
    unsigned char c = *p;
    if (!(c & 0x80))
        return 1;
    return g_0x00624528[(c >> 2) & 0xf];
}
