extern char g_0x0080a164;
// 0x005c2fe0 CCheckBoxWnd_sm_bdtRadio_AtexitDestructor: destroys CCheckBoxWnd_sm_bdtRadio (0x0080a138) once (bit 2 of the guard byte
// 0x0080a164): empties its Name (CXStr::Empty 0x00570af0)
#pragma optimize("t", on)

#include "CButtonDrawTemplate.h"   // its Name is a CXStr
extern "C" CButtonDrawTemplate CCheckBoxWnd_sm_bdtRadio;   // 0x0080a138

void CCheckBoxWnd_sm_bdtRadio_AtexitDestructor()   // 0x005c2fe0
{
    if ((g_0x0080a164 & 2) == 0) {
        g_0x0080a164 |= 2;
        CCheckBoxWnd_sm_bdtRadio.Name.Empty();   // CXStr::Empty 0x00570af0; 0x0080a138
    }
}
