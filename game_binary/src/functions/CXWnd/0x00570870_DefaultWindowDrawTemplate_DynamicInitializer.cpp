#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
// Left on purpose: 0x00570880 is CXWndDrawTemplate's default ctor (Mac CXWndDrawTemplate::CXWndDrawTemplate()),
// called out of line for the default template 0x00809990. CXWndDrawTemplate.h's default ctor is the inline form 0x0059a5a0
// inlines; this one's body differs (its scrollbars are built in the two forms of CTabWnd/0x00570880's local CScrollbarTemplate),
// so the two cannot share the name and this one keeps its own link name ??0GameObject_t@@QAE@XZ (name_va.txt).
// Left on purpose: GameObject_t -- see the note above.
struct GameObject_t { public: GameObject_t(); };   // definer's constructor (??0GameObject_t@@QAE@XZ)

// 0x00570870 DefaultWindowDrawTemplate_DynamicInitializer
#include "CXWndDrawTemplate.h"

extern "C" void __cdecl DefaultWindowDrawTemplate_DynamicInitializer() {   // 0x00570870
    ((GameObject_t*)&g_DefaultWindowDrawTemplate)->GameObject_t::GameObject_t(); // 0x00570880
}
