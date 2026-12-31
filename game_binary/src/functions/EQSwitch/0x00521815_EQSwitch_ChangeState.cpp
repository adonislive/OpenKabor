// 0x00521815 EQSwitch::ChangeState (file label EQSwitch_ChangeState)
// member function (ECX=this), RET 0xc -> 3 stack params (unsigned char newState, EQPlayer*, bool)
// Sets State, plays the type's opening / closing sound (CDisplay::PlaySoundAtLocation) and stamps LastChangeTime.

#include "CDisplay.h"
#include "EQSwitch.h"

#include "EQMisc.h"   // EqGetTime 0x004f35e0

#define PLAY(id) g_pDisplay->PlaySoundAtLocation(this->Y, this->X, this->Z, (id)) // 0x004afb26

void EQSwitch::ChangeState(unsigned char state, EQPlayer* player, bool a4)   // 0x00521815; a4 kept on purpose: not read here; UseSwitch passes the flag SwitchWasOpened was given
{
    if (state == 3) {
        this->SpinSpeed = TopSpeed(0); // 0x0052160f
    } else if (state == 1) {
        this->SpinSpeed = 0.0f;
    }

    unsigned char type = this->SwitchType;
    if (type == 0x39) return;
    if (type == 0x3a) return;
    if (this->State == state) return;
    this->State = state;

    switch (type) {
    case 0:
    case 5:
        if (state == 2) PLAY(0x87);
        if (this->State == 3) PLAY(0x88);
        break;
    case 1:
    case 6:
        if (state == 2) PLAY(0xb0);
        if (this->State == 3) PLAY(0xaf);
        break;
    case 2:
    case 7:
    case 8:
    case 0x8c:
    case 0x91:
    case 0x92:
    case 0x96:
    case 0x97:
    case 0x98:
        if (state == 2) PLAY(0xb3);
        if (this->State == 3) PLAY(0xb2);
        break;
    case 0xa:
    case 0xb:
    case 0xc:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x4e:
    case 0x4f:
    case 0x50:
    case 0x51:
        if (state == 2) PLAY(0xb8);
        if (this->State == 3) PLAY(0xb7);
        break;
    case 0x1e:
        if (state == 2 || state == 3) PLAY(0xad);
        if (this->State == 0) PLAY(0xae);
        break;
    case 0x23:
        if (state == 2) PLAY(0x87);
        if (this->State == 3) PLAY(0xbd);
        break;
    case 0x28:
        if (state == 2 || state == 3) PLAY(0xb4);
        break;
    case 0x3b:
        if (state == 2 || state == 3) PLAY(0xb9);
        break;
    case 0x3c:
    case 0x3d:
    case 0x41:
    case 0x42:
    case 0x46:
    case 0x47:
    case 0x4b:
    case 0x4c:
        if (state == 2 || state == 3) PLAY(0xb5);
        if (this->State == 0) PLAY(0xb6);
        break;
    case 0x3e:
    case 0x43:
    case 0x48:
    case 0x4d:
        if (state == 2) PLAY(0xb8);
        if (this->State == 3) PLAY(0xb7);
        if (this->State == 0) PLAY(0xb6);
        break;
    case 0x6e:
        if (state == 2) PLAY(0xac);
        break;
    case 0x73:
    case 0x74:
    case 0x82:
    case 0x87:
        if (state == 2) PLAY(0x77);
        if (this->State == 3) PLAY(0x77);
        break;
    case 0x78:
        if (state == 2) PLAY(0xbb);
        break;
    case 0x7d:
        if (state == 2) PLAY(0xbc);
        break;
    }

    this->LastChangeTime = EqGetTime();
}
