#include "EQPlayer.h"

// 0x004e24ae msg_trap_location
// PPC names it, msg_trap_location(trapLocation*); ours was msg_face_location (file get_bearing, the name of the function it
// calls, 0x004f3777). It turns the player toward the point and prints "You sense a trap in this direction".
// cdecl, 1 param (float*), no return value



#include "StringTable.h"


#include "CEverQuest.h"
#include "EQMisc.h"   // get_bearing 0x004f3777



// message 0x41F4 (Mac's MSG_TRAP_LOCATION, in Server's utils/structs/opcodes.h) is two floats, the point to face (y, then x); PPC's msg_trap_location names its record trapLocation, but no hint (Zeal, MMOBUGS, Mac's tables, Server's structs) defines one, so it stays a float pair
extern "C" void __cdecl msg_trap_location(float* location)   // 0x004e24ae
{
    if (g_pSelf) {
        g_pSelf->Heading = get_bearing(g_pSelf->Y, g_pSelf->X, location[0], location[1]);
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_YOU_SENSE_A_TRAP_IN_THIS, 0), 0x10e, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
    }
}
