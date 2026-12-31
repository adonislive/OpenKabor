// rdplib.h -- eqmain.dll's network library (0x10034830..0x1003d395): messages between two programs over UDP, IPX or a serial line; the
// reliable ones are sent again until the other side has them. It is an older version of the rdplib in eqgame.exe, whose names it takes where the
// code is the same.
// All times are in milliseconds, from time_get_ms.
#ifndef RDPLIB_H
#define RDPLIB_H

#include <windows.h>   // with winsock.h and mmsystem.h
#include <string.h>

// ------------------------------------------------------------------------------------------------------------------------------------------
// Numbers. The words are the library's own, as the Mac client has them.

// A packet's option bits. On the wire: options, seqnum, then only what the bits say: the ack and its mask, msgid, fragid with number and
// total, stream and stream_seqnum; then the data and, when the domain uses it, a CRC. All in network order.
// Where the code writes (short) before options, it is needed: without it the compiler tests only one byte of them.
#define RDP_FLAG_SYSTEM               0x0001   // a message for the library itself, such as tx_send_alive's
#define RDP_FLAG_ACKTHRU              0x0004   // the ack: everything up to this message number has come
#define RDP_FLAG_MASKOFFSET           0x0008   // the ack: this message number has come; the mask starts with the next one
#define RDP_FLAG_ACK_MASK_LENGTH      0x00F0   // how many bytes of mask follow the ack
#define RDP_FLAG_MULTI                0x0100   // refused when it comes in
#define RDP_FLAG_MSGID                0x0200   // a reliable message, with a number
#define RDP_FLAG_STOP                 0x0400   // the sender has closed: send it nothing more
#define RDP_FLAG_FRAGMENT             0x0800   // a part of a larger message
#define RDP_FLAG_SEQUENCED            0x1000   // belongs to a stream, whose messages are handed over in order
#define RDP_FLAG_SYN                  0x2000   // the first reliable message of a connection
#define RDP_FLAG_FIN                  0x4000   // the last one
#define RDP_FLAG_RESET                0x8000   // the sender has no such connection any more

// Why a connection was dropped (tx_abort_connection)
#define RDP_DISCONNECT_REASON_PEER_RESET               0x10000
#define RDP_DISCONNECT_REASON_ICMP                     0x30000
#define RDP_DISCONNECT_REASON_UNACKNOWLEDGED_MESSAGE   0x40000
#define RDP_DISCONNECT_REASON_CONNECTION_INACTIVITY    0x50000
#define RDP_DISCONNECT_REASON_PROTOCOL_ERROR           0x60000
#define RDP_DISCONNECT_REASON_SEND_ERROR               0x70000

// connection_t::cn_event_type: what is to be done at cn_event_time
#define CONNECTION_EVENT_NONE         0
#define CONNECTION_EVENT_DELETE       1
#define CONNECTION_EVENT_TX           2
#define CONNECTION_EVENT_ALIVE        3
#define CONNECTION_EVENT_TRACE        4

// connection_t::cn_flags
#define RDP_CONNECTION_FEATURE_KEEPALIVE    1
#define RDP_CONNECTION_FEATURE_TRACEROUTE   2

// rdp_create's socket_flags. This DLL only asks for RDP_CREATE_REQUIRE_IPV4 with RDP_CREATE_USE_CRC: it uses no IPX and encrypts nothing.
#define RDP_CREATE_ATTEMPT_BOTH       1
#define RDP_CREATE_REQUIRE_IPV4       2
#define RDP_CREATE_REQUIRE_IPX        4
#define RDP_CREATE_USE_CRC            0x40000000
#define RDP_CREATE_USE_ENCRYPTION     0x80000000

// What the functions return: 0 is success, and otherwise
//   1 failed                  2 no memory               3 Windows made no semaphore or event
//   5 try again               6 bad argument              8 no trace socket           9 the last trace is too recent
//   0xa no socket             0xb the address is in use, or there is such a connection already
//   0xc host not found        0xd too many connections    0xe not connected           0xf the send buffer is full
//   0x10 too many messages not acknowledged               0x11 closed on this side    0x12 closed on the other side
//   0x13 the message is too large
// The validate functions: 1 the packet is to be left out, 2 it is a bad one, which drops the connection.

// Sizes and limits. AF_COMPORT is the library's own word (its log says "AF_COMPORT %u"); the others are ours.
#define AF_COMPORT                    0x45     // the address family of the serial line, 'E'
#define IP_UDP_HEADER_SIZE            0x1c     // what IP and UDP put in front of a packet
#define RDP_PART_SIZE                 0x200    // a reliable message with more data goes out in parts, all but the last of this size
#define RDP_RECEIVE_SIZE              0x218    // how many bytes are read for one packet
#define RDP_MAX_STREAMS               20       // how many streams a connection has
#define RDP_WINDOW                    0x78     // 120: a reliable message waits when its number is so far or further ahead of tx_acked_thru

// ------------------------------------------------------------------------------------------------------------------------------------------
// Types

typedef struct rdp_t rdp_t;
typedef struct connection_t connection_t;
typedef struct msg_arrival_t msg_arrival_t;
typedef struct trace_probe_t trace_probe_t;
typedef struct uevent_t uevent_t;

typedef int (__cdecl *keycmp_f)(void*, void*);   // compares two keys: below 0, 0 or above 0
typedef void (__cdecl *uthread_f)(void*);
typedef CRITICAL_SECTION umutex_t;               // 0x18 bytes

// A list. The link sits inside the item, at the list's link_offset, and the item's key at key_offset.
struct rdp_link_t {                                           // 0x8 bytes
    rdp_link_t* next;                                         // +0x00
    rdp_link_t* prev;                                         // +0x04
};

struct list_t {                                               // 0x18 bytes
    rdp_link_t* head;                                         // +0x00
    rdp_link_t* tail;                                         // +0x04
    unsigned int link_offset;                                 // +0x08  where an item's link is
    unsigned int key_offset;                                  // +0x0C  where an item's key is
    unsigned int size;                                        // +0x10  how many items
    keycmp_f keycmp;                                          // +0x14  list_insert's order; 0 for a list that isn't sorted
};

// A heap: the item with the smallest key is on top.
struct qlink {                                                // 0xC bytes: an item's place in the heap
    unsigned int index;                                       // +0x00  its slot in pqueue_t::array
    void* item;                                               // +0x04
    void* key;                                                // +0x08
};

struct pqueue_t {                                             // 0x14 bytes
    qlink** array;                                            // +0x00
    unsigned int next_element;                                // +0x04  how many slots are in use
    unsigned int array_size;                                  // +0x08  how many there are
    unsigned int grow_size;                                   // +0x0C  how many are added when the array is full
    keycmp_f keycmp;                                          // +0x10
};

struct usemaphore_t {                                         // 0x4 bytes
    void* semid;                                              // +0x00  the semaphore's handle
};

struct uevent_t {                                             // 0x4 bytes
    void* event;                                              // +0x00  the event's handle
};

struct uthread_t {                                            // 0x10 bytes
    void* handle;                                             // +0x00
    unsigned int id;                                          // +0x04
    uthread_f proc;                                           // +0x08  what the thread runs
    void* data;                                               // +0x0C  and what proc is given
};

