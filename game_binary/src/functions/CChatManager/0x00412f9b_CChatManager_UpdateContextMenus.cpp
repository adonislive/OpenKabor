#include "CChatWindow.h"
#include "CContextMenu.h"
#include "CChatManager.h"
// 0x00412f9b CChatManager_UpdateContextMenus
// Zeal's name at this address (chatfilter.cpp:177, :577); Mac (__ZN12CChatManager18UpdateContextMenusEP11CChatWindow),
// PPC and MMOBUGS's list too. Ours: UpdateContextMenus_. It rebuilds the language submenu and the chat-channel
// submenus, checks the items that match the window, then calls UpdateTellMenus 0x00413439.
// Caller: CChatWindow::HandleRButtonDown 0x00413b5b.
// __thiscall, this=ESI, RET 4, __EH_prolog SEH (local CXStr dtors), EBX=zero cache

#include "CXStr.h"

#include "EQ_Overlay.h"
#include "CListWnd.h"


#include "ChannelServerApi.h"   // GetChannelName 0x0049cde1

#include "CEverQuest.h"
#include "EQ_PC.h"



void CChatManager::UpdateContextMenus(void* w)   // 0x00412f9b
{
    int i;

    if (LanguageMenu) {
        CXStr label;
        LanguageMenu->RemoveAllMenuItems(); // 0x00417a7f
        int langIDs[0x20];
        EQ_PC* character = g_pCharInfo;
        int count = 0;
        if (character) {
            int* fp = langIDs;
            for (i = 0x20; i != 0; i--) {
                *fp = -1;
                fp++;
            }
            i = 0;
            int* wp = langIDs;
            do {
                if (character->Languages[i] > 0) {
                    count++;
                    *wp = i;
                    wp++;
                }
                i++;
            } while (i < 0x20);
        }
        for (int j = 0; j < count; j++) {
            label = (const char*)g_pEverQuest->GetLangDesc(langIDs[j]);   // CXStr::operator=(const char*) 0x00576190 ; 0x0052d997
            int item = LanguageMenu->AddMenuItem(label, j + 0x12c, 0); // 0x00417910
            if (((CChatWindow*)w) != 0 && j == ((CChatWindow*)w)->DefaultLang) {
                LanguageMenu->CheckMenuItem(item, 1, 0); // 0x00417ae8
            }
        }
    }

    int active;
    if (g_pEverQuest->ChatServerApi != 0 &&
        (active = g_pEverQuest->ChatServerApi->GetChannelCount()) > 0) { // 0x0049cdab
        if (FilterChannelMenu != 0 && ChannelChannelMenu != 0) {
            FilterChannelMenu->RemoveAllMenuItems(); // 0x00417a7f
            ChannelChannelMenu->RemoveAllMenuItems(); // 0x00417a7f
            for (int k = 0; k < active; k++) {
                CXStr s(g_pEverQuest->ChatServerApi->GetChannelName(k));   // 0x0049cde1
                int item = FilterChannelMenu->AddMenuItem(s, k + 0x70, 0); // 0x00417910
                if (((CChatWindow*)w) == GetChannelMap(k + 0xc)) {   // 0x0041161d
                    FilterChannelMenu->CheckMenuItem(item, 1, 0); // 0x00417ae8
                }
                int item2 = ChannelChannelMenu->AddMenuItem(s, k + 0xcf, 0); // 0x00417910
                if (((CChatWindow*)w) != 0 && ((CChatWindow*)w)->ChannelType == 0x13 && ((CChatWindow*)w)->ChannelData == k) {
                    ChannelChannelMenu->CheckMenuItem(item2, 1, 0); // 0x00417ae8
                }
            }
            ((CListWnd*)(FilterMenu))->SetItemData(FilterChannelItem, FilterChannelMenuId - 0x80000000); // 0x00579d70
            FilterMenu->EnableMenuItem(FilterChannelItem, 1); // 0x00417a93
            ((CListWnd*)(ChannelMenu))->SetItemData(ChannelChannelItem, ChannelChannelMenuId - 0x80000000); // 0x00579d70
            ChannelMenu->EnableMenuItem(ChannelChannelItem, 1); // 0x00417a93
        }
    } else {
        FilterMenu->EnableMenuItem(FilterChannelItem, 0); // 0x00417a93
        ((CListWnd*)(FilterMenu))->SetItemData(FilterChannelItem, 0); // 0x00579d70
        ChannelMenu->EnableMenuItem(ChannelChannelItem, 0); // 0x00417a93
        ((CListWnd*)(ChannelMenu))->SetItemData(ChannelChannelItem, 0); // 0x00579d70
    }

    if (((CChatWindow*)w) != 0) {
        int cnt;
        int f140;
        cnt = FilterMenu->Lines.count;
        for (i = 0; i < cnt; i++) {
            int data = ((CListWnd*)(FilterMenu))->GetItemData(i); // 0x00578e80
            if (data <= 0) { FilterMenu->CheckMenuItem(i, 0, 0); continue; } // 0x00417ae8
            if (data >= 0x4000000) { FilterMenu->CheckMenuItem(i, 0, 0); continue; } // 0x00417ae8
            if (GetChannelMap(data - 100) == ((CChatWindow*)w)) {   // 0x0041161d
                FilterMenu->CheckMenuItem(i, 1, 0); // 0x00417ae8
            } else {
                FilterMenu->CheckMenuItem(i, 0, 0); // 0x00417ae8
            }
        }
        cnt = MeleeFilterMenu->Lines.count;
        for (i = 0; i < cnt; i++) {
            int data = ((CListWnd*)(MeleeFilterMenu))->GetItemData(i); // 0x00578e80
            if (data > 0 && data < 0x4000000 && GetChannelMap(data - 100) == ((CChatWindow*)w)) {   // 0x0041161d
                MeleeFilterMenu->CheckMenuItem(i, 1, 0); // 0x00417ae8
            } else {
                MeleeFilterMenu->CheckMenuItem(i, 0, 0); // 0x00417ae8
            }
        }
        cnt = SpellsFilterMenu->Lines.count;
        for (i = 0; i < cnt; i++) {
            int data = ((CListWnd*)(SpellsFilterMenu))->GetItemData(i); // 0x00578e80
            if (data > 0 && data < 0x4000000 && GetChannelMap(data - 100) == ((CChatWindow*)w)) {   // 0x0041161d
                SpellsFilterMenu->CheckMenuItem(i, 1, 0); // 0x00417ae8
            } else {
                SpellsFilterMenu->CheckMenuItem(i, 0, 0); // 0x00417ae8
            }
        }
        i = 0;
        cnt = ChannelMenu->Lines.count;
        f140 = ((CChatWindow*)w)->ChannelType;
        for (; i < cnt; i++) {
            int data = ((CListWnd*)(ChannelMenu))->GetItemData(i); // 0x00578e80
            if (data > 0 && data < 0x4000000) {
                if (data == 0xc8 && f140 == 8) {
                    ChannelMenu->CheckMenuItem(i, 1, 1); // 0x00417ae8
                    break;
                }
                if (data == 0xc9 && f140 == 7) {
                    ChannelMenu->CheckMenuItem(i, 1, 1); // 0x00417ae8
                    break;
                }
                if (data == 0xca && f140 == 2) {
                    ChannelMenu->CheckMenuItem(i, 1, 1); // 0x00417ae8
                    break;
                }
                if (data == 0xd9 && f140 == 0xf) {
                    ChannelMenu->CheckMenuItem(i, 1, 1); // 0x00417ae8
                    break;
                }
                if (data == 0xcb && f140 == 0) {
                    ChannelMenu->CheckMenuItem(i, 1, 1); // 0x00417ae8
                    break;
                }
                if (data == 0xce && f140 == 3) {
                    ChannelMenu->CheckMenuItem(i, 1, 1); // 0x00417ae8
                    break;
                }
                if (data == 0xcd && f140 == 4) {
                    ChannelMenu->CheckMenuItem(i, 1, 1); // 0x00417ae8
                    break;
                }
                if (data == 0xcc && f140 == 5) {
                    ChannelMenu->CheckMenuItem(i, 1, 1); // 0x00417ae8
                    break;
                }
            }
        }
    }

    UpdateTellMenus((int)(((CChatWindow*)w))); // 0x00413439
}
