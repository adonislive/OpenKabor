
// 0x005a8d10 CIMEManager::setInputState (MMOBUGS, Mac; our earlier name: setIMEState): sets the state field +0x18
#include "CIMEManager.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
void CIMEManager::setInputState(int v)   // 0x005a8d10
{ imeState = v; }
