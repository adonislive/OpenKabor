#include <stdio.h>
#include <wchar.h>
#include "ServerList.h"
#include "TextStyles.h"

// 0x10026eb0 -- draws the two lists again: names and numbers of players. Explains the green servers once to a player who has no last server.
// Mistake of the DLL: a server that is left out (SERVERFLAG_LAST_ONLY) has no row, so the rows after it no longer have their server's number in
// serverList, by which the chosen one is found
void __cdecl updateServerLists()
{
    int first = serverNameList->first;   // 0x101e6d18
    if (first < 0)
        first = 0;
    listbox_clear(serverNameList);   // 0x101e6d18
    listbox_clear(serverPlayersList);   // 0x101de208

    bool anyPreferred = false;
    int i;
    for (i = 0; i < serverCount; i++) {   // 0x101e859e
        if (serverList[i].preferred != 0) {   // 0x101de610
            listbox_add_row(serverNameList, 0x117, serverList[i].name, 0, TEXTCOLOR_GREEN);   // 0x101e6d18, 0x101de610
            anyPreferred = true;
        } else if ((serverList[i].flags & SERVERFLAG_LAST_ONLY) && lastServer != 0) {   // 0x101de610, 0x1028cd90
            if (serverList[i].id != lastServer)   // 0x101de610, 0x1028cd90
                continue;
            listbox_add_row(serverNameList, 0x117, serverList[i].name, 0, TEXTCOLOR_LIGHT_BROWN);   // 0x101e6d18, 0x101de610
        } else {   // the same row again: with one row for both the bytes differ
            listbox_add_row(serverNameList, 0x117, serverList[i].name, 0, TEXTCOLOR_LIGHT_BROWN);   // 0x101e6d18, 0x101de610
        }

        if (serverList[i].players == -1) {   // 0x101de610
            listbox_add_row(serverPlayersList, 0x78, eqText.strings[TXT_DOWN], 0, TEXTCOLOR_RED);   // 0x101de208, 0x1007ff60
        } else if (serverList[i].players == -2) {   // 0x101de610
            listbox_add_row(serverPlayersList, 0x78, eqText.strings[TXT_LOCKED], 0, TEXTCOLOR_BLUE);   // 0x101de208, 0x1007ff60
        } else if (showPlayerCounts != 0) {   // 0x101e85a0
            wchar_t text[16];
            swprintf(text, L"%d", serverList[i].players);   // 0x101de610
            listbox_add_row(serverPlayersList, 0x78, text, 0, TEXTCOLOR_LIGHT_BROWN);   // 0x101de208
        } else {
            listbox_add_row(serverPlayersList, 0x78, eqText.strings[SISATEXT_UP], 0, TEXTCOLOR_GREEN);   // 0x101de208, 0x1007ff60
        }
    }
    if (i >= 16)   // the lists show 16 rows
        text_draw(screenSurface, 0x82, 0x139, TEXTCOLOR_RED, eqText.strings[SCROLL_FOR_MORE_SERVERS], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60

    serverNameList->first = first;   // 0x101e6d18
    serverPlayersList->first = first;   // 0x101de208
    listbox_draw(serverNameList);   // 0x101e6d18
    listbox_draw(serverPlayersList);   // 0x101de208
    serverScrollbar->count = serverNameList->items.count - serverNameList->rows + 1;   // 0x101e6d14, 0x101e6d18
    serverScrollbar->position = serverNameList->first;   // 0x101e6d14, 0x101e6d18
    scrollbar_draw(serverScrollbar);   // 0x101e6d14
    wcscpy(chosenServer, serverList[serverNameList->selected].name);   // 0x101e85b0, 0x101de610, 0x101e6d18
    if (lastServer == 0 && anyPreferred && !preferredNoteShown) {   // 0x1028cd90, 0x101e859d
        showConfirmationDialog(screenSurface, eqText.strings[GREEN_SERVER], eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x1007ff60
        preferredNoteShown = true;   // 0x101e859d
    }
}
