
// 0x00558697 VCmdNotifySink_~VCmdNotifySink
// data close-out: VCmdNotifySink's dtor (VCmdNotifySink.h; the static object 0x008063c0's atexit
// thunk 0x00557506 calls it) -- was EmitterManager::g_0x00558697 on a local EmitterManager stand-in (EmitterManager's
// methods are not in this vtable), with the hand store of g_0x005e8fb8. The stand-in's other declarations went with it.
// was here: copies of EmitterManager::SetEffectsLevel (0x00550951), Add (0x005508dc), GiveTime (0x00550930), ~EmitterManager (0x005508b9)
// and Remove (0x005508fb) -- each has its own file (EmitterManager/), which defines the same name for three of them
// (duplicates); they spelled ?g_0x0054efb2 / ?g_0x0054fd50 / ?g_0x00554f63 @SoundObject, which no file defines (not-in-audit unit).
#include "VCmdNotifySink.h"
VCmdNotifySink::~VCmdNotifySink()   // 0x00558697
{
}
