#include "Chat.h"

// 0x1001aea0 -- shows the rooms again, those of the kind CHATROOM_PRIVATE in red, CHATROOM_GUILD in gray, the others in black. The one we are in
// is selected
void __cdecl updateRoomList()
{
    unsigned short count;
    int selected;
    int first;
    int i;

    count = chatRooms->count;   // 0x1028cd6c
    if (count != 0) {
        selected = chatRooms->findChatEntryIndex(currentRoom);   // 0x1028cd6c, 0x1022c8c8
        if (selected == -1)
            selected = 0;
        first = roomList->first;   // 0x1006323c
        if (first < 0 || first >= count)
            first = 0;
        listbox_clear(roomList);   // 0x1006323c
        for (i = 0; i < count; i++) {
            switch (chatRooms->kinds[(short)i]) {   // 0x1028cd6c; the bytes need the casts of i
            case CHATROOM_GUILD:
                listbox_add_row(roomList, 0x70, chatRooms->names[(short)i], 0, TEXTCOLOR_GRAY);   // 0x1006323c, 0x1028cd6c
                break;
            case CHATROOM_PRIVATE:
                listbox_add_row(roomList, 0x70, chatRooms->names[(short)i], 0, TEXTCOLOR_RED);   // 0x1006323c, 0x1028cd6c
                break;
            default:
                listbox_add_row(roomList, 0x70, chatRooms->names[(short)i], 0, TEXTCOLOR_BLACK);   // 0x1006323c, 0x1028cd6c
                break;
            }
        }
        roomList->first = first;   // 0x1006323c
        roomList->selected = selected;   // 0x1006323c
        if (roomList->selected == roomList->first - 1 || scrollToCurrentRoom)   // 0x1006323c, 0x10057fca
            listbox_scroll_to(roomList, selected);   // 0x1006323c
        scrollToCurrentRoom = false;   // 0x10057fca
        roomScrollbar->count = roomList->items.count - roomList->rows + 1;   // 0x1005e7d8, 0x1006323c
        roomScrollbar->position = roomList->first;   // 0x1005e7d8, 0x1006323c
        scrollbar_draw(roomScrollbar);   // 0x1005e7d8
        listbox_draw(roomList);   // 0x1006323c
    }
}
