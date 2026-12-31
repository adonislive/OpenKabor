// 0x100802a0 t3dDPVSIsActorVisible: whether the actor was among the visible ones of the last picture. Without the visibility library
// (dpvs.dll) always 1; with it 0 for an actor that has no entry there. The name is as in the Mac symbols.
#include "T3ddev.h"
#include "DPVS.h"

extern "C" int __cdecl t3dDPVSIsActorVisible(T3D_ACTORINSTANCE* actor)
{
    DPVSEntry* entry;

    if (!g_bUseUmbra)
        return 1;
    entry = *(DPVSEntry**)&actor->tag;
    if (entry)
        return entry->visible;
    return 0;
}
