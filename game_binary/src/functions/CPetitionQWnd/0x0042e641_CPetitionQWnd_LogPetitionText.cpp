#include "CPetitionQWnd.h"
#include "StringTable.h"   // the constants this file now names
#include "CStmlWnd.h"
// 0x0042e641 CPetitionQWnd_LogPetitionText
// Mac (__ZN13CPetitionQWnd15LogPetitionTextEv), PPC (LogPetitionText__13CPetitionQWndFv) and MMOBUGS's list
// (EQClasses.h:3686, EQClasses.cpp:2423); ours: LogPetitionTex, missing its last letter. When logging is on, it writes
// the petition's user text and GM text to the log (eqlog 0x005240dc). Caller: CheckedOut 0x0042e20c.
// Both GetText() temporaries in the natural form (real CXStr, inline ~CXStr; EH funclets lea ecx,[ebp-0x14] /
// [ebp-0x10]). The second temporary's rep = 0 survives because eqlog (eqlog) has C++ linkage: a call to an
// extern "C" function counts as non-throwing under /GX, and the store is then dropped.

void __cdecl eqlog(const char* msg);   // definer's C++ declaration; 0x005240dc

#include "CXStr.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8



void CPetitionQWnd::LogPetitionText()   // 0x0042e641
{
    char buffer[0x400];
    if (is_logging_enabled == 1) {
        build_token_string_PARAM((char*)(buffer), (int)(STR_USER_TEXT_PETITIONQWND), (char*)(UserText->GetSTMLText().operator char*()), 0, 0, 0, 0, 0, 0, 0, 0); // 0x00414cad; 0x00577e80
        eqlog(buffer);   // 0x005240dc
        build_token_string_PARAM((char*)(buffer), (int)(STR_GM_TEXT_PETITIONQWND), (char*)(GMText->GetSTMLText().operator char*()), 0, 0, 0, 0, 0, 0, 0, 0); // 0x00414cad; 0x00577e80
        eqlog(buffer);   // 0x005240dc
    }
}
