
// 0x00500349 /8
extern "C" void __cdecl SendToChannel(int channel, char* msg);   // 0x00500266
class EQPlayer;   // Mac / PPC parameter type of do_8
// 0x00500349
void do_8(EQPlayer* unused, char* msg) 
{
    SendToChannel(8, msg);   // 0x00500266
}
