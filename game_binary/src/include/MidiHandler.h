// MidiHandler.h -- shared class header.
// The one MIDI player (Mac MidiInstance): 0x20 bytes (SoundManager's ctor news it); Miles does its fades. Fields from our
// code.
#ifndef MIDIHANDLER_H
#define MIDIHANDLER_H

#include "AudioObject.h"   // the base
#include "CXStr.h"
#include "CXRect.h"

class MidiHandler : public AudioObject {   // vtable 0x005e8e6c
public:
    MidiHandler(SoundManager*);                                               // 0x0054f54c (calls AudioObject 0x0054efc2)
    virtual ~MidiHandler();                                                   // 0x0054f588 (scalar deleting dtor 0x0054f56c; vtable slot 0)
    // AudioObject's slots 3-8 (the Mac binary's names)
    virtual bool GiveTime();                   // 0x0054f5d1 slot 3
    virtual void Play(SoundControl*);          // 0x0054f67a slot 4
    virtual void AdjustVolume(float, int);     // 0x0054f613 slot 5
    virtual InstanceType GetType();            // 0x0054f753 slot 6
    virtual void Move(float, float, float);    // 0x0054f16d (folded: ret 0Ch) slot 7
    virtual void GuaranteeStopped();           // 0x0054f5b1 slot 8

    int Handle;                         // +0x18  AIL_allocate_sequence_handle, on the first Play; GuaranteeStopped and the dtor release it
    float Volume;                       // +0x1C  0.0 to 1.0; AdjustVolume stores it and gives Miles 127 times it; the ctor doesn't store it
};                                      // 0x20 bytes

#endif // MIDIHANDLER_H
