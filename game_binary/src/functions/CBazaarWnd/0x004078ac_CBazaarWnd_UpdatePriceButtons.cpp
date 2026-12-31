#include "CButtonWnd.h"
#include "CBazaarWnd.h"
// 0x004078ac CBazaarWnd_UpdatePriceButtons
// literal-translated mirror of asm flow

#include "CXWnd.h"


void CBazaarWnd::UpdatePriceButtons()   // 0x004078ac
{
    int zero = 0;
    if ((int)SetPriceButton == zero) return;
    if ((int)StartButton == zero) return;
    if ((int)ClearButton == zero) return;
    if ((int)EndButton == zero) return;
    if ((int)RemoveButton == zero) return;
    int btn164 = (int)AddButton;
    if (btn164 == zero) return;

    ((CButtonWnd*)btn164)->IsEnabled = (char)zero;
    RemoveButton->IsEnabled = (char)zero;
    ListButton->IsEnabled = (char)zero;
    SetPriceButton->IsEnabled = (char)zero;
    ClearButton->IsEnabled = (char)zero;

    if (TraderMode != (char)zero) {
        ((CXWnd*)(((CXWnd*)(void*)EndButton)))->Show(1, 1); // 0x00572310
        ((CXWnd*)(((CXWnd*)(void*)StartButton)))->Show(0, 1); // 0x00572310
        ListButton->IsEnabled = 1;
    } else {
        ((CXWnd*)(((CXWnd*)(void*)EndButton)))->Show(0, 1); // 0x00572310
        ((CXWnd*)(((CXWnd*)(void*)StartButton)))->Show(1, 1); // 0x00572310
    }

    if (SelectedItem != (EQ_Item*)zero) {
        SetPriceButton->IsEnabled = 1;
    }

    int price = GetPrice(); // 0x00407caf
    if (price != zero) {
        ClearButton->IsEnabled = 1;
        if (TraderMode != (char)zero) {
            int idx = SelectedSlot;
            if (Entries[idx].Active != (char)zero) {
                RemoveButton->IsEnabled = 1;
            } else {
                AddButton->IsEnabled = 1;
            }
        }
    }
}
