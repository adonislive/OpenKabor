// 0x0054f54c MidiHandler::MidiHandler
#include "MidiHandler.h"
// The compiler calls AudioObject 0x0054efc2 and stores the vtable (0x005e8e6c).
// 0x0054f54c
MidiHandler::MidiHandler(SoundManager* manager)
    : AudioObject(manager)
{
    Next = 0;     // again, after AudioObject's ctor
    Handle = 0;   // Volume is not stored: AdjustVolume reads it before any Play
}
