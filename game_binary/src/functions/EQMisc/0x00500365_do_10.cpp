
// 0x00500365 /10
extern "C" void __cdecl SendToChannel(int channel, char* msg);   // 0x00500266
class EQPlayer;   // Mac / PPC parameter type of do_10
// 0x00500365
void do_10(EQPlayer* unused, char* msg) 
{
    SendToChannel(10, msg);   // 0x00500266
}
