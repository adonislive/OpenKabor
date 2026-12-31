#include "CCastSpellWnd.h"
#include "CButtonWnd.h"

// 0x0040ab09 CCastSpellWnd_SpellBookDeactivating
void CCastSpellWnd::SpellBookDeactivating()   // 0x0040ab09
{
    if (SpellBook) {
        SpellBook->SetCheck(0); // 0x00595790
    }
}
