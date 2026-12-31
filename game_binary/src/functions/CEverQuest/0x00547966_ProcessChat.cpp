#include "EQ_TextIO.h"
#include "Packets.h"   // Feedback_Struct (g_Feedback)
#include "EQPlayer.h"
extern "C" unsigned char g_0x007f6b64[];   // container of the data around 0x007f6b64
extern "C" unsigned char g_0x007f67f8[];   // 0x007f67f8 (4 bytes since the split; the data after it is g_0x007f67fc)
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
// 0x00547966 ProcessChat (free, __cdecl)
// --length sits inside the lastChar expression (the decrement with the address evaluation, not before it).

#include <string.h>  // strcpy, strlen, strcmp (the real C runtime header)
#include <ctype.h>  // isprint (the real C runtime header)
#include "EQ_Main.h"

extern "C" char  g_0x0079859c[64];
extern "C" char  g_0x007f62e8[];
extern "C" char  g_0x007f62f8;
extern "C" char  g_0x0079856c;
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object

extern "C" int*  g_0x00809448;
extern "C" int*  g_0x0080944c;

extern "C" char  g_0x005fb6b4;
extern "C" char  g_0x0062ffe0;

extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*); // 0x005e3224 WritePrivateProfileStringA
extern "C" __declspec(dllimport) int __stdcall PostMessageA(int, int, int, int); // 0x005e3274 PostMessageA
extern int   g_0x00809434; // best guess: inputTextLength
extern int   g_0x00809438; // best guess: inputTextPointer
extern int   g_0x0080943c;
extern int   g_0x00809440; // best guess: null_00000000h_00809440

#include "CEverQuest.h"
#include "EQMisc.h"   // g_DefaultChannelTell
extern "C" unsigned char g_0x007f67fc[];   // 0x007f67fc

#define SMODE8 ((int)(*(volatile char*)((char*)((unsigned char*)g_0x007f67fc))) << 8)   // 0x007f67fc

