// COMPILE_FLAGS: /O2
// rdplib: the two keys, where the counters stand, and discard.log's two texts.
#include "rdplib.h"

char decode[0x24] =                                      // 0x1005aa84 (the Mac client's name): the key that rdp_decode passes to rdp_cypher
    "who's yo daddy?" "\0" "who's yo daddy?";
char encode[0x24] =                                      // 0x1005aaa8 (the Mac client's name): the key that rdp_encode passes to rdp_cypher
    " daddy?" "\0" "who's yo daddy?" "\0" "who's yo";
rdp_stat *g_rdp_stat = &rdp_stat_struct;                 // 0x1005aacc (the Mac client's name): the counters of all connections together, 0x102a61a0
extern "C" { char discardLogTimeFormat[0x24] = "[%02u/%02u/%02u %02u:%02u:%02u] "; } // 0x1005aad0 (our name): what discard_log_append puts before a line
extern "C" { char discardLogFileName[0xc] = "discard.log"; }   // 0x1005aaf4 (our name)
