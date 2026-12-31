// 0x00595920 CTextureAnimation::CTextureAnimation
// (on the real class CTextureAnimation.h -- was this file's own view of it (LastGroup_95920 / StrArray_95920), kept
// while CXRect.h's default ctor was empty; it zeroes now (bottom first), so the real class gives these bytes, measured equal)
// The members' inline ctors are the stores before the vtable (Name, Cells with its valid flag 1, Size, TexRect zeroed bottom
// first), the body the stores after it.

extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount(void);  // 0x005e3118 GetTickCount IAT

#include "CXStr.h"
#include "CTextureAnimation.h"

#pragma optimize("t", on)
// 0x00595920
CTextureAnimation::CTextureAnimation() : Size(0, 0)
{
    CurCell = 0;
    TotalTime = 0;
    LastTick = GetTickCount(); // 0x005e3118
    Paused = 0;
    Cycle = 1;
    Grid = 0;
    Vertical = 0;
    CellWidth = 0;
    CellHeight = 0;
    GridCell = -1;
    TexRect.left = 0;
    TexRect.top = 0;
    TexRect.right = 0;
    TexRect.bottom = 0;
}
#pragma optimize("s", on)
