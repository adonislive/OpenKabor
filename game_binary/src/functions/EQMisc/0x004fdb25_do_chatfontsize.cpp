#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strlen (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
#include "CChatWindow.h"
#include "CChatManager.h"
// 0x004fdb25 /chatfontsize
// Both strlen checks are > 0 (JBE), not != 0 (JE).

extern "C" unsigned char g_0x008092d8;

extern "C" char g_0x005fb6b4;


#include "EQ_TextIO.h"
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*); // 0x005e3224 WritePrivateProfileStringA

#include "CXStr.h"




#include "StringTable.h"



#include "CEverQuest.h"
#include "EQMisc.h"   // g_ChatFontSize

class EQPlayer;   // Mac / PPC parameter type of do_chatfontsize
// 0x004fdb25
void do_chatfontsize(EQPlayer* unused, char* font_size_str)
{
    char buf[16];

    if (g_bNewUI != 0) {
        if (g_pChatManager != 0) {   // 0x0063d5d0
            CChatWindow* win = (CChatWindow*)(g_pChatManager->GetActiveChatWindow()); // 0x0063d5d0; 0x0041114a
            if (strlen(font_size_str) > 0) {  // 0x005c69d0
                int size = atoi(font_size_str);  // 0x005c67f6
                if (size >= 0 && size <= 6) {
                    win->SetChatFont(size); // 0x00414b55
                    return;
                }
                win->AddOutputText(CXStr(g_pStringTable->getString(STR_FORMAT_CHATFONTSIZE_0_5_0_SMALLEST, 0)), 0x111); // 0x007f9490; 0x00550efe ; 0x004139a2
            } else {
                win->AddOutputText(CXStr(g_pStringTable->getString(STR_FORMAT_CHATFONTSIZE_0_5_0_SMALLEST, 0)), 0x111); // 0x007f9490; 0x00550efe ; 0x004139a2
            }
        }
    } else {
        if (strlen(font_size_str) > 0) {  // 0x005c69d0
            int size = atoi(font_size_str);  // 0x005c67f6
            if (size > 5) size = 5;
            g_ChatFontSize = size;
            g_pTextIO->UpdateBufferFromRawTextLines(); // 0x0049bca4
            sprintf(buf, "%d", g_ChatFontSize);  // 0x005c5f6c; 0x005fb348
            WritePrivateProfileStringA(&g_0x005fb6b4, "ChatFontSize", buf,".\\eqclient.ini"); // 0x005e3224; 0x005fb6d8; 0x0060cd8c
        } else {
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FORMAT_CHATFONTSIZE_0_5_0_SMALLEST, 0), 0x111, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        }
    }
}
