#include "EQ_PC.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <string.h>  // strlen, strcmp (the real C runtime header)
#include "CChatManager.h"
// 0x004f3e8e /report - C++ LINKAGE (no extern "C") -> __EH_prolog frame under /GX, byval folds
#include "Interlocked.h"

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World buffer
class CEverQuest;
extern "C" unsigned char g_0x008092d8;    // is_new_ui (byte)

extern "C" void __cdecl send_message(void*, int, const char*, int, int);         // 0x0054e51a; send_message

#include "CXStr.h"


#include "CEverQuest.h"

#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).

class EQPlayer;   // Mac / PPC parameter type of do_report
// 0x004f3e8e
void do_report(EQPlayer* spawn, char* cmd)
{
    if (*cmd == 0) {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_FORMAT_IS_REPORT_NAME_OF_PERSON, 0), 0xf, 1); // 0x007f9490; 0x00550efe
        return;
    }
    if (in_game == 1) {
        in_game = 2;
    } else {
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_REPORT_ONCE, 0), 0xf, 1); // 0x007f9490; 0x00550efe
        return;
    }

    char buf[0x200];
    CXStr msg;
    CXStr uiText;

    ((CXStr*)(&msg))->operator=(cmd); // 0x00576190
    ((CXStr*)(&msg))->operator+=('|'); // 0x00577430
    ((CXStr*)(&msg))->operator+=(g_pCharInfo->Name); // 0x00577310
    ((CXStr*)(&msg))->operator+=('|'); // 0x00577430

    if (g_bNewUI) {
        ((CXStr*)(&msg))->operator+=(*(CXStr*)&(g_pChatManager->GetAllVisibleText(*(CXStr*)&(uiText)))); // 0x0063d5d0; 0x005770d0 ; 0x00413598
    } else {
        int* p = (int*)0x7b9190;
        while ((int)p < 0x7b91b8) {
            if (*p != 0) {
                if (strcmp((const char*)*p, "@") != 0) {  // 0x005c6940; 0x005fc4e8
                    ((CXStr*)(&msg))->operator+=((const char*)*p); // 0x00577310
                    ((CXStr*)(&msg))->operator+=('\n'); // 0x00577430
                }
            }
            p++;
        }
    }

    int slen = strlen(((CXStr*)(&msg))->operator char*()) + 1;  // 0x005c69d0; 0x00577e80
    if (slen > 0x2004) {
        ((CXStr*)(&msg))->SetChar(0x2004, 0); // 0x00576250
    }

    char* text = ((CXStr*)(&msg))->operator char*(); // 0x00577e80
    int len = strlen(((CXStr*)(&msg))->operator char*()) + 1;  // 0x005c69d0; 0x00577e80
    send_message(&g_world, OP_Report, text, len, 1);   // 0x0054e51a

    build_token_string_PARAM(buf, (int)(STR_REPORTING_LAST_10_LINES_IN_CHAT), cmd, 0, 0, 0, 0, 0, 0, 0, 0);
    g_pEverQuest->dsp_chat(buf, 0xf, 1); // 0x00537f99
}
