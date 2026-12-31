// Mp3Manager.h -- shared class header.
// The music player's playlist: up to 0x1000 entries, the current one, the sort order; it plays them one at a time
// through SoundManager's stream. No base, no vtable; 0x4020 bytes (EqSoundManager's ctor news it). Fields from our code
#ifndef MP3MANAGER_H
#define MP3MANAGER_H

#include "CXStr.h"
#include "CXRect.h"
#include "SoundManager.h"   // enum StreamingStatus (GetStreamingMp3Status 0x0055022c returns it)

class AudioPlayer; class MusicManager; class SoundManager;

class Mp3Manager {
public:
    Mp3Manager(SoundManager*, MusicManager*);   // 0x00550090 the ctor (EqSoundManager's ctor news it)
    ~Mp3Manager();                                                            // 0x005500ba
    enum SortOrder {};   // the playlist's order, the field SortOrder's: 0 the added order, 1 shuffled (MMOBUGS Mp3Manager::SortOrder;
                         // no source names its values; the field's name hides it, so it is spelled 'enum SortOrder')
    enum SortOrder GetSort();                                                 // 0x005500f1 (MMOBUGS name and type)
    void SetPlaylistShuffleMode(enum SortOrder);                              // 0x005500f5
    void StopMusicAndUpdatePlayerState();                                     // 0x00550199 (MMOBUGS Stop)
    void Play();                                                              // 0x005501b8 (plays the current entry; MMOBUGS)
    StreamingStatus GetStreamingMp3Status();                                  // 0x0055022c (0 none, 1 playing, 2 paused)
    int GetSongLength();                                                      // 0x005502d0 (ms)
    int GetSongPosition();                                                    // 0x005502d8 (ms)
    void ToggleStreamPause();                                                 // 0x00550224
    void GiveTime();                                                          // 0x00550234
    void SkipToNextTrack();                                                   // 0x0055027d
    void SkipToPreviousTrack();                                               // 0x00550294
    void SetSongPosition(int);                                                // 0x005502e0
    char* GetMusicPlaylistItemName(int);                                      // 0x005502ef (the entry's Name; 0 out of range)
    int GetMusicPlaylistCount();                                              // 0x00550309
    void SetPosition(int);                                                    // 0x0055030d (stops, then plays entry N, clamped; MMOBUGS)
    int GetCurrentSoundIndex();                                               // 0x0055033c
    void SetVolumeLevel(float);                                               // 0x00550340
    float GetVolumeLevel();                                                   // 0x00550353
    void ClearMusicPlaylist();                                                // 0x0055035c
    void RemovePlaylistItem(int);                                             // 0x0055039b
    void ExportPlaylistToM3U(char*);                                          // 0x0055041f (writes the list as an .m3u file, in its added order)
    int loadMusicPlaylist(char*);                                             // 0x005504da (adds every file a wildcard path names; returns how many)
    int loadAudioFile(char*, char*, int);                                     // 0x005505b3 (file, name or 0, seconds or 0; an .m3u adds each file it names)

    char SingleSong;                    // +0x0000  unknown use: the ctor stores 0 and nothing writes it; GiveTime stays on the song when it is set
    char Repeat;                        // +0x0001  the ctor stores 1 and nothing writes it; GiveTime wraps to entry 0 when it is set
    int CurrentIndex;                   // +0x0004  the entry playing (or next to play)
    int NextOrderNumber;                // +0x0008  the next AudioPlayer's OrderNumber
    SoundManager* SoundMgr;             // +0x000C  the ctor's first argument; the stream calls go through it
    MusicManager* MusicMgr;             // +0x0010  the ctor's second argument; game music is turned off while a song plays
    char Playing;                       // +0x0014  Play sets it, Stop clears it
    int SortOrder;                      // +0x0018  0 ordered, 1 shuffled
    int EntryCount;                     // +0x001C
    AudioPlayer* Entries[0x1000];       // +0x0020  0x1000 from the 0x4020 of the new; loadAudioFile does not test it
};                                      // 0x4020 bytes

// The qsort compares SetPlaylistShuffleMode 0x005500f5 and ExportPlaylistToM3U 0x0055041f sort Entries with (free functions
// of Mp3Manager's module; their files sit in its folder).
int __cdecl ComparePlaylistItemsByTrackNumber(AudioPlayer**, AudioPlayer**);   // 0x005500cb by OrderNumber
int __cdecl ComparePlaylistItemsByRandomValue(AudioPlayer**, AudioPlayer**);   // 0x005500de by RandomKey

#endif // MP3MANAGER_H
