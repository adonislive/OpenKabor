// 0x0058ae90 STableCell::STableCell (MMOBUGS STableCell()), on the stand-in HT44::HT44: a table cell's lines array
// (ArrayClass2<STextLine>, pages of 32, empty) and its four ints zeroed
// Source shape: two sub-objects, the lines array and a trailer of the four ints, as 0x005ab670 / 0x00592ab0 / 0x0058e360 build theirs

#pragma optimize("t", on)

#include "ArrayClass2.h"
struct STextLine;

struct Trailer {
    int field_1c;    // HT44 +0x1c
    int field_20;    // HT44 +0x20
    int field_24;    // HT44 +0x24
    int field_28;    // HT44 +0x28
    Trailer() {
        field_28 = 0;
        field_24 = 0;
        field_20 = 0;
        field_1c = 0;
    }
};

struct HT44 {
    ArrayClass2<STextLine> hdr;     // 0x00 .. 0x1b
    Trailer tr;      // 0x1c .. 0x2b
    HT44();
};

// 0x0058ae90 -- empty body; both sub-object ctors run in member order
HT44::HT44()
{
}
