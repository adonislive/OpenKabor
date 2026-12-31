// 0x005501b8 Mp3Manager::Play (MMOBUGS; our earlier label StreamManager::CloseStreamIfNotActive): it plays the current entry,
// turning game music off first
#include "SoundManager.h"
#include "MusicManager.h"
#include "Mp3Manager.h"
#include "AudioPlayer.h"

// Link steering, on purpose (Mp3Manager pass): this object keeps its own 8-byte copy of GetSongLength 0x005502d0,
// first in the object as before. Link 8447's identical-code fold keeps, per group, the copy that sorts first in
// one array of every kept code COMDAT (tools/link.py, OBJECT_FIRST); without this copy CXStr::Empty's group left 0x00570af0
// (build: 0 of 4). Play calls the copy so /OPT:REF keeps it; the fold points that call at 0x005502d0.
struct tu_context_005501b8_1 : Mp3Manager { int twin(); };
int tu_context_005501b8_1::twin() { return SoundMgr->StreamingGetSongLength(); }   // 0x0054ee42; = Mp3Manager::GetSongLength 0x005502d0

void Mp3Manager::Play()   // 0x005501b8
{
    if (Playing) {
        if (SoundMgr->StreamingMp3Status() == 1) // 0x0054ee69
            return;
    }

    if (MusicMgr) {
        MusicMgr->Enable(0);   // 0x00550ba6
    }

    if (CurrentIndex < EntryCount) {
        SoundMgr->StreamingMp3Play(Entries[CurrentIndex]->FullPath); // 0x0054ed02
        if (Entries[CurrentIndex]->Duration == 0) {
            Entries[CurrentIndex]->Duration = (((tu_context_005501b8_1*)this)->twin() + 999) / 1000;   // 0x005502d0 GetSongLength (this file's steering copy)
        }
        Playing = 1;
    }
}
