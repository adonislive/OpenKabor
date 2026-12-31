// 0x00588fa0 StmlPageEntry_0x588fa0::StmlPageEntry_0x588fa0, the stand-in for SLinkInfo::SLinkInfo() (MMOBUGS SLinkInfo()): type 7,
// param -1, an empty text, last field 0
#include "CXStr.h"   // in the default state: its ~CXStr copy is the binary's /Os form (0x00402247)
typedef CXStr CXStr_0x588fa0;   // was a local stand-in (ctor / clear() / dtor; ??1CXStr_0x588fa0 a second name at 0x00402247)
inline void ClearText(CXStr& s) { if (s.rep) s.FreeRep(s.rep); s.rep = 0; }   // was CXStr_0x588fa0::clear() // 0x00575dc0
#pragma optimize("t", on)
struct StmlPageEntry_0x588fa0 {
    int type;
    int index;
    CXStr_0x588fa0 text;
    int field_c;
    StmlPageEntry_0x588fa0();
};
StmlPageEntry_0x588fa0::StmlPageEntry_0x588fa0() {
    type = 7;
    index = -1;
    ClearText(text);   // 0x00588fa0
    field_c = 0;
}
#pragma optimize("", on)
