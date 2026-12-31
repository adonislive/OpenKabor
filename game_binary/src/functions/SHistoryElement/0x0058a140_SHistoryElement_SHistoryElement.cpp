
// 0x0058a140 SHistoryElement::SHistoryElement (MMOBUGS SHistoryElement()), on the stand-in stub_0x0058a1c0 (the name of its
// destructor 0x0058a1c0): a history entry's constructor: type 7, index -1, its two strings (+8, +0x10) empty, +0xC 0

#include "CXStr.h"
#pragma optimize("t", on)
struct CXStr_t_58a140 : CXStr { void clear() { if (rep) FreeRep(rep); rep = 0; } };   // this file's inline clear helper

// one ctor under the element's one name, stub_0x0058a1c0 (the dtor definer 0x0058a1c0's);
// was ArrayElem_a140 here plus its fold twin HistoryEntry (0x00589ca0's element name, now stub_0x0058a1c0 too)
struct stub_0x0058a1c0 {
    int type;
    int index;
    CXStr text;
    int field_c;
    int field_10;
    stub_0x0058a1c0();
};

stub_0x0058a1c0::stub_0x0058a1c0() {   // 0x0058a140
    type = 7;
    index = -1;
    ((CXStr_t_58a140*)&text)->clear();
    field_c = 0;
    field_10 = 0;
}
