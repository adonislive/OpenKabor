#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "CConfirmationDialog.h"
#include "EQMisc.h"

// 0x00415b72 CConfirmationDialog_Deactivate
#include "CXWnd.h"
void CConfirmationDialog::Deactivate()   // 0x00415b72
{
    Activated = 0;
    ((CXWnd*)(this))->Show(0, 1); // 0x00572310
    Init(); // 0x00415a21
}
