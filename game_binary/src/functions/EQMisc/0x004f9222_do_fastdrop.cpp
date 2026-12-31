// 0x004f9222 /fastdrop
// A flat else-if, with the localized string separated (comma operator).
// in a 2-CS cdecl dispatch
// (param vs zero-cache), inlining getString into the stricmp call -- e.g.
// stricmp(arg, getString(id,0)) -- builds the zero-flag node before the param node,
// so the zero cache wins ESI and the param falls to EDI (15B swap). SEPARATING the
// getString result into its own local (localized_string = getString(id,0); then
// stricmp(arg, localized_string)) reorders Phase-1 coloring so the PARAM wins ESI and
// zero falls to EDI -- matching the original. Keep the chain FLAT (comma operator in
// the else-if conditions) so the error/else block lays out AFTER the common block;
// nesting the separation places the error block inline and shifts common +0x1f (C=13B).


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // g_FastDrop

extern "C" int __cdecl UTF8_stricmp(const char*, const char*);  // 0x00555d15; UTF8_stricmp

extern "C" void __cdecl do_fastdrop(EQPlayer* unused_param, char* command_arg)   // 0x004f9222
{
    char* localized_string;
    char* msg;

    localized_string = g_pStringTable->getString(STR_ON, 0); // 0x007f9490; 0x00550efe
    if (UTF8_stricmp(command_arg, localized_string) == 0) {   // 0x00555d15
        g_FastDrop = 1;
        msg = g_pStringTable->getString(STR_FAST_DROP_IS_NOW_ON_YOU, 0); // 0x007f9490; 0x00550efe
    }
    else if (localized_string = g_pStringTable->getString(STR_OFF, 0), // 0x007f9490; 0x00550efe
             UTF8_stricmp(command_arg, localized_string) == 0) {   // 0x00555d15
        g_FastDrop = 0;
        msg = g_pStringTable->getString(STR_FAST_DROP_IS_NOW_OFF_A, 0); // 0x007f9490; 0x00550efe
    }
    else if (localized_string = g_pStringTable->getString(STR_NEVER, 0), // 0x007f9490; 0x00550efe
             UTF8_stricmp(command_arg, localized_string) == 0) {   // 0x00555d15
        g_FastDrop = -1;
        msg = g_pStringTable->getString(STR_YOU_HAVE_CHOSEN_TO_NEVER_DROP, 0); // 0x007f9490; 0x00550efe
    }
    else {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_PLEASE_SPECIFY_IF_YOU_WANT_TO_TURN_FAST, 0)); // 0x007f9490; 0x00550efe
        return;
    }
    g_pEverQuest->dsp_chat(msg); // 0x005380fd
    g_pEverQuest->saveOptions2(); // 0x00536b25
}
