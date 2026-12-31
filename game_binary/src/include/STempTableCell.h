// STempTableCell.h -- shared class header.
// Name: PPC __ct__14STempTableCellFv, __dt__14STempTableCellFv, Assure__29ArrayClass2<14STempTableCell>Fi (0x005894a0).
// Layout 0x28 B from the ctor 0x00589630 (it stores 0, 0, 0, 1, 1, then -1 five times) and the array helpers (element size
// 0x28): a CXStr at +0x00, ints +0x04..+0x24. No user-declared dtor: the compiler's dtor is the CXStr member's inline dtor,
// in its /Ot form (`mov [esi], 0`), byte-identical to CXStr::Empty 0x00570af0, which the linker merged it with
// (compiler_generated.txt fold). Field names: none attested.
#ifndef STEMPTABLECELL_H
#define STEMPTABLECELL_H

#include "CXStr.h"

class STempTableCell {
public:
    STempTableCell();                 // 0x00589630

    CXStr Unknown00;                  // +0x00
    int   Unknown04;                  // +0x04  ctor 0
    int   Unknown08;                  // +0x08  ctor 0
    int   Unknown0C;                  // +0x0C  ctor 1
    int   Unknown10;                  // +0x10  ctor 1
    int   Unknown14;                  // +0x14  ctor -1
    int   Unknown18;                  // +0x18  ctor -1
    int   Unknown1C;                  // +0x1C  ctor -1
    int   Unknown20;                  // +0x20  ctor -1
    int   Unknown24;                  // +0x24  ctor -1
};                                    // 0x28 bytes

#endif // STEMPTABLECELL_H
