#include "CPetitionQWnd.h"

// 0x0042e2a0 CPetitionQWnd_ClearCurrentPetition
// MMOBUGS's list's ClearCurrentPet (EQClasses.h:3684; EQClasses.cpp:2414, between UndoCheckout 0x0042e24a and FillFields
// 0x0042e2e8, as this address sits in ours) with its last word spelled out: in a petition window "Pet" reads as a pet
//. Mac and PPC have no such name. Ours: FillFields, which is Mac's and PPC's
// name for 0x0042e2e8. It clears Petition (id -1, the names and texts emptied, level 0x3D, the counters 0), then shows
// it (FillFields 0x0042e2e8). Callers: WndNotification 0x0042d853 (two calls), UndoCheckout 0x0042e24a.
// thiscall, no stack args, no RET N (falls through to JMP at end)
// Sets many fields to 0 or -1, one to 0x3D
// Zero cache in EAX (many zero stores)
// ============================================================


void CPetitionQWnd::ClearCurrentPetition()   // 0x0042e2a0
{
    Petition.id_num |= -1;
    Petition.char_name[0] = 0;
    Petition.guide_handle[0] = 0;
    Petition.GmText[0] = 0;
    Petition.level = 0x3D;
    Petition.num_checkouts = 0;
    Petition.urgency = 0;
    Petition.user_handle[0] = 0;
    Petition.user_text[0] = 0;
    Petition.unavailable = 0;
    FillFields();   // 0x0042e2e8
}
