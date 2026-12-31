#include <stdio.h>  // sprintf (the real C runtime header)
#include "CChatManager.h"
#include "CChatWindow.h"
// 0x00410871 CChatManager::Deactivate
// thiscall, this=EBX, SEH (CXStr temporary), 954B

int __cdecl GetUIIniFilename();   // definer's C++ declaration; 0x00437481
void __cdecl SaveToUIIniFile(char* section, char* key, char* value);   // definer's C++ declaration; 0x004374fa

extern "C" char g_0x005fc66c[];  // "%s"

#include "CXStr.h"

#include "CXWnd.h"

void CChatManager::Deactivate()   // 0x00410871
{
    char valueBuf[128];
    char keyName[32];
    int i, j, lang, dch, cch, fs; char* tt; char* nm;
    CChatWindow** pw2;
    if (GetUIIniFilename()) {   // 0x00437481
        const char* fmtD = "%d";   // 0x005fb348

        sprintf(valueBuf, fmtD, ChatWindowCount - 1);  // 0x005c5f6c
        SaveToUIIniFile("ChatManager", "NumWindows", valueBuf);   // 0x004374fa; 0x005fc654; 0x005fc648
        sprintf(valueBuf, fmtD, AlwaysChatHereIndex);  // 0x005c5f6c
        SaveToUIIniFile("ChatManager", "LockedActiveWindow", valueBuf);   // 0x004374fa; 0x005fc654; 0x005fc59c

        for (i = 1; i < ChatWindowCount; i++) {
            if (ChatWindows[i] == 0) {
                sprintf(keyName, "ChatWindow%d_Language", i);  // 0x005c5f6c; 0x005fc604
                SaveToUIIniFile("ChatManager", keyName, "@42");   // 0x004374fa; 0x005fc654; 0x005fc600
            } else {
                sprintf(keyName, "ChatWindow%d_Language", i);  // 0x005c5f6c; 0x005fc604
                lang = ChatWindows[i]->DefaultLang; sprintf(valueBuf, fmtD, lang);  // 0x005c5f6c
                SaveToUIIniFile("ChatManager", keyName, valueBuf);   // 0x004374fa; 0x005fc654
                sprintf(keyName, "ChatWindow%d_DefaultChannel", i); dch = ChatWindows[i]->ChannelType;  // 0x005c5f6c; 0x005fc5e4
                sprintf(valueBuf, fmtD, dch);  // 0x005c5f6c
                SaveToUIIniFile("ChatManager", keyName, valueBuf);   // 0x004374fa; 0x005fc654
                sprintf(keyName, "ChatWindow%d_ChatChannel", i); cch = ChatWindows[i]->ChannelData;  // 0x005c5f6c; 0x005fc5c8
                sprintf(valueBuf, fmtD, cch);  // 0x005c5f6c
                SaveToUIIniFile("ChatManager", keyName, valueBuf);   // 0x004374fa; 0x005fc654
                sprintf(keyName, "ChatWindow%d_TellTarget", i);  // 0x005c5f6c; 0x005fc5b0
                tt = ChatWindows[i]->ChannelName; sprintf(valueBuf, g_0x005fc66c, tt);  // 0x005c5f6c
                SaveToUIIniFile("ChatManager", keyName, valueBuf);   // 0x004374fa; 0x005fc654
            }
        }

        for (i = 0; i < ChatWindowCount; i++) {
            if (ChatWindows[i]) {
                sprintf(keyName, "ChatWindow%d_FontStyle", i);  // 0x005c5f6c; 0x005fc630
                fs = ChatWindows[i]->FontSizeMember; sprintf(valueBuf, fmtD, fs);  // 0x005c5f6c
                SaveToUIIniFile("ChatManager", keyName, valueBuf);   // 0x004374fa; 0x005fc654
            }
            if (ChatWindows[i]) {
                sprintf(keyName, "ChatWindow%d_Name", i);  // 0x005c5f6c; 0x005fc61c
                sprintf(valueBuf, g_0x005fc66c, ((CXWnd*)ChatWindows[i])->GetWindowTextA().operator char*());  // 0x005c5f6c
                SaveToUIIniFile("ChatManager", keyName, valueBuf);   // 0x004374fa; 0x005fc654
            }
        }

        for (i = 0; i < 0x29; i++) {
            sprintf(keyName, "ChannelMap%d", i);  // 0x005c5f6c; 0x005fc58c
            j = 0;
            while (j < ChatWindowCount) {
                if (ChatWindows[j] == ChannelMapWnd[i]) {
                    if (j > -1) {
                        sprintf(valueBuf, fmtD, j);  // 0x005c5f6c
                        SaveToUIIniFile("ChatManager", keyName, valueBuf);   // 0x004374fa; 0x005fc654
                    }
                    break;
                }
                j++;
            }
        }

        for (i = 0; i < 8; i++) {
            sprintf(keyName, "HitMode%d", i);  // 0x005c5f6c; 0x005fc580
            sprintf(valueBuf, fmtD, HitModes[i]);  // 0x005c5f6c
            SaveToUIIniFile("ChatManager", keyName, valueBuf);   // 0x004374fa; 0x005fc654
        }
    }

    Activated = 0;
    for (i = 0; i < ChatWindowCount; i++) {
        if (ChatWindows[i]) {
            ((CXWnd*)(ChatWindows[i]))->Show(0, 1); // 0x00572310
        }
    }
}











