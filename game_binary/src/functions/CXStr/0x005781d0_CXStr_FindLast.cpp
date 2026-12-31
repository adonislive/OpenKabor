
// 0x005781d0 CXStr::FindLast (MMOBUGS bool FindLast(char, int&))
// member function, 2 stack args (searchChar, positionResult), RET 8

extern "C" char* __cdecl strrchr(const char* s, int c);
extern "C" unsigned short * __cdecl wcsrchr(const unsigned short *, unsigned short);  // 0x005cb6d4 _wcsrchr (the library_names.h prototype, wchar_t = unsigned short)

struct RepFL_73 {
    int refcount;
    int field_4;
    int length;       // 0x8
    int type;         // 0xC: 0=ASCII, 1=Wide
    int field_10;
    char data[1];     // 0x14
};

#pragma optimize("t", on)
#include "CXStr.h"

bool CXStr::FindLast(char searchChar, int& positionResult)   // 0x005781d0
{
    RepFL_73* r = (RepFL_73*)rep;
    if (r == 0) return 0;
    if (searchChar & 0x80) return 0;
    if (r->type == 0) {
        char* found = strrchr((const char*)&r->data[0], searchChar);
        if (found) {
            positionResult = (int)(found - (char*)rep - 0x14);
            return 1;
        }
    }
    else if (r->type == 1) {
        short* found = ((short* (__cdecl*)(const short*, short))wcsrchr)((const short*)&r->data[0], (short)searchChar);  // 0x005cb6d4; the stand-in's short types kept; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        if (found) {
            positionResult = (int)((char*)found - (char*)rep - 0x14) >> 1;
            return 1;
        }
    }
    return 0;
}
