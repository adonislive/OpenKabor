#include "CDisplay.h"
#include "CTradeWnd.h"
#include "CLootWnd.h"
#include "CInspectWnd.h"
#include "CBazaarWnd.h"
#include "CMerchantWnd.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_PC.h"
// 0x00423089 CInvSlotMgr_UpdateSlots
// member function, ECX=this, RET 0. this=EDI, EBP=0 zero-cache, EBX=10 divisor, no frame pointer

#include "CContainerMgr.h"
extern "C" CContainerMgr* g_0x0063d6b8;   // the container manager
#include "EQMisc.h"   // EqGetTime 0x004f35e0


#include "CInvSlotWnd.h"




#include "CInvSlotMgr.h"
#include "CInvSlot.h"
void CInvSlotMgr::UpdateSlots()   // 0x00423089
{
    int eqType;
    int bagIndex;
    int adj;
    int count;
    CInvSlot** slot;
    EQ_Container* container;

    if (g_pDisplay->GameTimeMs - LastUpdate >= 100) {
        LastUpdate = ((unsigned int)EqGetTime());
        count = 0;
        if (NumInvSlots > 0) {
            slot = InvSlots;
            do {
                if (*slot != 0) {
                    eqType = -1;
                    if ((*slot)->InvSlotWnd != 0) {
                        eqType = (*slot)->InvSlotWnd->EQType;
                    }
                    if (g_pCharInfo != 0 && eqType != -1) {
                        if (eqType < 0x1e && eqType >= 0) {
                            (*slot)->SetItem((void*)(g_pCharInfo->Inventory[eqType])); // 0x00421c22
                        }
                        else if (eqType < 0x14a) {
                            adj = eqType - 0x1e;
                            bagIndex = adj / 10;
                            if (bagIndex < 0x16 || bagIndex > 0x1d) {
                                (*slot)->SetItem(0); // 0x00421c22
                            } else {
                                container = (EQ_Container*)(g_pCharInfo)->Inventory[bagIndex];
                                if (container == 0 || container->Type != 1) goto cont;
                                (*slot)->SetItem((void*)(container->items[adj % 10])); // 0x00421c22
                            }
                        }
                        else {
                            if (eqType >= 2000) {
                                if (eqType < 0x7ee) {
                                    (*slot)->SetItem((void*)((int)g_pCharInfo->InventoryBankItem[eqType - 2000])); // 0x00421c22
                                    goto cont;
                                }
lab175:
                                if (eqType < 0x91a) {
                                    adj = eqType - 0x7ee;
                                    bagIndex = adj / 10;
                                    if (bagIndex < 0 || bagIndex >= 8) {
                                        (*slot)->SetItem(0); // 0x00421c22
                                        goto cont;
                                    }
                                    container = (EQ_Container*)(int)g_pCharInfo->InventoryBankItem[bagIndex];
                                    if (container == 0 || container->Type != 1) goto cont;
                                    (*slot)->SetItem((void*)(container->items[adj % 10])); // 0x00421c22
                                    goto cont;
                                }
                            } else {
                                if (eqType >= 0x7ee) goto lab175;
                            }
                            if (eqType >= 3000) {
                                if (eqType < 0xbd6) {
                                    (*slot)->SetItem((void*)g_pTradeWnd->TradeArray[eqType - 3000]); // 0x00421c22
                                    goto cont;
                                }
lab1d0:
                                if (eqType < 0xd02) {
                                    adj = eqType - 0xbd6;
                                    bagIndex = adj / 10;
                                    if (bagIndex < 0 || bagIndex >= 0x10) {
                                        (*slot)->SetItem(0); // 0x00421c22
                                        goto cont;
                                    }
                                    container = (EQ_Container*)g_pTradeWnd->TradeArray[bagIndex];
                                    if (container == 0 || container->Type != 1) goto cont;
                                    (*slot)->SetItem((void*)(container->items[adj % 10])); // 0x00421c22
                                    goto cont;
                                }
                            } else {
                                if (eqType >= 0xbd6) goto lab1d0;
                            }
                            if (eqType < 4000 || eqType >= 0xfbe) {
                                if (eqType < 5000 || eqType >= 0x13a6) {
                                    if (eqType < 6000 || eqType >= 0x17c0) {
                                        if (eqType < 7000 || eqType >= 0x1ba8) {
                                            if (eqType < 8000 || eqType >= 0x1f5e) goto cont;
                                            (*slot)->SetItem((void*)g_pInspectWnd->Slots[eqType - 8000]); // 0x00421c22
                                        } else {
                                            (*slot)->SetItem((void*)g_pBazaarWnd->Entries[eqType - 7000].Item); // 0x00421c22
                                        }
                                    } else {
                                        (*slot)->SetItem((void*)g_pMerchantWnd->Items[eqType - 6000]);   // 0x0063d664; 0x00421c22
                                    }
                                } else {
                                    (*slot)->SetItem((void*)g_pLootWnd->Item[eqType - 5000]); // 0x00421c22
                                }
                            } else {
                                (*slot)->SetItem((void*)(g_pContainerMgr->GetWorldContainerItem(eqType - 4000))); // 0x0063d6b8; 0x00416854 ; 0x00421c22
                            }
                        }
                    }
                }
cont:
                count = count + 1;
                slot = slot + 1;
            } while (count < NumInvSlots);
        }
    }
}
