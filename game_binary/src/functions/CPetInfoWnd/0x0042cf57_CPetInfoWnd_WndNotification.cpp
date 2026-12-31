#include "CCursorAttachment.h"
#include "CXWnd.h"
#include "EQPlayer.h"
#include <string.h>  // strcpy (the real C runtime header)
#include "CSidlScreenWnd.h"
#include "CPetInfoWnd.h"
// 0x0042cf57 -- the name button copies GetWindowText()'s CXStr temporary (inline ~CXStr, EH funclet
// `lea ecx,[ebp+0xc]`). The temporary's `rep = 0` survives only because the call after it (do_pet 0x004f8754) has C++
// linkage: a call to an extern "C" function counts as non-throwing under /GX, and the store is then dropped.

void __cdecl do_pet(EQPlayer* unused, char* commandText);   // the definer's declaration (?do_pet@@YAXPAVEQPlayer@@PAD@Z, 0x004f8754), C++ linkage (see the note above)

#include "CXStr.h"



#include "StringTable.h"




int CPetInfoWnd::WndNotification(CXWnd* sender, unsigned int msg, void* data)   // 0x0042cf57
{
    char szCommand[256];
    CXWnd* w = sender;

    if ((*(unsigned int*)&msg) == 1) {
        szCommand[0] = 0;
        if (w == AttackButton) {
            strcpy(szCommand, g_pStringTable->getString(STR_ATTACK, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        } else if (w == GuardButton) {
            strcpy(szCommand, g_pStringTable->getString(STR_GUARD_HERE, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        } else if (w == LostButton) {
            strcpy(szCommand, g_pStringTable->getString(STR_GET_LOST, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        } else if (w == SitButton) {
            strcpy(szCommand, w->GetWindowTextA().operator char*());  // 0x005c63c0; 0x00577e80; CXStr temp dtor (0x00402247) inline
        } else if (w == BackButton) {
            strcpy(szCommand, g_pStringTable->getString(STR_BACK_OFF, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        } else if (w == FollowButton) {
            strcpy(szCommand, g_pStringTable->getString(STR_FOLLOW_ME, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        } else if (w == TauntButton) {
            strcpy(szCommand, g_pStringTable->getString(STR_TAUNT_PET_COMMAND, 0));  // 0x007f9490; 0x005c63c0; 0x00550efe
        } else {
            goto defaultCall;
        }
        do_pet(g_pSelf, szCommand);   // 0x004f8754
        return 0;
    } else if ((*(unsigned int*)&msg) == 0x16) {
        CCursorAttachment* cur = g_pCursorAttachment;
        if (cur->Activated == 0 || cur->AttachType >= 4) {
            int petType = 0;
            if (w == AttackButton) petType = 1;
            else if (w == GuardButton) petType = 2;
            else if (w == LostButton) petType = 3;
            else if (w == SitButton) petType = 4;
            else if (w == BackButton) petType = 5;
            else if (w == FollowButton) petType = 6;
            else if (w == TauntButton) petType = 7;
            cur->Activate(0, 0xa, petType, -1);
        }
    }
defaultCall:
    return ((CSidlScreenWnd*)(this))->CSidlScreenWnd::WndNotification(w, (*(unsigned int*)&msg), data); // 0x0056e920
}
