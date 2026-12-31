#include "CTextureAnimation.h"
// MMOBUGS's list's name only (EQClasses.h:4508, void CTextureAnimation::Reset(void)); ours: resetTextureAnimationState.
// It frees Name, empties Cells (ArrayClass Reset 0x0040422e) and sets every other field back to its starting value.
// Caller: CCursorAttachment::Activate 0x00418abb.

void CTextureAnimation::Reset()   // 0x004194dd
{
    int rep = Name.rep;
    if (rep)
        Name.FreeRep(rep); // 0x00575dc0
    Name.rep = 0;
    Cells.Reset();   // 0x0040422e ArrayClass<STextureAnimationFrame>::Reset
    GridCell = -1;
    CXSize zp(0, 0);   // the size is cleared twice from one zero pair, as eqgame stores it (t23)
    Size = zp;
    TotalTime = 0;
    CurCell = 0;
    LastTick = 0;
    Size = zp;
    Paused = 0;
    Cycle = 1;
    Grid = 0;
    Vertical = 0;
    CellHeight = 0;
    CellWidth = 0;
    TexRect.left = 0;
    TexRect.top = 0;
    TexRect.right = 0;
    TexRect.bottom = 0;
}
