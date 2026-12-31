
// 0x00554f63 LogicalPacket::AddRef, and SoundObject::AddRef (MMOBUGS), the same code, after it
// INC [ECX+4]; RET (UDP): slot 0 of the LogicalPacket vtables, byte-identical to the 2003 source's
// LogicalPacket::AddRef; the sound code (SoundManager / EmitterManager / SoundEmitter /
// MusicTrack) calls this address on a sound object; eqgame keeps one copy for both (identical-code folding at the link).
#include "LogicalPacket.h"

void UdpLibrary::LogicalPacket::AddRef() const   // 0x00554f63
{ ++mRefCount; }

// the same address, folded: SoundObject::AddRef adds 1 to RefCount (+0x04); our earlier name
// SoundManager::incrementReferenceCount (the old label's class), called on an emitter, asset or instance
#include "SoundObject.h"

void SoundObject::AddRef()
{ RefCount++; }
