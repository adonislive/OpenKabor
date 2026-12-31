#include "EQPlayer.h"

// 0x004e33c0 msg_change_form
// PPC names it, msg_change_form(chngForm*), the same record; ours was msg_illusion (file do_change_form2). Message 0x4091
// (Illusion).

#include "Packets.h"   // chngForm, message 0x4091 in

void __cdecl msg_change_form(chngForm* form)   // 0x004e33c0
{
    unsigned short spawnId = form->spawnid;
    EQPlayer* entity;
    if (spawnId > 0 && spawnId < 0x1388) {
        entity = g_EntityArray[spawnId];
    } else {
        entity = 0;
    }
    if (entity) {
        entity->do_change_form(form); // 0x005074fa
    }
}
