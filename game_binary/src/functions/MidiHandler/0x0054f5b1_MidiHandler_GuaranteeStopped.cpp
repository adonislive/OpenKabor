extern "C" {
    __declspec(dllimport) void __stdcall AIL_end_sequence(int seq);  // 0x005e335c IAT: AIL_end_sequence
    __declspec(dllimport) void __stdcall AIL_release_sequence_handle(int seq);  // 0x005e3360 IAT: AIL_release_sequence_handle
}


#include "MidiHandler.h"

// 0x0054f5b1 MidiHandler::GuaranteeStopped: it ends and releases the sequence
void MidiHandler::GuaranteeStopped()   // 0x0054f5b1
{
    if (Handle != 0) {
        AIL_end_sequence(Handle); // 0x005e335c
        AIL_release_sequence_handle(Handle); // 0x005e3360
        Handle = 0;
    }
}
