#include "EQ_Book.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_ItemData.h"
#include "EqSoundManager.h"
#include "CDisplay.h"
#include "EQ_Container.h"
#include "EQ_Equipment.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x00798580[];   // container of the data around 0x00798580
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x00798624; // rightClickProcessed
extern "C" int g_0x007d0254; // actionInProgress; C, decided for this address
#include "EQ_Note.h"
// 0x0043e76c EQ_Bag_ProcessButton  member fn, ECX=this=ESI, RET 8

#include "EQ_Main.h"
extern "C" int   g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

#include "EQMisc.h"
extern "C" int   __cdecl CanGoInBag(int, int, int);              // 0x004f11a3; CanGoInBag
extern "C" void  __cdecl send_message(int, int, void*, int, int);  // 0x0054e51a; send_message

#include "EQ_Overlay.h"
#include "CEverQuest.h"
#include "EQ_Item.h"

#include "StringTable.h"




#include "EQ_Bag.h"
#include "EQ_HSlider2.h"
void EQ_Bag::ProcessButton(short buttonGroup, short button)   // 0x0043e76c
{
    char   itemName[128];
    char   message[128];
    doCombine pk;   // message 0x4105: combine the items in this bag
    EQ_Container* bagPtr;
    int    count;
    int    counter;
    int    one = 1;
    EQ_Main* em;

    Unknown0AC = 0;

    char cls = g_pEQMain->CurrentScreen;
    if (cls == 5) {
        if (g_pEQMain->LearningSpellId != -1) return;
    }
    if (cls = g_pEQMain->CurrentScreen, cls == 5) {
        if (g_pEQMain->MemorizingSpellId != -1) return;
    }

    LastButtonGroup = buttonGroup;
    LastButton = button;

    if (MouseDown != 0) {
        if (IsMoving == 0)
            PressedButton = button;
        if (buttonGroup != 1) return;
        if (g_0x00798624 == 0) return;
        if (button < 0) return;
        EQ_Container* cont = Container;
        if (button >= (short)cont->Capacity) return;
        EQ_Item* it = cont->items[button];
        if (it == 0) return;
        g_pItemData->Item = it;
        g_pItemData->Activate();
        return;
    }

    PressedButton = (short)0xffff;

    EQ_Equipment* item = 0;
    if (buttonGroup == (short)one) {
        if (g_pEQMain->MerchantOpen != 0) goto L_e8c5;
        if (g_ScreenMode != one) goto L_e8c5;
        EQ_Container* cont = Container;
        if (button >= (short)cont->Capacity) goto L_e8c5;
        item = (EQ_Equipment*)(cont->items[button]);
        if (item == 0) goto L_e8c5;
        if (item->Type == 2) {
            if (g_pBook->Active != 0) {
                if (g_pBook->IsActive() != 0 && // 0x0049cdab
                    (int)g_pBook->Item == (int)item) {
                    g_pBook->Deactivate();
                }
                goto L_e8c5;
            }
            g_pBook->Item = (EQ_Note*)item;
            g_pBook->Item->SendTextRequestMsg(); // 0x004ce45d
            goto L_e8c5;
        }
        if (item->Type != 0) goto L_e8c5;
        if (g_pEQMain->InspectActive != 0) goto L_e8c5;
        if (g_pEQMain->LootOpen != 0) goto L_e8c5;
        if ((char)item->Skill != '*') goto L_e8c5;
        int scan = 0;
        int idx = -1;
        while ((short)scan < 0x1e) {
            if ((int)g_pCharInfo->Inventory[(short)scan] == (int)cont) {
                idx = (short)scan;
                break;
            }
            scan = scan + 1;
        }
        if (idx == -1) goto L_e8ca;
        g_pEverQuest->ApplyPoison(item->InstanceId); // 0x00545c08
        goto L_ea68;
    }
    else {
L_ea68:
    if (buttonGroup == 0) {
        if (IsMoving != 0) {
            IsMoving = 0;
            return;
        }
        if (button == 10) {
            Deactivate();
            EQ_HSlider2* hs = g_pHSlider2;
            if (hs == 0) return;
            if (hs->Active == 0) return;
            hs->Deactivate();
            return;
        }
        if (button == 0xc) {
            if (g_pCharInfo->Inventory[0] != 0) return;
            if ((int)mouse_client_y >= DestRect[1] + 0x50) return;   // 0x00798582
            IsMoving = one;
            return;
        }
        if (TradeTargetBag != 0) return;
        if (TradeMyBag != 0) return;
        if (button == 0xb) {
            if (BankBag != 0) return;
            EQ_Container* bag = Container;
            EQ_PC* ci = g_pCharInfo;
            bagPtr = bag;
            char ct = (char)bag->Combine;
            if (ct == 0x18 && (char)(ci)->Class != CLASS_WIZARD) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOUR_CLASS_MAY_NOT_USE_THIS, 0), 0xf, true); // 0x007f9490; 0x00550efe
                return;
            }
            if (ct = (char)bag->Combine, (ct == 0x19 && (char)(ci)->Class != CLASS_MAGICIAN) ||
                (ct == 0x1a && (char)(ci)->Class != CLASS_NECROMANCER) ||
                (ct == 0x1b && (char)(ci)->Class != CLASS_ENCHANTER)) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOUR_CLASS_MAY_NOT_USE_THIS, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            if (ct = (char)bag->Combine, ct == 0x1f && ci->Race != RACE_HIGH_ELF) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_ONLY_HIGH_ELVES_MAY_USE_THIS, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            if (ct = (char)bag->Combine, ct == 0x20 && ci->Race != RACE_DARK_ELF) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_ONLY_DARK_ELVES_MAY_USE_THIS, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            if (ct = (char)bag->Combine, ct == 0x21 && ci->Race != RACE_OGRE) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_ONLY_OGRES_MAY_USE_THIS_FORGE, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            if (ct = (char)bag->Combine, ct == 0x22 && ci->Race != RACE_DWARF) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_ONLY_DWARVES_MAY_USE_THIS_FORGE, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            if (ct = (char)bag->Combine, ct == 0x23 && ci->Race != RACE_GNOME) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_ONLY_GNOMES_MAY_USE_THIS_FORGE, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            if (ct = (char)bag->Combine, ct == 0x24 && ci->Race != RACE_BARBARIAN) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_ONLY_BARBARIANS_MAY_USE_THIS_FORGE, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            if (ct = (char)bag->Combine, ct == 0x26 && ci->Race != RACE_IKSAR) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_ONLY_IKSARS_MAY_USE_THIS_FORGE, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            if (ct = (char)bag->Combine, (ct == 0x27 && ci->Race != (short)one) ||
                (ct == 0x28 && ci->Race != (short)one)) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_ONLY_HUMANS_MAY_USE_THIS_FORGE, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            if (ct = (char)bag->Combine, ct == 0x2d && ci->Race != RACE_IKSAR) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_ONLY_IKSAR_MAY_USE_THIS_POTTERY, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            if (ct = (char)bag->Combine, ct == 0x2a && ci->Race != RACE_ERUDITE) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_ONLY_ERUDITES_MAY_USE_THIS_TAILORING, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            if (ct = (char)bag->Combine, ct == 0x29 && ci->Race != RACE_HALFLING) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_ONLY_HALFLINGS_MAY_USE_THIS_TAILORING, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            if (ct = (char)bag->Combine, ct == 0x2b && ci->Race != RACE_WOOD_ELF) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_ONLY_WOOD_ELVES_MAY_USE_THIS_TAILORING, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            if (ct = (char)bag->Combine, ct == 0x2c && ci->Race != RACE_WOOD_ELF) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_ONLY_WOOD_ELVES_MAY_USE_THIS_FLETCHING, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            int p = (int)(ci)->Inventory;
            if (ci->Inventory[0] != 0 ||
                g_pDisplay->CursorMoneyType != 0) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_YOU_CANNOT_COMBINE_ITEMS_WHEN_YOUR, 0), 0xf, true); // 0x007f9490; 0x00550efe
                goto L_end;
            }
            pk.itemrefnum = bag->ID;
            pk.type = (char)bag->Combine;
            pk.skill = 0;
            pk.location = 0;
            if (g_pEQMain->WorldContainer == 0 ||
                (int)g_pEQMain->WorldContainer != (int)bag) {
                short s = 0;
                do {
                    if (*(int*)p == (int)bag) pk.location = s;
                    s = s + 1;
                    p = p + 4;
                } while (s < 0x1e);
            }
            else {
                pk.location = 1000;
            }
            count = 0;
            counter = 0;
            short* tp = &pk.item[0];
            EQ_Item** q = bag->items;
            do {
                *tp = (short)0xffff;
                if ((short)counter < (short)bagPtr->Capacity && *q != 0) {
                    count = count + 1;
                    *tp = (*q)->ID;
                }
                counter = counter + 1;
                q = q + 1;
                tp = tp + 1;
            } while ((short)counter < 10);
            pk.product = (short)0xffff;
            if (pk.location != 0) {
                if ((short)count != 0) {
                    g_WaitingForServerAck = g_WaitingForServerAck + 1;
                    send_message((int)&g_world, OP_TradeSkillCombine, &pk, sizeof(pk), 1);   // 0x0054e51a
                }
                else {
                    g_pEverQuest->dsp_chat( // 0x005380fd
                        g_pStringTable->getString(STR_YOU_MUST_PLACE_ITEMS_IN_THIS, 0)); // 0x007f9490; 0x00550efe
                }
            }
        }
    }

    }

