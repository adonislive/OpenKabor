
// 0x0050033b /7
extern "C" void __cdecl SendToChannel(int channel, char* msg);   // 0x00500266
class EQPlayer;   // Mac / PPC parameter type of do_7
// 0x0050033b
void do_7(EQPlayer* unused, char* msg) 
{
    SendToChannel(7, msg);   // 0x00500266
}