struct timeout_data {                                         // 0x8 bytes: when something is due
    unsigned int infinite;                                    // +0x00  1: never
    unsigned int time;                                        // +0x04
};

struct eventq_t {                                             // 0x2C bytes: the connections, the one whose cn_event_time comes first on top
    pqueue_t q;                                               // +0x00
    umutex_t lock;                                            // +0x14
};

// The store of message buffers: four pools, each with blocks of one size. A block that is too large for them comes from malloc.
struct fast_malloc_pool_t {                                   // 0x3C bytes
    unsigned int raw_size;                                    // +0x00  a block's bytes
    unsigned int avail_size;                                  // +0x04  the same without its fast_malloc_block_header_t
    unsigned int chunks;                                      // +0x08  how many blocks the pool has, free or in use
    list_t list;                                              // +0x0C  the free ones
    umutex_t lock;                                            // +0x24
};

struct fast_malloc_block_header_t {                           // 0x8 bytes, right before each pointer fast_malloc returns
    unsigned int pool;                                        // +0x00  the pool's number; 4: the block came from malloc
    unsigned int size;                                        // +0x04  the room in a block of this pool; for a block from malloc the size asked for
};

// The addresses Winsock has no type for in winsock.h. The family tells which kind a sockaddr is.
struct sockaddr_ipx {                                         // 0xE bytes
    short sa_family;                                          // +0x00  6, AF_IPX
    unsigned char sa_netnum[4];                               // +0x02
    unsigned char sa_nodenum[6];                              // +0x06
    unsigned short sa_socket;                                 // +0x0C
};

struct sockaddr_com {                                         // 0x10 bytes: the serial line's
    short scom_family;                                        // +0x00  AF_COMPORT
    short scom_port;                                          // +0x02  the local_port of the serial_t on the other side
    char scom_zero[12];                                       // +0x04
};

struct iov_t {                                                // 0x8 bytes: one piece of what is to be sent
    void* data;                                               // +0x00
    unsigned int size;                                        // +0x04
};

struct bitarray_t {                                           // 0x84 bytes: 0x400 bits; bit 0 is the first byte's highest
    unsigned char bits[0x80];                                 // +0x00
    unsigned int high_byte;                                   // +0x80  always 0; bitarray_copy reads on into it at the end of bits
};

struct bandwidth_t {                                          // 0x10 bytes: how much has been sent that the line can't have carried yet
    unsigned int queue_size;                                  // +0x00  those bytes, as of queue_time
    unsigned int queue_time;                                  // +0x04
    unsigned int bandwidth;                                   // +0x08  the line's bytes per second, taken to be 3000
    unsigned int Unknown0C;                                   // +0x0C  no code of this DLL touches it
};

struct rt_sample_t {                                          // 0x4 bytes
    unsigned short time_rt;                                   // +0x00  how long an acknowledgment took
    unsigned short weight;                                    // +0x02  0x3ff divided by how often the message was sent
};

struct timeout_t {                                            // 0x120 bytes: the last 64 round-trip times
    rt_sample_t sample[64];                                   // +0x00
    unsigned int oldest_sample;                               // +0x100 the one that the next time replaces
    unsigned __int64 sum_weighted_squares;                    // +0x108
    unsigned int sum_weighted_times;                          // +0x110
    unsigned short sum_weight;                                // +0x114
    unsigned short weighted_avg;                              // +0x116
    unsigned short std_deviation;                             // +0x118
};

struct trace_probe_t {                                        // 0x10 bytes: one packet of a traceroute and what came back
    unsigned int time_sent;                                   // +0x00
    unsigned int reply_time;                                  // +0x04  how long the answer took
    unsigned int icmp_from;                                   // +0x08  the address it came from
    unsigned char ttl;                                        // +0x0C
    unsigned char icmp_type;                                  // +0x0D
    unsigned char icmp_code;                                  // +0x0E
};

// Messages
struct rdp_header_t {                                         // 0x18 bytes: a packet's header, taken apart
    unsigned short options;                                   // +0x00  RDP_FLAG_
    unsigned short seqnum;                                    // +0x02  counts packets
    unsigned short* ack;                                      // +0x04  the ack's number and mask in the packet, still in network order
    unsigned short msgid;                                     // +0x08  counts reliable messages
    unsigned short fragid;                                    // +0x0A  the same for all parts of a message
    unsigned short frag_number;                               // +0x0C
    unsigned short frag_total;                                // +0x0E
    unsigned char stream;                                     // +0x10
    unsigned char stream_seqnum;                              // +0x11  counts the stream's reliable messages
    unsigned short header_size;                               // +0x12
    unsigned short data_size;                                 // +0x14
};

// A message that came in, or is still coming in, in parts of 0x200 bytes
struct msg_arrival_t {                                        // 0x34 bytes, then the data
    rdp_link_t rxq_link;                                      // +0x00
    connection_t* sender;                                     // +0x08
    unsigned short options;                                   // +0x0C  RDP_FLAG_; 0xffff: it belongs to no connection
    unsigned short seqnum;                                    // +0x0E
    unsigned short msgid;                                     // +0x10
    unsigned short fragid;                                    // +0x12
    unsigned short frag_total;                                // +0x14
    unsigned char stream;                                     // +0x16
    unsigned char stream_seqnum;                              // +0x17
    unsigned short fragments_collected;                       // +0x18
    unsigned int size;                                        // +0x1C  of the data
    unsigned int enqueue_time;                                // +0x20  set to 0 and never read
    sockaddr from;                                            // +0x24  only set when it belongs to no connection
};

struct msg_outgoing_t {                                       // 0x28 bytes, then the message as it goes on the wire
    rdp_link_t txq_link;                                      // +0x00
    unsigned int time_first_sent;                             // +0x08
    unsigned int time_last_sent;                              // +0x0C
    unsigned short options;                                   // +0x10  RDP_FLAG_
    unsigned short msgid;                                     // +0x12
    unsigned short fragid;                                    // +0x14
    unsigned short frag_number;                               // +0x16
    unsigned short frag_total;                                // +0x18
    unsigned char stream;                                     // +0x1A
    unsigned char stream_seqnum;                              // +0x1B
    unsigned short attempts;                                  // +0x1C  how often it was sent
    unsigned int size;                                        // +0x20  the bytes after this record
    unsigned int enqueue_time;                                // +0x24  set to 0 and never read
};

struct txq_t {                                                // 0x1C bytes: a queue of msg_outgoing_t
    list_t list;                                              // +0x00
    unsigned int queue_size;                                  // +0x18  the messages' bytes together
};

struct rxq_t {                                                // 0x18 bytes: a queue of msg_arrival_t
    list_t list;                                              // +0x00
};

