#include "CDisplay.h"
// 0x005039c6 EQMoneyList::~EQMoneyList
#include "EQMoneyList.h"


EQMoneyList::~EQMoneyList()
{
    EQMoneyList* p = prev;
    if (p != 0) {
        if (next != 0) {
            p->next = next;
            next->prev = prev;
            goto cleanup;
        }
    }
    if (prev == 0) {
        if (next != 0) {
            next->prev = 0;
            top = next;  // top 0x007f94a0
            goto cleanup;
        }
    }
    if (next == 0 && p != 0) {
        p->next = 0;
    } else {
        next = 0;
        prev = 0;
        top = 0;  // top 0x007f94a0
    }
cleanup:
    if (actorInstance != 0) {
        g_pDisplay->DeleteActor(actorInstance);
    }
}
