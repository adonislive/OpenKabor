#include "EQ_PC.h"
#include "CContextMenuManager.h"
// 0x0041179c CChatManager::InitContextMenu (6143 bytes)

#pragma optimize("s", on)

class CEverQuest;
#include "EQ_Overlay.h"
#include "CContextMenu.h"
#include "CChatWindow.h"
#include "CChatManager.h"

#include "CXStr.h"



#include "StringTable.h"



#include "ChannelServerApi.h"   // GetChannelName 0x0049cde1

#include "CEverQuest.h"



#define STR(id) CXStr(g_pStringTable->getString((id), 0)) // 0x007f9490; 0x00550efe

int CChatManager::InitContextMenu(CChatWindow* p1)   // 0x0041179c
{
    int channelCount = 0;
    int i;
    if (g_pEverQuest->ChatServerApi)
        channelCount = g_pEverQuest->ChatServerApi->GetChannelCount(); // 0x0049cdab

    if (FilterChannelMenu == 0 || ChannelChannelMenu == 0) {
        FilterChannelMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        ChannelChannelMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        if (channelCount > 0) {
            for (i = 0; i < channelCount; i++) {
                CXStr s(g_pEverQuest->ChatServerApi->GetChannelName(i));   // 0x0049cde1
                FilterChannelMenu->AddMenuItem(s, i + 0x70, 0); // 0x00417910
                ChannelChannelMenu->AddMenuItem(s, i + 0xcf, 0); // 0x00417910
            }
        }
        FilterChannelMenuId = g_pContextMenuManager->AddMenu(FilterChannelMenu); // 0x0063d5cc; 0x00417ed4
        ChannelChannelMenuId = g_pContextMenuManager->AddMenu(ChannelChannelMenu); // 0x0063d5cc; 0x00417ed4
    }

    if (FilterMenu == 0) {
        MeleeFilterMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        MeleeFilterMenu->AddMenuItem(STR(0x3aa6), 0x6d, 0); // 0x00417910
        MeleeFilterMenu->AddMenuItem(STR(0x3aa7), 0x7b, 0); // 0x00417910
        MeleeFilterMenu->AddMenuItem(STR(0x3aa8), 0x7c, 0); // 0x00417910
        MeleeFilterMenu->AddMenuItem(STR(0x3aa9), 0x7d, 0); // 0x00417910
        MeleeFilterMenu->AddMenuItem(STR(0x3aaa), 0x7e, 0); // 0x00417910
        MeleeFilterMenu->AddMenuItem(STR(0x3aab), 0x7f, 0); // 0x00417910
        MeleeFilterMenu->AddMenuItem(STR(0x3aac), 0x82, 0); // 0x00417910
        MeleeFilterMenu->AddMenuItem(STR(0x3aad), 0x83, 0); // 0x00417910
        MeleeFilterMenu->AddMenuItem(STR(0x3aae), 0x84, 0); // 0x00417910
        MeleeFilterMenu->AddMenuItem(STR(0x3aaf), 0x85, 0); // 0x00417910
        MeleeFilterMenu->AddMenuItem(STR(0x3ab0), 0x86, 0); // 0x00417910
        MeleeFilterMenu->AddMenuItem(STR(0x3ab1), 0x87, 0); // 0x00417910
        MeleeFilterMenu->AddMenuItem(STR(0x3ab2), 0x80, 0); // 0x00417910
        MeleeFilterMenu->AddMenuItem(STR(0x3ab3), 0x81, 0); // 0x00417910
        MeleeFilterMenuId = g_pContextMenuManager->AddMenu(MeleeFilterMenu); // 0x0063d5cc; 0x00417ed4

        SpellsFilterMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        SpellsFilterMenu->AddMenuItem(STR(0x3ab4), 0x6e, 0); // 0x00417910
        SpellsFilterMenu->AddMenuItem(STR(0x3ab5), 0x88, 0); // 0x00417910
        SpellsFilterMenu->AddMenuItem(STR(0x3ab6), 0x89, 0); // 0x00417910
        SpellsFilterMenu->AddMenuItem(STR(0x3ab7), 0x8a, 0); // 0x00417910
        SpellsFilterMenu->AddMenuItem(STR(0x3ab8), 0x8b, 0); // 0x00417910
        SpellsFilterMenu->AddMenuItem(STR(0x3ab9), 0x8c, 0); // 0x00417910
        SpellsFilterMenuId = g_pContextMenuManager->AddMenu(SpellsFilterMenu); // 0x0063d5cc; 0x00417ed4

        FilterMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        FilterMenu->AddMenuItem(STR(0x19e6), 0x64, 0); // 0x00417910
        FilterMenu->AddMenuItem(STR(0x19e7), 0x65, 0); // 0x00417910
        FilterMenu->AddMenuItem(STR(0x19e8), 0x66, 0); // 0x00417910
        FilterMenu->AddMenuItem(STR(0x13f9), 0x67, 0); // 0x00417910
        FilterMenu->AddMenuItem(STR(0x19e9), 0x68, 0); // 0x00417910
        FilterMenu->AddMenuItem(STR(0x19ea), 0x69, 0); // 0x00417910
        FilterMenu->AddMenuItem(STR(0x19eb), 0x6a, 0); // 0x00417910
        FilterMenu->AddMenuItem(STR(0x19ec), 0x6b, 0); // 0x00417910
        FilterMenu->AddMenuItem(STR(0x19ed), 0x6c, 0); // 0x00417910
        if (channelCount > 0) {
            FilterChannelItem = FilterMenu->AddMenuItem(STR(0x19ee), FilterChannelMenuId - 0x80000000, 0); // 0x00417910
            FilterMenu->EnableMenuItem(FilterChannelItem, 1); // 0x00417a93
        } else {
            FilterChannelItem = FilterMenu->AddMenuItem(STR(0x19ee), 0, 0); // 0x00417910
            FilterMenu->EnableMenuItem(FilterChannelItem, 0); // 0x00417a93
        }
        FilterMeleeItem = FilterMenu->AddMenuItem(STR(0x19ef), MeleeFilterMenuId - 0x80000000, 0); // 0x00417910
        FilterSpellsItem = FilterMenu->AddMenuItem(STR(0x19f0), SpellsFilterMenuId - 0x80000000, 0); // 0x00417910
        FilterMenu->AddMenuItem(STR(0x19f1), 0x6f, 0); // 0x00417910
        FilterMenu->AddMenuItem(STR(0x19f2), 0x7a, 0); // 0x00417910
        FilterMenuId = g_pContextMenuManager->AddMenu(FilterMenu); // 0x0063d5cc; 0x00417ed4
    }

    if (HitModesMenu == 0) {
        MyHitsMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        MyHitsMenu->AddMenuItem(STR(0x3aba), 0x190, 0); // 0x00417910
        MyHitsMenu->AddMenuItem(STR(0x3abb), 0x191, 0); // 0x00417910
        MyHitsMenu->AddMenuItem(STR(0x3abc), 0x192, 0); // 0x00417910
        MyHitsMenuId = g_pContextMenuManager->AddMenu(MyHitsMenu); // 0x0063d5cc; 0x00417ed4

        MyMissesMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        MyMissesMenu->AddMenuItem(STR(0x3aba), 0x19a, 0); // 0x00417910
        MyMissesMenu->AddMenuItem(STR(0x3abb), 0x19b, 0); // 0x00417910
        MyMissesMenu->AddMenuItem(STR(0x3abd), 0x19c, 0); // 0x00417910
        MyMissesMenuId = g_pContextMenuManager->AddMenu(MyMissesMenu); // 0x0063d5cc; 0x00417ed4

        OtherHitsMeMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        OtherHitsMeMenu->AddMenuItem(STR(0x3aba), 0x1a4, 0); // 0x00417910
        OtherHitsMeMenu->AddMenuItem(STR(0x3abb), 0x1a5, 0); // 0x00417910
        OtherHitsMeMenu->AddMenuItem(STR(0x3abc), 0x1a6, 0); // 0x00417910
        OtherHitsMeMenuId = g_pContextMenuManager->AddMenu(OtherHitsMeMenu); // 0x0063d5cc; 0x00417ed4

        OtherMissesMeMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        OtherMissesMeMenu->AddMenuItem(STR(0x3aba), 0x1ae, 0); // 0x00417910
        OtherMissesMeMenu->AddMenuItem(STR(0x3abb), 0x1af, 0); // 0x00417910
        OtherMissesMeMenu->AddMenuItem(STR(0x3abd), 0x1b0, 0); // 0x00417910
        OtherMissesMeMenuId = g_pContextMenuManager->AddMenu(OtherMissesMeMenu); // 0x0063d5cc; 0x00417ed4

        OthersHitsMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        OthersHitsMenu->AddMenuItem(STR(0x3aba), 0x1b8, 0); // 0x00417910
        OthersHitsMenu->AddMenuItem(STR(0x3abb), 0x1b9, 0); // 0x00417910
        OthersHitsMenu->AddMenuItem(STR(0x3abc), 0x1ba, 0); // 0x00417910
        OthersHitsMenuId = g_pContextMenuManager->AddMenu(OthersHitsMenu); // 0x0063d5cc; 0x00417ed4

        OthersMissesMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        OthersMissesMenu->AddMenuItem(STR(0x3aba), 0x1c2, 0); // 0x00417910
        OthersMissesMenu->AddMenuItem(STR(0x3abb), 0x1c3, 0); // 0x00417910
        OthersMissesMenu->AddMenuItem(STR(0x3abd), 0x1c4, 0); // 0x00417910
        OthersMissesMenuId = g_pContextMenuManager->AddMenu(OthersMissesMenu); // 0x0063d5cc; 0x00417ed4

        HitModesMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        HitModesMenu->AddMenuItem(STR(0x3aa6), MyHitsMenuId - 0x80000000, 0); // 0x00417910
        HitModesMenu->AddMenuItem(STR(0x3aa7), MyMissesMenuId - 0x80000000, 0); // 0x00417910
        HitModesMenu->AddMenuItem(STR(0x3aa8), OtherHitsMeMenuId - 0x80000000, 0); // 0x00417910
        HitModesMenu->AddMenuItem(STR(0x3aa9), OtherMissesMeMenuId - 0x80000000, 0); // 0x00417910
        HitModesMenu->AddMenuItem(STR(0x3aaa), OthersHitsMenuId - 0x80000000, 0); // 0x00417910
        HitModesMenu->AddMenuItem(STR(0x3aab), OthersMissesMenuId - 0x80000000, 0); // 0x00417910
        HitModesMenuId = g_pContextMenuManager->AddMenu(HitModesMenu); // 0x0063d5cc; 0x00417ed4
    }

    if (ChannelMenu == 0) {
        ChannelMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        ChannelMenu->AddMenuItem(STR(0x19e6), 0xc8, 0); // 0x00417910
        ChannelMenu->EnableMenuItem(ChannelMenu->AddMenuItem(STR(0x19e7), 0xc9, 0), 0); // 0x00417a93 ; 0x00417910
        ChannelMenu->AddMenuItem(STR(0x19e8), 0xca, 0); // 0x00417910
        ChannelMenu->AddMenuItem(STR(0x13f9), 0xd9, 0); // 0x00417910
        ChannelMenu->AddMenuItem(STR(0x19e9), 0xcb, 0); // 0x00417910
        ChannelMenu->AddMenuItem(STR(0x19ea), 0xcc, 0); // 0x00417910
        ChannelMenu->AddMenuItem(STR(0x19eb), 0xcd, 0); // 0x00417910
        if (channelCount > 0) {
            ChannelChannelItem = ChannelMenu->AddMenuItem(STR(0x19ee), ChannelChannelMenuId - 0x80000000, 0); // 0x00417910
            ChannelMenu->EnableMenuItem(ChannelChannelItem, 1); // 0x00417a93
        } else {
            ChannelChannelItem = ChannelMenu->AddMenuItem(STR(0x19ee), 0, 0); // 0x00417910
            ChannelMenu->EnableMenuItem(ChannelChannelItem, 0); // 0x00417a93
        }
        ChannelMenuId = g_pContextMenuManager->AddMenu(ChannelMenu); // 0x0063d5cc; 0x00417ed4
    }

    if (LanguageMenu == 0) {
        LanguageMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        CXStr langName;
        EQ_PC* character = g_pCharInfo;
        int count = 0;
        int langList[0x20];
        if (character) {
            for (int k = 0; k < 0x20; k++) langList[k] = -1;
            int j = 0;
            int* w = langList;
            for (; j < 0x20; j++) {
                if ((unsigned char)(char)character->Languages[j] > 0) {
                    count++;
                    *w = j;
                    w++;
                }
            }
        }
        for (int n = 0; n < count; n++) {
            langName = (const char*)g_pEverQuest->GetLangDesc((short)langList[n]);   // CXStr::operator=(const char*) 0x00576190 ; 0x0052d997
            LanguageMenu->AddMenuItem(langName, n + 0x12c, 0); // 0x00417910
        }
        LanguageMenuId = g_pContextMenuManager->AddMenu(LanguageMenu); // 0x0063d5cc; 0x00417ed4
    }

    if (ReplyToMenu == 0) {
        ReplyToMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        ReplyToMenuId = g_pContextMenuManager->AddMenu(ReplyToMenu); // 0x0063d5cc; 0x00417ed4
    }
    if (TellFriendMenu == 0) {
        TellFriendMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        TellFriendMenuId = g_pContextMenuManager->AddMenu(TellFriendMenu); // 0x0063d5cc; 0x00417ed4
    }
    if (TellRaidMenu == 0) {
        TellRaidMenu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
        TellRaidMenuId = g_pContextMenuManager->AddMenu(TellRaidMenu); // 0x0063d5cc; 0x00417ed4
    }

    CContextMenu* menu = new CContextMenu(0, 0, CXRect(0, 0, 0x32, 0xa));
    menu->AddMenuItem(STR(0x19f3), g_pContextMenuManager->GetDefaultMenuIndex() - 0x80000000, 0); // 0x0063d5cc; 0x00417910 ; 0x004137c2
    menu->AddSeparator(); // 0x00417a41
    menu->AddMenuItem(STR(0x19f4), 0x2a, 0); // 0x00417910
    menu->AddMenuItem(STR(0xc44), 0x2c, 0); // 0x00417910
    p1->ContextMenuId = menu->AddMenuItem(STR(0x3aa1), 0x2b, 0); // 0x00417910
    menu->AddSeparator(); // 0x00417a41
    ReplyToItem = menu->AddMenuItem(STR(0xc4b), ReplyToMenuId - 0x80000000, 0); // 0x00417910
    TellFriendItem = menu->AddMenuItem(STR(0xc4c), TellFriendMenuId - 0x80000000, 0); // 0x00417910
    TellRaidItem = menu->AddMenuItem(STR(0xc4d), TellRaidMenuId - 0x80000000, 0); // 0x00417910
    menu->AddSeparator(); // 0x00417a41
    menu->AddMenuItem(STR(0x19f5), FilterMenuId - 0x80000000, 0); // 0x00417910
    menu->AddMenuItem(STR(0x19f6), ChannelMenuId - 0x80000000, 0); // 0x00417910
    menu->AddMenuItem(STR(0x19f7), LanguageMenuId - 0x80000000, 0); // 0x00417910
    menu->AddMenuItem(STR(0x3abe), HitModesMenuId - 0x80000000, 0); // 0x00417910
    return g_pContextMenuManager->AddMenu(menu); // 0x0063d5cc; 0x00417ed4
}