// The counters: a connection's own, and those of all connections, at g_rdp_stat. This DLL only counts; it looks at none of them again
// but last_sendto_failed.
struct connection_stat {                                      // 0x10C bytes; best effort: not sent again when it gets lost
    unsigned int best_effort_packets_tx;                      // +0x00
    unsigned int best_effort_bytes_tx;                        // +0x04
    unsigned int guaranteed_packets_tx;                       // +0x08
    unsigned int guaranteed_bytes_tx;                         // +0x0C
    unsigned int guaranteed_packets_retx;                     // +0x10
    unsigned int guaranteed_bytes_retx;                       // +0x14
    unsigned int ack_only_packets_tx;                         // +0x18
    unsigned int ack_and_data_packets_tx;                     // +0x1C
    unsigned int best_effort_packets_rx;                      // +0x20
    unsigned int best_effort_bytes_rx;                        // +0x24
    unsigned int guaranteed_packets_rx;                       // +0x28
    unsigned int guaranteed_bytes_rx;                         // +0x2C
    unsigned int duplicate_packets_rx;                        // +0x30
    unsigned int duplicate_bytes_rx;                          // +0x34
    unsigned int header_bytes_rx;                             // +0x38
    unsigned int ack_only_packets_rx;                         // +0x3C
    unsigned int ack_and_data_packets_rx;                     // +0x40
    unsigned int messages_acked;                              // +0x44
    unsigned int duplicate_acks;                              // +0x48
    unsigned int bytes_in_duplicate_acks;                     // +0x4C
    unsigned int acks_for_unsent_messages;                    // +0x50
    unsigned int packets_rx_in_sequence;                      // +0x54
    unsigned int bytes_rx_in_sequence;                        // +0x58
    unsigned int packets_rx_out_of_sequence;                  // +0x5C
    unsigned int bytes_rx_out_of_sequence;                    // +0x60
    unsigned int discarded_bad_options;                       // +0x64
    unsigned int discarded_old_seqnum;                        // +0x68
    unsigned int discarded_dup_seqnum;                        // +0x6C
    unsigned int discarded_old_msgid;                         // +0x70
    unsigned int discarded_bad_fragment;                      // +0x74
    unsigned int discarded_bad_stream;                        // +0x78
    unsigned int discarded_too_short;                         // +0x7C
    unsigned int discarded_bad_fragment_size;                 // +0x80
    unsigned int discarded_bad_ack_header;                    // +0x84
    unsigned int discarded_bad_ackmask;                       // +0x88
    unsigned int discarded_mask_wo_ack;                       // +0x8C
    unsigned int discarded_old_ack;                           // +0x90
    unsigned int packets_updated_rtt;                         // +0x94
    unsigned int packets_updated_rtt_attempts;                // +0x98
    unsigned int icmp_unreachable[16];                        // +0x9C
    unsigned int icmp_source_quench;                          // +0xDC
    unsigned int icmp_ttl_expired[2];                         // +0xE0
    unsigned int icmp_parameter_problem[2];                   // +0xE8
    unsigned int icmp_unknown;                                // +0xF0
    unsigned int Unknown0F4[6];                               // +0xF4  only rx_init's memset reaches it; in the Mac client only a debug build counts here
};

struct rdp_stat {                                               // 0x880 bytes of 64-bit counters
    unsigned __int64 best_effort_packets_tx;                    // +0x00
    unsigned __int64 best_effort_bytes_tx;                      // +0x08
    unsigned __int64 guaranteed_packets_tx;                     // +0x10
    unsigned __int64 guaranteed_bytes_tx;                       // +0x18
    unsigned __int64 guaranteed_packets_retx;                   // +0x20
    unsigned __int64 guaranteed_bytes_retx;                     // +0x28
    unsigned __int64 ack_only_packets_tx;                       // +0x30
    unsigned __int64 ack_and_data_packets_tx;                   // +0x38
    unsigned __int64 best_effort_packets_rx;                    // +0x40
    unsigned __int64 best_effort_bytes_rx;                      // +0x48
    unsigned __int64 guaranteed_packets_rx;                     // +0x50
    unsigned __int64 guaranteed_bytes_rx;                       // +0x58
    unsigned __int64 duplicate_packets_rx;                      // +0x60
    unsigned __int64 duplicate_bytes_rx;                        // +0x68
    unsigned __int64 header_bytes_rx;                           // +0x70
    unsigned __int64 ack_only_packets_rx;                       // +0x78
    unsigned __int64 ack_and_data_packets_rx;                   // +0x80
    unsigned __int64 messages_acked;                            // +0x88
    unsigned __int64 duplicate_acks;                            // +0x90
    unsigned __int64 bytes_in_duplicate_acks;                   // +0x98
    unsigned __int64 acks_for_unsent_messages;                  // +0xA0
    unsigned __int64 packets_rx_in_sequence;                    // +0xA8
    unsigned __int64 bytes_rx_in_sequence;                      // +0xB0
    unsigned __int64 packets_rx_out_of_sequence;                // +0xB8
    unsigned __int64 bytes_rx_out_of_sequence;                  // +0xC0
    unsigned __int64 packets_received_after_close;              // +0xC8
    unsigned __int64 packets_received_after_disconnect;         // +0xD0
    unsigned __int64 discarded_bad_options;                     // +0xD8
    unsigned __int64 discarded_old_seqnum;                      // +0xE0
    unsigned __int64 discarded_dup_seqnum;                      // +0xE8
    unsigned __int64 discarded_old_msgid;                       // +0xF0
    unsigned __int64 discarded_bad_fragment;                    // +0xF8
    unsigned __int64 discarded_bad_stream;                      // +0x100
    unsigned __int64 discarded_too_short;                       // +0x108
    unsigned __int64 discarded_bad_fragment_size;               // +0x110
    unsigned __int64 discarded_bad_ack_header;                  // +0x118
    unsigned __int64 discarded_bad_ackmask;                     // +0x120
    unsigned __int64 discarded_old_ack;                         // +0x128
    unsigned __int64 discarded_mask_wo_ack;                     // +0x130
    unsigned __int64 discarded_invalid_localhost;               // +0x138
    unsigned __int64 discarded_bad_size;                        // +0x140
    unsigned __int64 discarded_bad_crc;                         // +0x148
    unsigned __int64 connection_requests;                       // +0x150
    unsigned __int64 connection_accepts;                        // +0x158
    unsigned __int64 connection_accept_failures;                // +0x160  (our name) a packet asked for a connection that couldn't be made
    unsigned __int64 bad_connection_attempts;                   // +0x168
    unsigned __int64 packets_without_connection;                // +0x170
    unsigned __int64 connections_established;                   // +0x178
    unsigned __int64 connections_closed;                        // +0x180  never touched
    unsigned __int64 connections_dropped;                       // +0x188  never touched
    unsigned __int64 embryonic_connections_dropped;             // +0x190
    unsigned __int64 packets_updated_rtt;                       // +0x198
    unsigned __int64 packets_updated_rtt_attempts;              // +0x1A0
    unsigned __int64 retx_timeouts;                             // +0x1A8
    unsigned __int64 connections_dropped_hacker;                // +0x1B0
    unsigned __int64 connections_dropped_rst;                   // +0x1B8
    unsigned __int64 connections_dropped_no_response;           // +0x1C0
    unsigned __int64 connections_dropped_msg_age;               // +0x1C8
    unsigned __int64 connections_dropped_unreachable[16];       // +0x1D0
    unsigned __int64 connections_dropped_source_quench;         // +0x250
    unsigned __int64 connections_dropped_ttl_expired[2];        // +0x258
    unsigned __int64 connections_dropped_parameter_problem[2];  // +0x268
    unsigned __int64 connections_dropped_icmp_unknown;          // +0x278
    unsigned __int64 icmp_received_with_connection;             // +0x280  never touched
    unsigned __int64 icmp_received_without_connection;          // +0x288  never touched
    unsigned __int64 icmp_unreachable[16];                      // +0x290
    unsigned __int64 icmp_source_quench;                        // +0x310
    unsigned __int64 icmp_ttl_expired[2];                       // +0x318
    unsigned __int64 icmp_parameter_problem[2];                 // +0x328
    unsigned __int64 icmp_unknown;                              // +0x338
    unsigned __int64 sendto_calls;                              // +0x340
    unsigned __int64 sendto_failures;                           // +0x348
    unsigned __int64 sendto_consecutive_failures;               // +0x350
    unsigned __int64 last_sendto_failed;                        // +0x358
    unsigned __int64 sendto_errno[152];                         // +0x360  never touched
    unsigned __int64 sendto_errno_big;                          // +0x820  never touched
    unsigned __int64 sendto_errno_big_last;                     // +0x828  never touched
    unsigned __int64 Unknown830[6];                             // +0x830  never touched; in the Mac client only a debug build counts here
    unsigned __int64 shipping_tx;                               // +0x860
    unsigned __int64 shipping_tx_useless;                       // +0x868
    unsigned __int64 shipping_tx_not_ready;                     // +0x870
    unsigned __int64 Unknown878;                                // +0x878  never touched, and no other build shows what it counts
};

