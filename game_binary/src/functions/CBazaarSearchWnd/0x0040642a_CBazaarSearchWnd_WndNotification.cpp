#include "CButtonWnd.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQPlayer.h"
class EQPlayer;
#include <string.h>  // strcpy, strncpy, memset, strrchr (the real C runtime header)
#include "CSidlScreenWnd.h"
#include "CBazaarSearchWnd.h"
#include "CListWnd.h"
#include "CEditWnd.h"
#include "CComboWnd.h"
// 0x0040642a CBazaarSearchWnd_WndNotification
// member fn, this=ESI (ECX), /Os base, SEH (__EH_prolog, CXStr temporaries with dtor)
// 334 instrs, big WndNotification dispatch on msg
// attempt 3: if/else-if with m_39a0 FALL-THROUGH to final return base.
//   shared exits (uistate/perform/base/ret0) placed by compiler tail-merge
//   at their first fall-through predecessor -> matches original block order.

extern "C" char g_0x0062ffe0[];   // EmptyStringValue
extern "C" char g_0x005fba28[];   // empty/space string
extern "C" char g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void  send_message(int, int, char*, int, int);         // 0x0054e51a; send_message/OpCode
extern "C" EQPlayer* GetPlayerFromName(const char*);                             // 0x005081db

#include "CXStr.h"







int CBazaarSearchWnd::WndNotification(CXWnd* pWnd, unsigned int msg, void* data)   // 0x0040642a
{
    if ((*(unsigned int*)&msg) == 1) {
        if (((void*)pWnd) == (void*)Default) {
            if (ItemNameInput) ItemNameInput->SetWindowTextA(CXStr(g_0x0062ffe0));
            if (PlayersCombobox) (PlayersCombobox)->SetChoice(0);
            if (ItemTypeCombobox) (ItemTypeCombobox)->SetChoice(0);
            if (ClassSlotCombobox) (ClassSlotCombobox)->SetChoice(0);
            if (RaceSlotCombobox) (RaceSlotCombobox)->SetChoice(0);
            if (StatSlotCombobox) (StatSlotCombobox)->SetChoice(0);
            if (ItemSlotCombobox) (ItemSlotCombobox)->SetChoice(0);
            if (MaxPriceInput) MaxPriceInput->SetWindowTextA(CXStr(g_0x005fba28));
            if (MinPriceInput) MinPriceInput->SetWindowTextA(CXStr(g_0x005fba28));
            UpdateComboButtons(); // 0x00405e27
            // fall through to final return base
        }
        else if (((void*)pWnd) == (void*)WelcomeButton) {
            bazaarCmd cmd;   // message 0x4211, command 9 (the Welcome button)
            memset(&cmd, 0, sizeof(cmd));  // 0x005c6810
            cmd.type = 9;
            send_message((int)&g_world, OP_BazaarSearch, (char*)&cmd, sizeof(cmd), 1);   // 0x0054e51a
            return 0;
        }
        else if (((void*)pWnd) == (void*)UpdatePlayerButton) {
            UpdatePlayerCombo(); // 0x0040557d
            UpdateComboButtons(); // 0x00405e27
            return 0;
        }
        else if (((void*)pWnd) == (void*)QueryButton) {
            QueryButton->IsEnabled = 0;
            doQuery(); // 0x0040614c
            return 0;
        }
        else if (((void*)pWnd) == (void*)ItemSlotCombobox || ((void*)pWnd) == (void*)StatSlotCombobox || ((void*)pWnd) == (void*)RaceSlotCombobox ||
                 ((void*)pWnd) == (void*)PlayersCombobox || ((void*)pWnd) == (void*)ClassSlotCombobox || ((void*)pWnd) == (void*)ItemTypeCombobox) {
            UpdateComboButtons(); // 0x00405e27
            return 0;
        }
        else if (((void*)pWnd) == (void*)RequestItemButton) {
            ItemViewRequest_Struct req;   // message 0x4264: ask to see this item
            memset(&req, 0, sizeof(req));  // 0x005c6810
            int sel = (ItemList->*(short (CListWnd::*)())&CListWnd::GetCurSel)();   // 0x00578e40 (re-typed: the caller's short result kept)
            req.item_id = (unsigned short)Records[sel].ItemID;
            char* s = ItemList->GetItemText(sel, 0).operator char*();
            char* paren = strrchr(s, '(');  // 0x005c7090
            strcpy(req.item_name, s);  // 0x005c63c0
            if (paren) {
                strncpy(req.item_name, s, paren - s);  // 0x005c6f90
                req.item_name[paren - s] = 0;
            }
            send_message((int)&g_world, OP_ItemLinkResponse, (char*)&req, sizeof(req), 1);   // 0x0054e51a
            return 0;
        }
        else if (((void*)pWnd) == (void*)ItemList) {
            UpdateComboButtons(); // 0x00405e27
            return 0;
        }
        // else fall through to final return base
    }
    else if ((*(unsigned int*)&msg) == 0xd) {
        UpdateComboButtons(); // 0x00405e27
        return 0;
    }
    else if ((*(unsigned int*)&msg) == 0xe) {
        int d = (int)data;
        SortColumn = d;
        switch (d) {
            case 0: SortAscending[0] ^= 1; break;
            case 1: SortAscending[1] ^= 1; break;
            case 2: SortAscending[2] ^= 1; break;
            case 3: SortAscending[3] ^= 1; break;
        }
        SortItemList(d); // 0x0040581e
        return 0;
    }
    else if ((*(unsigned int*)&msg) == 6) {
        if (((void*)pWnd) == (void*)ItemNameInput) {
            doQuery(); // 0x0040614c
            return 0;
        }
    }
    else if ((*(unsigned int*)&msg) == 3) {
        if (((void*)pWnd) == (void*)ItemList) {
            switch (ItemList->GetCurCol()) {
            case 0: {
                ItemViewRequest_Struct req;   // message 0x4264: ask to see this item
                memset(&req, 0, sizeof(req));  // 0x005c6810
                int sel = (ItemList->*(short (CListWnd::*)())&CListWnd::GetCurSel)();   // 0x00578e40 (re-typed: the caller's short result kept)
                req.item_id = (unsigned short)Records[sel].ItemID;
                char* s = ItemList->GetItemText(sel, 0).operator char*();
                char* paren = strrchr(s, '(');  // 0x005c7090
                strcpy(req.item_name, s);  // 0x005c63c0
                if (paren) {
                    strncpy(req.item_name, s, paren - s);  // 0x005c6f90
                    req.item_name[paren - s] = 0;
                }
                send_message((int)&g_world, OP_ItemLinkResponse, (char*)&req, sizeof(req), 1);   // 0x0054e51a
                break;
            }
            case 2: {
                char nameBuf[0x40];
                int sel = (ItemList->*(short (CListWnd::*)())&CListWnd::GetCurSel)();   // 0x00578e40 (re-typed: the caller's short result kept)
                strcpy(nameBuf, ItemList->GetItemText(sel, 2).operator char*());  // 0x005c63c0
                EQPlayer* player = GetPlayerFromName(nameBuf);   // 0x005081db
                if (player) g_pSelf->FacePlayer(player); // 0x00508120
                break;
            }
            }
            return 0;
        }
    }
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification((CXWnd*)(((void*)pWnd)), (*(unsigned int*)&msg), data); // 0x0056e920
}
