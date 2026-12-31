// 0x00503a43 EQMoneyList::is_money_actor
#include "EQMoneyList.h"

EQMoneyList* EQMoneyList::is_money_actor(T3D_tagACTORINSTANCE* actor)
{
    EQMoneyList* node = top;  // top 0x007f94a0
    while (node != 0) {
        if (node->actorInstance == (int)actor)
            return node;
        node = node->next;
    }
    return 0;
}
