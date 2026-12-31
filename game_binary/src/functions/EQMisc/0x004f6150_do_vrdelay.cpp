#include <stdlib.h>  // _itoa, atoi (the real C runtime header)

// 0x004f6150 /vrdelay
// __cdecl, 2 params: unused, char* delay_value_str

extern "C" int g_0x00806154;  // numbuffer for itoa

#include "EQMisc.h"

#include "StringTable.h"

#include "CEverQuest.h"

#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_vrdelay
// 0x004f6150
void do_vrdelay(EQPlayer* unused, char* delay_value_str)
{
    int zero = 0;
    char message_buffer[256];

    if (*delay_value_str != zero && is_number(delay_value_str) != zero) {
        g_VRDelay = atoi(delay_value_str);  // 0x005c67f6
        if (g_VRDelay < zero) {
            g_VRDelay = zero;
        } else if (g_VRDelay > 100) {
            g_VRDelay = 100;
        }
        build_token_string_PARAM((char*)(message_buffer), (int)(STR_SETTING_VR_DELAY_TO_MILLISECOND_S), (char*)(_itoa(g_VRDelay, (char*)(&g_0x00806154), 10)), (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x005d65ab */;
        g_pEverQuest->dsp_chat(message_buffer); // 0x005380fd
        g_pEverQuest->saveOptions2(); // 0x00536b25
    } else {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FORMAT_IS_VRDELAY_SLEEP_TIME_IN, (bool*)(zero)), 0xf, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_RECOMMENDED_SLEEP_TIMES_ARE_BETWEEN_0, (bool*)(zero)), 0xf, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_THE_HIGHER_THE_NUMBER_THE_SLOWER, (bool*)(zero)), 0xf, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_NOTE_THIS_DELAY_ONLY_APPLIES_WHILE, (bool*)(zero)), 0xf, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
        build_token_string_PARAM((char*)(message_buffer), (int)(STR_YOUR_CURRENT_VR_DELAY_IS_MILLISECOND), (char*)(_itoa(g_VRDelay, (char*)(&g_0x00806154), 10)), (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero, (char*)zero) /* 0x005d65ab */;
        g_pEverQuest->dsp_chat(message_buffer); // 0x005380fd
    }
}
#pragma optimize("y", on)
