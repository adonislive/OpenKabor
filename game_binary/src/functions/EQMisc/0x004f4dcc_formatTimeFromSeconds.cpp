
// 0x004f4dcc formatTimeFromSeconds
// PPC calls it GetTimeString(char*, long) (GetTimeString__FPcl, in this function's slot; its display_played calls it twice,
// as display_played 0x004f4e19 calls ours), an overload of GetTimeString 0x004f4be1. Ours is kept: it says it takes
// seconds and splits them into days, hours, minutes and seconds.

void __cdecl GetTimeString(char* outputBuffer, unsigned int days, unsigned int hours, unsigned int minutes, unsigned int seconds);   // definer's C++ declaration; 0x004f4be1

void __cdecl formatTimeFromSeconds(char* outputBuffer, long totalSeconds)   // 0x004f4dcc
{
    GetTimeString(outputBuffer, totalSeconds / 0x15180, (totalSeconds % 0x15180) / 0xe10,   // 0x004f4be1
        (totalSeconds % 0xe10) / 0x3c, totalSeconds % 0x3c);
}
