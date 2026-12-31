// 0x00595f70 CUITextureInfo::CUITextureInfo(unsigned int textureSlot, int size) (MMOBUGS EQClasses.h:4674, EQClasses.cpp:8578): the name empty, TextureSlot, Valid 1, Width = Height = size
#include "CXStr.h"
#include "CUITextureInfo.h"
#pragma optimize("t", on)

// 0x00595f70
CUITextureInfo::CUITextureInfo(unsigned int textureSlot, int size)
{
    int* slot = &TextureSlot;   // the slot stored through a pointer: it keeps eqgame's order (stored before Valid; measured)
    *slot = textureSlot;
    Valid = 1;
    Height = size;
    Width = size;
}
// the same init as the constructor AddBlankFrame 0x00595f90 constructs with (CellHeader_t); the f10 store
// is the definer's line above, copied word for word -- fold line
// Left on purpose (measured; replaces a note): CellHeader_t below is CUITextureInfo, and its ctor is the
// same code as the real ctor above (the probe of that ctor is byte-identical), under the name AddBlankFrame 0x00595f90
// constructs with: CellHeader_t is part of the link name of the cell ctor 0x00595c30 it passes it to, which is measured to
// need the stand-ins (see 0x00595c30). Fold line in compiler_generated.txt.
struct CellHeader_t {
    char f0;
    char pad[3];
    int f4;
    int f8;
    int fC;
    int f10;
    CellHeader_t(int p1, int p2);
};
CellHeader_t::CellHeader_t(int p1, int p2)
{
    f4 = 0;
    *(volatile int*)&f10 = p1;
    f0 = 1;
    fC = p2;
    f8 = p2;
}
#pragma optimize("", on)
