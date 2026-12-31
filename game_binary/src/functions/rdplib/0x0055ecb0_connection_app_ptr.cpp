// COMPILE_FLAGS: /Og /Oy
#include "rdplib.h"   // rdplib declarations (real names, one header)
// this file also carried copies of connection.c neighbours under their old g_0x names
// (connection_connected, connection_get_remote_addr, connection_set_send_buffer_size, connection_set_max_data_rate,
// connection_get_disconnect_info, connection_send, connection_close_wait, connection_get_perf_stats) and the
// declarations they used. Nothing referenced them, each has its own definer file, and they followed this function,
// so they were removed.

// 0x0055ecb0 connection_app_ptr
void** __cdecl connection_app_ptr(connection_t* c)
{
    return c->cn_app_ptr;   // the application's three pointers, at the start of the connection
}
