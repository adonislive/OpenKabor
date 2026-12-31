#include "EQ_PC.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
// 0x004f4fb5 /discipline
#include <string.h>  // _strnicmp, strlen (the real C runtime header)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" void __cdecl send_message(void*, int, char*, int, int);     // 0x0054e51a; send_message


#include "StringTable.h"
#include "CEverQuest.h"
#include "Packets.h"   // ClientDiscipline_Struct, message 0x41E6 out


#define ST   g_pStringTable   // 0x007f9490
#define CEQ  g_pEverQuest
#define GS(id) ST->getString((id), 0) // 0x00550efe
#define SC(id, n) (_strnicmp(inputCommand, ST->getString((id), 0), (n)) == 0)  // 0x005d6660; 0x00550efe
#define SEND send_message(&g_world, OP_Discipline, (char*)&disc, sizeof(disc), 1)   // 0x0054e51a

#pragma optimize("y", off)
class EQPlayer;   // Mac / PPC parameter type of do_discipline
// 0x004f4fb5
void do_discipline(EQPlayer* unused, char* disciplineName)
{
    char* inputCommand;
    char classId;
    int flags;
    int requiredLevel;
    unsigned char playerClass;
    unsigned int len0;
    char* m;
    ClientDiscipline_Struct disc;   // message 0x41E6: the discipline to use (0 asks for the reuse timer)

    flags = ((int)g_pCharInfo->Expansions);
    requiredLevel = 0x3d;
    if (flags == 0)
        return;
    playerClass = g_pCharInfo->Class;
    if (((playerClass == CLASS_PALADIN) || (playerClass == CLASS_RANGER) || (playerClass == CLASS_SHADOWKNIGHT) || (playerClass == CLASS_BARD)) && ((flags & 0x1e) == 0))
        return;
    if ((playerClass == CLASS_BEASTLORD) && ((flags & 4) == 0))
        return;
    if ((playerClass == CLASS_WARRIOR) || (playerClass == CLASS_MONK) || (playerClass == CLASS_ROGUE) || (playerClass == CLASS_PALADIN) ||
        (playerClass == CLASS_RANGER) || (playerClass == CLASS_SHADOWKNIGHT) || (playerClass == CLASS_BARD) || (playerClass == CLASS_BEASTLORD)) {

        inputCommand = disciplineName;
        len0 = strlen(inputCommand);  // 0x005c69d0

        if (len0 < 1) {
        classId = g_pCharInfo->Class;

        if (classId == CLASS_WARRIOR) {
            disc.disc_id = 0x0; m = GS(STR_USAGE_DISCIPLINE_WARRIOR);
        } else if (classId == CLASS_BEASTLORD) {
            disc.disc_id = 0x0; m = GS(STR_USAGE_DISCIPLINE_BEASTLORD);
        } else if (classId == CLASS_MONK) {
            disc.disc_id = 0x0; m = GS(STR_USAGE_DISCIPLINE_MONK);
        } else if (classId == CLASS_ROGUE) {
            CEQ->dsp_chat(GS(STR_USAGE_DISCIPLINE_ROGUE)); disc.disc_id = 0x0; goto do_send;        } else if (classId == CLASS_PALADIN) { // 0x005380fd
            CEQ->dsp_chat(GS(STR_USAGE_DISCIPLINE_PALADIN)); disc.disc_id = 0x0; goto do_send;        } else if (classId == CLASS_RANGER) { // 0x005380fd
            CEQ->dsp_chat(GS(STR_USAGE_DISCIPLINE_RANGER)); disc.disc_id = 0x0; goto do_send;        } else if (classId == CLASS_SHADOWKNIGHT) { // 0x005380fd
            CEQ->dsp_chat(GS(STR_USAGE_DISCIPLINE_SHADOWKNIGHT)); disc.disc_id = 0x0; goto do_send; // 0x005380fd
        } else {
            if (classId != CLASS_BARD)
                return;
            CEQ->dsp_chat(GS(STR_USAGE_DISCIPLINE_BARD)); disc.disc_id = 0x0; SEND; return; // 0x005380fd
        }
        CEQ->dsp_chat(m); // 0x005380fd

        } else {
        classId = g_pCharInfo->Class;

        if (classId == CLASS_MONK) {
            disc.disc_id = 0x0;
            if (SC(0x500, 4)) { requiredLevel = 0x3b; disc.disc_id = 0x14; }
            if (SC(0x501, 4)) { requiredLevel = 0x1e; disc.disc_id = 0x1e; }
            if (SC(0x502, 5)) { requiredLevel = 0x28; disc.disc_id = 0x1f; }
            if (SC(0x503, 3)) { requiredLevel = 0x3c; disc.disc_id = 0x5; }
            if (SC(0x504, 4)) { requiredLevel = 0x33; disc.disc_id = 0xb; }
            if (SC(0x505, 4)) { requiredLevel = 0x34; disc.disc_id = 0xc; }
            if (SC(0x506, 4)) { requiredLevel = 0x35; disc.disc_id = 0x6; }
            if (SC(0x507, 4)) { requiredLevel = 0x36; disc.disc_id = 0xd; }
            if (SC(0x508, 4)) { requiredLevel = 0x38; disc.disc_id = 0xe; }
            if (SC(0x512, 4)) { requiredLevel = 0x39; disc.disc_id = 0xf; }
            if (disc.disc_id == 0x0) { CEQ->dsp_chat(GS(STR_USAGE_DISCIPLINE_MONK)); return; } // 0x005380fd
        } else if (classId == CLASS_WARRIOR) {
            if      (SC(0x509, 4)) { requiredLevel = 0x3c; disc.disc_id = 0x1; }
            else if (SC(0x501, 4)) { requiredLevel = 0x1e; disc.disc_id = 0x1e; }
            else if (SC(0x502, 5)) { requiredLevel = 0x28; disc.disc_id = 0x1f; }
            else if (SC(0x50a, 4)) { requiredLevel = 0x39; disc.disc_id = 0x2; }
            else if (SC(0x50b, 4)) { requiredLevel = 0x37; disc.disc_id = 0x3; }
            else if (SC(0x50c, 4)) { requiredLevel = 0x34; disc.disc_id = 0x4; }
            else if (SC(0x50d, 3)) { requiredLevel = 0x38; disc.disc_id = 0x6; }
            else if (SC(0x50e, 4)) { requiredLevel = 0x35; disc.disc_id = 0x10; }
            else if (SC(0x50f, 3)) { requiredLevel = 0x36; disc.disc_id = 0x11; }
            else if (SC(0x510, 3)) { requiredLevel = 0x3a; disc.disc_id = 0xe; }
            else if (SC(0x511, 3)) { requiredLevel = 0x3b; disc.disc_id = 0xd; }
            else { CEQ->dsp_chat(GS(STR_USAGE_DISCIPLINE_WARRIOR)); return; } // 0x005380fd
        } else if (classId == CLASS_ROGUE) {
            if      (SC(0x513, 3)) { requiredLevel = 0x35; disc.disc_id = 0x6; }
            else if (SC(0x501, 4)) { requiredLevel = 0x1e; disc.disc_id = 0x1e; }
            else if (SC(0x502, 5)) { requiredLevel = 0x28; disc.disc_id = 0x1f; }
            else if (SC(0x514, 4)) { requiredLevel = 0x37; disc.disc_id = 0x13; }
            else if (SC(0x515, 4)) { requiredLevel = 0x3a; disc.disc_id = 0xf; }
            else if (SC(0x516, 4)) { requiredLevel = 0x34; disc.disc_id = 0xe; }
            else if (SC(0x517, 4)) { requiredLevel = 0x36; disc.disc_id = 0x10; }
            else if (SC(0x518, 4)) { requiredLevel = 0x39; disc.disc_id = 0x15; }
            else { CEQ->dsp_chat(GS(STR_USAGE_DISCIPLINE_ROGUE)); return; } // 0x005380fd
        } else if (classId == CLASS_PALADIN) {
            if      (SC(0x519, 3)) { requiredLevel = 0x37; disc.disc_id = 0x16; }
            else if (SC(0x51a, 3)) { requiredLevel = 0x3c; disc.disc_id = 0x17; }
            else if (SC(0x501, 4)) { requiredLevel = 0x33; disc.disc_id = 0x1e; }
            else if (SC(0x502, 5)) { requiredLevel = 0x36; disc.disc_id = 0x1f; }
            else { CEQ->dsp_chat(GS(STR_USAGE_DISCIPLINE_PALADIN)); return; } // 0x005380fd
        } else if (classId == CLASS_BEASTLORD) {
            if      (SC(0x501, 4)) { requiredLevel = 0x33; disc.disc_id = 0x1e; }
            else if (SC(0x502, 5)) { requiredLevel = 0x36; disc.disc_id = 0x1f; }
            else if (SC(0x51b, 4)) { requiredLevel = 0x37; disc.disc_id = 0xb; }
            else if (SC(0x51c, 5)) { requiredLevel = 0x3c; disc.disc_id = 0xe; }
            else { CEQ->dsp_chat(GS(STR_USAGE_DISCIPLINE_BEASTLORD)); return; } // 0x005380fd
        } else if (classId == CLASS_RANGER) {
            if      (SC(0x51d, 3)) { requiredLevel = 0x37; disc.disc_id = 0x18; }
            else if (SC(0x501, 4)) { requiredLevel = 0x33; disc.disc_id = 0x1e; }
            else if (SC(0x502, 5)) { requiredLevel = 0x36; disc.disc_id = 0x1f; }
            else if (SC(0x51e, 3)) { requiredLevel = 0x3c; disc.disc_id = 0x19; }
            else { CEQ->dsp_chat(GS(STR_USAGE_DISCIPLINE_RANGER)); return; } // 0x005380fd
        } else if (classId == CLASS_SHADOWKNIGHT) {
            if      (SC(0x51f, 3)) { requiredLevel = 0x37; disc.disc_id = 0x1a; }
            else if (SC(0x501, 4)) { requiredLevel = 0x33; disc.disc_id = 0x1e; }
            else if (SC(0x502, 5)) { requiredLevel = 0x36; disc.disc_id = 0x1f; }
            else if (SC(0x520, 3)) { requiredLevel = 0x3c; disc.disc_id = 0x1b; }
            else { CEQ->dsp_chat(GS(STR_USAGE_DISCIPLINE_SHADOWKNIGHT)); return; } // 0x005380fd
        } else {
            if (classId != CLASS_BARD)
                return;
            if      (SC(0x521, 3)) { requiredLevel = 0x37; disc.disc_id = 0x1c; }
            else if (SC(0x501, 4)) { requiredLevel = 0x33; disc.disc_id = 0x1e; }
            else if (SC(0x502, 5)) { requiredLevel = 0x36; disc.disc_id = 0x1f; }
            else if (SC(0x522, 3)) { requiredLevel = 0x3c; disc.disc_id = 0x1d; }
            else { CEQ->dsp_chat(GS(STR_USAGE_DISCIPLINE_BARD)); return; } // 0x005380fd
        }

        if (g_pCharInfo->Level < requiredLevel) {
            CEQ->dsp_chat(GS(STR_DISC_LEVEL_USE_ERROR)); // 0x005380fd
            return;
        }
        SEND;
        return;

        }
        do_send:
        SEND;
        return;
    }
    CEQ->dsp_chat(GS(STR_THIS_IS_A_WARRIOR_MONK_ROGUE)); // 0x005380fd
}
