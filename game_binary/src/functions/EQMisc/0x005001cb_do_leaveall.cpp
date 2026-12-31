
// 0x005001cb /leaveall
#include "CEverQuest.h"
class EQPlayer;   // Mac / PPC parameter type of do_leaveall
// 0x005001cb
void do_leaveall(EQPlayer* entity, char*) {
    g_pEverQuest->ChatServerMessage(";leaveall"); // 0x00524de9; 0x0060dddc
}
