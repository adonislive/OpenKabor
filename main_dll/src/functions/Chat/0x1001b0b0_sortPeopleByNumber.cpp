#include "Chat.h"

// 0x1001b0b0 -- sorts the first count people by number
void __cdecl sortPeopleByNumber(short count)
{
    short i;
    short j;
    int number;
    short place;

    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1; j++) {
            if (sortNumbers[j] > sortNumbers[j + 1]) {   // 0x10063240
                place = sortPlaces[j];   // 0x1005e7dc
                number = sortNumbers[j];   // 0x10063240
                sortPlaces[j] = sortPlaces[j + 1];   // 0x1005e7dc
                sortNumbers[j] = sortNumbers[j + 1];   // 0x10063240
                sortPlaces[j + 1] = place;   // 0x1005e7dc
                sortNumbers[j + 1] = number;   // 0x10063240
            }
        }
    }
}
