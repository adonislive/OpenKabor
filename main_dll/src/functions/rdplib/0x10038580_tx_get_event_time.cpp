#include "rdplib.h"

// 0x10038580 tx_get_event_time (the Mac client's name) -- when tx_tx has something to do: a new message as soon as the line is free, a sent one again
// when its answer is overdue, or an ack; infinite is 1 when there is nothing
void __cdecl tx_get_event_time(connection_t* conn, timeout_data* event_time)
{
    msg_outgoing_t* virgin = (msg_outgoing_t*)list_peek_head(&conn->tx_virgin_packets.list);
    msg_outgoing_t* outstanding = (msg_outgoing_t*)list_peek_head(&conn->tx_outstanding_packets.list);
    list_peek_head(&conn->tx_delayed_packets.list);
    if (virgin == 0 && outstanding == 0 && conn->tx_delayed_ack == 0) {
        event_time->time = 0;
        event_time->infinite = 1;
        return;
    }
    event_time->infinite = 0;
    event_time->time = bandwidth_get_time_empty(&conn->tx_bandwidth);
    if (((sockaddr_com*)&conn->tx_remote_addr)->scom_family == AF_COMPORT)   // a serial line
        event_time->time = rdp_serial_get_time_empty(conn->cn_rdp);
    if (virgin != 0 && conn->tx_syn_acked != 0)
        return;
    int nextTime = conn->tx_ack_time;
    if (outstanding != 0) {
        unsigned int roundTrip = conn->tx_rt_tracker.weighted_avg + conn->tx_rt_tracker.std_deviation * 2;
        // at least 50 ms
        unsigned short waitTime = (unsigned short)((roundTrip > 0x32 ? roundTrip : 0x32) < 0xffff ? (0x32 < roundTrip ? roundTrip : 0x32) : 0xffff);
        int resend = outstanding->time_last_sent + waitTime;
        if (!conn->tx_delayed_ack || nextTime - resend > 0)
            nextTime = resend;
    }
    if (nextTime - (int)event_time->time > 0)
        event_time->time = nextTime;
}
