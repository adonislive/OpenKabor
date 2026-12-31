#include "EQ_Equipment.h"
#include "EQ_Item.h"

// 0x004f0bd4 IsStackable (our name; ours was CanDropItem, which did not say what it tests)
// Mac's and PPC's name is Combine(EQ_Item*), a note only: Combine is also EQ_Container's tradeskill-type field (EQ_Container.h). The body tests whether the item stacks: a type-0 item with charges whose Skill is 14, 15, 17, 18, 19, 27, 28, 37 or 38; its callers then allow 20 at a time (a full stack is MaxCharges * 0x14, EQ_Equipment.h:25).
int IsStackable(EQ_Item* item)
{
    char t;
    goto entry;

body:
    if (item->Type != 0) return 0;
    if (((EQ_Equipment*)item)->MaxCharges <= 0) return 0;
    t = (char)((EQ_Equipment*)item)->Skill;
    if (t == 14 || t == 15 || t == 17 || t == 18 || t == 19 ||
        t == 27 || t == 28 || t == 37 || t == 38) return 1;
    return 0;

entry:
    if (item == 0) return 0;
    goto body;
}
