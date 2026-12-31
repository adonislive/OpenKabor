// AudioPlayer.h -- shared class header.
// One entry of Mp3Manager's playlist (MMOBUGS Mp3Manager::Entry); despite the name it plays nothing. No base, no vtable;
// 0x14 bytes (Mp3Manager::loadAudioFile news it). Fields from our code.
#ifndef AUDIOPLAYER_H
#define AUDIOPLAYER_H

#include "CXStr.h"
#include "CXRect.h"

class AudioPlayer {
public:
    AudioPlayer(char*, char*, int, int);               // 0x00550818 the ctor (callers new it; MMOBUGS Mp3Manager::Entry::Entry)
    ~AudioPlayer();                                    // 0x00550886 frees FullPath and Name

    char* Name;                         // +0x00  the title, or the file name without folder and extension (strdup)
    char* FullPath;                     // +0x04  the file to play (strdup)
    int Duration;                       // +0x08  seconds; 0 until known (#EXTINF:, or the stream's length)
    int RandomKey;                      // +0x0C  rand() when shuffled; the shuffle sort key
    int OrderNumber;                    // +0x10  the order it was added in; the ordered sort key
};                                      // 0x14 bytes

#endif // AUDIOPLAYER_H
