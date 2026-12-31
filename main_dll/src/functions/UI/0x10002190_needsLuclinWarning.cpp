#include <io.h>
#include "UI.h"
#include "ServerList.h"

// 0x10002190 -- whether to warn that files of the Shadows of Luclin expansion are missing. flags are the account's EXPANSION_ words
bool __cdecl needsLuclinWarning(int flags)
{
    if ((flags & EXPANSION_LUCLIN) && GetPrivateProfileIntA("Defaults", "LuclinWarning", 0, ".\\eqclient.ini") == 0 &&
        (_access("nexus.s3d", 0) != 0 || _access("lpatch.exe", 0) != 0))
        return true;
    return false;
}
