#include "EQ_Equipment.h"
#include "EQ_Item.h"
#include "CItemDisplayWnd.h"
// 0x004257ce CItemDisplayWnd_CreateEquipmentStatusString
// MMOBUGS's list (EQClasses.h:2517, CXStr CItemDisplayWnd::CreateEquipmentStatusString(EQ_Item*)); Mac (__Z27CreateEquipmentStatusStringP12EQ_Equipment) and PPC (CreateEquipmentStatusString__FP12EQ_Equipment) have it as a free function taking EQ_Equipment*;
// ours: the free function of the same name. The static member and EQ_Item* follow MMOBUGS's list, which ranks above Mac and PPC, and our code: it never uses this and SetItem 0x00423640 calls it without one, and SetItem also calls it for a container.
// It builds the item's status lines (magic, lore, pending lore, artifact, summoned, no drop, no rent).
// __cdecl static member (was a free function), returns CXStr by value (NRVO)
// /Os base, SEH (local CXStr dtor via __EH_prolog), EBX = zero cache
#include "Interlocked.h"

extern "C" char g_0x0062ffe0[];   // EmptyStringValue

#include "EQMisc.h"

#include "CXStr.h"


#include "StringTable.h"



CXStr __cdecl CItemDisplayWnd::CreateEquipmentStatusString(EQ_Item* item)   // 0x004257ce
{
    int zero = 0;
    int idx = 0;
    CXStr result((const char*)g_0x0062ffe0);

    // Left on purpose: eqgame tests +0xFE (EQ_Equipment::Magic) with no Type test, and SetItem also calls this
    // for bags (0x00423640 container branch) and books (its Type 2 branch). On a bag that byte is part of items[],
    // on a note part of File, so for those items the client reads a byte that is not a magic flag. The read is the client's own.
    if ((char)((EQ_Equipment*)item)->Magic & 1) {
        result += (const char*)g_pStringTable->getString(STR_MAGIC_ITEM, (bool*)(zero));   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
    }
    if (item->LoreName[0] == '*') {
        result += "  ";   // CXStr::operator+=(const char*) 0x00577310; 0x005fd450
        result += (const char*)g_pStringTable->getString(STR_LORE_ITEM, (bool*)(zero));   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
        idx = 1;
    } else if (item->LoreName[0] == '~') {
        result += "  ";   // CXStr::operator+=(const char*) 0x00577310; 0x005fd450
        result += (const char*)g_pStringTable->getString(STR_PENDING_LORE, (bool*)(zero));   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
        idx = 1;
    }
    if (item->LoreName[idx] == '#') {
        result += "  ";   // CXStr::operator+=(const char*) 0x00577310; 0x005fd450
        result += (const char*)g_pStringTable->getString(STR_ARTIFACT, (bool*)(zero));   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
    } else if (item->LoreName[idx] == '&') {
        result += "  ";   // CXStr::operator+=(const char*) 0x00577310; 0x005fd450
        result += (const char*)g_pStringTable->getString(STR_SUMMONED, (bool*)(zero));   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
    }
    if (CanDrop(item, (int)(0x29a)) == 0) {
        result += "  ";   // CXStr::operator+=(const char*) 0x00577310; 0x005fd450
        result += (const char*)g_pStringTable->getString(STR_NO_DROP, (bool*)(zero));   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
    }
    if (item->NoRent == 0) {
        result += "  ";   // CXStr::operator+=(const char*) 0x00577310; 0x005fd450
        result += (const char*)g_pStringTable->getString(STR_NO_RENT, (bool*)(zero));   // 0x007f9490; CXStr::operator+=(const char*) 0x00577310 ; 0x00550efe
    }
    return result;
}
