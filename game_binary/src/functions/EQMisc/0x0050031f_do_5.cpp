
// 0x0050031f /5
extern "C" void __cdecl SendToChannel(int channel, char* msg);   // 0x00500266
class EQPlayer;   // Mac / PPC parameter type of do_5
// 0x0050031f
void do_5(EQPlayer* unused, char* msg) 
{
    SendToChannel(5, msg);   // 0x00500266
}
