#include "EQPlayer.h"
#include "StringTable.h"   // the constants this file now names
// 0x00521c77 EQSwitch_SwitchWasOpened
// Source shape: the else-body returns on every path (registers s=AX, f62=CX) and BLOCK1 uses gotos.


#include "EQSwitch.h"
#include "EQMisc.h"   // token_string_to_client 0x004ef3bd
// 0x00521c77
unsigned char EQSwitch::SwitchWasOpened(short itemId, short skill, EQPlayer* player, bool* opened)   // 0x00521c77 (1: the lock or trap lets the use through; opened, Mac's bool*, is not read here; UseSwitch 0x00521d91 passes the address of its flag)
{
    EQ_Character* charInfo;
    short s;
    if ((this->*(short (EQSwitch::*)())&EQSwitch::GetSwitchDamage)() > 0) {   // 0x005217ba (definer returns int)
        if ((short)LockDifficulty < skill) goto ret1;
        if (player == 0) goto ret0;
        if (player->Type == 1) goto ret1;
        charInfo = player->CharInfo;
        if (charInfo == 0) goto ret0;
        token_string_to_client(charInfo, (int)(STR_FAILED_DISARM_TRAP), (int)(0xd), (short)(0));
        goto ret0;
    }
    s = KeyItemId;
    if (s == -1 || State == 1) return 1;
    if (Param > -2) {
        if (itemId == s) return 1;
        if (skill < 1 || skill == 0xfe) {
            if (player == 0) return 0;
            charInfo = player->CharInfo;
            if (charInfo == 0) return 0;
            token_string_to_client(charInfo, (int)(STR_DOORS_LOCKED), (int)(0xd), (short)(0));
            goto ret0;
        }
        if ((short)LockDifficulty < skill) return 1;
        if (player == 0) return 0;
        charInfo = player->CharInfo;
        if (charInfo == 0) return 0;
        if (LockDifficulty > 0xd1)
            token_string_to_client(charInfo, (int)(STR_DOORS_CANT_PICK), (int)(0xd), (short)(0));
        else
            token_string_to_client(charInfo, (int)(STR_DOORS_INSUFFICIENT_SKILL), (int)(0xd), (short)(0));
        return 0;
    }
    if (itemId != s) return 0;
    if (Param == skill) return 1;
ret0:
    return 0;
ret1:
    return 1;
}