L_e8c5:
L_e8ca:
    em = g_pEQMain;
    if (em->MerchantOpen != 0 && buttonGroup == 0) {
        EQ_Container* cont = Container;
        if (button < (short)cont->Capacity) {
            int off = button * 4 + 0xe4;   // EQ_Container::items[button] as a byte offset on purpose (measured): cont->items[button], or one EQ_Item** to that slot, changes the code -- off is reused below with the bag re-read from this
            if (*(int*)(off + (int)cont) != 0) {
                em->NeedsRedraw = 1;
                g_pEQMain->SelectedItem = (EQ_Item**)((int)Container + off);
                g_pEQMain->SelectedItemIndex =
                    (short)(button + (InventorySlot + 0xd) * 10);
                strcpy(itemName, ((EQ_Item*)*(int*)((int)Container + off))->Name);  // 0x005c63c0
                EQ_Item* it = (EQ_Item*)(*(int*)((int)Container + off));
                char ty = (char)it->Type;
                if (ty == 0) {
                    if (IsStackable(it) != 0) {   // 0x004f0bd4
                        build_token_string_PARAM((char*)(message), (int)(STR_TELLS_YOU_ILL_GIVE_YOU_PER), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)((int)((EQ_Item*)(*(int*)((int)Container + off)))->ValueSSell(    
                                g_pEQMain->PriceRate, 1)), (char*)(itemName), 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* ValueSSell 0x004cdb0f */;
                        g_pEverQuest->dsp_chat(message); // 0x005380fd
                    }
                    else {
                        build_token_string_PARAM((char*)(message), (int)(STR_TELLS_YOU_ILL_GIVE_YOU_FOR), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)((int)((EQ_Item*)(*(int*)((int)Container + off)))->ValueSSell(    
                                g_pEQMain->PriceRate, 1)), (char*)(itemName), 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* ValueSSell 0x004cdb0f */;
                        g_pEverQuest->dsp_chat(message); // 0x005380fd
                    }
                }
                else if (ty == 2) {
                    build_token_string_PARAM((char*)(message), (int)(STR_TELLS_YOU_ILL_GIVE_YOU_FOR), (char*)(g_pEverQuest->trimName(g_pMerchant->Name)), (char*)((int)(it)->ValueSSell(g_pEQMain->PriceRate, 1)), (char*)(itemName), 0, 0, 0, 0, 0, 0) /* 0x00537d39 */ /* ValueSSell 0x004cdb0f */;
                    g_pEverQuest->dsp_chat(message); // 0x005380fd
                }
            }
        }
    }

