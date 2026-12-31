
// 0x00521434 EQSwitch::~EQSwitch
// Unlinks the switch from g_pSwitchList and deletes its actor. Modeled on EQBBoard::~EQBBoard at 0x0049c1c7 - same linked list removal pattern.
#include "CDisplay.h"
#include "EQSwitch.h"

EQSwitch::~EQSwitch() {   // 0x00521434
    EQSwitch* p = this->Prev;
    if (p != 0) {
        if (this->Next != 0) {
            p->Next = this->Next;
            this->Next->Prev = this->Prev;
            goto epilogue;
        }
    }
    if (this->Prev == 0) {
        if (this->Next != 0) {
            this->Next->Prev = 0;
            g_pSwitchList = this->Next;
            goto epilogue;
        }
    }
    if (this->Next == 0 && p != 0) {
        p->Next = 0;
    } else {
        this->Next = 0;
        this->Prev = 0;
        g_pSwitchList = 0;
    }
epilogue:
    int actor = this->Actor;
    if (actor != 0) {
        if (this->SwitchType == 0x35) {
            g_pDisplay->DeleteParticleCloudInstance((int)(&this->Actor)); // 0x004a3011 (type 0x35's Actor is an effect handle)
        } else {
            g_pDisplay->DeleteActor(actor); // 0x004b0507
        }
    }
}
