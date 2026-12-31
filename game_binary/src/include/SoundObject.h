// SoundObject.h -- shared class header.
// The sound objects' base: vtable 0x005e8dfc + RefCount. Derived: SoundAsset, SoundEmitter, AudioObject (SampleSound,
// Audio3DSample, MidiHandler). Members: the definers' names and types.
#ifndef SOUNDOBJECT_H
#define SOUNDOBJECT_H

#include "CXStr.h"
#include "CXRect.h"

class SoundObject {   // vtable 0x005e8dfc
public:
    SoundObject();                                                            // 0x0054ef7f (refCount +0x04 = 1)
    virtual ~SoundObject() throw();                                           // 0x0054efab (scalar deleting dtor 0x0054ef8f -- was the member destroyObject; vtable slot 0). throw(): ~SoundAsset 0x0054f8c0 sets no EH state before calling it

    void AddRef();                                                            // 0x00554f63 (MMOBUGS; folded with UdpLibrary::LogicalPacket::AddRef; our earlier name SoundManager::incrementReferenceCount)
    void Release();                                                           // 0x0054efb2

    int RefCount;                       // +0x04  the ctor sets 1; AddRef 0x00554f63 adds 1; Release deletes the object at 0
};                                      // 8 bytes

#endif // SOUNDOBJECT_H