L_ee9d:
    if (g_pEQMain->MerchantOpen == 0 && buttonGroup == 0 &&
        button < (short)Container->Capacity &&
        (TradeMyBag == 0 ||
         g_pEQMain->TradeOpen == 0 ||
         g_pTradeTarget == 0 ||
         g_pCharInfo->Inventory[0] == 0 ||
         g_pTradeTarget->Type == 1 ||
         CanDrop((EQ_Item*)(g_pCharInfo->Inventory[0]), (int)(1)) != 0) &&
        g_pBag1->IsMoving == 0 &&
        g_pBag2->IsMoving == 0 &&
        g_pDisplay->CursorMoneyType == 0) {

        if (g_pEQMain->CursorObject != 0) {
            g_pEQMain->CursorObject = 0;
            g_pDisplay->CursorHasItem = 0;
            g_pEQMain->NeedsRedraw = 1;
        }
        short slot = (short)((InventorySlot + 3) * 10);
        if (BankBag != 0) slot = slot + 2000;
        int ea4 = (int)g_pEQMain->WorldContainer;
        if (ea4 != 0 && ea4 == (int)Container) slot = 4000;

        if (g_pCharInfo->Inventory[0] == 0) {
            if (ea4 != 0 && ea4 == (int)Container) {
                g_pEqSoundManager->WavePlay(0x92, 0); // 0x004d518b
                g_pEQMain->MoveItem(slot + button, 0, 1, 1); // 0x0047db86
            }
            else {
                int buttonIndex = button;
                int stackable = IsStackable(Container->items[buttonIndex]);   // 0x004f0bd4
                if (stackable != 0) {
                    g_pHSlider2->Activate(
                        &Container->items[buttonIndex], slot + buttonIndex);
                    return;
                }
                g_pEqSoundManager->WavePlay(0x92, 0); // 0x004d518b
                g_pEQMain->MoveItem(slot + buttonIndex, 0, 1, 1); // 0x0047db86
            }
            if (g_pCharInfo->Inventory[0] == 0)
                g_pDisplay->CursorHasItem = 0;
            else
                g_pDisplay->CursorHasItem = 1;
            return;
        }
        else {
            int cg = CanGoInBag((int)g_pCharInfo->Inventory[0],   // 0x004f11a3
                                  (int)Container, 1);
            if (cg == 0) return;
            if (g_pEQMain->WorldContainer == 0 ||
                (int)g_pEQMain->WorldContainer != (int)Container) {
                g_pEQMain->MoveItem(0, slot + button, 1, 1); // 0x0047db86
            }
            else {
                g_pEQMain->MoveItem(0, slot + button, 1, 0); // 0x0047db86
            }
            g_pEqSoundManager->WavePlay(0x92, 0); // 0x004d518b
            if (g_pCharInfo->Inventory[0] == 0)
                g_pDisplay->CursorHasItem = 0;
            else
                g_pDisplay->CursorHasItem = 1;
        }
    }
L_end:
    ;
}
