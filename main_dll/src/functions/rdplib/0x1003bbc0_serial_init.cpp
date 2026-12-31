#include "rdplib.h"

// 0x1003bbc0 serial_init (the Mac client's name) -- sets up a serial line that isn't open
void __cdecl serial_init(serial_t* serial)
{
    tx_bufq_t* queue = &serial->tx_in_progress;
    serial->file = (void*)-1;
    serial->rx_state = 0;
    list_init(&queue->list, 0, 0, 0);
    queue->bytes = 0;
    serial_rx_init(&serial->serial_rx);
    memset(&serial->stats, 0, sizeof(serial_stat_t));
}
