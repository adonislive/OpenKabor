// CXMLDataManager::GetNumClass (0x005a9850) -- the number of classes (Classes.Count)
// (MMOBUGS EQClasses.h:4780 int GetNumClass())
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CXMLDataManager.h"

int CXMLDataManager::GetNumClass()   // 0x005a9850
{
    return Classes.Count;
}