void __cdecl ProcessChat(int key)   // 0x00547966
{
    char  inputCopy[2048];
    unsigned int length;
    char* lastChar;
    char  screen;

    if (g_pEQMain != 0 && g_pEQMain->KeymapEditIndex != 0)
        return;

    switch (key)
    {
    case 8:
        if (g_pTextIO != 0 && g_pTextIO->InputActive != 0) {
            length = strlen(g_DefaultChannelTell);  // 0x005c69d0
            if (length == 0) return;
            g_DefaultChannelTell[length - 1] = 0;
            return;
        }
        if (g_pEQMain == 0) return;
        if (g_pEQMain->InspectActive != 0 &&
            g_pEQMain->InspectSpawnId == (short)g_pSelf->SpawnId) {
            length = strlen(g_InspectMessage);  // 0x007F69FA; 0x005c69d0
            if (length == 0) return;
            lastChar = g_InspectMessage + length - 1;   // 0x007f69fa
            g_0x00809440 -= g_0x00809448[(signed char)*lastChar];
        }
        else {
            screen = g_pEQMain->CurrentScreen;
            if (screen == 8) {
                length = strlen(g_Feedback.message);  // 0x007F6B66; 0x005c69d0
                if (length == 0) return;
                g_Feedback.message[length - 1] = 0;   // 0x007f6b66
                return;
            }
            if (screen >= 9 && screen <= 10) return;
            if (screen == 11) {
                if (g_pEQMain->BoardEditingSubject != 0) {
                    if (strcmp("type subject here", g_pEQMain->BoardSubject) == 0) {  // 0x005c6940; 0x006016c8
                        strcpy(g_pEQMain->BoardSubject, &g_0x0062ffe0);  // 0x005c63c0
                        return;
                    }
                    length = strlen(g_pEQMain->BoardSubject);  // 0x005c69d0
                    if (length == 0) return;
                    g_pEQMain->BoardSubject[length - 1] = 0;
                    return;
                }
                if (strcmp("type message here", g_pEQMain->BoardBody) == 0) {  // 0x005c6940; 0x006016b4
                    strcpy(g_pEQMain->BoardBody, &g_0x0062ffe0);  // 0x005c63c0
                    return;
                }
                length = strlen(g_pEQMain->BoardBody);  // 0x005c69d0
                if (length == 0) return;
                g_pEQMain->BoardBody[length - 1] = 0;
                return;
            }
            if (g_pEQMain->Unknown98B84 != 0) {
                g_pEQMain->MenuPanelRedraw = 1;
                return;
            }
            if (g_pEQMain->SocialEditOpen == 0) return;
            if (g_SocialEditLine < 0) return;   // 0x007f67fc
            if (g_SocialEditLine == 5) {   // 0x007f67fc
                length = strlen(g_EditSocial.Name);  // 0x007F62E8; 0x005c69d0
                if (length == 0) return;
                lastChar = g_EditSocial.Name + length - 1;   // 0x007F62E8
                g_0x00809434 -= g_0x0080944c[(signed char)*lastChar];
            }
            else {
                length = strlen(g_EditSocial.Line[0] + (((int)g_SocialEditLine) << 8));  // 0x007F62F8; 0x007f67fc; 0x005c69d0
                if (length == 0) return;
                --length;
                g_0x00809438 -= g_0x0080944c[(signed char)g_EditSocial.Line[0][(((int)g_SocialEditLine) << 8) + length]];   // 0x007F62F8; 0x007f67fc
                g_EditSocial.Line[0][(((int)g_SocialEditLine) << 8) + length] = 0;   // 0x007F62F8; 0x007f67fc
                return;
            }
        }
        *lastChar = 0;
        return;

    case 10:
    case 13:
        if (g_pTextIO != 0 && g_pTextIO->InputActive != 0) return;
        if (g_pEQMain == 0) return;
        if (g_pEQMain->InspectActive != 0 &&
            g_pEQMain->InspectSpawnId == (short)g_pSelf->SpawnId) return;
        if (g_pEQMain->CurrentScreen >= 8) return;
        if (g_pEQMain->Unknown98B84 != 0) {
            g_pEQMain->Unknown98B84 = 0;
            g_0x0080943c = 0;
            return;
        }
        if (g_pEQMain->SocialEditOpen == 0) return;
        if (g_SocialEditLine < 0) return;   // 0x007f67fc
        g_SocialEditLine = -1;   // 0x007f67fc
        g_0x00809434 = 0;
        g_0x00809438 = 0;
        return;

    default:
        if (g_pTextIO != 0 && g_pTextIO->InputActive != 0) {
            if (isprint(key) == 0) return;  // 0x005c85f4
            if (strlen(g_DefaultChannelTell) >= 0x10) return;  // 0x005c69d0
            length = strlen(g_DefaultChannelTell);  // 0x005c69d0
            g_DefaultChannelTell[length] = (char)key;
            g_DefaultChannelTell[length + 1] = 0;
            WritePrivateProfileStringA(&g_0x005fb6b4, "DefaultChannelTell", g_DefaultChannelTell,".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060c950
            return;
        }
        if (g_pEQMain != 0) {
            if (g_pEQMain->InspectActive != 0 &&
                g_pEQMain->InspectSpawnId == (short)g_pSelf->SpawnId) {
                if (isprint(key) == 0) return;  // 0x005c85f4
                if (strlen(g_InspectMessage) >= 0xc8) return;  // 0x007F69FA; 0x005c69d0
                if (g_0x00809440 >= 0x438) return;
                if ((short)g_InspectLineCount > 0xb) return;   // 0x007F69F8
                length = strlen(g_InspectMessage);  // 0x007F69FA; 0x005c69d0
                g_InspectMessage[length] = (char)key;   // 0x007f69fa
                g_InspectMessage[length + 1] = 0;   // 0x007f69fa
                if (g_InspectMessage[key] <= 0) return;   // 0x007f69fa
                g_0x00809440 += g_0x00809448[(signed char)g_InspectMessage[key]];   // 0x007f69fa
                return;
            }
            {
                screen = g_pEQMain->CurrentScreen;
                if (screen == 8) {
                    if (isprint(key) == 0) return;  // 0x005c85f4
                    if (strlen(g_Feedback.message) >= 0x3ff) return;  // 0x007F6B66; 0x005c69d0
                    length = strlen(g_Feedback.message);  // 0x007F6B66; 0x005c69d0
                    g_Feedback.message[length] = (char)key;   // 0x007f6b66
                    g_Feedback.message[length + 1] = 0;   // 0x007f6b66
                    return;
                }
                if (screen >= 9 && screen <= 10) return;
                if (screen == 11) {
                    if (g_pEQMain->BoardEditingSubject != 0) {
                        if (strcmp("type subject here", g_pEQMain->BoardSubject) == 0)  // 0x005c6940; 0x006016c8
                            strcpy(g_pEQMain->BoardSubject, &g_0x0062ffe0);  // 0x005c63c0
                        if (isprint(key) == 0) return;  // 0x005c85f4
                        if (strlen(g_pEQMain->BoardSubject) >= 0x1d) return;  // 0x005c69d0
                        length = strlen(g_pEQMain->BoardSubject);  // 0x005c69d0
                        g_pEQMain->BoardSubject[length] = (char)key;
                        g_pEQMain->BoardSubject[length + 1] = 0;
                        return;
                    }
                    if (strcmp("type message here", g_pEQMain->BoardBody) == 0)  // 0x005c6940; 0x006016b4
                        strcpy(g_pEQMain->BoardBody, &g_0x0062ffe0);  // 0x005c63c0
                    if (isprint(key) == 0) return;  // 0x005c85f4
                    if (strlen(g_pEQMain->BoardBody) >= 0x3ff) return;  // 0x005c69d0
                    if ((unsigned char)g_pEQMain->BoardBodyLines >= 0xa) return;
                    length = strlen(g_pEQMain->BoardBody);  // 0x005c69d0
                    g_pEQMain->BoardBody[length] = (char)key;
                    g_pEQMain->BoardBody[length + 1] = 0;
                    return;
                }
                if (g_pEQMain->Unknown98B84 != 0) {
                    g_pEQMain->MenuPanelRedraw = 1;
                    return;
                }
                if (g_pEQMain->SocialEditOpen != 0 && g_SocialEditLine >= 0) {   // 0x007f67fc
                    if (g_SocialEditLine == 5) {   // 0x007f67fc
                        if (isprint(key) == 0) return;  // 0x005c85f4
                        if (strlen(g_EditSocial.Name) >= 6) return;  // 0x007F62E8; 0x005c69d0
                        if (g_0x00809434 >= 0x37) return;
                        length = strlen(g_EditSocial.Name);  // 0x007F62E8; 0x005c69d0
                        g_EditSocial.Name[length] = (char)key;   // 0x007F62E8
                        g_EditSocial.Name[length + 1] = 0;   // 0x007F62E8
                        {
                            int adv = g_0x0080944c[key];
                            if (adv <= 0) return;
                            g_0x00809434 += adv;
                        }
                        return;
                    }
                    if (isprint(key) == 0) return;  // 0x005c85f4
                    if (strlen(g_EditSocial.Line[0] + SMODE8) >= 0xff) return;  // 0x007F62F8; 0x005c69d0
                    if (g_0x00809438 >= 0x17f) return;
                    length = strlen(g_EditSocial.Line[0] + SMODE8);  // 0x007F62F8; 0x005c69d0
                    g_EditSocial.Line[0][SMODE8 + length] = (char)key;   // 0x007F62F8
                    ((g_EditSocial.Line[0] + 0x1))[SMODE8 + length] = 0;   // 0x007f62f9
                    {
                        int adv = g_0x0080944c[key];
                        if (adv <= 0) return;
                        g_0x00809438 += adv;
                    }
                    return;
                }
            }
        }
        if (isprint(key) == 0) return;  // 0x005c85f4
        if (key == 0x5d) return;
        if (key == 0x7d) return;
        if (key == 0x5b) return;
        if (key == 0x7b) return;
        if (strlen(g_pEverQuest->InputBuffer) >= 0xff) return;  // 0x005c69d0
        if (g_pTextIO == 0) return;
        if (g_0x0079856c != 0) return;
        {
            int sel = g_pTextIO->CursorPos;
            strcpy(inputCopy, g_pEverQuest->InputBuffer);  // 0x005c63c0
            inputCopy[sel] = (char)key;
            strcpy(inputCopy + sel + 1, g_pEverQuest->InputBuffer + sel);  // 0x005c63c0
            strcpy(g_pEverQuest->InputBuffer, inputCopy);  // 0x005c63c0
        }
        g_pEverQuest->UpdateChatIndex(g_pTextIO->CursorPos + 1); // 0x00536bae
        PostMessageA(g_HWnd, 0x4ca, 0, 0); // 0x005e3274
        return;
    }
}
