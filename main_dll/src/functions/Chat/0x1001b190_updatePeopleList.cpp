#include "Chat.h"

// 0x1001b190 -- shows the people again, in six groups by their flags. Each group has a color and is sorted by itself, the first four always by name,
// the others as the room says. Someone both red and blue, and not hidden or dimmed, would stand there twice. Mistake of the DLL: when our
// room isn't in the list, method comes from the place in front of flags, kinds[99]; with fewer than 100 rooms that is 0, by name
void __cdecl updatePeopleList()
{
    int method;
    int selected;
    int first;
    unsigned short count;
    short i;
    short groupCount;

    method = chatRooms->flags[chatRooms->findChatEntryIndex(currentRoom)];   // 0x1028cd6c, 0x1022c8c8
    count = chatPeople->count;   // 0x1028cd70
    if (count != 0) {
        selected = peopleList->selected;   // 0x10063238
        first = peopleList->first;   // 0x10063238
        if (first < 0 || first >= count)
            first = 0;
        listbox_clear(peopleList);   // 0x10063238
        groupCount = 0;
        for (i = 0; i < count; i++) {
            if ((chatPeople->flags[i] & CHATPERSON_DIMMED) && (chatPeople->flags[i] & CHATPERSON_RED)   // 0x1028cd70
                && !(chatPeople->flags[i] & CHATPERSON_HIDDEN)) {   // 0x1028cd70
                wcscpy(sortNames[groupCount], chatPeople->names[i]);   // 0x1005e8a4, 0x1028cd70
                sortNumbers[groupCount] = chatPeople->numbers[i];   // 0x10063240, 0x1028cd70
                sortPlaces[groupCount] = i;   // 0x1005e7dc
                groupCount++;
            }
        }
        sortPeople(groupCount, 0);
        for (i = 0; i < groupCount; i++)
            listbox_add_row(peopleList, 0x70, chatPeople->names[sortPlaces[i]], 0, 0x4b4bf0);   // 0x10063238, 0x1028cd70, 0x1005e7dc; pale red
        groupCount = 0;
        for (i = 0; i < count; i++) {
            if ((chatPeople->flags[i] & CHATPERSON_DIMMED) && !(chatPeople->flags[i] & CHATPERSON_RED)) {   // 0x1028cd70
                wcscpy(sortNames[groupCount], chatPeople->names[i]);   // 0x1005e8a4, 0x1028cd70
                sortNumbers[groupCount] = chatPeople->numbers[i];   // 0x10063240, 0x1028cd70
                sortPlaces[groupCount] = i;   // 0x1005e7dc
                groupCount++;
            }
        }
        sortPeople(groupCount, 0);
        for (i = 0; i < groupCount; i++)
            listbox_add_row(peopleList, 0x70, chatPeople->names[sortPlaces[i]], 0, TEXTCOLOR_GRAY);   // 0x10063238, 0x1028cd70, 0x1005e7dc
        groupCount = 0;
        for (i = 0; i < count; i++) {
            if ((chatPeople->flags[i] & CHATPERSON_RED) && !(chatPeople->flags[i] & (CHATPERSON_HIDDEN | CHATPERSON_DIMMED))) {   // 0x1028cd70
                wcscpy(sortNames[groupCount], chatPeople->names[i]);   // 0x1005e8a4, 0x1028cd70
                sortNumbers[groupCount] = chatPeople->numbers[i];   // 0x10063240, 0x1028cd70
                sortPlaces[groupCount] = i;   // 0x1005e7dc
                groupCount++;
            }
        }
        sortPeople(groupCount, 0);
        for (i = 0; i < groupCount; i++)
            listbox_add_row(peopleList, 0x70, chatPeople->names[sortPlaces[i]], 0, TEXTCOLOR_RED);   // 0x10063238, 0x1028cd70, 0x1005e7dc
        groupCount = 0;
        for (i = 0; i < count; i++) {
            if ((chatPeople->flags[i] & CHATPERSON_BLUE) && !(chatPeople->flags[i] & (CHATPERSON_HIDDEN | CHATPERSON_DIMMED))) {   // 0x1028cd70
                wcscpy(sortNames[groupCount], chatPeople->names[i]);   // 0x1005e8a4, 0x1028cd70
                sortNumbers[groupCount] = chatPeople->numbers[i];   // 0x10063240, 0x1028cd70
                sortPlaces[groupCount] = i;   // 0x1005e7dc
                groupCount++;
            }
        }
        sortPeople(groupCount, 0);
        for (i = 0; i < groupCount; i++)
            listbox_add_row(peopleList, 0x70, chatPeople->names[sortPlaces[i]], 0, TEXTCOLOR_BLUE);   // 0x10063238, 0x1028cd70, 0x1005e7dc
        groupCount = 0;
        for (i = 0; i < count; i++) {
            if (!(chatPeople->flags[i] & (CHATPERSON_RED | CHATPERSON_BLUE)) && (chatPeople->flags[i] & CHATPERSON_WHITE)   // 0x1028cd70
                && !(chatPeople->flags[i] & CHATPERSON_DIMMED)) {   // 0x1028cd70
                wcscpy(sortNames[groupCount], chatPeople->names[i]);   // 0x1005e8a4, 0x1028cd70
                sortNumbers[groupCount] = chatPeople->numbers[i];   // 0x10063240, 0x1028cd70
                sortPlaces[groupCount] = i;   // 0x1005e7dc
                groupCount++;
            }
        }
        sortPeople(groupCount, method);
        for (i = 0; i < groupCount; i++)
            listbox_add_row(peopleList, 0x70, chatPeople->names[sortPlaces[i]], 0, TEXTCOLOR_WHITE);   // 0x10063238, 0x1028cd70, 0x1005e7dc
        groupCount = 0;
        for (i = 0; i < count; i++) {
            if (!(chatPeople->flags[i] & (CHATPERSON_RED | CHATPERSON_BLUE | CHATPERSON_DIMMED | CHATPERSON_WHITE))) {   // 0x1028cd70
                wcscpy(sortNames[groupCount], chatPeople->names[i]);   // 0x1005e8a4, 0x1028cd70
                sortNumbers[groupCount] = chatPeople->numbers[i];   // 0x10063240, 0x1028cd70
                sortPlaces[groupCount] = i;   // 0x1005e7dc
                groupCount++;
            }
        }
        sortPeople(groupCount, method);
        for (i = 0; i < groupCount; i++)
            listbox_add_row(peopleList, 0x70, chatPeople->names[sortPlaces[i]], 0, TEXTCOLOR_BLACK);   // 0x10063238, 0x1028cd70, 0x1005e7dc
        peopleList->first = first;   // 0x10063238
        peopleList->selected = selected;   // 0x10063238
        listbox_scroll_to(peopleList, selected);   // 0x10063238
        peopleScrollbar->count = peopleList->items.count - peopleList->rows + 1;   // 0x10063034, 0x10063238
        if (peopleScrollbar->position < peopleList->first) {   // 0x10063034, 0x10063238
            peopleScrollbar->position = peopleList->first;   // 0x10063034, 0x10063238
            scrollbar_draw(peopleScrollbar);   // 0x10063034
        }
    }
}
