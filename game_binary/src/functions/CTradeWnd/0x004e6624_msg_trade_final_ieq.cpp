#include "EQ_Main.h"
#include "Packets.h"   // tradeitem, message 0x413E
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "EQ_Container.h"
#include "EQ_Item.h"
#include "EQ_Equipment.h"
#include "EQ_Note.h"
#include "EQ_PC.h"
// 0x004e6624 msg_trade_final_ieq

namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <stdlib.h>  // _itoa (the real C runtime header)
#include <string.h>  // memcpy (the real C runtime header)
extern "C" {
    // the 8 "extern" lines below were definitions here (link duplicates); the one definition is in the named data file
    extern unsigned char g_0x008092d8;     // is_new_ui (CEverQuest_data.cpp)
#include "CEverQuest.h"
    extern char g_0x00806154;     // numbuffer (CEverQuest_data.cpp)
    int  g_0x0079541c[];   // globalItemValidationTable
}

extern "C" void  CheckDupLoreItems(int);                    // 0x004f13d2; CheckDupLoreItems


#include "StringTable.h"




#include "EQMisc.h"   // UpdateLight 0x004f0c7b

void msg_trade_final_ieq(tradeitem* msg)   // 0x004e6624; message 0x413E
{
    EQ_Container* obj;
    EQ_Item* p;
    EQ_Item* p2;
    char buf[0x200];

    if (msg == 0) goto ret;

    if (g_bNewUI != 0) {
        // ---- new-UI path (states 0-4) ----
        if (g_pCharInfo == 0) goto ret;
        if (msg->slot < 0) goto ret;
        if (msg->slot < 0x1e) {
            switch (msg->type) {
            case 0:
                obj = (EQ_Container*)new EQ_Equipment();          // state 0
                if (obj != 0) {
                    memcpy((void*)obj, (void*)msg->item, 0x168);  // 0x005c6c50
                    if (obj->ID == 0) {
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                        ::operator delete((void*)obj);  // 0x005c63b3
                    } else {
                        EQ_Equipment* e = (EQ_Equipment*)obj;
                        if (e->Skill == 0xd) {
                            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                            ::operator delete((void*)e);  // 0x005c63b3
                        } else {
                            g_pCharInfo->Inventory[msg->slot] = (EQ_Item*)e;
                        }
                        goto do_updatelight;
                    }
                }
                break;
            case 1:
                obj = (EQ_Container*)new EQ_Container();          // state 1
                if (obj != 0) {
                    memcpy((void*)obj, (void*)msg->item, 0x114);  // 0x005c6c50
                    if (obj->ID == 0) {
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                        obj->~EQ_Container();   // ~EQ_Container 0x004cd789
                        ::operator delete((void*)obj);  // 0x005c63b3
                    } else {
                        obj->isOpen = 0;
                        EQ_Item** dp = &obj->items[0];
                        for (int n = 10; n != 0; n--) *dp++ = 0;
                        g_pCharInfo->Inventory[msg->slot] = (EQ_Item*)obj;
                    }
                }
                break;
            case 2:
                obj = (EQ_Container*)new EQ_Note();               // state 2
                if (obj != 0) {
                    memcpy((void*)obj, (void*)msg->item, 0x108);  // 0x005c6c50
                    if (obj->ID == 0) {
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                        ((UdpLibrary::UdpManager*)((EQ_Note*)obj))->ProcessIcmpErrors();   /* 0x0043777e */
                        ::operator delete((void*)obj);  // 0x005c63b3
                    } else {
                        g_pCharInfo->Inventory[msg->slot] = (EQ_Item*)obj;
                    }
                }
                break;
            }
            goto do_updatelight;
        } else {
            // new-UI else path (states 3,4)
            msg->slot = (short)(msg->slot - 0x1e);
            p = g_pCharInfo->Inventory[(msg->slot / 10)];
            if (p == 0) goto do_cleanup;
            if (p->Type != 1) goto do_cleanup;
            {
                int q = (int)((EQ_Container*)p)->items[msg->slot % 10];
                if (q != 0) {
                    ::operator delete((void*)q);  // 0x005c63b3
                    ((EQ_Container*)p)->items[msg->slot % 10] = 0;
                }
            }
            switch (msg->type) {
            case 0:
                obj = (EQ_Container*)new EQ_Equipment();          // state 3
                if (obj != 0) {
                    memcpy((void*)obj, (void*)msg->item, 0x168);  // 0x005c6c50
                    if (obj->ID == 0) {
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                        ::operator delete((void*)obj);  // 0x005c63b3
                        goto do_cleanup;
                    } else {
                        ((EQ_Container*)p)->items[msg->slot % 10] = obj;
                    }
                }
                break;
            case 2:
                obj = (EQ_Container*)new EQ_Note();               // state 4
                if (obj != 0) {
                    memcpy((void*)obj, (void*)msg->item, 0x108);  // 0x005c6c50
                    if (obj->ID == 0) {
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                        ((UdpLibrary::UdpManager*)((EQ_Note*)obj))->ProcessIcmpErrors();   /* 0x0043777e */
                        ::operator delete((void*)obj);  // 0x005c63b3
                        goto do_cleanup;
                    } else {
                        ((EQ_Container*)p)->items[msg->slot % 10] = obj;
                    }
                }
                break;
            }
            goto do_cleanup;
        }
    } else {
        // ---- classic-UI path (states 5-9) ----
        if (g_pEQMain == 0) goto do_cleanup;
        if (g_pCharInfo == 0) goto do_cleanup;
        g_pEQMain->NeedsRedraw = 1;
        if (msg->slot < 0) goto ret;
        if (g_pHSlider2 != 0 && g_pHSlider2->Active != 0)
            g_pHSlider2->Deactivate();
        if (g_pHSlider != 0 && g_pHSlider->Active != 0) {
            g_pHSlider->Cancelled = 1;
            g_pHSlider->Deactivate();
        }
        if (msg->slot < 0x1e) {
            switch (msg->type) {
            case 0:
                obj = (EQ_Container*)new EQ_Equipment();          // state 5
                if (obj != 0) {
                    memcpy((void*)obj, (void*)msg->item, 0x168);  // 0x005c6c50
                    if (obj->ID == 0) {
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                        ::operator delete((void*)obj);  // 0x005c63b3
                    } else {
                        EQ_Equipment* e = (EQ_Equipment*)obj;
                        if (e->Skill == 0xd) {
                            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                            ::operator delete((void*)e);  // 0x005c63b3
                        } else {
                            if (g_0x0079541c[e->IconID] == 0) {
                                build_token_string_PARAM((char*)(buf), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa(e->ID, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                                g_pEverQuest->dsp_chat(buf, 0xd, 1); // 0x00537f99
                                e->IconID = 0x1f4;
                            }
                            g_pCharInfo->Inventory[msg->slot] = (EQ_Item*)e;
                        }
                        goto do_updatelight;
                    }
                }
                break;
            case 1:
                obj = (EQ_Container*)new EQ_Container();          // state 6
                if (obj != 0) {
                    memcpy((void*)obj, (void*)msg->item, 0x114);  // 0x005c6c50
                    if (obj->ID == 0) {
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                        obj->~EQ_Container();   // ~EQ_Container 0x004cd789
                        ::operator delete((void*)obj);  // 0x005c63b3
                        goto do_updatelight;
                    } else {
                        obj->isOpen = 0;
                        EQ_Item** dp = &obj->items[0];
                        for (int n = 10; n != 0; n--) *dp++ = 0;
                        if (g_0x0079541c[obj->IconID] == 0) {
                            build_token_string_PARAM((char*)(buf), (int)(STR_BAD_IMAGE_NUMBER_ON_CON), (char*)(_itoa(obj->ID, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                            g_pEverQuest->dsp_chat(buf, 0xd, 1); // 0x00537f99
                            obj->IconID = 0x1f4;
                        }
                        g_pCharInfo->Inventory[msg->slot] = (EQ_Item*)obj;
                    }
                }
                break;
            case 2:
                obj = (EQ_Container*)new EQ_Note();               // state 7
                if (obj != 0) {
                    memcpy((void*)obj, (void*)msg->item, 0x108);  // 0x005c6c50
                    if (obj->ID == 0) {
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                        ((UdpLibrary::UdpManager*)((EQ_Note*)obj))->ProcessIcmpErrors();   /* 0x0043777e */
                        ::operator delete((void*)obj);  // 0x005c63b3
                    } else {
                        EQ_Equipment* e = (EQ_Equipment*)obj;
                        if (g_0x0079541c[e->IconID] == 0) {
                            build_token_string_PARAM((char*)(buf), (int)(STR_BAD_IMAGE_NUMBER_ON_NOTE), (char*)(_itoa(e->ID, &g_0x00806154, 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
                            g_pEverQuest->dsp_chat(buf, 0xd, 1); // 0x00537f99
                            e->IconID = 0x1f4;
                        }
                        g_pCharInfo->Inventory[msg->slot] = (EQ_Item*)e;
                        goto do_updatelight;
                    }
                }
                break;
            }
            UpdateLight(g_pCharInfo);
            goto do_cleanup;
        } else {
            // classic-UI else path (states 8,9)
            msg->slot = (short)(msg->slot - 0x1e);
            p2 = g_pCharInfo->Inventory[(msg->slot / 10)];
            if (p2 == 0) goto do_cleanup;
            if (p2->Type != 1) goto do_cleanup;
            {
                int q = (int)((EQ_Container*)p2)->items[msg->slot % 10];
                if (q != 0) {
                    ::operator delete((void*)q);  // 0x005c63b3
                    ((EQ_Container*)p2)->items[msg->slot % 10] = 0;
                }
            }
            switch (msg->type) {
            case 0:
                obj = (EQ_Container*)new EQ_Equipment();          // state 8
                if (obj != 0) {
                    memcpy((void*)obj, (void*)msg->item, 0x168);  // 0x005c6c50
                    if (obj->ID == 0) {
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                        ::operator delete((void*)obj);  // 0x005c63b3
                    } else {
                        ((EQ_Container*)p2)->items[msg->slot % 10] = obj;
                    }
                }
                break;
            case 2:
                obj = (EQ_Container*)new EQ_Note();               // state 9
                if (obj != 0) {
                    memcpy((void*)obj, (void*)msg->item, 0x108);  // 0x005c6c50
                    if (obj->ID == 0) {
                        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
                        ((UdpLibrary::UdpManager*)((EQ_Note*)obj))->ProcessIcmpErrors();   /* 0x0043777e */
                        ::operator delete((void*)obj);  // 0x005c63b3
                        goto do_cleanup;
                    } else {
                        ((EQ_Container*)p2)->items[msg->slot % 10] = obj;
                    }
                }
                break;
            }
            goto do_cleanup;
        }
    }

do_updatelight:
    UpdateLight(g_pCharInfo);
do_cleanup:
    CheckDupLoreItems((int)g_pCharInfo);   // 0x004f13d2
ret:
    ;
}
