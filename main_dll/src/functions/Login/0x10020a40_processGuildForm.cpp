#include "Login.h"

// 0x10020a40 -- takes the form of one guild from the server's message SISAMSG_GUILD; a new guild comes with its name only. Mistake of the DLL: a
// server's text as long as its room or longer gets no end 0: guildName has 0x40 characters, guildComments 0x12c, guildSummary 0xfa0
void __cdecl processGuildForm(void *message)
{
    unpack_begin(message);
    guildFormNumber = unpack_long();   // 0x10069f20
    guildFormRights = unpack_long();   // 0x10069f1c
    if (guildFormNumber != 0) {   // 0x10069f20
        guildStatus = unpack_long();   // 0x1007f710
        wcsncpy(g_0x1007f6f8, IncommingConvert(unpack_string()), 0xc);
        wcsncpy(guildName, IncommingConvert(unpack_string()), 0x40);   // 0x10067c80
        wcsncpy(guildSummary, IncommingConvert(unpack_string()), 0xfa0);   // 0x10067fdc
        wcsncpy(guildComments, IncommingConvert(unpack_string()), 0x12c);   // 0x10067d04
    } else {
        guildStatus = GUILDSTATUS_SUBMITTED;   // 0x1007f710
        wcsncpy(g_0x1007f6f8, emptyWideText, 0xc);   // 0x1005e12c
        wcsncpy(guildName, IncommingConvert(unpack_string()), 0x40);   // 0x10067c80
        wcsncpy(guildSummary, emptyWideText, 0xfa0);   // 0x10067fdc, 0x1005e12c
        wcsncpy(guildComments, emptyWideText, 0x12c);   // 0x10067d04, 0x1005e12c
    }
    wcsncpy(guildNameBefore, guildName, 0x40);   // 0x10067f5c, 0x10067c80
    if (guildStatus < GUILDSTATUS_NEEDS_REVISION || guildStatus > 5)   // 0x1007f710  nothing says what 5 is
        guildStatus = GUILDSTATUS_SUBMITTED;   // 0x1007f710
}
