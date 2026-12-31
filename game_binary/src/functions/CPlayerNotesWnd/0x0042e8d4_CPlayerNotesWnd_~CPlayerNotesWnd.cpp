
// 0x0042e8d4 CPlayerNotesWnd_~CPlayerNotesWnd
// SEH destructor: __EH_prolog, vtable write, conditional SaveNotes, base dtor

#include "CSidlScreenWnd.h"

#include "CPlayerNotesWnd.h"
typedef char CPlayerNotesWnd_size_check[sizeof(CPlayerNotesWnd) == 0x13C ? 1 : -1];


CPlayerNotesWnd::~CPlayerNotesWnd()   // 0x0042e8d4
{
    if (SidlPiece) {
        SaveNotes(); // 0x0042e9cd
    }
}
