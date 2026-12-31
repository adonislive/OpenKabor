
// 0x00500357 /9
extern "C" void __cdecl SendToChannel(int channel, char* msg);   // 0x00500266
class EQPlayer;   // Mac / PPC parameter type of do_9
// 0x00500357
void do_9(EQPlayer* unused, char* msg) 
{
    SendToChannel(9, msg);   // 0x00500266
}
