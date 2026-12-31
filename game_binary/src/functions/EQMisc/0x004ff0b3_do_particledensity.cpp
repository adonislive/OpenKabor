#include <string.h>  // _strnicmp, _strupr (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include <stdlib.h>  // atoi (the real C runtime header)
extern int g_0x0060daac;

#include "EQMisc.h"

#include "CDisplay.h"
#include "CEverQuest.h"

// 0x004ff0b3 do_particledensity
// Our name, in this run's do_ form; ours was _particledensity (C name
// __particledensity), for the /particledensity command. Mac and PPC call it do_pclouddensity(EQPlayer*, char*) (PPC's in this
// slot, between do_alternateadv 0x004fed79 and do_targetgroupbuff 0x004ff181); kept as a note: pcloud is a short form, and
// our eqgame's command for it is /particledensity, with no pclouddensity string.
#pragma optimize("y", off)
extern "C" void do_particledensity(EQPlayer* unused_param, char* density_input)   // 0x004ff0b3
{
    char message_buffer[252];

    int density_level = atoi(density_input);  // 0x005c67f6
    _strupr(density_input);  // 0x005d808e
    int is_numeric = is_number(density_input);

    if (is_numeric == 0 || density_level > 3 || density_level < 0) {
        if (_strnicmp(density_input, "OFF", 3) == 0) {  // 0x005d6660; 0x00600adc
            g_pDisplay->SetPCloudDensity(0); // 0x004a9507
        } else if (_strnicmp(density_input, "LOW", 3) == 0) {  // 0x005d6660; 0x006009e8
            g_pDisplay->SetPCloudDensity(1); // 0x004a9507
        } else if (_strnicmp(density_input, "MED", 3) == 0) {  // 0x005d6660; 0x006009ec
            g_pDisplay->SetPCloudDensity(2); // 0x004a9507
        } else if (_strnicmp(density_input, (const char*)&g_0x0060daac, 3) == 0) {  // 0x005d6660
            g_pDisplay->SetPCloudDensity(3); // 0x004a9507
        } else {
            g_pEverQuest->dsp_chat("Please choose either OFF, LOW, MED, or HIGH."); // 0x005380fd; 0x0060da54
            return;
        }
    } else {
        g_pDisplay->SetPCloudDensity(density_level); // 0x004a9507
    }

    sprintf(message_buffer, "Particle Cloud Density is currently: %s", density_input);  // 0x005c5f6c; 0x0060da84
    g_pEverQuest->dsp_chat(message_buffer); // 0x005380fd
}
#pragma optimize("", on)
