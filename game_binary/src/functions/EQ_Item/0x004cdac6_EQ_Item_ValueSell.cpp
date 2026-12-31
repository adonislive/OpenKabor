
// 0x004cdac6 EQ_Item_ValueSell
// It takes (float, long), as Mac and PPC declare it (ours took (float, int)).
#include "EQ_Item.h"

#pragma optimize("y", off)
int EQ_Item::ValueSell(float discount, long quantity) {   // 0x004cdac6
    int val = Cost;
    if(val <= 0) return 0;
    int result = (int)((double)val / (double)discount + 0.5);   // 0x005e86c8
    result *= quantity;
    if(!(result < 10000000)) {
        result += 50;
        result = result - result % 100;
    }
    return result;
}
#pragma optimize("", on)
