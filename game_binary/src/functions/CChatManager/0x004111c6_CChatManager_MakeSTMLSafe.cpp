// 0x004111c6 CChatManager_MakeSTMLSafe -- __cdecl, returns CXStr by value (sret),
// takes CXStr by value. /GX __EH_prolog. HTML-encode '&' -> "&AMP;" (unless
// already AMP;/PCT;) and '<' -> "&LT;".
// Mac's and PPC's name (__ZN12CChatManager12MakeSTMLSafeE5CXStr, MakeSTMLSafe__12CChatManagerF5CXStr); not in
// MMOBUGS's list. Ours: processHtmlEntities, a free __cdecl function. It has no this and its caller passes none, so
// it is a static member (also __cdecl). Caller: CEverQuest::dsp_chat 0x00537f99.
#include "Interlocked.h"


#include "CXStr.h"

// 0x004111c6 CChatManager_MakeSTMLSafe
#include "CChatManager.h"
CXStr CChatManager::MakeSTMLSafe(CXStr input)   // 0x004111c6
{
    CXStr result = input;
    result.SetEncoding(1);
    for (int i = 1; i - 1 < (result.rep ? ((int*)result.rep)[2] : 0); i++) {
        unsigned short c = result.GetUnicode(i - 1);
        if (c == 0x26) {
            char* amp = "AMP;";   // 0x005fc684
            bool found = result.Mid(i, 4).Compare(amp, 0) != 0
                      && result.Mid(i, 4).Compare("PCT;", 0) != 0;   // 0x005fc67c
            if (found) {
                result.Insert(i, amp);
            }
        } else if (c == 0x3c) {
            result.SetChar(i - 1, 0x26); // 0x00576250
            result.Insert(i, "LT;");   // 0x005fc678
        }
    }
    return result;
}
