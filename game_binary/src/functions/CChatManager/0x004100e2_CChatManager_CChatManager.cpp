#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strncpy, strcmp (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include "CSidlScreenWnd.h"
#include "CChatWindow.h"
#include "CChatManager.h"
// 0x004100e2 CChatManager::CChatManager  (monster ctor, __EH_prolog SEH, this=ESI)

extern "C" unsigned char g_0x00798598; // defaultChatChannel (byte)
extern "C" char g_0x0079859c[64];   // g_DefaultChannelTell (EQMisc.h, char[64])


int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
extern "C" int  LoadStringFromUIIniFile(char*, char*, char*, char*, int); // 0x00437542; LoadStringFromUIIniFile

#include "CXStr.h"


#include "StringTable.h"
#include "EQMisc.h"   // g_DefaultChannelTell





// 0x004100e2 CChatManager::CChatManager
CChatManager::CChatManager()
{
    int zero = 0;

    LanguageMenu = (CContextMenu*)zero;
    LanguageMenuId = -1;
    FilterMenu = (CContextMenu*)zero;
    FilterMenuId = -1;
    FilterChannelItem = -1;
    FilterChannelMenu = (CContextMenu*)zero;
    FilterChannelMenuId = -1;
    ChannelMenu = (CContextMenu*)zero;
    ChannelMenuId = -1;
    ChannelChannelItem = -1;
    ChannelChannelMenuId = -1;
    MeleeFilterMenuId = -1;
    SpellsFilterMenuId = -1;
    MyHitsMenuId = -1;
    MyMissesMenuId = -1;
    OtherHitsMeMenuId = -1;
    OtherMissesMeMenuId = -1;
    OthersHitsMenuId = -1;
    OthersMissesMenuId = -1;
    HitModesMenuId = -1;
    ReplyToMenuId = -1;
    TellFriendMenuId = -1;
    TellRaidMenuId = -1;
    ChannelChannelMenu = (CContextMenu*)zero;
    MeleeFilterMenu = (CContextMenu*)zero;
    SpellsFilterMenu = (CContextMenu*)zero;
    MyHitsMenu = (CContextMenu*)zero;
    MyMissesMenu = (CContextMenu*)zero;
    OtherHitsMeMenu = (CContextMenu*)zero;
    OtherMissesMeMenu = (CContextMenu*)zero;
    OthersHitsMenu = (CContextMenu*)zero;
    OthersMissesMenu = (CContextMenu*)zero;
    HitModesMenu = (CContextMenu*)zero;
    ReplyToMenu = (CContextMenu*)zero;
    TellFriendMenu = (CContextMenu*)zero;
    TellRaidMenu = (CContextMenu*)zero;

    {
        int* p = HitModes;
        for (int k = 8; k != 0; k--) {
            *p = 0;
            p++;
        }
    }

    CChatWindow* w = (CChatWindow*)new CChatWindow(0) /* 0x004137c9 CChatWindow.h ctor */;
    AlwaysChatHereIndex = -1;
    ChatWindows[0] = w;
    ChatWindowCount = 1;
    ActiveChatWnd = 0;
    if (w) {
        w->ChatMgr = this;
        char* s = g_pStringTable->getString(STR_MAIN_CHAT, 0); // 0x007f9490; 0x00550efe
        ChatWindows[0]->SetWindowTextA(CXStr(s));
        ChatWindows[0]->IsMainWindow = 1;
        ChatWindows[0]->WindowStyleFlags &= 0xffffffd7;
        ChatWindows[0]->DefaultLang = g_DefaultLanguage;   // 0x0079859a
        ChatWindows[0]->ChannelType = g_DefaultChannel;
        strncpy(ChatWindows[0]->ChannelName, g_DefaultChannelTell, 0x40);  // 0x005c6f90
        ChatWindows[0]->ChannelData = 0;
        ChatWindows[0]->EnableIniStorage(0xfffffeff, "MainChat"); // 0x00570250; 0x005fc660
        ChatWindows[0]->ContextMenu = InitContextMenu(ChatWindows[0]);   // 0x0041179c
        ChatWindows[0]->SetChatFont(3); // 0x00414b55
    }

    {
        CChatWindow** cp = ChannelMapWnd;
        int k = 0x29;
        do {
            *cp = ChatWindows[0];
            cp++;
            k--;
        } while (k != 0);
    }

    if (GetUIIniFilename()) {   // 0x00437481
        char valueBuf[0x80];
        char keyBuf[0x80];
        struct { char nmB[0x80]; char ttB[0x80]; } nb;
        int indexArray[32];
        int i;
        int created;
        int defChanVal;
        int langVal;
        int* ptr9;
        int numWindows;
        int chatChanVal;

        LoadStringFromUIIniFile("ChatManager", "NumWindows", (char*)"*NULL*", valueBuf, 0x80);   // 0x00437542; 0x005fc654; 0x005fc648; 0x005fbec0
        if (valueBuf[0] != '*') {
            numWindows = atoi(valueBuf);  // 0x005c67f6
            if (numWindows > 0x20) numWindows = 0x20;
            created = 0;

            sprintf(keyBuf, "ChatWindow%d_FontStyle", 0);  // 0x005c5f6c; 0x005fc630
            LoadStringFromUIIniFile("ChatManager", keyBuf, (char*)"*NULL*", valueBuf, 0x80);   // 0x00437542; 0x005fc654; 0x005fbec0
            int font;
            if (valueBuf[0] != '*' && (font = atoi(valueBuf)) >= 0 && font <= 7) {  // 0x005c67f6
            } else {
                font = 3;
            }
            ((CChatWindow*)(ChatWindows[0]))->SetChatFont(font); // 0x00414b55

            sprintf(keyBuf, "ChatWindow%d_Name", 0);  // 0x005c5f6c; 0x005fc61c
            LoadStringFromUIIniFile("ChatManager", keyBuf, (char*)"*NULL*", valueBuf, 0x80);   // 0x00437542; 0x005fc654; 0x005fbec0
            if (valueBuf[0] != '*') {
                ChatWindows[0]->SetWindowTextA(CXStr(valueBuf));
            }

            i = 1;
            if (i <= numWindows) {
                ptr9 = indexArray;
                do {
                    sprintf(keyBuf, "ChatWindow%d_Language", i);  // 0x005c5f6c; 0x005fc604
                    LoadStringFromUIIniFile("ChatManager", keyBuf, (char*)"*NULL*", valueBuf, 0x80);   // 0x00437542; 0x005fc654; 0x005fbec0
                    if (strcmp(valueBuf, "@42") != 0) {  // 0x005c6940; 0x005fc600
                        if (valueBuf[0] != '*') langVal = atoi(valueBuf);  // 0x005c67f6
                        else langVal = ChatWindows[0]->DefaultLang;

                        sprintf(keyBuf, "ChatWindow%d_DefaultChannel", i);  // 0x005c5f6c; 0x005fc5e4
                        LoadStringFromUIIniFile("ChatManager", keyBuf, (char*)"*NULL*", valueBuf, 0x80);   // 0x00437542; 0x005fc654; 0x005fbec0
                        if (valueBuf[0] != '*') defChanVal = atoi(valueBuf);  // 0x005c67f6
                        else defChanVal = ChatWindows[0]->ChannelType;

                        sprintf(keyBuf, "ChatWindow%d_ChatChannel", i);  // 0x005c5f6c; 0x005fc5c8
                        LoadStringFromUIIniFile("ChatManager", keyBuf, (char*)"*NULL*", valueBuf, 0x80);   // 0x00437542; 0x005fc654; 0x005fbec0
                        if (valueBuf[0] != '*') chatChanVal = atoi(valueBuf);  // 0x005c67f6
                        else chatChanVal = ChatWindows[0]->ChannelData;

                        sprintf(keyBuf, "ChatWindow%d_TellTarget", i);  // 0x005c5f6c; 0x005fc5b0
                        LoadStringFromUIIniFile("ChatManager", keyBuf, (char*)"*NULL*", valueBuf, 0x80);   // 0x00437542; 0x005fc654; 0x005fbec0
                        strcpy(nb.ttB, valueBuf[0] != '*' ? valueBuf : ChatWindows[0]->ChannelName);  // 0x005c63c0

                        sprintf(keyBuf, "ChatWindow%d_Name", i);  // 0x005c5f6c; 0x005fc61c
                        LoadStringFromUIIniFile("ChatManager", keyBuf, (char*)"*NULL*", valueBuf, 0x80);   // 0x00437542; 0x005fc654; 0x005fbec0
                        nb.nmB[0] = 0;
                        if (valueBuf[0] != '*') strcpy(nb.nmB, valueBuf);  // 0x005c63c0

                        sprintf(keyBuf, "ChatWindow%d_FontStyle", i);  // 0x005c5f6c; 0x005fc630
                        LoadStringFromUIIniFile("ChatManager", keyBuf, (char*)"*NULL*", valueBuf, 0x80);   // 0x00437542; 0x005fc654; 0x005fbec0
                        int font2;
                        if (valueBuf[0] != '*' && (font2 = atoi(valueBuf)) >= 0 && font2 <= 7) {  // 0x005c67f6
                        } else {
                            font2 = 3;
                        }
                        CreateChatWindow(nb.nmB, langVal, defChanVal, chatChanVal, nb.ttB, font2);   // 0x00410e84
                    } else {
                        CreateChatWindow();   // 0x00410c5a
                        *ptr9 = i;
                        created++;
                        ptr9++;
                    }
                    i++;
                } while (i <= numWindows);

                if (created > 0) {
                    int* cp = indexArray;
                    int n = created;
                    do {
                        int idx = *cp;
                        CChatWindow* win = ChatWindows[idx];
                        int* pw = (int*)&ChatWindows[idx];
                        win->Deactivate();
                        FreeChatWindow(*pw);   // 0x0041110c
                        cp++;
                        n--;
                    } while (n != 0);
                }
            }
        }

        LoadStringFromUIIniFile("ChatManager", "LockedActiveWindow", (char*)"*NULL*", valueBuf, 0x80);   // 0x00437542; 0x005fc654; 0x005fc59c; 0x005fbec0
        if (valueBuf[0] != '*') {
            int a = atoi(valueBuf);  // 0x005c67f6
            if (a < 0 || a >= ChatWindowCount) a = -1;
            AlwaysChatHereIndex = a;
        }

        i = 0;
        do {
            sprintf(keyBuf, "ChannelMap%d", i);  // 0x005c5f6c; 0x005fc58c
            LoadStringFromUIIniFile("ChatManager", keyBuf, (char*)"*NULL*", valueBuf, 0x80);   // 0x00437542; 0x005fc654; 0x005fbec0
            int a;
            if (valueBuf[0] != '*' && (a = atoi(valueBuf)) > -1 && a < ChatWindowCount) {  // 0x005c67f6
                SetChannelMap(i, (int)ChatWindows[a]);   // 0x004113f1
            }
            i++;
        } while (i < 0x29);

        i = 0;
        int* hp = HitModes;
        do {
            sprintf(keyBuf, "HitMode%d", i);  // 0x005c5f6c; 0x005fc580
            LoadStringFromUIIniFile("ChatManager", keyBuf, (char*)"*NULL*", valueBuf, 0x80);   // 0x00437542; 0x005fc654; 0x005fbec0
            int a;
            if (valueBuf[0] != '*' && (a = atoi(valueBuf)) >= 0 && a <= 2) {  // 0x005c67f6
                *hp = a;
            }
            i++;
            hp++;
        } while (i < 8);
    }
}
