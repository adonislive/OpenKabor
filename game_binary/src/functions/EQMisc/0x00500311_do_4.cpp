
// 0x00500311 /4
extern "C" void __cdecl SendToChannel(int channel, char* msg);   // 0x00500266
class EQPlayer;   // Mac / PPC parameter type of do_4
// 0x00500311
void do_4(EQPlayer* unused, char* msg) 
{
    SendToChannel(4, msg);   // 0x00500266
}
