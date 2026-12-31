#include "CPlayerNotesWnd.h"
// 0x0042e95c CPlayerNotesWnd_Deactivate
#include "CXWnd.h"
void CPlayerNotesWnd::Deactivate()   // 0x0042e95c
{
    if ((int)SidlPiece) {
        SaveNotes(); // 0x0042e9cd
        Activated = 0;
        ((CXWnd*)(this))->Show(0, 1); // 0x00572310
    }
}
