#include "Chat.h"

// 0x1001b160 -- sorts the first count people: by name for method 0, by number for 1
void __cdecl sortPeople(short count, int method)
{
    switch (method) {
    case 0:
        sortPeopleByName(count);
        break;
    case 1:
        sortPeopleByNumber(count);
        break;
    }
}
