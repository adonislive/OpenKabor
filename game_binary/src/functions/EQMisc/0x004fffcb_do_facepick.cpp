int ExecuteCmd(int nCmd, int Down, int keyId);   // definer's C++ declaration; 0x0054050c
class EQPlayer;   // Mac / PPC parameter type of do_facepick
// 0x004fffcb
void do_facepick(EQPlayer*, char*) {
    ExecuteCmd(0xd2, 0x1, 0x0);   // 0x0054050c
}
