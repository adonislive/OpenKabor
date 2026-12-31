#include "CTradeWnd.h"
#include "CItemDisplayWnd.h"
#include "CCharacterSelect.h"
#include "EQPlayer.h"
#include "CFeedbackWnd.h"
#include "EQMisc.h"

// 0x0041add7 CFeedbackWnd_Deactivate
#include "CXWnd.h"
void CFeedbackWnd::Deactivate()   // 0x0041add7
{
    Show(0, 1); // 0x00572310
    Activated = 0;
}
