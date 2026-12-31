
// 0x005002f5 /2
extern "C" void __cdecl SendToChannel(int channel, char* msg);   // 0x00500266
class EQPlayer;   // Mac / PPC parameter type of do_2
// 0x005002f5
void do_2(EQPlayer* unused, char* msg) 
{
    SendToChannel(2, msg);   // 0x00500266
}