// A connection. cn_ is the connection itself, rx_ what comes in, tx_ what goes out, trace_ the traceroute.
struct connection_t {                                              // 0x740 bytes
    void* cn_app_ptr[3];                                           // +0x00  for the program that uses the library; this DLL only sets them to 0
    rdp_t* cn_rdp;                                                 // +0x0C
    rdp_link_t cn_addr_map_link;                                   // +0x10  its link in the connection table
    unsigned int cn_ref_count;                                     // +0x18
    qlink cn_event_queue_link;                                     // +0x1C  its place in rdp_t::conn_eventq
    timeout_data cn_event_time;                                    // +0x28
    int cn_event_type;                                             // +0x30  CONNECTION_EVENT_
    umutex_t cn_lock;                                              // +0x34
    unsigned int cn_closed;                                        // +0x4C
    unsigned int cn_delete_time;                                   // +0x50  when a closed connection goes away
    unsigned int cn_accepted;                                      // +0x54  1: rdp_connect made it; never read
    unsigned int cn_abort;                                         // +0x58  not 0: drop its packets; nothing sets it
    unsigned int cn_flags;                                         // +0x5C  RDP_CONNECTION_FEATURE_
    connection_stat stat;                                          // +0x60
    unsigned char rx_icmp_type;                                    // +0x16C the last ICMP error about it
    unsigned char rx_icmp_code;                                    // +0x16D
    unsigned int rx_icmp_time;                                     // +0x170
    unsigned int rx_icmp_received;                                 // +0x174 how many there were
    unsigned int rx_icmp_from;                                     // +0x178 who sent the last one; never read
    unsigned short rx_received_all_thru;                           // +0x17C every message up to this one has come
    unsigned short rx_highest_received;                            // +0x17E
    bitarray_t rx_others_received;                                 // +0x180 which of the messages after rx_received_all_thru have come
    unsigned short rx_msgid_count;                                 // +0x204 the messages that came since the last ack: how many,
    unsigned short rx_msgid_lo;                                    // +0x206 the lowest number
    unsigned short rx_msgid_hi;                                    // +0x208 and the highest
    unsigned int rx_time_last_arrival;                             // +0x20C
    unsigned int rx_time_last_msgid_arrival;                       // +0x210 never read
    list_t rx_reassembly_pool;                                     // +0x214 messages of which only some parts have come
    unsigned short rx_best_effort_stream_seqnum_reset;             // +0x22C where the numbers below were last moved up to
    unsigned short rx_best_effort_stream_seqnum[RDP_MAX_STREAMS];  // +0x22E for each stream, the lowest packet number it still takes
    unsigned char rx_guaranteed_stream_seqnum[RDP_MAX_STREAMS];    // +0x256 for each stream, the reliable message that is next
    list_t rx_sequencer[RDP_MAX_STREAMS];                          // +0x26C for each stream, those that came too early
    unsigned short rx_syn_recvd;                                   // +0x44C
    unsigned short rx_syn_msgid;                                   // +0x44E
    unsigned short rx_fin_recvd;                                   // +0x450
    unsigned short rx_fin_msgid;                                   // +0x452
    msg_arrival_t* rx_fin_storage;                                 // +0x454 the last message, kept until all before it have come
    unsigned short rx_highest_seqnum_received;                     // +0x458
    unsigned __int64 rx_recent_seqnum_history;                     // +0x460 which of the 64 packets before that one have come
    trace_probe_t* rx_connect_trace;                               // +0x468 the first traceroute, kept when a second one starts
    unsigned int rx_connect_count;                                 // +0x46C how many probes it has; never read
    int rx_connect_clock;                                          // +0x470 its trace_clock; never read
    int tx_socket;                                                 // +0x474 -1 on the serial line
    sockaddr tx_remote_addr;                                       // +0x478 the other side, and the connection table's key
    unsigned short tx_acked_thru;                                  // +0x488 the other side has every message up to this one
    unsigned short tx_next_seqnum;                                 // +0x48A
    unsigned short tx_next_msgid;                                  // +0x48C
    unsigned short tx_next_fragid;                                 // +0x48E
    unsigned int tx_time_last_guaranteed_send;                     // +0x490
    bitarray_t tx_outstanding_packet_mask;                         // +0x494 which of the messages after tx_acked_thru aren't acknowledged
    txq_t tx_outstanding_packets;                                  // +0x518 sent, not acknowledged yet
    txq_t tx_virgin_packets;                                       // +0x534 not sent yet
    txq_t tx_delayed_packets;                                      // +0x550 too far ahead of tx_acked_thru to be sent
    bandwidth_t tx_bandwidth;                                      // +0x56C
    unsigned int tx_send_buffer_size;                              // +0x57C how many bytes the three queues may hold: 8000
    unsigned int tx_time_since_bandwidth_change;                   // +0x580 never read
    unsigned int tx_modem;                                         // +0x584 never read
    timeout_t tx_rt_tracker;                                       // +0x588
    unsigned char tx_guaranteed_stream_seqnum[RDP_MAX_STREAMS];    // +0x6A8 for each stream, the next reliable message's number
    unsigned int tx_syn_sent;                                      // +0x6BC
    unsigned int tx_syn_acked;                                     // +0x6C0
    unsigned short tx_syn_msgid;                                   // +0x6C4 never read
    unsigned int tx_fin_sent;                                      // +0x6C8
    unsigned int tx_fin_acked;                                     // +0x6CC
    unsigned short tx_fin_msgid;                                   // +0x6D0
    unsigned int tx_connected;                                     // +0x6D4 1 until tx_abort_connection
    unsigned int tx_stopped;                                       // +0x6D8 the other side takes nothing more
    unsigned int tx_disconnect_reason;                             // +0x6DC RDP_DISCONNECT_REASON_; never read
    unsigned int tx_enqueued_disconnect_msg;                       // +0x6E0 the program has been told
    unsigned int tx_max_message_age;                               // +0x6E4 how long a message may stay without acknowledgment
    unsigned int tx_max_service_outage;                            // +0x6E8 and how long nothing may come at all
    unsigned int tx_delayed_ack;                                   // +0x6EC an ack is due, at tx_ack_time
    unsigned int tx_ack_time;                                      // +0x6F0
    unsigned short tx_last_rt_time;                                // +0x6F4 never read
    uevent_t* tx_all_acked_event;                                  // +0x6F8 connection_close's: signaled when the other side has closed or the connection ends
    unsigned int* tx_all_acked;                                    // +0x6FC connection_close's status: 1 when the other side closed, 0 when it ended first
    sockaddr trace_remote_addr;                                    // +0x700 tx_remote_addr with the port's highest bit set
    int trace_socket;                                              // +0x710
    unsigned int trace_udp_ttl;                                    // +0x714 the socket's own TTL, put back after each probe
    trace_probe_t* trace_probes;                                   // +0x718 90 of them: 30 hops, three times
    unsigned int trace_en_route;                                   // +0x71C a probe is out
    unsigned int trace_time;                                       // +0x720 when it left, or its answer came
    unsigned int trace_start;                                      // +0x724
    int trace_clock;                                               // +0x728 time() at the start
    unsigned int trace_next_ttl;                                   // +0x72C
    unsigned int trace_max_ttl;                                    // +0x730 30, or how far away the other side has turned out to be
    unsigned int trace_pass;                                       // +0x734 3: done
    unsigned int trace_next_index;                                 // +0x738
};

