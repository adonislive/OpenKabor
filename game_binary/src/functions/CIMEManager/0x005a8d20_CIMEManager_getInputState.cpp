
// 0x005a8d20 CIMEManager::getInputState (MMOBUGS, Mac; our earlier name: GetIMECompositionState): returns the state field +0x18
#include "CIMEManager.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CIMEManager::getInputState() const   // 0x005a8d20
{ return imeState; }
