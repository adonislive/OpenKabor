#include "CPetitionQWnd.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
// 0x0042d7c8 CPetitionQWnd_Activate (85B; Deactivate split to 0x0042d81d)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); opcode target

#include "CXWnd.h"



extern "C" void __cdecl send_message(int* target, int opcode, int p1, int p2, int p3);   // 0x0054e51a

void CPetitionQWnd::Activate()   // 0x0042d7c8
{
    SelectedNumber[0] = 0;
    UpdatePetitions(); // 0x0042d60b
    Show(1, 1); // 0x00572310
    Activated = 1;
    if (Petition.id_num != -1)
        SetButtonsForPetition(0, 1); // 0x0042e5a4
    else
        SetButtonsForPetition(1, 0); // 0x0042e5a4
    send_message(&g_world, OP_PetitionRefresh, 0, 0, 1);   // 0x0054e51a
}
