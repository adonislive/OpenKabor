/* 0x10019df0 t3dSetZoneUserData: gives a zone other user data. The old text is not freed, and t3dDestroyZone 0x10028ac0 will free the new
   one, so its memory has to come from t3dAllocateMemory 0x10081140. Gives 0. t3dSetLightSkipFrames has the same code; the linker kept one
   copy. */
#include "Zoneapi.h"

int __cdecl t3dSetZoneUserData(Zone* zone, char* data)   /* 0x10019df0 */
{
    zone->userData = data;
    return 0;
}
