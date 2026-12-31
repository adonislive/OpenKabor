
// 0x00578250 CXStr::Find (Mac / PPC Find(char, int&))
// member function, 2 stack args (searchChar, positionOut), RET 8
// The same shape as 0x005781d0 CXStr::FindLast, with strchr 0x005c7cf0 for strrchr 0x005c7090

extern "C" char* __cdecl strchr(const char* s, int c);
extern "C" unsigned short * __cdecl wcschr(const unsigned short *, unsigned short);  // 0x005cb714 _wcschr (the library_names.h prototype, wchar_t = unsigned short)

struct RepFC_74 {
    int refcount;
    int field_4;
    int length;       // 0x8
    int type;         // 0xC: 0=ASCII, 1=Wide
    int field_10;
    char data[1];     // 0x14
};

#pragma optimize("t", on)
#include "CXStr.h"

bool CXStr::Find(char searchChar, int& positionOut)   // 0x00578250
{
    RepFC_74* r = (RepFC_74*)rep;
    if (r == 0) return 0;
    if (searchChar & 0x80) return 0;
    if (r->type == 0) {
        char* found = strchr((const char*)&r->data[0], searchChar);
        if (found) {
            positionOut = (int)(found - (char*)rep - 0x14);
            return 1;
        }
    }
    else if (r->type == 1) {
        short* found = ((short* (__cdecl*)(const short*, short))wcschr)((const short*)&r->data[0], (short)searchChar);  // 0x005cb714; the stand-in's short types kept; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        if (found) {
            positionOut = (int)((char*)found - (char*)rep - 0x14) >> 1;
            return 1;
        }
    }
    return 0;
}
