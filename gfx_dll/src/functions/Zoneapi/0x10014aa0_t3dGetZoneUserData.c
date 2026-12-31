/* 0x10014aa0 t3dGetZoneUserData: a zone's user data, a text from the world file, or 0. s3dGetDMRGBTrackNumCycles has the same code; the
   linker kept one copy. */
#include "Zoneapi.h"

char* __cdecl t3dGetZoneUserData(Zone* zone)   /* 0x10014aa0 */
{
    return zone->userData;
}
