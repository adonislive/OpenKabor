// EqEmitterData.h -- one emitter row of a zone's .emt file, 0x64 bytes. Mac, PPC and MMOBUGS name the class; the fields are
//'s ("EqEmitterData, 0x64 bytes"). EmitterLoad 0x004d646a reads the rows; EmitterAdd 0x004d6526 makes an
// emitter from each, reading the fields by name. Its own header,
// not EqSoundManager.h: with the class there, CEverQuest::CEverQuest 0x005264cf (which includes it) built 1 byte shorter
#ifndef EQEMITTERDATA_H
#define EQEMITTERDATA_H

class EqEmitterData {
public:
    EqEmitterData();                  // 0x004d681f (MMOBUGS's and PPC's constructor; ours: EmitterDefaults::initializeDefaults)
    void SetLoadString(char*);        // 0x004d6884 (MMOBUGS's, Mac's and PPC's name; ours: EmitterData::parseEmitterDataFromCSV)
    char  Name[0x20];                 // +0x00 the wave or music file (GetAsset 0x004d5ea6)
    int   RequiredEnvState;           // +0x20 the emitter's RequiredEnvState
    int   RequiredTimeOfDay;          // +0x24 the emitter's RequiredTimeOfDay
    float Volume;                     // +0x28 1.0 by default
    float EffectsLevel;               // +0x2C 1.0 by default
    int   FadeInTime;                 // +0x30
    int   FadeOutTime;                // +0x34
    int   LoopCount;                  // +0x38 1 by default
    float X;                          // +0x3C
    float Y;                          // +0x40
    float Z;                          // +0x44 negated for the emitter
    float MinDistance;                // +0x48
    float MaxDistance;                // +0x4C
    float Scatter;                    // +0x50
    float Radius;                     // +0x54
    int   MinDelay;                   // +0x58 5000 by default
    int   MaxDelay;                   // +0x5C 5000 by default
    int   SequenceNumber;             // +0x60 MusicManager::Set 0x00550af8's third argument
};

#endif // EQEMITTERDATA_H