// The connection table: the connections by the other side's address.
struct hashbin_t {                                            // 0x30 bytes
    umutex_t lock;                                            // +0x00
    list_t list;                                              // +0x18
};

struct connhash_t {                                           // 0x8 bytes
    unsigned short table_size;                                // +0x00  how many bins
    hashbin_t* table;                                         // +0x04
};

// The serial line
struct serial_rx_t {                                          // 0x14 bytes: what has been read from it, in a ring
    char* head;                                               // +0x00  the ring's memory
    unsigned int max_size;                                    // +0x04
    char* read_pos;                                           // +0x08
    char* write_pos;                                          // +0x0C
    unsigned int size;                                        // +0x10  the bytes waiting
};

// A frame for the serial line: s_sync_cookie, four words (source port, destination port, size, checksum), the data
struct serial_tx_buf_t {                                      // 0x24 bytes, then the frame
    rdp_link_t link;                                          // +0x00
    OVERLAPPED o;                                             // +0x08
    unsigned int write_size;                                  // +0x1C  the frame's bytes
    unsigned int start_time;                                  // +0x20  never read
};

struct tx_bufq_t {                                            // 0x1C bytes: the writes Windows hasn't finished
    list_t list;                                              // +0x00
    unsigned int bytes;                                       // +0x18
};

struct serial_stat_t {                                        // 0x40 bytes: counters nothing in this DLL reads
    unsigned int time_since_retire;                           // +0x00  this one and the next three are never touched
    unsigned int tx_operations;                               // +0x04
    unsigned int tx_bytes;                                    // +0x08
    unsigned int tx_age;                                      // +0x0C
    unsigned int bad_header_size;                             // +0x10
    unsigned int bad_checksum;                                // +0x14
    unsigned int wrong_rdp;                                   // +0x18  frames for another port
    unsigned int bytes_accepted;                              // +0x1C
    unsigned int bytes_discarded;                             // +0x20
    unsigned int incomplete_writes;                           // +0x24
    unsigned int complete_writes;                             // +0x28
    unsigned int instant_writes;                              // +0x2C  finished at once
    unsigned int failed_writes;                               // +0x30
    unsigned int fail_error;                                  // +0x34  the last one's error
    unsigned int partial_writes;                              // +0x38
    unsigned int try_again;                                   // +0x3C
};

struct serial_t {                                             // 0x98 bytes
    umutex_t lock;                                            // +0x00
    unsigned int time_next_recv;                              // +0x18
    void* file;                                               // +0x1C  the port's handle; -1, always here: nothing in this DLL opens one
    unsigned short local_port;                                // +0x20
    serial_rx_t serial_rx;                                    // +0x24
    tx_bufq_t tx_in_progress;                                 // +0x38
    serial_stat_t stats;                                      // +0x54
    int rx_state;                                             // +0x94  0: looking for s_sync_cookie, 1: a frame follows
};

// A domain: the sockets, their thread and the connections over them. The program has one, sisa_rdp.
struct rdp_t {                                                // 0x1D8 bytes
    unsigned int startup;                                     // +0x00  WSAStartup went well
    int udp_socket;                                           // +0x04  -1: none, as with the three below
    int icmp_socket;                                          // +0x08
    int trace_socket;                                         // +0x0C
    int ipx_socket;                                           // +0x10
    sockaddr_in local_udp_addr;                               // +0x14
    sockaddr_in trace_local_addr;                             // +0x24
    sockaddr_ipx local_ipx_addr;                              // +0x34
    unsigned int udp_socket_ttl;                              // +0x44  the trace socket's TTL when it was made
    unsigned int ipx_broadcast;                               // +0x48  the socket may broadcast; never read
    unsigned int udp_broadcast;                               // +0x4C  the same
    connhash_t addr_map;                                      // +0x50
    eventq_t conn_eventq;                                     // +0x58
    unsigned int wake_sent;                                   // +0x84  the thread has been sent a packet to wake it
    unsigned int app_is_waiting_for_exit;                     // +0x88  rdp_destroy waits for the thread and frees this record itself
    unsigned int io_thread_running;                           // +0x8C  0: the thread is to end
    uthread_t io_thread;                                      // +0x90
    usemaphore_t receive_semaphore;                           // +0xA0  signaled when message_rxq is no longer empty
    rxq_t message_rxq;                                        // +0xA4  messages from the thread
    umutex_t message_rxq_mutex;                               // +0xBC
    rxq_t external_rxq;                                       // +0xD4  those rdp_receive has taken over
    umutex_t external_rxq_mutex;                              // +0xEC
    unsigned int bytes_recvd;                                 // +0x104 since last_sample
    unsigned int duplicate_bytes_recvd;                       // +0x108
    unsigned int last_sample;                                 // +0x10C
    unsigned int bytes_per_second;                            // +0x110 never read
    unsigned int duplicate_bytes_per_second;                  // +0x114 never read
    unsigned int encrypt;                                     // +0x118 1: packets are encrypted, and carry a CRC too
    unsigned int crc;                                         // +0x11C 1: packets carry a CRC, also without encryption
    umutex_t open_count_mutex;                                // +0x120 (our name)
    unsigned int open_count;                                  // +0x138 (our name) the connections that aren't closed
    unsigned int open_count_max;                              // +0x13C (our name) no more than this; rdp_init sets 0xffffffff
    serial_t serial;                                          // +0x140
};

// ------------------------------------------------------------------------------------------------------------------------------------------
// Data

extern "C" fast_malloc_pool_t g_fast_malloc_pool[4];   // 0x102a6a20 (the Mac client's name): blocks of 0x48, 0x90, 0x120 and 0x248 bytes
extern "C" list_t g_malloc_memory;                     // 0x102a6b20 (the Mac client's name): what malloc gave, for the pools' blocks to be cut from
extern "C" int g_fast_malloc_ready;                    // 0x102a5cdc (the Mac client's name): the size fast_malloc_init was given; 0 while there is no store

extern "C" rdp_stat rdp_stat_struct;       // 0x102a61a0 (the Mac client's name): the counters of all connections
extern rdp_stat* g_rdp_stat;               // 0x1005aacc (the Mac client's name): points to them

