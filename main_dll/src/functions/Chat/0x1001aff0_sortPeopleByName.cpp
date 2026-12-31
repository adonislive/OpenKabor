#include "Chat.h"

// 0x1001aff0 -- sorts the first count people by name; capitals don't matter
void __cdecl sortPeopleByName(short count)
{
    wchar_t name[0x40];
    short i;
    short j;
    short place;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1; j++) {
            if (wcsicmp(sortNames[j], sortNames[j + 1]) > 0) {   // 0x1005e8a4
                place = sortPlaces[j];   // 0x1005e7dc
                sortPlaces[j] = sortPlaces[j + 1];   // 0x1005e7dc
                sortPlaces[j + 1] = place;   // 0x1005e7dc
                wcscpy(name, sortNames[j]);   // 0x1005e8a4
                wcscpy(sortNames[j], sortNames[j + 1]);   // 0x1005e8a4
                wcscpy(sortNames[j + 1], name);   // 0x1005e8a4
            }
        }
    }
}
