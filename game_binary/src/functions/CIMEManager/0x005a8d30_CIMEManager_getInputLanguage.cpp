
// 0x005a8d30 CIMEManager::getInputLanguage (MMOBUGS, Mac; our earlier name: getIMEState): returns the language field +0x1C
#include "CIMEManager.h"
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
int CIMEManager::getInputLanguage() const   // 0x005a8d30
{ return languageID; }
