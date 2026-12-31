
// 0x004f2abd DoesS3dZoneFileExist
// Mac (__Z20DoesS3dZoneFileExist11EQZoneIndex) and PPC (DoesS3dZoneFileExist__F11EQZoneIndex) name it as our code does;
// the label said DoesZoneFileExist.
// EQZoneIndex as Mac and PPC give it: the enum is in EQZoneInfo.h, whose line says why not EQMisc.h
// (CDisplay::MovePlayer 0x00504765 +8 B) or EQWorldData.h (CEverQuest::CEverQuest 0x005264cf -1 B, MainThread 0x005589d1's $T).
// __cdecl, 1 stack param, plain RET

#include <string.h>  // strcat (the real C runtime header)

#include "EQWorldData.h"
#include "EQZoneInfo.h"   // EQZoneIndex
#include "EQMisc.h"   // DoesFileExist 0x004f2aa1

#pragma optimize("y", off)
extern "C" char __cdecl DoesS3dZoneFileExist(EQZoneIndex zoneIndex)   // 0x004f2abd; (EQZoneIndex) as Mac and PPC give it
{
    char buffer[128];
    if (!g_pEQWorldData->GetZoneNameFromIndex(zoneIndex, buffer)) // 0x00523f73
        return 0;
    strcat(buffer, ".s3d");  // 0x005c63d0; 0x006046d4
    return DoesFileExist((const char*)(buffer));
}
#pragma optimize("", on)
