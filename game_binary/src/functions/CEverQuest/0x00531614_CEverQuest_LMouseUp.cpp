#include "EQ_Columns.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_Bag.h"
#include "EQ_Guide.h"
#include "EQ_CharCreateS.h"
#include "EQ_CharSelS.h"
#include "EQ_Requestor2.h"
#include "EQ_Requestor.h"
#include "EQ_TextIO.h"
#include "EQ_Book.h"
#include "EQ_3DView.h"
#include "EQ_ItemData.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "CDisplay.h"
#include "CInventoryWnd.h"
#include "CCursorAttachment.h"
#include "EQ_Equipment.h"
#include "EQ_Item.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
// Left on purpose (measured): the viewport's top and bottom (g_viewport_top / g_viewport_bottom, EQMisc.h) are read here
// from 0x00798540 + 0xA / + 0xE; through those aliases (their own base symbols) the object's first code section is 4360 bytes, not 4362.
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x0063beb0; // oldScreenMode
extern int g_0x00798630; // _MouseLeftClickTimer
extern "C" int g_0x00798738; // unknown int (the C name 0x00530829 defines -- SH)
extern "C" int g_0x007d0254; // g_actionInProgress; C, decided for this address
extern int g_0x007f949c; // EQItemList list head (is_item_actor this)
// 0x00531614 CEverQuest_LMouseUp
// member function CEverQuest::LMouseUp(short x, short y), ECX=this, RET 8, EBX=0 zero cache
#include "EQMoneyList.h"

extern "C" unsigned char g_0x008092d8;  // is_new_ui (byte)
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" unsigned char g_0x00798570;  // g_isSwimming (byte)

extern "C" int g_0x007d0258;  // g_characterStatusEffect

class CConfirmationDialog;
#include "CContainerMgr.h"
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager
#include "EQ_Main.h"
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (object base)

// cdecl callees
extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
extern "C" void __cdecl send_message(int world, int opcode, int* data, int size, int flag);  // 0x0054e51a; send_message
#include "EQMisc.h"

// EQ_Main::MoveItem -- member call, ECX = g_0x007f9574, RET 0x10 (every solved caller:
// 0x004dfc2a / 0x004e590c / 0x00495861 / 0x0043e76c load ecx,[0x7f9574] before call 0x47db86)

// thiscall callees (via stub structs)
struct EQ_Overlay;  // incomplete (used only as opaque pointer)
#include "EQ_Overlay.h"
// on purpose: Ov and View3D give EQ_Overlay::MouseUp (0x0046a224) and EQ_3DView::MouseUp (0x0043c8af) a second link name, so the
// compiler does not merge these identical calls (g_pCharSelS->MouseUp / g_p3DView->MouseUp here: 20 bytes shorter, measured)
struct Ov {
    int MouseUp(short btn, short x, short y);   // 0x0046a224's second function (defined in its file, fold line) -- the definer's short button
};     // EQ_Overlay::MouseUp
struct View3D {
    int MouseUp(short btn, short x, short y);   // 0x0043c8af's second function (defined in its file, fold line) -- the definer's short button
};   // EQ_3DView::MouseUp
struct ItemList {
};                // EQItemList::is_item_actor

#include "StringTable.h"
 // StringTable::getString


