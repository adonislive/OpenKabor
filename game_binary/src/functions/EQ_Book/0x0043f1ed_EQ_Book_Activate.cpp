#include "EQ_Note.h"   // the book's note (+0x571c)
#include "EQ_Book.h"
// Test: EQ_Book_Activate (0x0043f1ed) - 321B target, this=ESI thiscall

#include "EQ_Main.h"

extern "C" __declspec(dllimport) int __stdcall SetRect(int*, int, int, int, int);

#include "EQ_Overlay.h"


void EQ_Book::Activate()   // 0x0043f1ed
{
    DelButtons();   // 0x0046a4a6
    PressedButton |= 0xffff;   // = -1, written as |= (eqgame's or word ptr, 0xffff)
    Buttons = 0;
    if (Item != 0) {
        if (g_pEQMain != 0) {
            g_pEQMain->DetailedInventoryOpen = 0;
            g_pEQMain->Activate();   // vtable[1]
            g_pEQMain->NeedsRedraw = 1;
        }
        CurrentPage = 0;
        LineCount = 0;
        loadText(); // 0x0043f7cd
        if (Item->IsBook != 0) {
            SetRect(PageBackRect, 0x80, 0x115, 0x9f, 0x133);
            SetRect(PageForwardRect, 0x1de, 0x115, 0x1fd, 0x133);
            SetRect(CloseRect, 0x128, 0x117, 0x156, 0x128);
            AddButton(0, PageBackRect, -1, -1, 0, 0); // 0x0046a401
            AddButton(1, PageForwardRect, -1, -1, 0, 0); // 0x0046a401
            AddButton(2, CloseRect, -1, -1, 0, 0); // 0x0046a401
        } else {
            SetRect(PageBackRect, 0x128, 0x117, 0x156, 0x128);
            AddButton(0, PageBackRect, -1, -1, 0, 0); // 0x0046a401
        }
        Active = 1;
    }
}
