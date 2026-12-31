// 0x0054f613 MidiHandler::AdjustVolume (Mac MidiInstance::AdjustVolume): the volume scale is a literal 127.0f (Miles sequence
// volume range 0..127)
// the original's constant at 0x005e8df8 is 127.0f, not 100.0f
extern "C" {
    __declspec(dllimport) void __stdcall AIL_set_sequence_volume(int seq, int vol, int ms); // 0x005e3350 AIL_set_sequence_volume
    __declspec(dllimport) void __stdcall AIL_end_sequence(int seq); // 0x005e335c AIL_end_sequence
}


#include "MidiHandler.h"

// 0x0054f613
void MidiHandler::AdjustVolume(float volume, int ms)   // was void EQ_ssv::g_0x0054f613; Miles does the fade
{
    if (ms == 0 || volume != Volume) {
        int seq = Handle;
        if (seq != 0 && Asset != 0) {
            float scaled = volume * 127.0f;
            Volume = volume;
            AIL_set_sequence_volume(seq, (int)scaled, ms); // 0x005e3350
            if (volume == 0.0 && ms == 0)
                AIL_end_sequence(Handle); // 0x005e335c
        }
    }
}
