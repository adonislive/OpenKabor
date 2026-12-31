// 0x0054f588 MidiHandler::~MidiHandler
extern "C" __declspec(dllimport) void __stdcall AIL_end_sequence(int);  // 0x005e335c AIL_end_sequence
extern "C" __declspec(dllimport) void __stdcall AIL_release_sequence_handle(int);  // 0x005e3360 AIL_release_sequence_handle

#include "MidiHandler.h"   // on the header class (0x0054f588)
// 0x0054f588
MidiHandler::~MidiHandler()   // the compiler stores the vtable (0x005e8e6c) and calls ~AudioObject 0x0054f004
{
    if (Handle) {
        AIL_end_sequence(Handle); // 0x005e335c
        AIL_release_sequence_handle(Handle); // 0x005e3360
    }
}
