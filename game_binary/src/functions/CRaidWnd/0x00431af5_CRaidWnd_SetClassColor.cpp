#include "CRaidWnd.h"
// 0x00431af5 CRaidWnd_SetClassColor
void CRaidWnd::SetClassColor(int classIdx, unsigned long color)   // 0x00431af5
{
    if ((int)SidlPiece) {
        ClassColors[classIdx] = color;
    }
}