#include "CEverQuest.h"
#include "EQItemList.h"
#include "CConfirmationDialog.h"
#include "EQPMInfo.h"
#include "Packets.h"   // groundDelete 0x402B / 0x4008, moveMoney 0x412D, TradeRequest_Struct 0x40D1 (out)
extern "C" char strings_IsNotInAGuild[];   // 0x00612668 (the block; uses below at offsets into it)
void CEverQuest::LMouseUp(short x, short y)   // 0x00531614
{
    int zero = 0;
    char tradeFarMessage[0x80];
    moveMoney coin;   // message 0x412D: the cursor's coins into the trade window
    int msg[2];
    int entity;
    struct TS { int count; TradeRequest_Struct req; } ts;   // req: message 0x40D1 (the trade request)
    EQ_Item* h;
    EQ_Equipment* held4;
    unsigned char ttType;
    unsigned char a;
    unsigned char t;
    EQ_Overlay* overlay;
    EQ_Overlay* ov;
    int m1 = -1;

    if (g_bNewUI != 0) {
        if (g_WaitingForServerAck != 0) return;
        if (is_right_mouse_look_down != 0) { g_MouseForward = 0; return; }   // 0x00798570; 0x007985ea
        if ((unsigned int)(g_pDisplay->GameTimeMs- g_0x00798630) > 0x2ee) return;
        if (g_pCursorAttachment != 0) g_pCursorAttachment->RemoveAttachment(); // 0x00419474
        int clicked = (int)g_pEverQuest->ClickedPlayer(x, y); // 0x00547182
        if (clicked != 0) {
            if ((short)((EQPlayer*)clicked)->Race == RACE_HORSE) {
                int actor = (int)((EQPlayer*)clicked)->ActorInfo;
                if (actor != 0) {
                    EQPlayer* sub = ((EQPMInfo*)actor)->Rider;
                    if ((int)sub != 0) clicked = (int)sub;
                }
            }
            LeftClickedOnPlayer((EQPlayer*)clicked);
            return;
        }
        // clicked == 0
        if ((int)g_pSelf->ActorInfo->AttachedEntity == 0 && g_pTradeTarget == 0) {
            short vpY2 = (*(short*)((unsigned char*)&g_0x00798540 + 0xe));   // g_viewport_bottom, read from 0x00798540 on purpose (the label at the top of the file)
            short vpX2 = g_viewport_right;
            EQ_PC* pci = g_pCharInfo;
            EQ_Equipment* held = (EQ_Equipment*)(pci->Inventory[0]);
            if (held == 0 || x > vpX2 || y > vpY2 ||
                x < g_viewport_left || y < (*(short*)((unsigned char*)&g_0x00798540 + 0xa))) {   // g_viewport_top, read from 0x00798540 on purpose (the label at the top of the file)
                unsigned char uiHit = g_pDisplay->CursorMoneyType;
                if (uiHit != 0 && x <= g_viewport_right && y <= (*(short*)((unsigned char*)&g_0x00798540 + 0xe)) && x >= g_viewport_left && y >= (*(short*)((unsigned char*)&g_0x00798540 + 0xa))) return;   // g_viewport_top and g_viewport_bottom, read from 0x00798540 on purpose (the label at the top of the file)
                if (g_pDisplay->CursorMoneyType!= 0) goto clickSwitch;
                if (held == 0) {
                    if (g_bNewUI != 0 && g_pContainerMgr != 0 &&   // 0x0063d6b8
                        g_pContainerMgr->WorldContainer != 0) return;   // 0x0063d6b8
                    int* actor = (int*)(g_pDisplay->GetClickedActor((int)x, (int)y, 0)); // 0x004b008a
                    int* item = ((EQItemList*)(((ItemList*)g_pEQItemList)))->is_item_actor((int)(actor)); // 0x007f949c; 0x004eeee3
                    if (item != 0 &&
                        g_pDisplay->TrueDistance( // 0x004b1ed3
                            g_pSelf->Y,
                            g_pSelf->X,
                            g_pSelf->Z,
                            *(float*)((char*)item + 0x98),
                            *(float*)((char*)item + 0x94),
                            *(float*)((char*)item + 0x90), 1.0f) < 20.0f) {
                        groundDelete clickObject;   // message 0x402B (Server's ClickObject): pick up this ground item
                        clickObject.DropID = *(int*)((char*)item + 0xc);
                        clickObject.SpawnID = (short)g_pSelf->SpawnId;
                        EQTRACE(strings_IsNotInAGuild + 564, (int)*(short*)((char*)item + 8), clickObject.DropID);   // 0x00402314; 0x0061289c
                        g_WaitingForServerAck++;
                        g_WaitingForNPC++;
                        if (passed_solo == 0 && passed_tutorial == 0)
                            send_message((int)&g_world, OP_ClickObject, (int*)&clickObject, sizeof(clickObject), 1);   // 0x0054e51a
                        g_pInventoryWnd->Activate(); // 0x004214aa
                        return;
                    }
                }
            } else if (held->Type != 0 ||
                       (held->Skill != 0xc &&
                        held->Skill != 0x21 &&
                        held->Skill != 0x27)) {
                if (CanDrop((EQ_Item*)((EQ_Item*)(held)), (int)(1)) == 0) return;
                if (g_FastDrop == 1) goto dropToGround;
                if (g_FastDrop == -1) { dsp_chat(g_pStringTable->getString(STR_YOU_CURRENTLY_CANNOT_DROP_ITEMS_GOTO, 0)); return; } // 0x007f9490; 0x00550efe
                {
                char dropMsgA[0x200];
                build_token_string_PARAM((char*)(dropMsgA), (int)(STR_ARE_YOU_SURE_YOU_WISH_TO_DROP), g_pCharInfo->Inventory[0]->Name, 0, 0, 0, 0, 0, 0, 0, 0);
                if (g_pConfirmationDialog->Activated != 0) return;   // 0x0063d5d4
                g_pConfirmationDialog->Activate(0x15, 20000, dropMsgA); // 0x0063d5d4; 0x00415a80
                return;
                }
            }
        }
clickSwitch:
        g_pEverQuest->ClickedSwitch(x, y); // 0x00547034
        return;
    }
    // is_new_ui == 0  (classic UI)
    if (0) {
view3dC:
        ((View3D*)g_p3DView)->MouseUp(0, x, y);   // 0x0043c8af
        return;
    }
    msg[1] = m1;
    if (g_pCharCreateS != 0) {
        g_pCharCreateS->StatDirection = 1;
        g_pCharCreateS->Unknown1BBC = 0;
        g_pCharCreateS->MouseDown = 0;
        g_pCharCreateS->PressedButton = (short)m1;
        g_pCharCreateS->AlignmentDragging = 0;
        if (g_pCharCreateS->MouseUp(0, x, y) != 0) return;
    }
    if (g_pCharSelS != 0) {
        g_pCharSelS->MouseDown = 0;
        g_pCharSelS->PressedButton = (short)m1;
        g_pRequestor2->MouseDown = 0;
        g_pRequestor2->PressedButton = (short)m1;
        if (g_pRequestor2->MouseUp(0, x, y) != 0) return;
        ((Ov*)g_pCharSelS)->MouseUp(0, x, y);   // 0x0046a224
        return;
    }
    if (g_pDisplay->is_3dON() == 0) return; // 0x004a3ca8
    if (g_pEQMain == 0) return;
    if (g_ScreenMode == 3) {
        if (is_right_mouse_look_down == 0) return;   // 0x007985ea
        goto swimZero;
    } else {
        g_pRequestor->MouseDown = 0;
        g_pRequestor->PressedButton = (short)m1;
        g_pEQMain->MouseIsDown = 0;
        g_pEQMain->ReleasedAction = g_pEQMain->PressedAction;
        g_pEQMain->PressedAction = (short)m1;
        g_pEQMain->LastActionCode = (short)m1;
        g_pEQMain->List0ScrollDragging = 0;
        g_pEQMain->GmTeachableScrollDragging = 0;
        g_pEQMain->GmKnownScrollDragging = 0;
        g_pEQMain->TrackScrollDragging = 0;
        g_pBag2->MouseDown = 0;
        g_pBag1->MouseDown = 0;
        g_pBag1->PressedButton = (short)m1;
        g_pBag2->PressedButton = (short)m1;
        g_pBook->MouseDown = 0;
        g_pBook->PressedButton = (short)m1;
        g_pHSlider->MouseDown = 0;
        g_pHSlider->PressedButton = (short)m1;
        g_pHSlider->Dragging = 0;
        g_pHSlider2->MouseDown = 0;
        g_pHSlider2->PressedButton = (short)m1;
        g_pHSlider2->Dragging = 0;
        g_pTextIO->PressedButton = (short)m1;
        g_pTextIO->ThumbDragging = 0;
        g_pTextIO->Unknown1E6 = 0;
        g_pTextIO->Unknown1E4 = (short)m1;
        g_pTextIO->MouseDown = 0;
        if (is_right_mouse_look_down != 0) goto swimZero;   // 0x007985ea
    }
    // 0x531b66
    if (g_WaitingForServerAck != 0) return;
    {
        EQ_Main* mainUI = g_pEQMain;
        if (mainUI->CurrentScreen >= 8) {
            ((Ov*)mainUI)->MouseUp(0, x, y);   // 0x0046a224
            return;
        }
    }
    if (g_ScreenMode == 1) {
        if (g_pItemData->Active != 0) return;
        if (g_pRequestor->MouseUp(0, x, y) != 0) return;
        EQ_Overlay* ovA = g_pHSlider2;
        if (ovA->Active != 0) { ovA->MouseUp(0, x, y); return; }   // 0x0046a224
        EQ_Overlay* ovB = g_pHSlider;
        if (ovB->Active != 0) { ovB->MouseUp(0, x, y); return; }   // 0x0046a224
        else if (g_pBag2->MouseUp(0, x, y) != 0) return;
        if (g_pBag1->MouseUp(0, x, y) != 0) return;
        if (g_pBook != 0 && g_pBook->Active != 0 &&
            g_pBook->MouseUp(0, x, y) != 0) return;
        if (g_pGuide != 0 && g_pGuide->Active != 0 &&
            g_pGuide->MouseUp(0, x, y) != 0) return;
        if (g_pColumns != 0 && g_pColumns->Active != 0 &&
            g_pColumns->MouseUp(0, x, y) != 0) return;
        if (g_pEQMain->SocialEditOpen == 0 &&
            g_pTextIO->MouseUp(0, x, y) != 0) return;
        if (g_pEQMain->MouseUp(0, x, y) != 0) return;
        g_pDisplay->CursorHasHotButton= 0;
        if ((unsigned char)g_pEQMain->CurrentScreen == 5) return;
        entity = (int)g_pEverQuest->ClickedPlayer(x, y); // 0x00547182
    } else {
        if (g_pRequestor->MouseUp(0, x, y) != 0) return;
        if (g_pItemData->Active != 0) return;
        EQ_Overlay* ovA = g_pHSlider2;
        if (ovA->Active != 0) { ovA->MouseUp(0, x, y); return; }   // 0x0046a224
        EQ_Overlay* ovB = g_pHSlider;
        if (ovB->Active != 0) { ovB->MouseUp(0, x, y); return; }   // 0x0046a224
        else if (g_pBag2->MouseUp(0, x, y) != 0) return;
        if (g_pBag1->MouseUp(0, x, y) != 0) return;
        if (g_pGuide != 0 && g_pGuide->Active != 0 &&
            g_pGuide->MouseUp(0, x, y) != 0) return;
        if (g_pColumns != 0 && g_pColumns->Active != 0 &&
            g_pColumns->MouseUp(0, x, y) != 0) return;
        if (g_pEQMain->SocialEditOpen == 0 &&
            g_pTextIO->MouseUp(0, x, y) != 0) return;
        if (g_pEQMain->MouseUp(0, x, y) != 0) return;
        g_pDisplay->CursorHasHotButton= 0;
        entity = (int)g_pEverQuest->ClickedPlayer(x, y); // 0x00547182
    }
    // afterChains (0x531dbd): ClickedPlayer + trade/drop logic
    // ClickedPlayer duplicated into both overlay arms (cross-jumped tail)
    ts.count = entity;
    if (entity != 0) {
        a = ((EQPlayer*)entity)->Type;
        if (a == 0 || a == 1) {
    if ((int)((EQPlayer*)entity)->ActorInfo != 0 && (int)((EQPlayer*)entity)->ActorInfo->Rider == 0) {
        h = g_pCharInfo->Inventory[0];
        if (h == 0 && g_pDisplay->CursorMoneyType== 0) goto view3d;
        if (g_pEQMain->TradeOpen != 0) {
        if (g_pTradeTarget == 0) return;
        if (entity != (int)g_pTradeTarget) return;
        if (g_pEQMain->TradeAcceptedSelf != 0) return;
        ttType = g_pTradeTarget->Type;
        ts.count = ((ttType == 1) ? 4 : 8);
        if (h != 0) {
            if (g_pTradeTarget->Class != CLASS_UNKNOWN) { if (ttType == 1) goto L_cd; if (CanDrop(h, (int)(1)) == 0) return; } else { if (ttType == 1) goto L_cd; if (CanDrop(h, (int)(1)) == 0) return; }
L_cd:
            if (IsStackable((EQ_Item*)(((void*)g_pCharInfo->Inventory[0]))) != 0) {   // 0x004f0bd4
                int i = 0;
                if (ts.count > 0) {

                do {
                    EQ_Item* heldp = g_pCharInfo->Inventory[0];
                    if (heldp != 0) {
                        EQ_Item* slotv = g_pEQMain->TradeMyItems[i];
                        if (slotv != 0 &&
                            heldp->ID == slotv->ID) {
                            if (SwapCombine(g_pCharInfo->Inventory, &g_pEQMain->TradeMyItems[i], (short)(0), (short)(i + 0xbb8)) != 0)
                                msg[1] = i;
                        }
                    }

                    i++;
                } while (i < ts.count);
                }
            }
            if (g_pCharInfo->Inventory[0] != 0) {
                for (int i = 0; i < ts.count; i++) {
                    if (g_pCharInfo->Inventory[0] != 0 &&
                        g_pEQMain->TradeMyItems[i] == 0) {
                        g_pEQMain->MoveItem(0, i + 0xbb8, 0, 1); // 0x0047db86
                        msg[1] = i;
                    }
                }
            }
            if (g_pCharInfo->Inventory[0] == 0)
                g_pDisplay->CursorHasItem= 0;
            else
                g_pDisplay->CursorHasItem= 1;
            if ((short)msg[1] == -1) {
                dsp_chat(g_pStringTable->getString(STR_ALL_YOUR_TRADE_SLOTS_ARE_FULL, 0), 0xa, 1); // 0x007f9490; 0x00550efe
                return;
            }
        }
        if (g_pDisplay->CursorMoneyType!= 0) {
            g_pEQMain->TradeAcceptedSelf = 0;
            g_pEQMain->TradeAcceptedOther = 0;
            coin.to = 3;
            coin.from = 0;
            if (g_pCharInfo->CursorPlatinum > 0) {
                coin.typeFrom = 3; coin.typeTo = 3;
                coin.amt = g_pCharInfo->CursorPlatinum;
                send_message((int)&g_world, OP_MoveCoin, (int*)&coin, sizeof(coin), 1);   // 0x0054e51a
                g_pEQMain->TradeMyMoney[0] += g_pCharInfo->CursorPlatinum;
                g_pCharInfo->CursorPlatinum = 0;
            }
            if (g_pCharInfo->CursorGold > 0) {
                coin.typeFrom = 2; coin.typeTo = 2;
                coin.amt = g_pCharInfo->CursorGold;
                send_message((int)&g_world, OP_MoveCoin, (int*)&coin, sizeof(coin), 1);   // 0x0054e51a
                g_pEQMain->TradeMyMoney[1] += g_pCharInfo->CursorGold;
                g_pCharInfo->CursorGold = 0;
            }
            if (g_pCharInfo->CursorSilver > 0) {
                coin.typeFrom = 1; coin.typeTo = 1;
                coin.amt = g_pCharInfo->CursorSilver;
                send_message((int)&g_world, OP_MoveCoin, (int*)&coin, sizeof(coin), 1);   // 0x0054e51a
                g_pEQMain->TradeMyMoney[2] += g_pCharInfo->CursorSilver;
                g_pCharInfo->CursorSilver = 0;
            }
            if (g_pCharInfo->CursorCopper > 0) {
                coin.typeFrom = 0; coin.typeTo = 0;
                coin.amt = g_pCharInfo->CursorCopper;
                send_message((int)&g_world, OP_MoveCoin, (int*)&coin, sizeof(coin), 1);   // 0x0054e51a
                g_pEQMain->TradeMyMoney[3] += g_pCharInfo->CursorCopper;
                g_pCharInfo->CursorCopper = 0;
            }
            g_pDisplay->CursorMoneyType= 0;
        }
view3d:
        ((View3D*)g_p3DView)->MouseUp(0, x, y);   // 0x0043c8af
        return;
        }
    if (g_pEQMain->CurrentScreen >= 5) goto view3d;
    if (g_WaitingForNPC != 0) goto view3d;
    if ((int)g_pSelf->ActorInfo->AttachedEntity != 0) goto view3d;
    if (g_pTradeTarget != 0) goto view3d;
    {
        if (g_pDisplay->PlayerDistance((EQPlayer*)entity, g_pSelf, 1.0f) // 0x004b1f80
                > ((EQPlayer*)entity)->ModelHeightOffset + 20.0f) {
            build_token_string_PARAM((char*)(tradeFarMessage), (int)(STR_YOU_ARE_TOO_FAR_AWAY_FROM_TO), (char*)((int)stripName(((EQPlayer*)entity)->Name)), 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(tradeFarMessage); // 0x005380fd
            goto view3d;
        } else {
            if ((short)g_pSelf->SpawnId == (short)((EQPlayer*)entity)->SpawnId) goto view3d;
            if (g_pEQMain == 0) goto view3d;
            if ((int)g_pSelf->ActorInfo->DeathTimer != 0) goto view3d;
            if (g_CampingInProgress != 0) goto view3d;   // 0x00798738
            if (g_pSelf->VisibilityState != 0) goto view3d;
            h = g_pCharInfo->Inventory[0];
            if ((short)((EQPlayer*)entity)->SpawnId != g_viewport_left) { if (h == 0) goto noH; } else { if (h == 0) goto noH; }
            {
                if (((EQPlayer*)ts.count)->Type == 1) {   // ts.count still holds entity here (line 336)
                    ts.req.to_id = (short)((EQPlayer*)entity)->SpawnId;
                    ts.req.from_id = (short)g_pSelf->SpawnId;
                    send_message((int)&g_world, OP_TradeRequest, (int*)&ts.req, sizeof(ts.req), 1);   // 0x0054e51a
                } else {
                    if (CanDrop(h, (int)(1)) == 0) return;
                    ts.req.to_id = (short)((EQPlayer*)ts.count)->SpawnId;
                    ts.req.from_id = (short)g_pSelf->SpawnId;
                    send_message((int)&g_world, OP_TradeRequest, (int*)&ts.req, sizeof(ts.req), 1);   // 0x0054e51a
                }
            }
        noH:
            if (g_pDisplay->CursorMoneyType!= 0) {
                ts.req.to_id = (short)((EQPlayer*)ts.count)->SpawnId;
                ts.req.from_id = (short)g_pSelf->SpawnId;
                send_message((int)&g_world, OP_TradeRequest, (int*)&ts.req, sizeof(ts.req), 1);   // 0x0054e51a
            }
            goto view3d;
        }
    }
        }
        }
    }

    if (g_pEQMain == 0 || g_WaitingForNPC != 0 ||
        g_pCharInfo->Deity == DEITY_MNPC) {
view3dB:
        g_p3DView->MouseUp(0, x, y);   // 0x0043c8af
        return;
    }
    if (entity != 0 && (int)((EQPlayer*)entity)->ActorInfo != 0 &&
        (int)((EQPlayer*)entity)->ActorInfo->Rider != 0) goto view3dC;
    if ((int)g_pSelf->ActorInfo->AttachedEntity != 0) goto view3d;
    if (g_pTradeTarget != 0) goto view3d;
    if (g_pEQMain->TradeOpen != 0) goto view3d;
        held4 = (EQ_Equipment*)(g_pCharInfo->Inventory[0]);
    {
        short vp2y = (*(short*)((unsigned char*)&g_0x00798540 + 0xe));   // g_viewport_bottom, read from 0x00798540 on purpose (the label at the top of the file)
        short vp2x = g_viewport_right;
        if (held4 == 0 || x > vp2x || y > (*(short*)((unsigned char*)&g_0x00798540 + 0xe)) || x < g_viewport_left || y < (*(short*)((unsigned char*)&g_0x00798540 + 0xa))) goto afterHeld4;   // g_viewport_top and g_viewport_bottom, read from 0x00798540 on purpose (the label at the top of the file)
        if (held4 == 0) goto afterHeld4;
        {
        if (held4->Type != 0 ||
            (t = held4->Skill, t != 0xc && t != 0x21) && t != 0x27) {
        if (CanDrop((EQ_Item*)((EQ_Item*)(held4)), (int)(1)) == 0) return;
        if (g_FastDrop == 1) goto dropToGround;
        if (g_FastDrop == -1) { dsp_chat(g_pStringTable->getString(STR_YOU_CURRENTLY_CANNOT_DROP_ITEMS_GOTO, 0)); return; } // 0x007f9490; 0x00550efe
        {
        char dropMsgB[0x200];
        build_token_string_PARAM((char*)(dropMsgB), (int)(STR_ARE_YOU_SURE_YOU_WISH_TO_DROP), g_pCharInfo->Inventory[0]->Name, 0, 0, 0, 0, 0, 0, 0, 0);
        if (g_bNewUI != 0) {
            if (g_pConfirmationDialog->Activated != 0) return;   // 0x0063d5d4
            g_pConfirmationDialog->Activate(0x15, 20000, dropMsgB); // 0x0063d5d4; 0x00415a80
            return;
        }
        g_pRequestor->RequestType = 0x15;
        g_pRequestor->Activate();
        g_pRequestor->ExpireTime = g_pDisplay->GameTimeMs+ 20000;
        strcpy(g_pRequestor->Message, dropMsgB);  // 0x005c63c0
        return;
        }
        }
        g_p3DView->MouseUp(0, x, y);   // 0x0043c8af
        return;
        }
afterHeld4:
        unsigned char d41 = g_pDisplay->CursorMoneyType;
        if (d41 != 0 && x <= vp2x && y <= vp2y &&
            x >= g_viewport_left && y >= (*(short*)((unsigned char*)&g_0x00798540 + 0xa))) return;   // g_viewport_top, read from 0x00798540 on purpose (the label at the top of the file)
        if (g_pDisplay->CursorMoneyType!= 0) goto view3d;
        if (held4 == 0) {
        int* actor = (int*)(g_pDisplay->GetClickedActor((int)x, (int)y, 0)); // 0x004b008a
        int* item = ((EQItemList*)(((ItemList*)g_pEQItemList)))->is_item_actor((int)(actor)); // 0x007f949c; 0x004eeee3
        if (item != 0 &&
            g_pDisplay->TrueDistance( // 0x004b1ed3
                g_pSelf->Y, g_pSelf->X,
                g_pSelf->Z, *(float*)((char*)item + 0x98),
                *(float*)((char*)item + 0x94), *(float*)((char*)item + 0x90), 1.0f) < 20.0f) {
            groundDelete clickObject;   // message 0x402B (Server's ClickObject): pick up this ground item
            clickObject.DropID = *(int*)((char*)item + 0xc);
            clickObject.SpawnID = (short)g_pSelf->SpawnId;
            EQTRACE(strings_IsNotInAGuild + 564, (int)*(short*)((char*)item + 8), clickObject.DropID);   // 0x00402314; 0x0061289c
            g_WaitingForServerAck++;
            g_WaitingForNPC++;
            if (passed_solo == 0 && passed_tutorial == 0)
                send_message((int)&g_world, OP_ClickObject, (int*)&clickObject, sizeof(clickObject), 1);   // 0x0054e51a
            if (g_bNewUI != 0) return;
            if (g_ScreenMode == 2 && g_mouse_screen_res_x == 0x280) {
                g_0x0063beb0 = 2;
                g_ScreenMode = 1;
                if (g_pEQMain != 0) g_pEQMain->NeedsRedraw = 1;
                g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
            }
            g_pEQMain->Deactivate();   // vtable slot 2
            g_pEQMain->CurrentScreen = 4;
            g_pEQMain->Activate();   // vtable slot 1
            return;
        }
        int* money = (int*)EQMoneyList::top->is_money_actor((T3D_tagACTORINSTANCE*)actor);  // top 0x007f94a0, is_money_actor 0x00503a43
        if (money == 0) goto view3d;
        if (g_pDisplay->TrueDistance( // 0x004b1ed3
                g_pSelf->Y, g_pSelf->X,
                g_pSelf->Z, *(float*)((char*)money + 0x38),
                *(float*)((char*)money + 0x3c), *(float*)((char*)money + 0x40), 1.0f) >= 20.0f)
            goto view3d;
        {
        groundDelete clickMoney;   // message 0x4008 (Server's MoneyUpdate): pick up these coins from the ground
        clickMoney.DropID = *(int*)((char*)money + 0x18);
        clickMoney.SpawnID = (short)g_pSelf->SpawnId;
        g_WaitingForServerAck++;
        if (passed_solo != 0) return;
        if (passed_tutorial != 0) return;
        send_message((int)&g_world, OP_MoneyUpdate, (int*)&clickMoney, sizeof(clickMoney), 1);   // 0x0054e51a
        if (money == 0) goto view3dC;
        return;
        }
        }
    }
    goto view3d;

swimZero:
    g_MouseForward = 0;   // 0x00798570
    return;
dropToGround:
    g_pEverQuest->DropHeldItemOnGround(1); // 0x00530d7e
    return;
}