extern int g_next_local_port;              // 0x10059c60 (the Mac client's name): the port the next rdp_create gives its serial line
extern "C" const char s_sync_cookie[18];   // 0x10051524 (the Mac client's name): "\n\rwho's yo daddy?", in front of every frame
extern "C" unsigned int s_last_retire;     // 0x102a5ce4 (eqgame's name): when a serial function last looked at the writes; never read

extern unsigned int rdp_crc_table[256];    // 0x10059e84 (the Mac client's name): CRC-32's table, polynomial 0xEDB88320
extern unsigned int SP1[64];               // 0x1005a284 (SP1 to SP8: the Mac client's names): rdp_cypher's DES tables, eight numbers wrong (rdplib_data4.cpp)
extern unsigned int SP2[64];               // 0x1005a384
extern unsigned int SP3[64];               // 0x1005a484
extern unsigned int SP4[64];               // 0x1005a584
extern unsigned int SP5[64];               // 0x1005a684
extern unsigned int SP6[64];               // 0x1005a784
extern unsigned int SP7[64];               // 0x1005a884
extern unsigned int SP8[64];               // 0x1005a984
extern char decode[];                      // 0x1005aa84 (the Mac client's name): rdp_decode's key
extern char encode[];                      // 0x1005aaa8 (the Mac client's name): rdp_encode's key

extern "C" char net_error_string[];        // 0x102a5ce8 (the Mac client's name): where net_strerror writes an error it has no name for
extern struct _iobuf* s_discard_log;       // 0x102a5ce0 (the Mac client's name): discard.log's FILE*, once it is open
extern "C" char discardLogTimeFormat[];    // 0x1005aad0 (our name): what discard_log_append puts in front of a line
extern "C" char discardLogFileName[];      // 0x1005aaf4 (our name): "discard.log"

// ------------------------------------------------------------------------------------------------------------------------------------------
// Functions

// The store of message buffers
void __cdecl fast_malloc_init(unsigned int bytes) throw();                                                                  // 0x10034830
void __cdecl fast_malloc_destroy(void) throw();                                                                             // 0x10034930
void* __cdecl fast_malloc(unsigned int size) throw();                                                                       // 0x10034990
char* __cdecl fast_malloc_raw(unsigned int poolIndex) throw();                                                              // 0x10034a00
void __cdecl fast_free(void* ptr) throw();                                                                                  // 0x10034b70

// Domains and what arrives in them
void __cdecl rdp_resort(connection_t* c, unsigned int wakeThread) throw();                                                  // 0x10034bc0
void __cdecl rdp_unlock(connection_t* c) throw();                                                                           // 0x10034cd0
void __cdecl rdp_enqueue_arrival(rdp_t* rdp, msg_arrival_t* arrival) throw();                                               // 0x10034d30
void __cdecl rdp_handle_complete_arrival(rdp_t* rdp, connection_t* c, msg_arrival_t* arrival) throw();                      // 0x10034db0
void __cdecl rdp_handle_connection_recv(rdp_t* rdp, connection_t* c, char* packet_data, int packet_size) throw();           // 0x10035030
unsigned int __cdecl rdp_handle_data_recv(rdp_t* rdp, char* packet_data, int packet_size,
                                          sockaddr* sender_addr) throw();                                                   // 0x10035280
void __cdecl rdp_handle_icmp_recv(rdp_t* rdp, char* packet_data, int packet_size, sockaddr_in* sender_addr) throw();        // 0x100357c0
void __cdecl rdp_destroy_internal(rdp_t* rdp) throw();                                                                      // 0x10035bc0
void __cdecl rdp_io_thread(void* data) throw();                                                                             // 0x10035d30
void __cdecl rdp_init(rdp_t* rdp) throw();                                                                                  // 0x10036440
unsigned int __cdecl rdp_create(rdp_t** out_rdp, unsigned short port, unsigned int connections,
                                unsigned int socket_flags) throw();                                                         // 0x10036540
void __cdecl rdp_destroy(rdp_t* rdp, int waitForExit) throw();                                                              // 0x10036a30
void __cdecl format_sockaddr(char* output, sockaddr* address) throw();                                                      // 0x10036b00
unsigned int __cdecl rdp_connection_create_internal(rdp_t* rdp, connection_t** connection_out, sockaddr* address,
                                                    unsigned int flags) throw();                                            // 0x10036bb0
unsigned int __cdecl rdp_connect(rdp_t* rdp, connection_t** connection_out, char* host, unsigned int port,
                                 unsigned int flags) throw();                                                               // 0x10036d60
void __cdecl rdp_connection_mark_for_delete(rdp_t* rdp, connection_t* c) throw();                                           // 0x10036ef0
msg_arrival_t* __cdecl rdp_receive(rdp_t* rdp, unsigned int timeout_ms) throw();                                            // 0x10036f10
unsigned int __cdecl rdp_serial_tx_ready(rdp_t* rdp) throw();                                                               // 0x100370a0
unsigned int __cdecl rdp_serial_get_time_empty(rdp_t* rdp) throw();                                                         // 0x100370c0

// Sending, and the traceroute
void __cdecl tx_init(connection_t* c, rdp_t* rdp, sockaddr* address) throw();                                               // 0x100370e0
void __cdecl tx_destroy(connection_t* c) throw();                                                                           // 0x100372f0
void __cdecl tx_handle_ack(connection_t* c, unsigned short sequence_number) throw();                                        // 0x100373b0
unsigned int __cdecl tx_validate_ack_arrival(connection_t* conn, rdp_header_t* packetHeader,
                                             unsigned int* headerDataSize) throw();                                         // 0x10037550
void __cdecl tx_record_ack_arrival(connection_t* c, rdp_header_t* header) throw();                                          // 0x10037890
void __cdecl tx_enqueue_outgoing(connection_t* c, msg_outgoing_t* packet) throw();                                          // 0x10037bc0
unsigned int __cdecl tx_send_fin(connection_t* conn) throw();                                                               // 0x10037e20
unsigned int __cdecl tx_send_alive(connection_t* conn) throw();                                                             // 0x10037ef0
unsigned int __cdecl trace_send(connection_t* c) throw();                                                                   // 0x10037fa0
unsigned int __cdecl connection_send(connection_t* c, const char* data, unsigned int len, unsigned int stream,
                                     unsigned int reliable) throw();                                                        // 0x100380f0
unsigned int __cdecl connection_sendv(connection_t* conn, iov_t* iov, unsigned int count, unsigned int stream,
                                      unsigned int reliable) throw();                                                       // 0x10038130
void __cdecl tx_get_event_time(connection_t* conn, timeout_data* event_time) throw();                                       // 0x10038580
void __cdecl tx_abort_connection(connection_t* conn, unsigned int reason) throw();                                          // 0x10038690
void __cdecl tx_received_stopped(connection_t* conn) throw();                                                               // 0x10038910
void __cdecl tx_set_delayed_ack(connection_t* conn) throw();                                                                // 0x100389e0
void __cdecl tx_tx(connection_t* c) throw();                                                                                // 0x10038a10
unsigned int __cdecl tx_send_packet(connection_t* conn, char* data, unsigned int size, unsigned short options) throw();     // 0x10038e50
unsigned int __cdecl trace_start(connection_t* conn) throw();                                                               // 0x100390a0

