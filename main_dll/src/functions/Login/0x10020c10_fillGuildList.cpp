#include "Login.h"
#include "TextStyles.h"

// 0x10020c10 -- puts the guilds into the list: the date in black, status and name in the color of the status
void __cdecl fillGuildList(UIScrollableList *list, UIScrollbar *scrollbar)
{
    const wchar_t *statusName;
    UIListItem *item;
    int color;
    int i;

    wcscpy(guildStatusNames[0], eqText.strings[GUILD_STATUS_REJECT]);   // 0x10067980, 0x1007ff60
    wcscpy(guildStatusNames[1], eqText.strings[GUILD_STATUS_SUBMIT]);   // 0x10067980, 0x1007ff60
    wcscpy(guildStatusNames[2], eqText.strings[GUILD_STATUS_REVISED]);   // 0x10067980, 0x1007ff60
    wcscpy(guildStatusNames[3], eqText.strings[GUILD_STATUS_IN_REVIEW]);   // 0x10067980, 0x1007ff60
    wcscpy(guildStatusNames[4], eqText.strings[GUILD_STATUS_GM_ACCEPTED]);   // 0x10067980, 0x1007ff60
    wcscpy(guildStatusNames[5], eqText.strings[GUILD_STATUS_ACCEPTED]);   // 0x10067980, 0x1007ff60
    for (i = 0; i < guildCount; i++) {   // 0x1007f714
        switch (guildRows[i].status) {   // 0x10069f28
        case GUILDSTATUS_NEEDS_REVISION:
            statusName = guildStatusNames[guildRows[i].status + 1];   // 0x10067980, 0x10069f28
            color = TEXTCOLOR_RED;
            break;
        case GUILDSTATUS_SUBMITTED:
        case GUILDSTATUS_REVISED:
        case GUILDSTATUS_UNDER_REVIEW:
            statusName = guildStatusNames[guildRows[i].status + 1];   // 0x10067980, 0x10069f28
            color = TEXTCOLOR_BLUE;
            break;
        case GUILDSTATUS_INITIAL_APPROVAL:
        case GUILDSTATUS_ACCEPTED:
            statusName = guildStatusNames[guildRows[i].status + 1];   // 0x10067980, 0x10069f28
            color = TEXTCOLOR_BLACK;
            break;
        default:
            statusName = emptyWideText;   // 0x1005e12c
            color = TEXTCOLOR_BLUE;
            break;
        }
        item = listbox_add_row(list, 0x41, IncommingConvert(guildRows[i].date), 0, TEXTCOLOR_BLACK);   // 0x10069f28
        listbox_add_column(list, item, 0x87, statusName, color);
        listbox_add_column(list, item, 0x14a, IncommingConvert(guildRows[i].name), color);   // 0x10069f28
    }
    listbox_draw(list);
    scrollbar->count = list->items.count - list->rows + 1;
    scrollbar->position = list->first;
    scrollbar_draw(scrollbar);
}
