#include "CConfirmationDialog.h"
extern "C" int g_0x0062ffe0[];   // 0x0062ffe0

// 0x00415a21 CConfirmationDialog_Init
// MMOBUGS's list's name only (EQClasses.h:1314, void Init(void)); ours: InitializeConfirmationDialogState. It resets the
// dialog's state (guild id, the names, GM target, guild war data, spell to delete) and the name approval record
// (SetNameApprovalData 0x004162b8). Callers: the constructor 0x004158fa and Deactivate 0x00415b72.
// thiscall, 0 stack params



void CConfirmationDialog::Init()   // 0x00415a21
{
    GuildId = -1;
    TargetName[0] = 0;
    KillerName[0] = 0;
    RequesterName[0] = 0;
    Surname[0] = 0;
    GmTargetId = 0;
    GuildWarData = 0;
    GuildRank = 0;
    Unknown150 = 0;
    SpellToDelete = 1;
    GmTargetLevel = 0.0f;
    SetNameApprovalData((const char*)(g_0x0062ffe0), (const char*)(g_0x0062ffe0), -1, -1, (const char*)(g_0x0062ffe0)); // 0x004162b8; 0x0062ffe0
}