// Connections
void __cdecl connection_init(connection_t* c, rdp_t* rdp, sockaddr* address, unsigned int flags) throw();                   // 0x10039260
unsigned int __cdecl connection_create(connection_t* c) throw();                                                            // 0x100392d0
void __cdecl connection_destroy(connection_t* c) throw();                                                                   // 0x100392f0
void __cdecl connection_recalc_event_timeout(connection_t* c, timeout_data* due) throw();                                   // 0x10039310
unsigned int __cdecl connection_parse_and_validate_arrival(connection_t* c, unsigned short* packet, unsigned short size,
                                                           rdp_header_t* header) throw();                                   // 0x100394a0
void __cdecl connection_record_arrival(connection_t* c, rdp_header_t* header, unsigned int* is_duplicate) throw();          // 0x10039740
void __cdecl connection_handle_icmp(connection_t* connection, unsigned char packet_type, unsigned char packet_subtype,
                                    unsigned char is_trace, unsigned char sequence_number,
                                    sockaddr_in* sender_addr) throw();                                                      // 0x10039950
void __cdecl connection_event_process(connection_t* c, unsigned int curTime, timeout_data* due) throw();                    // 0x10039bc0
unsigned int __cdecl connection_close(connection_t* c, unsigned int timeout_ms, unsigned int* status,
                                      uevent_t* event) throw();                                                             // 0x10039c30
unsigned int __cdecl connection_linger_expired(connection_t* c) throw();                                                    // 0x10039de0
unsigned int __cdecl connection_connected(connection_t* c) throw();                                                         // 0x10039e10

// Messages that came in
void __cdecl msg_arrival_init(msg_arrival_t* msg, unsigned short fragid) throw();                                           // 0x10039e20
unsigned int __cdecl msg_arrival_assemble(msg_arrival_t* msg, connection_t* c, rdp_header_t* header, char* data) throw();   // 0x10039e40
void __cdecl msg_arrival_init_disconnect_msg(msg_arrival_t* msg, connection_t* c) throw();                                  // 0x10039ef0
unsigned int __cdecl msg_arrival_validate_fragment_arrival(msg_arrival_t* msg, rdp_header_t* packet_header) throw();        // 0x10039f10
char* __cdecl msg_arrival_get_data(const msg_arrival_t* msg) throw();                                                       // 0x10039f50
connection_t* __cdecl msg_arrival_get_sender(const msg_arrival_t* msg) throw();                                             // 0x10039f70

// Lists
void __cdecl list_destroy(list_t* list) throw();                                                                            // 0x10033960  an empty function
void __cdecl list_init(list_t* list, unsigned int link_offset, unsigned int key_offset, keycmp_f keycmp) throw();           // 0x10039f80
void __cdecl list_add_head(list_t* list, void* item) throw();                                                               // 0x10039fb0
void __cdecl list_add_tail(list_t* list, void* item) throw();                                                               // 0x1003a000
void __cdecl list_insert(list_t* list, void* item) throw();                                                                 // 0x1003a050
void* __cdecl list_find_link_by_key(list_t* list, void* key) throw();                                                       // 0x1003a1a0
void* __cdecl list_peek_head(list_t* list) throw();                                                                         // 0x1003a200  the first item, or 0
void* __cdecl list_remove_head(list_t* list) throw();                                                                       // 0x1003a210
void* __cdecl list_remove_by_link(list_t* list, void* item) throw();                                                        // 0x1003a250

// Heaps
unsigned int __cdecl pqueue_create(pqueue_t* heap, unsigned int grow_size, keycmp_f keycmp) throw();                        // 0x1003a2e0
void __cdecl pqueue_destroy(pqueue_t* heap) throw();                                                                        // 0x1003a320
unsigned int __cdecl pqueue_insert(pqueue_t* heap, qlink* newElement) throw();                                              // 0x1003a340
void* __cdecl pqueue_remove_by_link(pqueue_t* heap, qlink* link) throw();                                                   // 0x1003a3f0
void __cdecl pqueue_siftdown(pqueue_t* heap, unsigned int startIndex) throw();                                              // 0x1003a480
void __cdecl pqueue_resort_by_link(pqueue_t* heap, qlink* link) throw();                                                    // 0x1003a560
void* __cdecl pqueue_remove_head(pqueue_t* heap) throw();                                                                   // 0x1003a5d0
void* __cdecl pqueue_peek_head(pqueue_t* heap) throw();                                                                     // 0x1003a610

// The connection table
void __cdecl connhash_init(connhash_t* hashTable) throw();                                                                  // 0x1003a630
int __cdecl sockaddr_cmp(void* first_key, void* second_key) throw();                                                        // 0x1003a650
unsigned int __cdecl connhash_create(connhash_t* hashTable, unsigned short bucketSizeExponent) throw();                     // 0x1003a6b0
void __cdecl connhash_destroy(connhash_t* hashTable) throw();                                                               // 0x1003a760
connection_t* __cdecl connhash_lock(connhash_t* hashTable, void* key) throw();                                              // 0x1003a7c0
void __cdecl connhash_insert(connhash_t* hashTable, connection_t* conn) throw();                                            // 0x1003a850
connection_t* __cdecl connhash_subref(connhash_t* hashTable, connection_t* c) throw();                                      // 0x1003a8e0

// Semaphores
void __cdecl usemaphore_destroy(usemaphore_t* sem) throw();                                                                 // 0x1003a970
unsigned int __cdecl usemaphore_create(usemaphore_t* sem) throw();                                                          // 0x1003a990
unsigned int __cdecl usemaphore_decrement(usemaphore_t* sem, unsigned int timeout) throw();                                 // 0x1003a9c0
void __cdecl usemaphore_increment(usemaphore_t* sem) throw();                                                               // 0x1003a9f0

// Receiving
void __cdecl rx_init(connection_t* c) throw();                                                                              // 0x1003aa10
unsigned int __cdecl rx_create(connection_t* c) throw();                                                                    // 0x1003ab40
unsigned int __cdecl tx_create(connection_t* c) throw();                                                                    // 0x1003ab40  the same code
void __cdecl rx_destroy(connection_t* c) throw();                                                                           // 0x1003ab50
void __cdecl rx_flush_input_buffers(connection_t* c) throw();                                                               // 0x1003ac20
void __cdecl rx_record_packet_arrival(connection_t* c) throw();                                                             // 0x1003aca0
void __cdecl rx_record_seqnum_arrival(connection_t* c, rdp_header_t* header) throw();                                       // 0x1003acb0
unsigned int __cdecl rx_validate_seqnum_arrival(connection_t* c, unsigned short seqnum) throw();                            // 0x1003ae80
unsigned int __cdecl rx_validate_msgid_arrival(connection_t* c, rdp_header_t* header) throw();                              // 0x1003af50
unsigned int __cdecl rx_validate_fragment_arrival(connection_t* c, rdp_header_t* header) throw();                           // 0x1003b050
unsigned int __cdecl rx_validate_stream_arrival(connection_t* c, rdp_header_t* header) throw();                             // 0x1003b1d0
unsigned int __cdecl rx_record_msgid_arrival(connection_t* c, unsigned short msgid) throw();                                // 0x1003b250
unsigned int __cdecl rx_append_ack(connection_t* conn, unsigned short* ack_out, unsigned short* pflags) throw();            // 0x1003b380
void __cdecl rx_sort_into_sequence(connection_t* c, msg_arrival_t* message) throw();                                        // 0x1003b490
msg_arrival_t* __cdecl rx_get_next_in_sequence(connection_t* c, unsigned char stream) throw();                              // 0x1003b4c0
unsigned int __cdecl rx_in_sequence(connection_t* c, msg_arrival_t* message) throw();                                       // 0x1003b520
msg_arrival_t* __cdecl rx_assemble(connection_t* c, rdp_header_t* header, char* packet_data) throw();                       // 0x1003b550
msg_arrival_t* __cdecl rx_load_fin_arrival(connection_t* c) throw();                                                        // 0x1003b610
void __cdecl rx_save_fin_arrival(connection_t* c, msg_arrival_t* message) throw();                                          // 0x1003b630

