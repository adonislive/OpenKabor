#include "Login.h"

// 0x10021400 -- sends the guild form. Only a GM's comments and status are taken from the form
void __cdecl sendGuildForm()
{
    wcsncpy(guildName, guildFields[0]->text, 0x40);   // 0x10067c80, 0x1007f6e8
    wcsncpy(guildSummary, guildFields[1]->text, 0xfa0);   // 0x10067fdc, 0x1007f6e8
    if (guildFormNumber >= 0 && guildFormNumber <= 1) {   // 0x10069f20
        wcscpy(guildComments, emptyWideText);   // 0x10067d04, 0x1005e12c
    } else {
        wcsncpy(guildComments, guildFields[2]->text, 0x12c);   // 0x10067d04, 0x1007f6e8
        guildStatus = guildStatusRollout->selected - 1;   // 0x1007f710, 0x10067d00
    }
    pack_begin(SISAMSG_SAVE_GUILD);
    pack_long(guildFormNumber);   // 0x10069f20
    pack_long(guildStatus);   // 0x1007f710
    pack_string(OutgoingConvert(guildNameBefore));   // 0x10067f5c
    pack_string(OutgoingConvert(guildName));   // 0x10067c80
    pack_string(OutgoingConvert(guildSummary));   // 0x10067fdc
    pack_string(OutgoingConvert(guildComments));   // 0x10067d04
    sendPackedMessage();
}
