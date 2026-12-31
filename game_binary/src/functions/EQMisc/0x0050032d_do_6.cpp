
// 0x0050032d /6
extern "C" void __cdecl SendToChannel(int channel, char* msg);   // 0x00500266
class EQPlayer;   // Mac / PPC parameter type of do_6
// 0x0050032d
void do_6(EQPlayer* unused, char* msg) 
{
    SendToChannel(6, msg);   // 0x00500266
}