// CRC and encryption
unsigned int __cdecl rdp_crc(unsigned int initial_value, const char* data, unsigned int length) throw();                    // 0x1003b660
void __cdecl rdp_cypher(unsigned int* blockData, unsigned int* keyData) throw();                                            // 0x1003b7a0
void __cdecl rdp_encode(void* data, int blockCount) throw();                                                                // 0x1003b910
void __cdecl rdp_decode(void* data, int blockCount) throw();                                                                // 0x1003b960

// The socket, the clock and the log
unsigned int __cdecl usend(int socket, iov_t* iov, unsigned int count, const sockaddr* to, unsigned int useEncryption,
                           unsigned int useCrc) throw();                                                                    // 0x1003b9b0
unsigned int __cdecl time_get_ms(void) throw();                                                                             // 0x1003bad0
void __cdecl sleep_ms(unsigned int ms) throw();                                                                             // 0x1003bae0
void __cdecl discard_log_append(char* format_string, ...) throw();                                                          // 0x1003baf0

// The serial line
void __cdecl serial_init(serial_t* serial) throw();                                                                         // 0x1003bbc0
unsigned int __cdecl serial_create(serial_t* serial, unsigned short port) throw();                                          // 0x1003bc10
void __cdecl serial_destroy(serial_t* serial) throw();                                                                      // 0x1003bd40
int __cdecl serial_recv_from(serial_t* serial, char* packetBuffer, unsigned int maxBufferSize,
                             sockaddr_com* senderAddr) throw();                                                             // 0x1003be30
unsigned int __cdecl serial_tx_write(serial_t* serial, serial_tx_buf_t* buf) throw();                                       // 0x1003c130
unsigned int __cdecl serial_send(serial_t* serial, iov_t* iov, unsigned int count, sockaddr_com* to) throw();               // 0x1003c220
void __cdecl serial_set_time_next_recv(serial_t* serial, unsigned int time) throw();                                        // 0x1003c4b0
unsigned int __cdecl serial_get_time_next_recv(serial_t* serial) throw();                                                   // 0x1003c4d0
unsigned int __cdecl serial_tx_ready(serial_t* serial) throw();                                                             // 0x1003c4f0
unsigned int __cdecl serial_get_time_empty(serial_t* serial) throw();                                                       // 0x1003c520

// Threads, the event queue and Winsock errors
unsigned int __cdecl uthread_wait_exit_code(uthread_t* thread, unsigned int* exitCode) throw();                             // 0x1003c580
void __cdecl uthread_init(uthread_t* thread) throw();                                                                       // 0x1003c5e0
unsigned int __stdcall start_routine(void* thread) throw();                                                                 // 0x1003c5f0
unsigned int __cdecl uthread_create(uthread_t* thread, uthread_f threadFunction, void* data) throw();                       // 0x1003c610
unsigned int __cdecl eventq_create(eventq_t* eventq, unsigned int size) throw();                                            // 0x1003c660
int __cdecl ascending_timeout_data_cmp(void* first, void* second) throw();                                                  // 0x1003c690
timeval* __cdecl eventq_get_event_timeout(eventq_t* eventq, timeval* timeout) throw();                                      // 0x1003c6d0
char* __cdecl net_strerror(unsigned int errorCode) throw();                                                                 // 0x1003c740
unsigned int __cdecl disable_blocking(int socket_handle) throw();                                                           // 0x1003cab0
void __cdecl uevent_signal(uevent_t* event) throw();                                                                        // 0x1003cae0

// Round-trip times and the line's speed
void __cdecl timeout_init(timeout_t* timeout, unsigned int rtt, unsigned short) throw();                                    // 0x1003caf0
void __cdecl timeout_add_sample(timeout_t* timeout, unsigned int rtt, unsigned short weight_div) throw();                   // 0x1003cb60
void __cdecl bandwidth_init(bandwidth_t* bandwidth) throw();                                                                // 0x1003ccf0
void __cdecl bandwidth_enqueue_bytes(bandwidth_t* bandwidth, unsigned int bytesToAdd) throw();                              // 0x1003cd10
unsigned int __cdecl bandwidth_get_queue_size(bandwidth_t* bandwidth) throw();                                              // 0x1003cd90
unsigned int __cdecl bandwidth_get_time_empty(bandwidth_t* bandwidth) throw();                                              // 0x1003ce10

// Bit arrays
void __cdecl bitarray_clear(bitarray_t* bitarray) throw();                                                                  // 0x1003ce30
void __cdecl bitarray_copy(bitarray_t* bitarray, unsigned char* dest, unsigned int bitOffset,
                           unsigned int byteCount) throw();                                                                 // 0x1003ce50
unsigned char __cdecl bitarray_setbit(bitarray_t* bitarray, unsigned int bit_index) throw();                                // 0x1003cf10
unsigned char __cdecl bitarray_clearbit(bitarray_t* bitarray, unsigned int bit_index) throw();                              // 0x1003cf50
unsigned char __cdecl getbit(unsigned char* bits, unsigned int bit_index) throw();                                          // 0x1003cf90

// Message queues
msg_outgoing_t* __cdecl txq_remove_msgid(txq_t* queue, unsigned short msgid) throw();                                       // 0x1003cfb0
void __cdecl msg_outgoing_init(msg_outgoing_t* msg) throw();                                                                // 0x1003d010
unsigned int __cdecl rxq_flush_all_messages(rxq_t* rxq, connection_t* c) throw();                                           // 0x1003d0d0

// Keys to compare
int __cdecl uint16_cmp(void* first, void* second) throw();                                                                  // 0x1003d120
int __cdecl uint8_cmp(void* first, void* second) throw();                                                                   // 0x1003d150

// The serial line's ring
void __cdecl serial_rx_init(serial_rx_t* serial_rx) throw();                                                                // 0x1003d170
unsigned int __cdecl serial_rx_create(serial_rx_t* serial_rx, unsigned int bufferSize) throw();                             // 0x1003d190
void __cdecl serial_rx_fill(serial_rx_t* serial_rx, void* file) throw();                                                    // 0x1003d1d0
void __cdecl serial_rx_read(serial_rx_t* serial_rx, void* dest, unsigned int bytesToRead) throw();                          // 0x1003d2a0
void __cdecl serial_rx_peek(serial_rx_t* serial_rx, void* dest, unsigned int bytesToRead) throw();                          // 0x1003d330

#endif
