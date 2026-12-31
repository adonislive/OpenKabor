#include "EQPlayer.h"
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x0063d6c0; // best guess: ViewActor

// 0x004b3527 CDisplay_SetViewActorByName
#include "CDisplay.h"
extern "C" EQPlayer* __cdecl GetPlayerFromName(const char*);   // 0x005081db
extern "C" EQPlayer* __cdecl GetPlayerFromPartialName(char*);   // 0x0050820e


#include "StringTable.h"

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
#include "EQPMInfo.h"

// 0x004b3527
void CDisplay::SetViewActorByName(char* name)
{
    int zero = 0;
    char messageBuffer[192];
    int foundEntity = (int)GetPlayerFromName(name);   // 0x005081db
    if (foundEntity == zero)
        foundEntity = (int)GetPlayerFromPartialName(name);   // 0x0050820e
    if (foundEntity != zero) {
        EQPMInfo* actor = ((EQPlayer*)foundEntity)->ActorInfo;
        if (actor != (EQPMInfo*)zero) {
            int actorInstance = (int)actor->ActorInstance;
            if (actorInstance != zero) {
                int viewActor = ViewActor;   // 0x0063d6c0
                if (viewActor == actorInstance) return;
                if (viewActor == zero) {
                    SetViewActor(actorInstance);
                    return;
                }
                SetViewActor(actorInstance);
                if (foundEntity == (int)g_pSelf) {
                    char* str = g_pStringTable->getString(STR_RETURNING_TO_YOUR_OWN_PERSPECTIVE, (bool*)(zero)); // 0x007f9490; 0x00550efe
                    strcpy(messageBuffer, str);  // 0x005c63c0
                } else {
                    build_token_string_PARAM((char*)(messageBuffer), (int)(STR_SUCCESSFUL_CHANGE_TO_S_PERSPECTIVE), (char*)((int)g_pEverQuest->trimName(((EQPlayer*)foundEntity)->Name)), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero)) /* 0x00537d39 */;
                }
                g_pEverQuest->dsp_chat(messageBuffer, 0xd, 1); // 0x00537f99
                return;
            }
        }
    }
    build_token_string_PARAM((char*)(messageBuffer), (int)(STR_I_CANT_FIND_A_PLAYER_NAMED), (char*)((int)name), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    g_pEverQuest->dsp_chat(messageBuffer, 0xd, 1); // 0x00537f99
}
