#include "EQ_PC.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"

// 0x00485184 IsPlaying
// Mac (__ZN7EQ_Main9IsPlayingEv) and PPC (IsPlaying__7EQ_MainFv) call it EQ_Main::IsPlaying(). Ours was BardCastBard,
// which is Mac's name for another function, EQ_Character::BardCastBard 0x004c61f1. It stays a free function: declared
// as an EQ_Main member it raises MainThread 0x005589d1's SEH scope-table name from $T5879 to $T5880
// (link_facts/scope_tables.txt:3; probed). It returns 1 while the player is a bard and a spell is
// being cast: a song is playing. Its six callers call it as an EQ_Main member, through a union, with this or g_pEQMain
// in ECX.
int IsPlaying()   // 0x00485184
{
    EQ_PC* charInfo = g_pCharInfo;
    if (charInfo) {
        EQPlayer* self = g_pSelf;
        if (self) {
            EQPMInfo* actor = self->ActorInfo;
            if (actor) {
                if (charInfo->Class == CLASS_BARD) {
                    if (actor->CastingSpellId != -1)
                        return 1;
                }
            }
        }
    }
    return 0;
}
