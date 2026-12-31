
// 0x00500303 /3
extern "C" void __cdecl SendToChannel(int channel, char* msg);   // 0x00500266
class EQPlayer;   // Mac / PPC parameter type of do_3
// 0x00500303
void do_3(EQPlayer* unused, char* msg) 
{
    SendToChannel(3, msg);   // 0x00500266
}
