namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include "CPlayerNotesWnd.h"
// 0x0042e915 CPlayerNotesWnd_Activate
// thiscall, 0 stack params


#include "StringTable.h"
#include "CXWnd.h"

#include "CEverQuest.h"


void CPlayerNotesWnd::Activate()   // 0x0042e915
{
    if (!(int)SidlPiece) {
        char* msg = g_pStringTable->getString(STR_ERROR_FAILED_TO_ADD_NOTE_PLEASE, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(msg); // 0x005380fd
        return;
    }
    ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   /* 0x0043777e */
    Show(1, 1); // 0x00572310
    Activated = 1;
}
