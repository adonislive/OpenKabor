#include "CCharacterSelect.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <string.h>  // strlen (the real C runtime header)
extern int g_0x0079861c; // g_isZoneLoading
#include "CEverQuest.h"

// 0x0040f93e CCharacterSelect_DeleteCharacter
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" void send_message(int, int, char*, int, int);  // 0x0054e51a


void CCharacterSelect::DeleteCharacter()   // 0x0040f93e
{
    char* name = g_pEverQuest->CharNames[SelectIndex];
    g_pEverQuest->RemoveCharacterOptionFile(name);   // 0x0053b149
    name = g_pEverQuest->CharNames[SelectIndex];
    int len = strlen(name) + 1;  // 0x005c69d0
    name = g_pEverQuest->CharNames[SelectIndex];
    send_message((int)&g_world, OP_DeleteCharacter, name, len, 1);   // 0x0054e51a
    g_0x0079861c = 1;
    SelectCharacter(0x3ea, 1); // 0x0040f56d
}
