// SoundManager.h -- shared class header.
// No base, no vtable; 0x4AC bytes (EqSoundManager's ctor news it). The layer over the Miles sound library: drivers, the
// sample pools, the asset list, the listener and one mp3 stream. Fields from our code.
// Members: the definers' names and types. Two declarations below are marked: they run on other objects.
#ifndef SOUNDMANAGER_H
#define SOUNDMANAGER_H

#include "CXStr.h"
#include "CXRect.h"
#include "EqSoundManager.h"           // enum EnvironmentType (SetListenerEnvironment 0x0054eac0 takes it)
#include "AudioObject.h"              // enum InstanceType (AddPool 0x0054e98c and BorrowInstance 0x0054ebb8 take it)

class AudioObject; class MidiHandler; class SoundAsset;

enum StreamingStatus {};              // the stream's state StreamingMp3Status 0x0054ee69 returns: 0 none, 1 playing, 2 paused (MMOBUGS names the type; no source names its values)
enum SpeakerType {};                  // the speaker layout the ctor 0x0054e6ee sets (Mac, MMOBUGS name the type; no source names its values)

class SoundManager {
public:
    SoundManager(int, int, bool, int, int, bool, enum SpeakerType);           // 0x0054e6ee (3D samples, flat samples, open MIDI, rate, bits, stereo, speaker type)
    ~SoundManager();                                                          // 0x0054e89a
    void AddPool(InstanceType, int, int);                                     // 0x0054e98c
    void GiveTime();                                                          // 0x0054ea88 (Mac, PPC, MMOBUGS; it jumps to AssetGiveTime 0x0054ec4e)
    void SetMixAhead(int);                                                    // 0x0054ea8d
    void AssetGiveTime();                                                     // 0x0054ec4e (GiveTime 0x0054ea88 jumps here)
    void SetListenerEnvironment(EnvironmentType);                             // 0x0054eac0
    void SetListenerLocation(float, float, float, float);                     // 0x0054eae2
    void GetListenerLocation(float*, float*, float*, float*);                 // 0x0054eb82 (x, y, z, angle; each may be 0)
    AudioObject* BorrowInstance(InstanceType, int);                           // 0x0054ebb8 (MMOBUGS; the pair of ReturnInstance 0x0054ec05)
    void ReturnInstance(AudioObject*);                                        // 0x0054ec05 (puts a free sample back in its pool; MMOBUGS)
    void AssetAdd(SoundAsset*);                                               // 0x0054ec6a (adds an asset to AssetList; MMOBUGS)
    void AssetRemove(SoundAsset*);                                            // 0x0054ec89 (takes an asset off AssetList; MMOBUGS)
    SoundAsset* AssetGet(char*);                                              // 0x0054eccb (Mac, PPC, MMOBUGS; adds a reference to the asset it returns)
    void StreamingMp3Play(char*);                                             // 0x0054ed02
    void ToggleStreamPause();                                                 // 0x0054ed8f
    StreamingStatus StreamingMp3Status();                                     // 0x0054ee69
    void StreamingStop();                                                     // 0x0054edb1 (closes the stream; MMOBUGS StreamingStop)
    void StreamingSetVolumeLevel(float);                                      // 0x0054edce (StreamVolume)
    void StreamingSetSongPosition(int);                                       // 0x0054ee03 (ms)
    int StreamingGetSongPosition();                                           // 0x0054ee1b (ms)
    int StreamingGetSongLength();                                             // 0x0054ee42 (ms)
    int ReturnTrueOr1();                                                      // 0x0054f548 (on purpose here: the label's class; the same code as Audio3DSample::GetType, folded; three callers use this name)

    float ListenerX;                    // +0x000  SetListenerLocation stores it (AIL_set_3D_position); GetListenerLocation returns it
    float ListenerY;                    // +0x004
    float ListenerZ;                    // +0x008
    float ListenerAngle;                // +0x00C  SetListenerLocation turns it into AIL_set_3D_orientation
    int XmidiDriver;                    // +0x010  AIL_open_XMIDI_driver (a Miles handle)
    int DigitalDriver;                  // +0x014  AIL_open_digital_driver
    int Provider3D;                     // +0x018  AIL_open_3D_provider ("Miles Fast 2D Positional Audio")
    int Listener3D;                     // +0x01C  AIL_open_3D_listener
    int DlsDevice;                      // +0x020  AIL_DLS_unload's first argument in the dtor; no code opens a DLS, so it stays 0
    int DlsFile;                        // +0x024  AIL_DLS_unload's second argument; never set (as DlsDevice)
    void* DlsBuffer;                    // +0x028  the dtor deletes it; never set (as DlsDevice)
    int Unknown2C;                      // +0x02C  unknown: only the ctor touches it, storing 0
    AudioObject* Pools3D[6];            // +0x030  free Audio3DSample instances per pool number (kind 1)
    int PoolSizes3D[6];                 // +0x048  AddPool 0x0054e98c adds to it
    AudioObject* PoolsFlat[6];          // +0x060  free SampleSound instances per pool number (kind 0)
    int PoolSizesFlat[6];               // +0x078  AddPool 0x0054e98c adds to it
    MidiHandler* MidiInstance;          // +0x090  the one MIDI instance (kind 2)
    int Environment;                    // +0x094  AIL_set_3D_room_type's value (EqSoundManager::EnvHigh / Low / Outside)
    int SpeakerType;                    // +0x098  the ctor's last argument (AIL_set_3D_speaker_type)
    SoundAsset* AssetList;              // +0x09C  the loaded assets, linked through SoundAsset +0x21C
    int AssetCount;                     // +0x0A0
    float StreamVolume;                 // +0x0A4  AIL_set_stream_volume_levels; 1.0 by default
    int StreamHandle;                   // +0x0A8  AIL_open_stream's result (the music player's mp3)
    char StreamFile[0x400];             // +0x0AC  the streamed file's name (0x400 runs to the end of the class)
};                                      // 0x4AC bytes, no vtable

#endif // SOUNDMANAGER_H
