#include "CSpellBookWnd.h"
#include "CButtonWnd.h"

// 0x004346af CSpellBookWnd_HandleKeys



int CSpellBookWnd::HandleKeys(unsigned int keyCode, bool downFlag)   // 0x004346af
{
    unsigned char result = 0;
    if (Activated) {
        switch (keyCode) {
        case 0xCB:
            if (!downFlag)
                break;
            if (!(int)PageDownButton || !PageDownButton->IsEnabled)
                break;
            TurnToPage(SpellBookIndex - 2); // 0x004352c8
            result = 1;
            break;
        case 0xCD:
            if (!downFlag)
                break;
            if (!(int)PageUpButton || !PageUpButton->IsEnabled)
                break;
            TurnToPage(SpellBookIndex + 2); // 0x004352c8
            result = 1;
            break;
        case 0xD3:
            if (!downFlag)
                break;
            GetSpellDeletionConfirmation(SelectedSpell); // 0x004355c0
            break;
        }
    }
    return result;
}
