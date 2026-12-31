#include "CCursorAttachment.h"
#include "CItemDisplayWnd.h"
#include "EQ_Equipment.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007f69f4[];   // container of the data around 0x007f69f4
extern "C" unsigned char g_0x007f67f8[];   // container of the data around 0x007f67f8
#include "CHotButtonWnd.h"
#include "CInvSlotWnd.h"



#include "EQMisc.h"
extern "C" bool IsValidSpellIndex(int spell);  // 0x004d79ea; IsValidSpellIndex (cdecl)

#include "CEverQuest.h"




#include "CSidlScreenWnd.h"
int CHotButtonWnd::WndNotification(CXWnd* sender, unsigned int notif, void* data)   // 0x00420462
{
    int buttonIndex;
    int buttonCounter;
    if ((*(unsigned int*)&notif) == 1) {
        int initial = g_HotkeyPage;   // 0x007f69f6
        if ((int)sender == (int)PageLeftButton) {
            g_HotkeyPage--;   // 0x007f69f6
        } else if ((int)sender == (int)PageRightButton) {
            g_HotkeyPage++;   // 0x007f69f6
        }
        if (g_HotkeyPage != initial) {   // 0x007f69f6
            UpdatePage(); // 0x00420969
        }
        buttonIndex = 0;
        do {
            if ((int)sender != (int)Button[buttonIndex] && (int)sender != (int)InvSlot[buttonIndex] && (int)sender != (int)SpellGem[buttonIndex]) goto L_next1;
            {
                int cursorType;
                if (g_pCursorAttachment->Activated == 0 || (cursorType = g_pCursorAttachment->AttachType) < 4) {
                    DoHotButton((short)buttonIndex, true);   // 0x004209bd
                } else {
                    int prevId = -1;
                    int prevType = 0;
                    unsigned char st1 = ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Type;   // 0x007F69F6; 0x007f6862
                    if (cursorType != 1) {
                        if (st1 > 0) goto L_take1;
                    } else {
                        if (st1 > 0) goto L_take1;
                    }
                    goto L_sw1;
L_take1:
                    prevType = st1;
                    prevId = ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Id;   // 0x007F69F6; 0x007f6862
L_sw1:
                    switch (cursorType) {
                    case 4: ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Type = 4; goto storeAct1;   // 0x007F69F6; 0x007f6862
                    case 5: ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Type = 6; goto storeAct1;   // 0x007F69F6; 0x007f6862
                    case 6: ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Type = 3; goto storeAct1;   // 0x007F69F6; 0x007f6862
                    case 7:
                        { int curAct7 = g_pCursorAttachment->Index;
                        ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Id = (short)curAct7; }   // 0x007F69F6; 0x007f6862
                        if (((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Id < 2) {   // 0x007F69F6; 0x007f6862
                            ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Type = 1;   // 0x007F69F6; 0x007f6862
                        } else {
                            ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Type = 2;   // 0x007F69F6; 0x007f6862
                            ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Id = ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Id - 2;   // 0x007F69F6; 0x007f6862
                        }
                        goto afterCur1;
                    case 8: ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Type = 5; goto storeAct1;   // 0x007F69F6; 0x007f6862
                    case 9: ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Type = 7; goto storeAct1;   // 0x007F69F6; 0x007f6862
                    case 10: ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Type = 8; goto storeAct1;   // 0x007F69F6; 0x007f6862
                    default: goto afterCur1;
                    }
                storeAct1:
                    { int curActS = g_pCursorAttachment->Index;
                    ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Id = (short)curActS; }   // 0x007F69F6; 0x007f6862
                afterCur1: ;
                    if (prevType > 0) {
                        switch (prevType) {
                        case 6: prevType = 5; break;
                        case 4: prevType = 4; break;
                        case 1: prevType = 7; break;
                        case 2: prevType = 7; prevId += 2; break;
                        case 3: prevType = 6; break;
                        case 7: prevType = 9; break;
                        case 5: prevType = 8; break;
                        case 8: prevType = 10; break;
                        }
                        if (prevType == 8) {
                            EQ_PC* ci = g_pCharInfo;
                            int computed = -1;
                            if (ci != 0) {
                                EQ_Equipment* itemPtr = (EQ_Equipment*)(ci->Inventory[prevId]);
                                if (itemPtr != 0 && itemPtr->Type == 0) {
                                    if (IsStackable(itemPtr) != 0) {   // 0x004f0bd4
                                        computed = (itemPtr->StackCount - 1) / itemPtr->MaxCharges + 1;
                                    }
                                }
                            }
                            g_pCursorAttachment->Activate(InvSlot[buttonIndex]->Background, 8, prevId, computed);   // 0x0063d640; 0x00418abb
                            g_HotButtonDirty[g_HotButtonBank.Page * 10 + buttonIndex] = 1;   // 0x007F69F6; 0x007f6862, 0x007f67fd
                            g_pEverQuest->saveCustom(); // 0x00548348
                            break;
                        } else {
                            g_pCursorAttachment->Activate(0, prevType, prevId, -1);
                            g_HotButtonDirty[g_HotButtonBank.Page * 10 + buttonIndex] = 1;   // 0x007F69F6; 0x007f6862, 0x007f67fd
                            g_pEverQuest->saveCustom(); // 0x00548348
                            break;
                        }
                    } else {
                        g_pCursorAttachment->Deactivate();
                        g_HotButtonDirty[g_HotButtonBank.Page * 10 + buttonIndex] = 1;   // 0x007F69F6; 0x007f6862, 0x007f67fd
                        g_pEverQuest->saveCustom(); // 0x00548348
                        break;
                    }
                }
                break;
            }
L_next1:
            buttonIndex++;
        } while (buttonIndex < 10);
    } else if ((*(unsigned int*)&notif) == 3) {
        buttonCounter = 0;
        do {
            if ((int)sender != (int)Button[buttonCounter] && (int)sender != (int)SpellGem[buttonCounter]) goto L_next3;
            {
                DoHotButtonRightClick((short)buttonCounter); // 0x00420cc6
                break;
            }
L_next3:
            buttonCounter++;
        } while (buttonCounter < 10);
    } else if ((*(unsigned int*)&notif) == 0x16) {
        buttonIndex = 0;
        do {
            if ((int)sender != (int)Button[buttonIndex] && (int)sender != (int)InvSlot[buttonIndex] && (int)sender != (int)SpellGem[buttonIndex]) goto L_next16;
            {
                if (g_pCursorAttachment->Activated == 0) {
                    if (((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Type > 0) {   // 0x007F69F6; 0x007f6862
                        int action = ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Id;   // 0x007F69F6; 0x007f6862
                        int actArg = ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Type;   // 0x007F69F6; 0x007f6862
                        switch (actArg) {
                        default: goto skip16;
                        case 6: actArg = 5; break;
                        case 4: actArg = 4; break;
                        case 1: actArg = 7; break;
                        case 2: actArg = 7; action += 2; break;
                        case 3: actArg = 6; break;
                        case 7: actArg = 9; break;
                        case 5: actArg = 8; break;
                        case 8: actArg = 10; break;
                        }
                        if (actArg == 8) {
                            EQ_PC* ci = g_pCharInfo;
                            int computed = -1;
                            if (ci != 0) {
                                EQ_Equipment* itemPtr = (EQ_Equipment*)(ci->Inventory[action]);
                                if (itemPtr != 0 && itemPtr->Type == 0) {
                                    if (IsStackable(itemPtr) != 0) {   // 0x004f0bd4
                                        computed = (itemPtr->StackCount - 1) / itemPtr->MaxCharges + 1;
                                    }
                                }
                            }
                            g_pCursorAttachment->Activate(InvSlot[buttonIndex]->Background, 8, action, computed);   // 0x0063d640; 0x00418abb
                        } else {
                            g_pCursorAttachment->Activate(0, actArg, action, -1);
                        }
skip16:
                        ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Type = 0;   // 0x007F69F6; 0x007f6862
                        ((HotButtonSlot*)g_HotButtonSlots)[buttonIndex + g_HotButtonBank.Page * 10].Id = -1;   // 0x007F69F6; 0x007f6862
                        g_HotButtonDirty[g_HotButtonBank.Page * 10 + buttonIndex] = 1;   // 0x007F69F6; 0x007f6862, 0x007f67fd
                        g_pEverQuest->saveCustom(); // 0x00548348
                        skipped16: ;
                    }
                }
                break;
            }
L_next16:
            buttonIndex++;
        } while (buttonIndex < 10);
    } else if ((*(unsigned int*)&notif) == 0x17) {
        buttonCounter = 0;
        for (; buttonCounter < 10; buttonCounter++) {
            if (!((int)sender == (int)SpellGem[buttonCounter]
                && IsValidSpellIndex(g_pCharInfo->MemorizedSpell[((HotButtonSlot*)g_HotButtonSlots)[buttonCounter + g_HotButtonBank.Page * 10].Id]))) continue;   // 0x004d79ea; 0x007F69F6; 0x007f6862
                g_pItemDisplayWnd->SetSpell(g_pCharInfo->MemorizedSpell[((HotButtonSlot*)g_HotButtonSlots)[buttonCounter + g_HotButtonBank.Page * 10].Id], 1, -1);   // 0x007F69F6; 0x007f6862
                g_pItemDisplayWnd->Activate();
            break;
        }
    } else if ((*(unsigned int*)&notif) == 0x19) {
        buttonCounter = 0;
        do {
            if ((int)sender != (int)SpellGem[buttonCounter]) goto L_next19;
            {
                if (g_pItemDisplayWnd->IsActivated != 0) {
                    g_pItemDisplayWnd->Deactivate();
                }
                break;
            }
L_next19:
            buttonCounter++;
        } while (buttonCounter < 10);
    }
    return CSidlScreenWnd::WndNotification(sender, (*(unsigned int*)&notif), data); // 0x0056e920
}
