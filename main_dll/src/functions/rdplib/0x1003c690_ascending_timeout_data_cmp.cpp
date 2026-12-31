#include "rdplib.h"

// 0x1003c690 ascending_timeout_data_cmp (the Mac client's name) -- compares two times, the earlier one first and "never" last: below 0, 0 or above 0
int __cdecl ascending_timeout_data_cmp(void* first, void* second)
{
    timeout_data* a = (timeout_data*)first;
    timeout_data* b = (timeout_data*)second;
    int diff = a->infinite - b->infinite;
    if (diff == 0 && a->infinite == 0) {
        diff = a->time - b->time;
        if (diff > 0) return 1;
        if (diff < 0) return -1;
    }
    return diff;
}
