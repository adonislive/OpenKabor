// EqSoundManager.h -- shared class header.
// One object: CEverQuest's ctor 0x005264cf `new` (0x9B94 bytes), pointer in 0x0063dea8. No vtable (+0 is the mp3
// manager pointer). Members: the folder functions every typed call reaches with this object in ecx (0x0063dea8 or a
// member's this). Names: the Mac binary where the label matches, else the label without the class prefix.
// Signatures: the definers' (types only). Fields from our code; +0x0FF3 is alignment.
#ifndef EQSOUNDMANAGER_H
#define EQSOUNDMANAGER_H

class Mp3Manager; class SoundManager; class EmitterManager; class MusicManager; class SoundAsset; class SoundEmitter; class PackFS;
class EqEmitterData;                  // one row of a zone's .emt file (Mac, PPC, MMOBUGS; EqEmitterData.h): EmitterLoad 0x004d646a reads it, EmitterAdd 0x004d6526 takes it

enum EnvironmentType {};              // the listener's room type (Mac, PPC, MMOBUGS name the type; no source names its values)

struct WaveSlot {                     // 8 bytes, one entry of EqSoundManager::Waves
    SoundAsset* Asset;                // +0x0
    char ZoneLoaded;                  // +0x4  1 = a zone's wave: ReleaseZoneSpecificWaves 0x004d5ff2 releases it at each zone change
};

class EqSoundManager {
public:
    EqSoundManager(char, char, int);                               // 0x004d482a
    ~EqSoundManager();                                             // 0x004d4ba8
    void LoadGlobalEmitters();                                     // 0x004d4ebf
    int GetMusicId();                                              // 0x004d5050 (MMOBUGS's name; ours: IncrementSoundEmitterCounter)
    void LoadGlobalWaves();                                        // 0x004d505a
    void LoadListOfWaveFiles(char**, int);                         // 0x004d50c5 (MMOBUGS's name; ours: WaveLoad)
    void WaveLoad(char*, int, bool);                               // 0x004d5103 (Mac's, PPC's and MMOBUGS's name; ours: WaveLoadSingle)
    char WaveIsPlaying(int);                                       // 0x004d5170 (Mac's, PPC's and MMOBUGS's name; ours: IsSoundPlaying)
    void WavePlay(int, void*);                                     // 0x004d518b; the second parameter is Mac's SoundControl*, void* on purpose: parameter types are in the link name
    void WaveStop(int);                                            // 0x004d5228
    SoundAsset* WaveGet(int);                                      // 0x004d5245 (MMOBUGS's name; ours: SetAsset; it returns Waves[id].Asset)
    void LoadGlobalMusic();                                        // 0x004d5253
    void SetMusicSelection(int, char);                             // 0x004d54c1
    void GiveTime();                                               // 0x004d54e4
    void SetCurrentZone(char*);                                    // 0x004d5512
    void LoadOldEmitters();                                        // 0x004d58aa
    SoundEmitter* CreateOldEmitter(int, float, float, float, int, int, int, float, int, int, int);     // 0x004d5b50 (Mac's, PPC's and MMOBUGS's name and types; ours: CreateSoundEmitter)
    SoundAsset* GetAsset(char*);                                   // 0x004d5ea6
    void ReleaseZoneSpecificMidi();                                // 0x004d5fbb (MMOBUGS's name; ours: SetCurrentZone4)
    void ReleaseZoneSpecificWaves();                               // 0x004d5ff2 (MMOBUGS's name; ours: SetCurrentZone2)
    void ReleaseZoneSpecificEmitters();                            // 0x004d6031 (MMOBUGS's name; ours: SetCurrentZone3)
    void SetEffectsLevel(float);                                   // 0x004d6071
    void SetMixAhead(int);                                         // 0x004d6094
    void SetWaveVolume(float);                                     // 0x004d60a9 (sets SoundVolume; MMOBUGS's, Mac's and PPC's name; ours: SetMusicVolume)
    void SetMusicVolume(float);                                    // 0x004d60cc (sets the music volume; MMOBUGS's, Mac's and PPC's name; ours: SetWaveVolume)
    EnvironmentType GetListenerEnvironment();                      // 0x004d60e5 (MMOBUGS's and PPC's name and type; ours: int SetListenerEnvironment_)
    void SetListenerEnvironment(EnvironmentType);                  // 0x004d60f6 (Mac's, PPC's and MMOBUGS's type; ours: int)
    void SetListenerEnvironmentLow();                              // 0x004d610b
    void SetListenerEnvironmentHigh();                             // 0x004d6137
    void SetListenerEnvironmentOutside();                          // 0x004d6163
    void SetListenerLocation(float, float, float, float);          // 0x004d618f
    void EmitterSetRaining(bool);                                  // 0x004d61c8
    void EmitterSetWind(bool);                                     // 0x004d61e0
    void EmitterSetNight(char);                                    // 0x004d61f8 (MMOBUGS's, Mac's and PPC's name; ours: SetSoundEnvironmentMode; keeps char: their bool lengthens the caller 0x004aa957)
    void EmitterSetIndoors(char);                                  // 0x004d621c (MMOBUGS's, Mac's and PPC's name; ours: setSoundEmitterUnderwater; keeps char: their bool lengthens the caller 0x004aa957)
    void UpdateEmitterStates();                                    // 0x004d6234 (MMOBUGS's and PPC's name; ours: Enable2)
    void OldMp3ClearSelections();                                  // 0x004d62da (MMOBUGS's name; ours: SetCurrentZone5)
    void OldMp3Init();                                             // 0x004d631a
    void OldMp3Terminate();                                        // 0x004d641b (MMOBUGS's name; ours: CheckAndResetCurrentZone)
    SoundAsset* OldMp3GetSelection(int);                           // 0x004d6427 (MMOBUGS's name; ours: getSoundAssetById)
    bool EmitterLoad(char*);                                       // 0x004d646a
    void EmitterAdd(EqEmitterData*);                               // 0x004d6526 (Mac's, PPC's and MMOBUGS's type; ours: int*)

