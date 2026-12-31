#include "EQ_CharSelS.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include <string.h>  // strlen (the real C runtime header)
extern int g_0x0079861c; // best guess: g_isZoneLoading

// 0x0053b21b CEverQuest_DoCharacterDeletion (PPC, in this slot; Mac has no such name; our earlier names DeleteCharacter2,
// label CCharacterSelect_DeleteCharacter)
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" void __cdecl send_message(int* dest, int op, void* data, int len, int flag);   // 0x0054e51a



#include "CEverQuest.h"
void CEverQuest::DoCharacterDeletion()   // 0x0053b21b
{
    char* name = CharNames[g_pCharSelS->SelectedCharacter];
    this->RemoveCharacterOptionFile(name);   // 0x0053b149
    name = CharNames[g_pCharSelS->SelectedCharacter];
    int len = strlen(name) + 1;  // 0x005c69d0
    name = CharNames[g_pCharSelS->SelectedCharacter];
    send_message(&g_world, OP_DeleteCharacter, name, len, 1);   // 0x0054e51a
    g_0x0079861c = 1;
}
