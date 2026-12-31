#include "CEditWnd.h"
#include <string.h>  // strcpy, strlen (the real C runtime header)
#include "CPetitionQWnd.h"
// 0x0042e021 CPetitionQWnd::AddGMText
// fully inline: no named locals for lengths, no gmBuf local.
// Hypothesis: MOV EDX,EAX (temp spill) + 2nd LEA EBX (remat of a cheap addr expr)
// are what c2 does with COMPILER TEMPS; a user local char* gmBuf makes ONE held web.

extern "C" char g_0x0062ffe0[];   // EmptyString ""
extern "C" char g_0x0062ffe0[];
// #pragma comment(linker, "/alternatename:_g_0x0062ffe0_alias=_g_0x0062ffe0")  // not needed: g_0x0062ffe0_alias is merged into g_0x0062ffe0


#include "CStmlWnd.h"
#include "EQPlayer.h"

struct CXStr_t_42e021 { int rep; int Length() const { return rep ? *(int*)(rep + 8) : 0; } };   // this file's inline length accessor
#include "CXStr.h"

#include "StringTable.h"



#include "CEverQuest.h"


void CPetitionQWnd::AddGMText()   // 0x0042e021
{
    CXStr inputText = GMInput->GetSTMLSafeText();   // 0x005a4590
    CXStr text((const char*)g_0x0062ffe0);

    if (((CXStr_t_42e021*)&inputText)->Length() > 0) {
        if ((unsigned int)(((CXStr_t_42e021*)&inputText)->Length()
                           + strlen(g_pSelf->Name)  // 0x005c69d0
                           + strlen(Petition.GmText)  // 0x005c69d0
                           + 10) < 0x400) {
            text = Petition.GmText;
            if (((CXStr_t_42e021*)&text)->Length() > 0) {
                text += "<BR>";   // 0x005fb35c
            }
            text += g_pSelf->Name;
            text += ": ";   // 0x005fdeb4
            text += inputText;

            GMInput->SetWindowTextA(CXStr((const char*)g_0x0062ffe0));
            GMText->SetSTMLText(CXStr(text), 1, 0); // 0x00588e50
            strcpy(Petition.GmText, (const char*)text);  // 0x005c63c0

            text = g_pStringTable->getString(STR_GM_TEXT_ADDED, 0); // 0x007f9490; 0x00550efe
            text += " ";   // 0x005fbefc
            text += g_pSelf->Name;
            text += ": ";   // 0x005fdeb4
            text += inputText;

            g_pEverQuest->dsp_chat((char*)((const char*)text)); // 0x005380fd
        } else {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_NEW_GM_TEXT_WOULD_MAKE_TOTAL, 0), // 0x007f9490; 0x00550efe
                0xd, 1);
        }
    }
}
