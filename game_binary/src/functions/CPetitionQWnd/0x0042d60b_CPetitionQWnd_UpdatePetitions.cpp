#include <string.h>  // strcmp (the real C runtime header)
#include "CPetitionQWnd.h"
// 0x0042d60b CPetitionQWnd_UpdatePetitions - attempt 1
// __thiscall, this=ESI, /Os, SEH (local CXStr dtor via __EH_prolog)
// Model: CTrainWnd_UpdateRight (PrintString + inline copy ctor SetWindowText vtable[0xec])
//        + CPetitionQWnd_FillFields (CEverQuest*, CXStr loop) + SetPriorityDisplay (color)
#include "Interlocked.h"



// CXStr for the loop temp (out-of-line copy ctor -> CALL 0x0040221d into AddString)
#include "CXStr.h"


#include "CListWnd.h"
#define VF virtual void

#undef VF

#include "CEverQuest.h"


void CPetitionQWnd::UpdatePetitions()   // 0x0042d60b
{
    CXStr name;
    int selIndex = -1;

    PetitionList->ClearAllSel(); // 0x00579cc0
    PetitionList->DeleteAll();

    int i = 0;
    if (g_pEverQuest->PetitionCount > 0) {
        do {
            if (g_pEverQuest->Petitions[i].Id > -1) {
                unsigned long color = 0xff00ff00;
                if (g_pEverQuest->Petitions[i].Priority == 1) {
                    color = 0xffffff00;
                }
                if (g_pEverQuest->Petitions[i].Priority >= 2) {
                    color = 0xffff0000;
                }
                CXStr temp(g_pEverQuest->Petitions[i].UserName);
                temp += " ";   // 0x005fbefc
                temp += g_pEverQuest->Petitions[i].Subject;
                int idx = PetitionList->AddString(temp, color, 0, 0); // 0x005797a0
                PetitionList->SetItemData(idx, i); // 0x00579d70
                if (strcmp(SelectedNumber, g_pEverQuest->Petitions[i].UserName) == 0) {  // 0x005c6940
                    selIndex = idx;
                }
            }
            i++;
        } while (i < g_pEverQuest->PetitionCount);
    }
    if (selIndex != -1) {
        PetitionList->SetCurSel(selIndex); // 0x00579af0
    }
    ((CXStr*)(&name))->PrintString("%d", g_pEverQuest->num_active); // 0x00578110; 0x005fb348
    PetitionTotal->SetWindowTextA(name);
}
