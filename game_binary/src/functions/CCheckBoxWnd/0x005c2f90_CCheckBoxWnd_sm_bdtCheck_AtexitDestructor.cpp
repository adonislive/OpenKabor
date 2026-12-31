extern char g_0x0080a164;
// 0x005c2f90 CCheckBoxWnd_sm_bdtCheck_AtexitDestructor: destroys CCheckBoxWnd_sm_bdtCheck (0x0080a168) once (bit 1 of the guard byte
// 0x0080a164): empties its Name (CXStr::Empty 0x00570af0)
#pragma optimize("t", on)

#include "CButtonDrawTemplate.h"   // its Name is a CXStr
extern "C" CButtonDrawTemplate CCheckBoxWnd_sm_bdtCheck;   // 0x0080a168

void CCheckBoxWnd_sm_bdtCheck_AtexitDestructor()   // 0x005c2f90
{
    if ((g_0x0080a164 & 1) == 0) {
        g_0x0080a164 |= 1;
        CCheckBoxWnd_sm_bdtCheck.Name.Empty();   // CXStr::Empty 0x00570af0; 0x0080a168
    }
}
