

// 0x00581d40 SAmpersandEntry::SAmpersandEntry (MMOBUGS SAmpersandEntry(CXStr, char), EQClasses.h:6271-6275)
// One entry of CStmlWnd's entity table, which ParseAmpersand 0x00581de0 looks up: the name and its character
#pragma optimize("t", on)
#include "CXStr.h"
class SAmpersandEntry {   // MMOBUGS's class: the name and its character
public:
    CXStr name;
    char value;
    SAmpersandEntry(CXStr nm, char v);
};
// The entity table at 0x00809cb8 as one static array. VC6 emits from it the dynamic-init
// thunk 0x00581b10 (_$E4), the initializer 0x00581b20 (_$E1), the atexit registration 0x00581db0 (_$E3), the exit 0x00581dc0
// (_$E2 -> ??_M 0x005c64b0) and the element destructor ??1SAmpersandEntry (folds onto 0x00570af0); see compiler_generated.txt.
// The six entries were g_0x00809cb8 / g_gt / g_amp / g_nbsp / g_quot / g_pct (CStmlWnd_data.cpp), filled in place by 0x00581b20.
// (in-object order): the table now comes before the ctor's definition, so _$E4 / _$E1 come before the
// ctor as in eqgame (0x00581b10 / 0x00581b20, then 0x00581d40); _$E3 / _$E2 still after it.
// (in-object order of _$E3 / _$E2): the ctor inline and defined before the table, the table's
// initializer at inline_depth(0), so _$E1 calls it and its copy is made in _$E1's flush, ahead of _$E3 / _$E2 as in eqgame.
inline SAmpersandEntry::SAmpersandEntry(CXStr nm, char v) {   // 0x00581d40
    name = nm;   // 0x00576140
    value = v;
}
#pragma bss_seg(".datz$00809cb8")
extern "C" SAmpersandEntry g_0x00809cb8[6] = {
    SAmpersandEntry(CXStr("LT"), '<'), SAmpersandEntry(CXStr("GT"), '>'), SAmpersandEntry(CXStr("AMP"), '&'),
    SAmpersandEntry(CXStr("NBSP"), ' '), SAmpersandEntry(CXStr("QUOT"), '"'), SAmpersandEntry(CXStr("PCT"), '%') };
#pragma bss_seg()
#pragma optimize("", on)