    Mp3Manager* Mp3Mgr;                           // +0x0000
    SoundManager* SoundMgr;                       // +0x0004
    EmitterManager* EmitterMgr;                   // +0x0008
    MusicManager* MusicMgr;                       // +0x000C
    SoundAsset* GlobalMidiAsset;                  // +0x0010  gl.xmi
    SoundAsset* OpenerAsset;                      // +0x0014  opener4.xmi
    SoundAsset* ThemeAsset;                       // +0x0018  eqtheme.mp3
    SoundAsset* DeathAsset;                       // +0x001C  deaththeme.mp3
    SoundAsset* CombatAsset;                      // +0x0020  combattheme1 or 2.mp3
    SoundAsset* ZoneMidiAsset;                    // +0x0024  the zone's %s.xmi
    char Disabled;                                // +0x0028  the ctor's first argument (sound off)
    int NextMusicId;                              // +0x002C  starts at 0x10; ids 1 to 0xF are the fixed music ids
    SoundEmitter* Emitters[1000];                 // +0x0030  the zone's; the code has no bound (1000 = the gap to EmitterCount)
    int EmitterCount;                             // +0x0FD0
    SoundEmitter* RainEmitter;                    // +0x0FD4  wave slot 0x9F, rainloop
    SoundEmitter* WindEmitter;                    // +0x0FD8  wave slot 0x9E, wind_lp1
    int EnvHigh;                                  // +0x0FDC  room type indoors under a high ceiling
    int EnvLow;                                   // +0x0FE0  room type under a low ceiling
    int EnvOutside;                               // +0x0FE4  room type outside
    float EffectsLevel;                           // +0x0FE8
    float SoundVolume;                            // +0x0FEC  the ini key SoundVolume
    char Raining;                                 // +0x0FF0
    char Windy;                                   // +0x0FF1
    char Indoors;                                 // +0x0FF2  from the actor's ambient light; turns rain and wind off
    int EnvState;                                 // +0x0FF4  1 outside, 2 high, 3 low
    int TimeOfDay;                                // +0x0FF8  1 day, 2 night
    WaveSlot Waves[4000];                         // +0x0FFC  by wave id
    char ZoneName[0x80];                          // +0x8CFC
    PackFS* PackFiles;                            // +0x8D7C  snd1.pfs to snd14.pfs
    SoundAsset* Mp3Assets[100];                   // +0x8D80  by mp3 number - 1
    char Mp3Names[100][0x20];                     // +0x8F10  mp3index.txt; the code has no bound
    int Mp3Count;                                 // +0x9B90
};                                                                 // 0x9B94 bytes

#define g_pEqSoundManager      g_0x0063dea8   // 0x0063dea8  the one EqSoundManager; CEverQuest::CEverQuest news it

// The wave-name table: char* entries indexed by sound id, as SetSounds 0x0050c2c9 and EQSwitch::LoadSwitchSounds 0x00522072 call
// WaveLoad(g_WaveNames[id], id, 1) (0x004d5103); ids start at 11, so index 0 is 0x0061B190 and the first entry 0x0061B1BC. The data places
// each entry as a global of its own; users declare g_0x0061b1bc (extern "C" char*).
#define g_WaveNames (&g_0x0061b1bc - 11)   // 0x0061B190  char*[]: named from our code ("the wave-name table"; LoadGlobalWaves 0x004d505a)

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EqSoundManager* g_0x0063dea8;   // g_pEqSoundManager

#endif // EQSOUNDMANAGER_H
