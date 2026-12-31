// EqMobileEmitter.h -- shared class header.
// One per actor (EQPMInfo::MobileEmitter): a SoundEmitter that follows the actor. Members: the definers' names and types.
#ifndef EQMOBILEEMITTER_H
#define EQMOBILEEMITTER_H

#include "CXStr.h"
#include "CXRect.h"

class SoundEmitter; class EqSoundManager;

class EqMobileEmitter {   // 8 bytes; one per actor (EQPMInfo::MobileEmitter)
public:
    EqMobileEmitter(EqSoundManager*);                                         // 0x004d66b0
    ~EqMobileEmitter();                                                       // 0x004d6744
    void Move(float, float, float);                                           // 0x004d6766
    void SetWave(int, char*);                                                 // 0x004d6793
    void SetNpcHeight(float);                                                 // 0x004d67d3

    SoundEmitter* Emitter;              // +0x00  the ctor's new SoundEmitter
    EqSoundManager* SoundMgr;           // +0x04  the ctor's argument
};                                      // 8 bytes

#endif // EQMOBILEEMITTER_H
