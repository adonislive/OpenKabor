#include "CBazaarWnd.h"
#include "CInvSlotWnd.h"
#include "CStmlWnd.h"

// 0x00406aef CBazaarWnd_Init





#include "CChatManager.h"
void CBazaarWnd::Init()   // 0x00406aef
{
    int color12 = g_pChatManager->GetRGBAFromIndex(12); // 0x0063d5d0; 0x004116b8
    int color10 = g_pChatManager->GetRGBAFromIndex(10); // 0x0063d5d0; 0x004116b8

    BazaarText->MaxLines = 0x64;
    CreateBZRIniFilename(); // 0x00406b8f

    int i = 0;
    int count = 80;

    do {
        Entries[i].ItemId = 0;
        Entries[i].Item = 0;
        Entries[i].Price = 0;
        Entries[i].Active = 0;
        CInvSlotWnd* item = BazaarSlot[i];
        i++;
        --count;
        item->Tint = color12;
        item->HoverTint = color10;
    } while (count != 0);

    SelectedSlot = -1;
    MoneyButton = -1;
    Price = 0;
    SelectedItem = 0;
}
