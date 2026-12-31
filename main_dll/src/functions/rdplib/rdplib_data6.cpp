// COMPILE_FLAGS: /O2
// rdplib: the constant text in front of every packet on the serial line, 0x12 bytes with its end: serial_send writes it, serial_recv_from looks for it.

extern "C" extern const char s_sync_cookie[18] = "\n\rwho's yo daddy?";   // 0x10051524 (the Mac client's name)
