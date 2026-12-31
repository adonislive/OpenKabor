// COMPILE_FLAGS: /Og /Oy
#include "rdplib.h"   // rdplib declarations (real names, one header)
// bandwidth_get_time_empty 0x00564540 (rdplib.h)
// rdp_serial_get_time_empty 0x0055e0b0 (rdplib.h)
#pragma optimize("gty", on)
// 0x005602b0
void __cdecl tx_get_event_time(connection_t* conn, timeout_data* status) {
    connection_t* c = conn;
    timeout_data* t = status;
    int virgin, outstanding, value;   // the first virgin and the first outstanding packet (msg_outgoing_t)
    value = (int)c->tx_virgin_packets.list.head; if (value != 0) { virgin = (int)((rdp_link_t*)value)->item; } else { virgin = 0; }
    value = (int)c->tx_outstanding_packets.list.head; if (value != 0) { outstanding = (int)((rdp_link_t*)value)->item; } else { outstanding = 0; }
    if (virgin == 0 && outstanding == 0 && c->tx_delayed_ack == 0) { t->time = outstanding; t->infinite = 1; return; }
    t->infinite = 0; int timeMs = bandwidth_get_time_empty(&c->tx_bandwidth); t->time = timeMs;   // 0x00564540
    if (((sockaddr_com*)&c->tx_remote_addr)->scom_family == 0x45) { timeMs = rdp_serial_get_time_empty(c->cn_rdp); t->time = timeMs; }   // 0x0055e0b0
    if (virgin != 0) { value = c->tx_syn_acked; if (value != 0) goto done; }
    { int ackTime = c->tx_ack_time;
      if (outstanding != 0) { int stdDeviation = 0, weightedAvg = 0; stdDeviation = c->tx_rt_tracker.std_deviation; weightedAvg = c->tx_rt_tracker.weighted_avg; value = weightedAvg + stdDeviation * 2;
        if ((unsigned int)value <= 0x32) goto clamp_lo;
        if ((unsigned int)value >= 0xffff) goto clamp_hi;
        if (0x32 < (unsigned int)value) goto clamp_ok;
    clamp_lo:
        value = 0x32;
        if (1) goto clamp_ok;
    clamp_hi:
        value = 0xffff;
    clamp_ok:
        { int other = ((msg_outgoing_t*)outstanding)->time_last_sent; value &= 0xffff; other += value; value = c->tx_delayed_ack; if (value != 0) { value = ackTime - other; if (value <= 0) goto sk; } ackTime = other; sk:; } }
      { int now = t->time; int other = ackTime - now; if (other > 0) { t->time = ackTime; } } }
done: return; }
#pragma optimize("s", on)
