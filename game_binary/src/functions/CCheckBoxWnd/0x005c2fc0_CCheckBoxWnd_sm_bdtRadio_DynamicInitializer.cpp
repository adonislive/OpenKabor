#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CButtonDrawTemplate.h"   // its default ctor out of line, 0x00570ac0
extern "C" CButtonDrawTemplate CCheckBoxWnd_sm_bdtRadio;   // 0x0080a138

// 0x005c2fc0 CCheckBoxWnd_sm_bdtRadio_DynamicInitializer: constructs CCheckBoxWnd_sm_bdtRadio (0x0080a138) by
// CButtonDrawTemplate::CButtonDrawTemplate 0x00570ac0
extern "C" void __cdecl CCheckBoxWnd_sm_bdtRadio_DynamicInitializer() {   // 0x005c2fc0
    CCheckBoxWnd_sm_bdtRadio.CButtonDrawTemplate::CButtonDrawTemplate(); // 0x00570ac0; 0x0080a138
}
