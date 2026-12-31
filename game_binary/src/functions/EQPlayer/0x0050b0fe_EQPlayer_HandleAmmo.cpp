#include "EQ_Equipment.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
// 0x0050b0fe EQPlayer_HandleAmmo

#include <string.h>  // memcpy (the real C runtime header)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" int  __cdecl send_message(int*, int, void*, int, int);  // send_message -- the definer's C name (_send_message, 0x0054e51a)

#include "EQPlayer.h"

#include "StringTable.h"

#include "CEverQuest.h"
#include "EQ_PC.h"
#include "Packets.h"   // moveItem, message 0x412C out


unsigned char EQPlayer::HandleAmmo()   // 0x0050b0fe
{
    EQ_PC* ci = (EQ_PC*)CharInfo;
    EQ_Equipment* curr = (EQ_Equipment*)(ci->Inventory[11]);
    char ammoType = (char)curr->Skill;

    if (ammoType != 0x13 && ammoType != 0x05 && ammoType != 0x06) {
        if ((char)curr->Range == 0) return 2;
        return 0;
    }

    EQ_Equipment* quiver = ((EQ_Equipment*)ci->Inventory[21]);
    bool needNew = true;

    if (quiver == 0) {
        if (ammoType != 0x13 || curr->StackCount <= 1) {
            goto out_of_ammo;
        }
        EQ_Equipment* newAmmo = new EQ_Equipment;
        memcpy(newAmmo, curr, 0x168);  // 0x005c6c50
        moveItem msg;   // message 0x412C: move the rest of the stack (qty) from slot 0xB to slot 0x15
        *(volatile int*)&msg.from = 0x0b;
        *(volatile int*)&msg.to = 0x15;
        msg.qty = curr->StackCount - 1;
        int (__cdecl* sendMsg)(int*, int, void*, int, int) = send_message;   // 0x0054e51a: the definer's C name through a pointer, so /GX keeps the call as may-throw
        sendMsg(&g_world, OP_MoveItem, &msg, sizeof(msg), 1);
        char newQty = (char)curr->StackCount - 1;
        newAmmo->StackCount = newQty;
        curr->StackCount = 1;
        ci->Inventory[21] = (EQ_Item*)newAmmo;
    } else {
        if ((curr->Skill ==0x13) && (quiver->ID == curr->ID)) {
            needNew = false;
        }
        if (((curr->Skill ==0x05) && (quiver->Skill == 0x1b))
            && (quiver->StackCount > 0)) {
            needNew = false;
        }
        if (((curr->Skill ==0x06) && (quiver->Skill == 0x1c))
            && (quiver->StackCount > 0)) {
            needNew = false;
        }
        if (((curr->Skill ==0x13) && ((char)quiver->Skill == (char)curr->Skill))
            && (quiver->StackCount > 0)) {
            needNew = false;
        }
        if (needNew) goto out_of_ammo;
    }
    return 1;

out_of_ammo:
    int strRet = (int)g_pStringTable->getString(STR_YOU_HAVE_RUN_OUT_OF_AMMO, 0); // 0x007f9490; 0x00550efe
    g_pEverQuest->dsp_chat((char*)((void*)strRet)); // 0x005380fd
    return 2;
}
