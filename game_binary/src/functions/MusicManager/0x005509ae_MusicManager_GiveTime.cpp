// 0x005509ae MusicManager::GiveTime
#include "MusicManager.h"
#include "MusicTrack.h"
void MusicManager::GiveTime()   // 0x005509ae
{
    int zero = 0;   // on purpose: no line uses it, as in the original
    MusicTrack* best = Current;
    if (best != 0 && best->Selected == 0) {
        best = 0;
    }

    MusicTrack* node = Head;
    while (node != 0) {
        if (node->Selected != 0) {
            if (best == 0 || node->Priority < best->Priority) {
                best = node;
            }
        }
        node = node->Next;
    }

    if (best != Current) {
        if (Current != 0) {
            Current->FadeOut(best == 0); // 0x0054ef5f (fade out when nothing replaces it, else cross-fade)
        }
        Current = best;
    }

    MusicTrack* newCur = Current;
    if (newCur != 0) {
        if (Enabled != 0) {
            if (newCur->Pending != 0) {
                if (VolumeLevel > 0.0) {
                    newCur->FadeIn(VolumeLevel); // 0x0054eeff
                }
                MusicTrack* cur3 = Current;
                if (cur3->LoopCount != 0) {
                    cur3->Pending = 0;
                }
            } else {
                newCur->Selected = 0;
            }
        } else {
            newCur->FadeOut(false); // 0x0054ef5f
        }
    }
}
