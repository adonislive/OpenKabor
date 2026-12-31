#include "CNoteWnd.h"
// 0x004293b6 CNoteWnd::CNoteWnd
// SEH cookie 0x005d94b2 / __EH_prolog
// /O1 + /GX



namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include "CXStr.h"

#include "CSidlScreenWnd.h"
#include "CControlTemplate.h"


// 0x004293b6 CNoteWnd::CNoteWnd
CNoteWnd::CNoteWnd(int* parent)
    : CSidlScreenWnd((CXWnd*)parent, CXStr("NoteWindow"))
{
    if (SidlPiece) {
        WindowStyleFlags |= ((CControlTemplate*)SidlPiece)->Style | 0x800;
        CreateChildren();
        Activated = 0;
        NoteStr.BlankPreAllocate(0x800);
        Note = (CXWnd*)GetChildItem(CXStr("Note"));
        DoneButton = (CXWnd*)GetChildItem(CXStr("DoneButton"));
        NoteBuffer[0] = 0;
        CurrentNote = 0;
        ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   /* 0x0043777e */
    }
}
