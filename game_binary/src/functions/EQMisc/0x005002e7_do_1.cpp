
// 0x005002e7 /1
extern "C" void __cdecl SendToChannel(int channel, char* msg);   // 0x00500266
class EQPlayer;   // Mac / PPC parameter type of do_1
// 0x005002e7
void do_1(EQPlayer* unused, char* msg) 
{
    SendToChannel(1, msg);   // 0x00500266
}
