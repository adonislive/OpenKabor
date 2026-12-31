// 0x005782d0 CXStr::Find (Mac / PPC Find(wchar_t, int&))
// Source shape: a named pointer with `if (r == 0) goto callit;` keeps the wide branch's add out of the shared tail, and the narrow
// tail re-reads rep through a volatile pointer, so the out position loads after it, as in the original.
#include <string.h>  // strchr, wcschr (the real C runtime header)
struct RepFC { int refcount; int field_4; int length; int type; int field_10; char data[1]; };
#pragma optimize("t", on)
#include "CXStr.h"
bool CXStr::Find(unsigned short charToFind, int& outPos) {   // 0x005782d0
    short* found;
    RepFC* r = (RepFC*)rep;
    if (r == 0) return 0;
    if (r->type == 0) {
        if (charToFind & 0xFF80) {
            Assure(r->length + 1, 1);
            r = (RepFC*)rep;
            if (r == 0) return 0;
            found = (short*)&r->data[0];
            if (r == 0) goto callit;
callit:
            found = ((short*)wcschr((const wchar_t *)(found), (wchar_t)((short)charToFind)));  // 0x005cb714
            if (found == 0) return 0;
            goto wt;
        }
        {
            char* f = strchr((const char*)&r->data[0], (signed char)charToFind);  // 0x005c7cf0
            if (f) { outPos = (int)(f - (char*)rep - 0x14); return 1; }
        }
    }
    else if (r->type == 1) {
        found = ((short*)wcschr((const wchar_t *)((const short*)&r->data[0]), (wchar_t)((short)charToFind)));  // 0x005cb714
        if (found == 0) return 0;
        goto et;
    }
    return 0;
wt:
    outPos = (int)((char*)found - (char*)rep - 0x14) >> 1;
    return 1;
et:
    outPos = (int)((char*)found - (char*)rep - 0x14) >> 1;
    return 1;
}
#pragma optimize("", on)
