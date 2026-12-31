#include "rdplib.h"

// 0x1003d150 uint8_cmp (the Mac client's name) -- compares two 8-bit numbers that start again at 0 after 0xff: -1, 0 or 1
int __cdecl uint8_cmp(void* first, void* second)
{
    char first_number = *(char*)first;
    char second_number = *(char*)second;
    char difference = first_number - second_number;
    if (difference > 0) {
        difference = 1;
    } else if (difference < 0) {
        difference |= 0xff;
    }
    return difference;
}
