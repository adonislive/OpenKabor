// 0x00503a27 EQMoneyList::get_money
#include "EQMoneyList.h"

EQMoneyList* EQMoneyList::get_money(long moneyID)
{
    EQMoneyList* node = top;  // top 0x007f94a0
    while (node != 0) {
        if (node->moneyID == moneyID)
            return node;
        node = node->next;
    }
    return 0;
}
