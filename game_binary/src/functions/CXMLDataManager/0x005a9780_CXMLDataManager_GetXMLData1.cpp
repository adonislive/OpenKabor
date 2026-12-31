// CXMLDataManager::GetXMLData(CXStr, CXStr) (0x005a9780) -- the data of the item named keyString in the class named pathString
// (GetClassIdx 0x005a98a0, GetItemIdx 0x005a9960, GetXMLData 0x005a9720), or 0
// (Mac, MMOBUGS EQClasses.h:4776 CXMLData* GetXMLData(CXStr, CXStr))
// Source shape: the original's frame has 6 dword slots and uses 2; frameSlotTop (one slot above those two) and frameSlotsBottom
// (three below) keep the other 4, each address-taken by a difference that compiles to nothing (as CXStr::Copy 0x00577a60 does).
#include "Interlocked.h"
#include "CXMLDataManager.h"
#pragma optimize("t", on)
CXMLData* CXMLDataManager::GetXMLData(CXStr pathString, CXStr keyString)   // 0x005a9780
{
    int frameSlotTop;        // the frame slot above the two the code uses (Source shape above)
    int frameSlotsBottom[3]; // the three frame slots below them
    int pathHash = GetClassIdx(pathString);             // 0x005a98a0
    int keyHash = GetItemIdx(pathHash, keyString);      // 0x005a9960
    keyHash += (int)((char*)&frameSlotTop - (char*)&frameSlotTop);
    keyHash += (int)((char*)&frameSlotsBottom[0] - (char*)&frameSlotsBottom[0]);
    if (0) {
        // Never runs. The original's FuncInfo (0x005f6b88) has two chained states with no action after the two
        // parameter states (2 -> 1, 3 -> 2): the states of objects in code that never runs. What that code was is
        // not known; these two strings held across a call reproduce them (and compile to nothing).
        CXStr pathCopy(pathString);
        CXStr keyCopy(keyString);
        GetItemIdx(0, keyCopy);
    }
    return GetXMLData(pathHash, keyHash);               // 0x005a9720
}
#pragma optimize("", on)
