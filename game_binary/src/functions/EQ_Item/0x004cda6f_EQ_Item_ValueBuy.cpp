
// 0x004cda6f EQ_Item_ValueBuy
// It takes (float, long), as Mac and PPC declare it (ours took (float, int)).
#include "EQ_Equipment.h"

#pragma optimize("y", off)
int EQ_Item::ValueBuy(float discount, long quantity) {   // 0x004cda6f
    int val = Cost;
    if(val < 0) return 0;
    float result = (float)val;
    result *= discount;
    if(!Type) {
        if(((EQ_Equipment*)this)->SellRate > 1.0f)  // 0x005e780c
            result *= ((EQ_Equipment*)this)->SellRate;
    }
    result *= (float)quantity;
    result += 0.5f;  // 0x005e60ec
    return (int)result;
}
#pragma optimize("", on)
