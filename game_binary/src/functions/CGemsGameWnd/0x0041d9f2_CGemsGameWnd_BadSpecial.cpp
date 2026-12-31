
// 0x0041d9f2 CGemsGameWnd_BadSpecial
// MMOBUGS's list's name only (EQClasses.h:1984, bool BadSpecial(int) const); Mac and PPC have no such name. Ours:
// IsSpecialGemType. It returns 1 for gem types 4, 0x1C, 0x28, 0x2A, 0x55 and 0x99, not for every special; among them are
// 0x28's reversed moves and 0x55's random moves (MoveCurBlock 0x0041dc13) and 0x99's score drain (DoMatchScore 0x0041d432).
// Callers: PostDraw 0x0041d57c (three calls), ProcessMatches 0x0041dee4.
#include "CGemsGameWnd.h"
bool CGemsGameWnd::BadSpecial(int gemType)   // 0x0041d9f2 (bool: MMOBUGS's list; ours was char)
{
    switch (gemType) { case 4: case 0x1C: case 0x28: case 0x2A: case 0x55: case 0x99: return 1; }
    return 0;
}
