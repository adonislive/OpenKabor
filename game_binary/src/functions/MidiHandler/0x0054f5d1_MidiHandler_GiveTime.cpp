
// 0x0054f5d1 MidiHandler::GiveTime
#pragma optimize("gsy", on)

extern "C" __declspec(dllimport) int __stdcall AIL_sequence_status(int);  // 0x005e3354 _AIL_sequence_status@4
extern "C" __declspec(dllimport) int __stdcall AIL_sequence_volume(int);  // 0x005e3358 _AIL_sequence_volume@4
extern "C" __declspec(dllimport) int __stdcall AIL_end_sequence(int);  // 0x005e335c _AIL_end_sequence@4

#include "MidiHandler.h"

// 0x0054f5d1
bool MidiHandler::GiveTime()   // was bool stub_music::isMusicSequenceActive(): true while the sequence plays at a volume above 0
{
    int seqHandle = Handle;
    if (seqHandle != 0) {
        if (AIL_sequence_status(seqHandle) == 4) { // 0x005e3354
            if ((double)Volume > 0.0) {   // 0x005e84f0
                return true;
            }
            if (AIL_sequence_volume(Handle) > 0) { // 0x005e3358
                return true;
            }
        }
        AIL_end_sequence(Handle); // 0x005e335c
    }
    return false;
}
