#include <stdio.h>  // fclose, fopen, fread (the real C runtime header)
#include <string.h>  // strcat (the real C runtime header)
extern int g_0x007986d8; // the switches kept (each record that got an actor, or is type 0x35)
// 0x005472a3 CEverQuest::LoadSwitchesNonAvatar (reads the zone's _switches.dat: 0x90-byte images of EQSwitch)
// SEH from new EQSwitch + __EH_prolog, thiscall (1 stack arg, this unused)

#include "EQSwitch.h"
#include "CEverQuest.h"
#include "EQWorldData.h"
extern "C" char strings_DisconnectedAtZStatusGoingToFrom[];   // 0x00613c74 (the block; uses below at offsets into it)
void CEverQuest::LoadSwitchesNonAvatar(int zoneIndex)   // 0x005472a3
{
    char zoneName[0x200];
    char switchBuf[0x90];   // one record of the file: an EQSwitch image

    g_pEQWorldData->GetZoneNameFromIndex(zoneIndex, zoneName); // 0x00523f73
    strcat(zoneName, strings_DisconnectedAtZStatusGoingToFrom + 284);  // 0x005c63d0; 0x00613d90

    int fp = ((int)fopen(zoneName, "rb"));  // 0x005c7486; 0x005fd168
    if (fp != 0) {
        g_0x007986d8 = 0;

        if (((int)fread(switchBuf, (size_t)(0x90), (size_t)(1), (FILE *)(fp))) == 1) {  // 0x005c733e
            do {
                EQSwitch* record = (EQSwitch*)switchBuf;
                *(int*)&record->DefaultHeading = *(int*)&record->Heading;   // int copies of the floats, as the original's
                *(int*)&record->DefaultPitch = *(int*)&record->Pitch;

                EQSwitch* sw = new EQSwitch(record, 0, 0, record->Name, 0);   // 0x00520f91

                if (sw->Actor != 0 || sw->SwitchType == 0x35) {
                    g_0x007986d8++;
                } else {
                    delete sw;   // 0x00521434 + operator delete
                }
            } while (((int)fread(switchBuf, (size_t)(0x90), (size_t)(1), (FILE *)(fp))) == 1);  // 0x005c733e
        }

        fclose((FILE *)(fp));  // 0x005c72c1
    }
}
