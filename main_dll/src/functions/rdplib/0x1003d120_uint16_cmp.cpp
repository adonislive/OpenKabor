#include "rdplib.h"

// 0x1003d120 uint16_cmp (the Mac client's name) -- compares two 16-bit numbers that start again at 0 after 0xffff: -1, 0 or 1
int __cdecl uint16_cmp(void* first, void* second)
{
    short first_number = *(short*)first;
    short second_number = *(short*)second;
    short difference = first_number - second_number;
    if (difference > 0) {
        difference = 1;
    } else if (difference < 0) {
        difference |= 0xffff;
    }
    return difference;
}
