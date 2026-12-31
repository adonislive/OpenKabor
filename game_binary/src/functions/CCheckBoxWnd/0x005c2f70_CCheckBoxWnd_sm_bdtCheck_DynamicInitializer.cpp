#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CButtonDrawTemplate.h"   // its default ctor out of line, 0x00570ac0
extern "C" CButtonDrawTemplate CCheckBoxWnd_sm_bdtCheck;   // 0x0080a168, its own symbol

// 0x005c2f70 CCheckBoxWnd_sm_bdtCheck_DynamicInitializer: constructs CCheckBoxWnd_sm_bdtCheck (0x0080a168) by
// CButtonDrawTemplate::CButtonDrawTemplate 0x00570ac0
extern "C" void __cdecl CCheckBoxWnd_sm_bdtCheck_DynamicInitializer() {   // 0x005c2f70
    CCheckBoxWnd_sm_bdtCheck.CButtonDrawTemplate::CButtonDrawTemplate(); // 0x00570ac0; 0x0080a168
}
