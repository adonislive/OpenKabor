
// 0x004054c3 CBazaarSearchWnd_InitListArray
// MMOBUGS's list's name (EQClasses.h, CBazaarSearchWnd); ours: ClearBazaarSearchItems. It resets all 100 Records
// (Index -1, the rest zero). Callers: Init 0x004054e9 and SortItemList 0x0040581e.
// 38 bytes, thiscall, has zero cache

// Original: push 100; lea eax,[ecx+0x1cc]; pop edx; xor ecx,ecx
// Loop: or [eax+4],-1; mov [eax],ecx; mov [eax-0x40],cl; mov [eax-0x80],cl
//       mov [eax+8],ecx; mov [eax+0xc],ecx; add eax,0x90; dec edx; jnz loop; ret



#include "CBazaarSearchWnd.h"
void CBazaarSearchWnd::InitListArray()   // 0x004054c3
{
    int zero = 0;
    int i = 0;
    int count = 100;
    do {
        Records[i].Index = -1;
        Records[i].Price = zero;
        Records[i].ItemName[0] = zero;
        Records[i].PlayerName[0] = zero;
        Records[i].ItemID = zero;
        Records[i].Quantity = zero;
        i++;
        count--;
    } while (count != 0);
}
