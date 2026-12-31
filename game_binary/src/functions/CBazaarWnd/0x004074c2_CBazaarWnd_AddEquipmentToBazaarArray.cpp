#include "EQ_Item.h"

// 0x004074c2 CBazaarWnd_AddEquipmentToBazaarArray
// MMOBUGS's list's name (EQClasses.h: AddEquipmentToBazaarArray(EQ_Item*, int, unsigned long)); ours: AddItemToBazaarList.
// It stores the item, its ID and the price in Entries[slot], reading the price from IniPath. The item parameter is EQ_Item*,
// as the body uses it; the price stays int, as BazaarEntry::Price is. Callers: RebuildItemArray 0x00407293, BuildBazaarItemArray 0x004073a3.
// thiscall, 3 stack args, RET 0xc
// EBX, ESI, EDI saved; EBP frame; SEH=N

extern "C" {
    typedef int BOOL;
    typedef unsigned long DWORD;
    typedef const char* LPCSTR;
    typedef char* LPSTR;
    __declspec(dllimport) DWORD __stdcall GetPrivateProfileStringA(LPCSTR, LPCSTR, LPCSTR, LPSTR, DWORD, LPCSTR);
    __declspec(dllimport) BOOL __stdcall WritePrivateProfileStringA(LPCSTR, LPCSTR, LPCSTR, LPCSTR);
    int __cdecl atoi(const char*);
}


#pragma optimize("y", off)
#include "CBazaarWnd.h"
extern "C" char g_0x005fba28[];   // 0x005fba28
void CBazaarWnd::AddEquipmentToBazaarArray(EQ_Item* item, int slot, int defaultPrice)   // 0x004074c2
{
    char buf[32];

    Entries[slot].Item = (EQ_Item*)item;
    Entries[slot].ItemId = ((EQ_Item*)item)->ID;
    Entries[slot].Price = defaultPrice;
    Entries[slot].Active = 0;

    GetPrivateProfileStringA("ItemToSell", (LPCSTR)((EQ_Item*)item), "*NULL*", buf, 64, IniPath);   // 0x005fbec8; 0x005fbec0

    if (buf[0] == '*') {
        WritePrivateProfileStringA("ItemToSell", (LPCSTR)((EQ_Item*)item), (LPCSTR)g_0x005fba28, IniPath);   // 0x005fba28; 0x005fbec8
    } else {
        Entries[slot].Price = atoi(buf);
    }
}
