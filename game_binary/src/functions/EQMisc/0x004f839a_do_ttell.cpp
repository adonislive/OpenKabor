#include "EQPlayer.h"

// 0x004f839a /ttell
// __cdecl, 2 params (unused, message)

#include <string.h>  // strcpy, strchr (the real C runtime header)



#include "StringTable.h"

#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_ttell
// 0x004f839a
void do_ttell(EQPlayer* unused, char* message)
{
    char buffer[0x200];

    if (message == 0) return;
    if (*message == 0) return;
    if (g_pTarget == 0) return;

    char valid = 1;
    if (g_pTarget->Name[0] == 0 || (char)g_pTarget->Type == 1) {
        valid = 0;
    }

    strcpy(buffer, g_pTarget->Name);  // 0x005c63c0

    char type = (char)g_pTarget->Type;
    if (type == 2) goto tag_check;
    if (type == 3) goto send_tell;
tag_check:
    if (strchr(buffer, '#') != 0 || strchr(buffer, '_') != 0) {  // 0x005c7cf0
        valid = 0;
    } else {
        valid = 1;
    }
    {
        char* quote = strchr(buffer, '\'');  // 0x005c7cf0
        if (quote) *quote = 0;
    }
send_tell:
    if (!valid) {
        g_pEverQuest->dsp_chat( // 0x005380fd
            g_pStringTable->getString(STR_YOU_MUST_HAVE_ANOTHER_PERSON_OR, 0)); // 0x007f9490; 0x00550efe
    } else {
        g_pEverQuest->send_tell(buffer, message); // 0x005367fb
    }
}
