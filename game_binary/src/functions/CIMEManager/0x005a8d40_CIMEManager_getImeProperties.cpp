#include "CIMEManager.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)

// 0x005a8d40 CIMEManager::getImeProperties (MMOBUGS; our earlier name: CEditWnd::getWindowFlags): returns the IME properties the constructor stored (+0x04, queryImeProperties 0x005a8cf0's result)
int CIMEManager::getImeProperties() const { return convMode; }   // 0x005a8d40
