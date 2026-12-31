#include "Login.h"
#include <stdlib.h>
#include "TextStyles.h"

// 0x10021150 -- makes the guild form's input fields: name, summary, comments. guildFormNumber decides about the comments: the GM can write them, the
// player can only read them, and for a new guild the field says what to write in the summary. The GM also gets the rollout with the status.
// Mistake of the DLL: a summary of 0x7cf characters or more, for which guildSummary has room, doesn't fit into its field: the form shows none and sends
// an empty one back
void __cdecl createGuildForm()
{
    wchar_t number[0x10];
    int i;

    guildStatusChoices = eqText.strings[GUILD_STATUS_ROLLOUT];   // 0x1007f6f4, 0x1007ff60
    for (i = 0; i < 3; i++)
        guildFields[i] = 0;   // 0x1007f6e8
    guildStatusRollout = 0;   // 0x10067d00
    text_draw(screenSurface, 0x38, 0x4e, TEXTCOLOR_DARK_BROWN, eqText.strings[GUILD_NAME], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    input_draw_frame(0x78, 0x4e, 0x1c0);
    guildFields[0] = input_create(screenSurface, 0x78, 0x4e, 0x1c0, 0xe, 0x40, 0, TEXTSIZE_NORMAL, TEXTCOLOR_LIGHT_BROWN, 0);   // 0x1007f6e8, 0x1005e1b0
    if (guildName[0])   // 0x10067c80
        input_insert(guildFields[0], guildName, true);   // 0x1007f6e8, 0x10067c80
    input_draw_frame_lines(0x38, 0x66, 0x200, 0xee);
    guildFields[1] = input_create(screenSurface, 0x3b, 0x66, 0x200, 0xee, 0x7d0, 0,   // 0x1007f6e8, 0x1005e1b0
        TEXTSIZE_NORMAL, TEXTCOLOR_LIGHT_BROWN, UIINPUT_LINES);
    if (guildSummary[0])   // 0x10067fdc
        input_insert(guildFields[1], guildSummary, true);   // 0x1007f6e8, 0x10067fdc
    switch (guildFormNumber) {   // 0x10069f20
    case 0:
        guildFields[2] = input_create(screenSurface, 0x3b, 0x15a, 0x200, 0x54, 0x1f4, 0,   // 0x1007f6e8, 0x1005e1b0
            TEXTSIZE_NORMAL, TEXTCOLOR_BLUE, UIINPUT_READONLY);
        input_insert(guildFields[2], eqText.strings[GUILD_SUMMARY], true);   // 0x1007f6e8, 0x1007ff60
        break;
    case 1:
        guildFields[2] = input_create(screenSurface, 0x3b, 0x162, 0x200, 0x2a, 0x12c, 0,   // 0x1007f6e8, 0x1005e1b0
            TEXTSIZE_NORMAL, TEXTCOLOR_BLUE, UIINPUT_READONLY);
        if (guildComments[0])   // 0x10067d04
            input_insert(guildFields[2], guildComments, true);   // 0x1007f6e8, 0x10067d04
        break;
    default:
        input_draw_frame_lines(0x38, 0x162, 0x200, 0x2a);
        guildFields[2] = input_create(screenSurface, 0x3b, 0x162, 0x200, 0x2a, 0x12c, 0,   // 0x1007f6e8, 0x1005e1b0
            TEXTSIZE_NORMAL, TEXTCOLOR_BLUE, UIINPUT_LINES);
        if (guildComments[0])   // 0x10067d04
            input_insert(guildFields[2], guildComments, true);   // 0x1007f6e8, 0x10067d04
        // the bytes need the two calls
        if (guildFormRights == 2)   // 0x10069f1c
            guildStatusRollout = rollout_create_from_text(screenSurface, 0x78, 0x198, 0, emptyWideText, 6,   // 0x10067d00, 0x1005e1b0, 0x1005e12c
                guildStatusChoices, false);   // 0x1007f6f4
        else
            guildStatusRollout = rollout_create_from_text(screenSurface, 0x78, 0x198, 0, emptyWideText, 5,   // 0x10067d00, 0x1005e1b0, 0x1005e12c
                guildStatusChoices, false);   // 0x1007f6f4
        if (guildStatus < GUILDSTATUS_ACCEPTED)   // 0x1007f710
            rollout_select(guildStatusRollout, guildStatus + 1);   // 0x10067d00, 0x1007f710
        _itow(guildFormNumber, number, 10);   // 0x10069f20
        text_draw(screenSurface, 0x1f4, 0x18c, TEXTCOLOR_DARK_BROWN, number, TEXTSIZE_NORMAL, 0);   // 0x1005e1b0
        break;
    }
}
