// rdplib.h -- the rdplib module's declarations. One declaration per rdplib function, in
// address order, each with its address; the definers and every caller include this header (one
// header per module; #30: C++ linkage). Names: the original rdplib names -- eqmac.exe's rdplib symbols and debug
// stabs, rdp-main2 for its statics. Parameter types are the definers' own; Windows
// typedefs are spelled as their base types (HANDLE = void*, DWORD = unsigned long, CRITICAL_SECTION =
// _RTL_CRITICAL_SECTION) so this header needs no <windows.h>. The local types are the definers' own structs.
// Every declaration is throw(): rdplib is C code the original called as C, and /GX assumes extern "C" functions do not
// throw -- without throw() a C++ declaration makes callers with destructors build a different frame (0x0053b9cf).
#ifndef RDPLIB_H
#define RDPLIB_H

struct _RTL_CRITICAL_SECTION;
struct timeval;

// The rdplib structs. Names are the library's own, from Mac's
// symbols and the rdp-main2 hint, on rows our code confirms (a socket call, a counter beside the event it counts, a size,
// a loop); the few rows our code never touches say so. Sizes are the ones our code allocates (rdp_t 0x1AC, connection_t
// 0x9E8, ...). No <windows.h> here: addresses are addr16 and locks are umutex_t (24 bytes, a CRITICAL_SECTION's size).
// Adding or removing types in this header renumbers the compiler's $T names in every file that includes it; rdp_io_thread's
// SEH scope table is placed by its $T name, which src/link_facts/scope_tables.txt records, so update that line with any type
// change here or in rdp_io_thread's own file -- even dropping a cast there to a declared type moved it ($T2017 ->
// $T2679 over six steps); without the update the build is 0 of 4.
struct rdp_t;
struct connection_t;

typedef int (__cdecl *keycmp_f)(void*, void*);
typedef void (__cdecl *uthread_f)(void*);

struct addr16 {   // 0x10 bytes: a socket address (sockaddr_in, or the IPX / serial forms below), copied as four ints
    int a;                                                    // +0x00
    int b;                                                    // +0x04
    int c;                                                    // +0x08
    int d;                                                    // +0x0C
};

struct sockaddr_ipx {   // 0xE bytes
    short sa_family;                                          // +0x00  6
    unsigned char sa_netnum[4];                               // +0x02
    unsigned char sa_nodenum[6];                              // +0x06
    unsigned short sa_socket;                                 // +0x0C
};

struct sockaddr_com {   // 0x10 bytes: the serial address
    short scom_family;                                        // +0x00  0x45
    short scom_port;                                          // +0x02
    char scom_zero[12];                                       // +0x04
};

struct umutex_t {   // 0x18 bytes: a CRITICAL_SECTION (Enter / LeaveCriticalSection take its address)
    char cs[0x18];                                            // +0x00
};

struct rdp_link_t {   // 0x10 bytes: a list_t link
    rdp_link_t* next;                                         // +0x00
    rdp_link_t* prev;                                         // +0x04
    void* item;                                               // +0x08
    void* key;                                                // +0x0C
};

struct list_t {   // 0x14 bytes
    rdp_link_t* head;                                         // +0x00
    rdp_link_t* tail;                                         // +0x04
    unsigned int size;                                        // +0x08
    keycmp_f keycmp;                                          // +0x0C  list_insert's order
    unsigned int sorted;                                      // +0x10
};

struct qlink {   // 0xC bytes: a pqueue_t entry's link
    unsigned int index;                                       // +0x00  its slot in pqueue_t::array
    void* item;                                               // +0x04
    void* key;                                                // +0x08
};

struct pqueue_t {   // 0x14 bytes: a heap of qlinks
    qlink** array;                                            // +0x00
    unsigned int next_element;                                // +0x04
    unsigned int array_size;                                  // +0x08
    unsigned int grow_size;                                   // +0x0C
    keycmp_f keycmp;                                          // +0x10
};

struct hashbin_t {   // 0x2C bytes
    umutex_t lock;                                            // +0x00
    list_t list;                                              // +0x18
};

struct connhash_t {   // 0x8 bytes
    unsigned short table_size;                                // +0x00
    hashbin_t* table;                                         // +0x04
};

struct eventq_t {   // 0x2C bytes
    pqueue_t q;                                               // +0x00
    umutex_t lock;                                            // +0x14
};

struct rxq_t {   // 0x14 bytes
    list_t list;                                              // +0x00
};

struct sequencer_t {   // 0x14 bytes
    list_t list;                                              // +0x00
};

struct arrival_fragid_t {   // 0x14 bytes
    list_t list;                                              // +0x00
};

struct txq_t {   // 0x18 bytes
    list_t list;                                              // +0x00
    unsigned int queue_size;                                  // +0x14
};

struct tx_bufq_t {   // 0x18 bytes
    list_t list;                                              // +0x00
    unsigned int bytes;                                       // +0x14
};

struct timeout_data {   // 0x8 bytes: an event time
    unsigned int infinite;                                    // +0x00
    unsigned int time;                                        // +0x04
};

struct rt_sample_t {   // 0x4 bytes
    unsigned short time_rt;                                   // +0x00
    unsigned short weight;                                    // +0x02
};

struct timeout_t {   // 0x120 bytes: the round-trip tracker
    rt_sample_t sample[64];                                   // +0x00
    unsigned int oldest_sample;                               // +0x100
    unsigned __int64 sum_weighted_squares;                    // +0x108
    unsigned int sum_weighted_times;                          // +0x110
    unsigned short sum_weight;                                // +0x114
    unsigned short weighted_avg;                              // +0x116
    unsigned short std_deviation;                             // +0x118
};

struct bandwidth_t {   // 0x10 bytes
    unsigned int queue_size;                                  // +0x00
    unsigned int queue_time;                                  // +0x04
    unsigned int bandwidth;                                   // +0x08
    unsigned int Unknown0C;                                   // +0x0C  unknown: our code never touches it (the hint's autoadjust, written only in its dead code)
};

struct bitarray_t {   // 0x204 bytes
    unsigned char bits[512];                                  // +0x00
    unsigned int high_byte;                                   // +0x200  bitarray_clear stores 0 and nothing reads it (the hint's store is the same)
};

struct trace_probe_t {   // 0x10 bytes
    unsigned int time_sent;                                   // +0x00
    unsigned int reply_time;                                  // +0x04
    unsigned int icmp_from;                                   // +0x08
    unsigned char ttl;                                        // +0x0C
    unsigned char icmp_type;                                  // +0x0D
    unsigned char icmp_code;                                  // +0x0E
};

struct iov_t {   // 0x8 bytes
    void* data;                                               // +0x00
    unsigned int size;                                        // +0x04
};

struct uthread_t {   // 0x10 bytes
    void* handle;                                             // +0x00
    unsigned int id;                                          // +0x04
    uthread_f proc;                                           // +0x08
    void* data;                                               // +0x0C
};

struct usemaphore_t {   // 0x4 bytes
    void* semid;                                              // +0x00
};

struct uevent_t {   // 0x4 bytes
    void* event;                                              // +0x00
};

struct serial_rx_t {   // 0x14 bytes: a ring buffer
    char* head;                                               // +0x00
    unsigned int max_size;                                    // +0x04
    char* read_pos;                                           // +0x08
    char* write_pos;                                          // +0x0C
    unsigned int size;                                        // +0x10
};

struct serial_stat_t {   // 0x40 bytes
    unsigned int time_since_retire;                           // +0x00  serial_init's clear only (the hint fills it in serial_get_stats, which we lack)
    unsigned int tx_operations;                               // +0x04  the same
    unsigned int tx_bytes;                                    // +0x08  the same
    unsigned int tx_age;                                      // +0x0C  the same
    unsigned int bad_header_size;                             // +0x10
    unsigned int bad_checksum;                                // +0x14
    unsigned int wrong_rdp;                                   // +0x18
    unsigned int bytes_accepted;                              // +0x1C
    unsigned int bytes_discarded;                             // +0x20
    unsigned int incomplete_writes;                           // +0x24
    unsigned int complete_writes;                             // +0x28
    unsigned int instant_writes;                              // +0x2C
    unsigned int failed_writes;                               // +0x30
    unsigned int fail_error;                                  // +0x34
    unsigned int partial_writes;                              // +0x38
    unsigned int try_again;                                   // +0x3C
};

struct serial_t {   // 0x94 bytes
    umutex_t lock;                                            // +0x00
    unsigned int time_next_recv;                              // +0x18
    void* file;                                               // +0x1C  -1: nothing in the game opens a port
    unsigned short local_port;                                // +0x20
    serial_rx_t serial_rx;                                    // +0x24
    tx_bufq_t tx_in_progress;                                 // +0x38
    serial_stat_t stats;                                      // +0x50
    int rx_state;                                             // +0x90
};

struct serial_tx_buf_t {   // 0x2C bytes, followed by the frame
    rdp_link_t link;                                          // +0x00
    unsigned int o[5];                                        // +0x10  an OVERLAPPED
    unsigned int write_size;                                  // +0x24
    unsigned int start_time;                                  // +0x28
};

struct msg_arrival_t {   // 0x3C bytes, followed by the data
    rdp_link_t rxq_link;                                      // +0x00
    connection_t* sender;                                     // +0x10
    unsigned short options;                                   // +0x14
    unsigned short seqnum;                                    // +0x16
    unsigned short msgid;                                     // +0x18
    unsigned short fragid;                                    // +0x1A
    unsigned short frag_total;                                // +0x1C
    unsigned char stream;                                     // +0x1E
    unsigned char stream_seqnum;                              // +0x1F
    unsigned short fragments_collected;                       // +0x20
    unsigned int size;                                        // +0x24
    unsigned int enqueue_time;                                // +0x28
    addr16 from;                                              // +0x2C
};

struct msg_outgoing_t {   // 0x30 bytes, followed by the data
    rdp_link_t txq_link;                                      // +0x00
    unsigned int time_first_sent;                             // +0x10
    unsigned int time_last_sent;                              // +0x14
    unsigned short options;                                   // +0x18
    unsigned short msgid;                                     // +0x1A
    unsigned short fragid;                                    // +0x1C
    unsigned short frag_number;                               // +0x1E
    unsigned short frag_total;                                // +0x20
    unsigned char stream;                                     // +0x22
    unsigned char stream_seqnum;                              // +0x23
    unsigned short attempts;                                  // +0x24
    unsigned int size;                                        // +0x28
    unsigned int enqueue_time;                                // +0x2C
};

struct rdp_header_t {   // 0x18 bytes: a parsed packet header
    unsigned short options;                                   // +0x00
    unsigned short seqnum;                                    // +0x02
    unsigned short* ack;                                      // +0x04
    unsigned short msgid;                                     // +0x08
    unsigned short fragid;                                    // +0x0A
    unsigned short frag_number;                               // +0x0C
    unsigned short frag_total;                                // +0x0E
    unsigned char stream;                                     // +0x10
    unsigned char stream_seqnum;                              // +0x11
    unsigned short header_size;                               // +0x12
    unsigned short data_size;                                 // +0x14
};

struct connection_stat {   // 0x10C bytes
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
    unsigned int Unknown0F4[6];                               // +0xF4  unknown: only rx_init's clear reaches it (the hint's tqd_* fields, written only in its debug build)
};

struct connection_t {   // 0x9E8 bytes
    void* cn_app_ptr[3];                                      // +0x00
    rdp_t* cn_rdp;                                            // +0x0C
    rdp_link_t cn_addr_map_link;                              // +0x10
    unsigned int cn_ref_count;                                // +0x20
    qlink cn_event_queue_link;                                // +0x24
    timeout_data cn_event_time;                               // +0x30
    int cn_event_type;                                        // +0x38  0 none, 1 delete, 2 tx, 3 alive, 4 trace
    umutex_t cn_lock;                                         // +0x3C
    unsigned int cn_closed;                                   // +0x54
    unsigned int cn_delete_time;                              // +0x58
    unsigned int cn_accepted;                                 // +0x5C  rdp_connect sets it, connection_init clears it, nothing reads it (the hint the same)
    unsigned int cn_abort;                                    // +0x60  rdp_handle_data_recv tests it; nothing here sets it (the hint sets it only in its own later fix)
    unsigned int cn_flags;                                    // +0x64  bit 0 keepalive, bit 1 traceroute
    connection_stat stat;                                     // +0x68
    unsigned char rx_icmp_type;                               // +0x174
    unsigned char rx_icmp_code;                               // +0x175
    unsigned int rx_icmp_time;                                // +0x178
    unsigned int rx_icmp_received;                            // +0x17C
    unsigned int rx_icmp_from;                                // +0x180
    unsigned short rx_received_all_thru;                      // +0x184
    unsigned short rx_highest_received;                       // +0x186
    bitarray_t rx_others_received;                            // +0x188
    unsigned short rx_msgid_count;                            // +0x38C
    unsigned short rx_msgid_lo;                               // +0x38E
    unsigned short rx_msgid_hi;                               // +0x390
    unsigned int rx_time_last_arrival;                        // +0x394
    unsigned int rx_time_last_msgid_arrival;                  // +0x398  written, never read here
    arrival_fragid_t rx_reassembly_pool;                      // +0x39C
    unsigned short rx_best_effort_stream_seqnum_reset;        // +0x3B0
    unsigned short rx_best_effort_stream_seqnum[20];          // +0x3B2
    unsigned char rx_guaranteed_stream_seqnum[20];            // +0x3DA
    sequencer_t rx_sequencer[20];                             // +0x3F0
    unsigned short rx_syn_recvd;                              // +0x580
    unsigned short rx_syn_msgid;                              // +0x582
    unsigned short rx_fin_recvd;                              // +0x584
    unsigned short rx_fin_msgid;                              // +0x586
    msg_arrival_t* rx_fin_storage;                            // +0x588
    unsigned short rx_highest_seqnum_received;                // +0x58C
    unsigned __int64 rx_recent_seqnum_history;                // +0x590
    trace_probe_t* rx_connect_trace;                          // +0x598
    unsigned int rx_connect_count;                            // +0x59C
    int rx_connect_clock;                                     // +0x5A0
    int tx_socket;                                            // +0x5A4
    addr16 tx_remote_addr;                                    // +0x5A8
    unsigned short tx_acked_thru;                             // +0x5B8
    unsigned short tx_next_seqnum;                            // +0x5BA
    unsigned short tx_next_msgid;                             // +0x5BC
    unsigned short tx_next_fragid;                            // +0x5BE
    unsigned int tx_time_last_guaranteed_send;                // +0x5C0
    bitarray_t tx_outstanding_packet_mask;                    // +0x5C4
    txq_t tx_outstanding_packets;                             // +0x7C8
    txq_t tx_virgin_packets;                                  // +0x7E0
    txq_t tx_delayed_packets;                                 // +0x7F8
    bandwidth_t tx_bandwidth;                                 // +0x810
    unsigned int tx_send_buffer_size;                         // +0x820
    unsigned int tx_time_since_bandwidth_change;              // +0x824  tx_init stores the time and nothing reads it (the hint's store is the same)
    unsigned int tx_modem;                                    // +0x828  tx_init stores 0 and nothing reads it (the hint's store is the same)
    timeout_t tx_rt_tracker;                                  // +0x830
    unsigned char tx_guaranteed_stream_seqnum[20];            // +0x950
    unsigned int tx_syn_sent;                                 // +0x964
    unsigned int tx_syn_acked;                                // +0x968
    unsigned short tx_syn_msgid;                              // +0x96C  written, never read here
    unsigned int tx_fin_sent;                                 // +0x970
    unsigned int tx_fin_acked;                                // +0x974
    unsigned short tx_fin_msgid;                              // +0x978
    unsigned int tx_connected;                                // +0x97C
    unsigned int tx_stopped;                                  // +0x980
    unsigned int tx_disconnect_reason;                        // +0x984  0x10000 peer reset ... 0x70000 send error
    unsigned int tx_enqueued_disconnect_msg;                  // +0x988
    unsigned int tx_max_message_age;                          // +0x98C
    unsigned int tx_max_service_outage;                       // +0x990
    unsigned int tx_delayed_ack;                              // +0x994
    unsigned int tx_ack_time;                                 // +0x998
    unsigned short tx_last_rt_time;                           // +0x99C
    uevent_t* tx_all_acked_event;                             // +0x9A0
    unsigned int* tx_all_acked;                               // +0x9A4
    addr16 trace_remote_addr;                                 // +0x9A8
    int trace_socket;                                         // +0x9B8
    unsigned int trace_udp_ttl;                               // +0x9BC
    trace_probe_t* trace_probes;                              // +0x9C0
    unsigned int trace_en_route;                              // +0x9C4
    unsigned int trace_time;                                  // +0x9C8
    unsigned int trace_start;                                 // +0x9CC
    int trace_clock;                                          // +0x9D0
    unsigned int trace_next_ttl;                              // +0x9D4
    unsigned int trace_max_ttl;                               // +0x9D8
    unsigned int trace_pass;                                  // +0x9DC
    unsigned int trace_next_index;                            // +0x9E0
};                                                            // +0x9E4: padding to 8

struct rdp_t {   // 0x1AC bytes
    unsigned int startup;                                     // +0x00
    int udp_socket;                                           // +0x04
    int icmp_socket;                                          // +0x08
    int trace_socket;                                         // +0x0C
    int ipx_socket;                                           // +0x10
    addr16 local_udp_addr;                                    // +0x14
    addr16 trace_local_addr;                                  // +0x24
    sockaddr_ipx local_ipx_addr;                              // +0x34
    unsigned int udp_socket_ttl;                              // +0x44
    unsigned int ipx_broadcast;                               // +0x48
    unsigned int udp_broadcast;                               // +0x4C
    connhash_t addr_map;                                      // +0x50
    eventq_t conn_eventq;                                     // +0x58
    unsigned int wake_sent;                                   // +0x84
    unsigned int app_is_waiting_for_exit;                     // +0x88
    unsigned int io_thread_running;                           // +0x8C
    uthread_t io_thread;                                      // +0x90
    usemaphore_t receive_semaphore;                           // +0xA0
    rxq_t message_rxq;                                        // +0xA4
    umutex_t message_rxq_mutex;                               // +0xB8
    rxq_t external_rxq;                                       // +0xD0
    umutex_t external_rxq_mutex;                              // +0xE4
    unsigned int bytes_recvd;                                 // +0xFC
    unsigned int duplicate_bytes_recvd;                       // +0x100
    unsigned int last_sample;                                 // +0x104
    unsigned int bytes_per_second;                            // +0x108
    unsigned int duplicate_bytes_per_second;                  // +0x10C  written, never read here
    unsigned int encrypt;                                     // +0x110
    unsigned int crc;                                         // +0x114
    serial_t serial;                                          // +0x118
};

struct rdp_stat {   // 0x880 bytes (rdplib_commons.c's object); 64-bit counters
    unsigned __int64 best_effort_packets_tx;                  // +0x00
    unsigned __int64 best_effort_bytes_tx;                    // +0x08
    unsigned __int64 guaranteed_packets_tx;                   // +0x10
    unsigned __int64 guaranteed_bytes_tx;                     // +0x18
    unsigned __int64 guaranteed_packets_retx;                 // +0x20
    unsigned __int64 guaranteed_bytes_retx;                   // +0x28
    unsigned __int64 ack_only_packets_tx;                     // +0x30
    unsigned __int64 ack_and_data_packets_tx;                 // +0x38
    unsigned __int64 best_effort_packets_rx;                  // +0x40
    unsigned __int64 best_effort_bytes_rx;                    // +0x48
    unsigned __int64 guaranteed_packets_rx;                   // +0x50
    unsigned __int64 guaranteed_bytes_rx;                     // +0x58
    unsigned __int64 duplicate_packets_rx;                    // +0x60
    unsigned __int64 duplicate_bytes_rx;                      // +0x68
    unsigned __int64 header_bytes_rx;                         // +0x70
    unsigned __int64 ack_only_packets_rx;                     // +0x78
    unsigned __int64 ack_and_data_packets_rx;                 // +0x80
    unsigned __int64 messages_acked;                          // +0x88
    unsigned __int64 duplicate_acks;                          // +0x90
    unsigned __int64 bytes_in_duplicate_acks;                 // +0x98
    unsigned __int64 acks_for_unsent_messages;                // +0xA0
    unsigned __int64 packets_rx_in_sequence;                  // +0xA8
    unsigned __int64 bytes_rx_in_sequence;                    // +0xB0
    unsigned __int64 packets_rx_out_of_sequence;              // +0xB8
    unsigned __int64 bytes_rx_out_of_sequence;                // +0xC0
    unsigned __int64 packets_received_after_close;            // +0xC8
    unsigned __int64 packets_received_after_disconnect;       // +0xD0
    unsigned __int64 discarded_bad_options;                   // +0xD8
    unsigned __int64 discarded_old_seqnum;                    // +0xE0
    unsigned __int64 discarded_dup_seqnum;                    // +0xE8
    unsigned __int64 discarded_old_msgid;                     // +0xF0
    unsigned __int64 discarded_bad_fragment;                  // +0xF8
    unsigned __int64 discarded_bad_stream;                    // +0x100
    unsigned __int64 discarded_too_short;                     // +0x108
    unsigned __int64 discarded_bad_fragment_size;             // +0x110
    unsigned __int64 discarded_bad_ack_header;                // +0x118
    unsigned __int64 discarded_bad_ackmask;                   // +0x120
    unsigned __int64 discarded_old_ack;                       // +0x128
    unsigned __int64 discarded_mask_wo_ack;                   // +0x130
    unsigned __int64 discarded_invalid_localhost;             // +0x138
    unsigned __int64 discarded_bad_size;                      // +0x140
    unsigned __int64 discarded_bad_crc;                       // +0x148
    unsigned __int64 connection_requests;                     // +0x150
    unsigned __int64 connection_accepts;                      // +0x158
    unsigned __int64 bad_connection_attempts;                 // +0x160
    unsigned __int64 packets_without_connection;              // +0x168
    unsigned __int64 connections_established;                 // +0x170
    unsigned __int64 connections_closed;                      // +0x178  layout only: our code never touches it (the hint only prints it)
    unsigned __int64 connections_dropped;                     // +0x180  layout only: nothing touches it here or in the hint
    unsigned __int64 embryonic_connections_dropped;           // +0x188
    unsigned __int64 packets_updated_rtt;                     // +0x190
    unsigned __int64 packets_updated_rtt_attempts;            // +0x198
    unsigned __int64 retx_timeouts;                           // +0x1A0
    unsigned __int64 connections_dropped_hacker;              // +0x1A8
    unsigned __int64 connections_dropped_rst;                 // +0x1B0
    unsigned __int64 connections_dropped_no_response;         // +0x1B8
    unsigned __int64 connections_dropped_msg_age;             // +0x1C0
    unsigned __int64 connections_dropped_unreachable[16];     // +0x1C8
    unsigned __int64 connections_dropped_source_quench;       // +0x248
    unsigned __int64 connections_dropped_ttl_expired[2];      // +0x250
    unsigned __int64 connections_dropped_parameter_problem[2];// +0x260
    unsigned __int64 connections_dropped_icmp_unknown;        // +0x270
    unsigned __int64 icmp_received_with_connection;           // +0x278  layout only: nothing touches it here or in the hint
    unsigned __int64 icmp_received_without_connection;        // +0x280  layout only: the same
    unsigned __int64 icmp_unreachable[16];                    // +0x288
    unsigned __int64 icmp_source_quench;                      // +0x308
    unsigned __int64 icmp_ttl_expired[2];                     // +0x310
    unsigned __int64 icmp_parameter_problem[2];               // +0x320
    unsigned __int64 icmp_unknown;                            // +0x330
    unsigned __int64 sendto_calls;                            // +0x338
    unsigned __int64 sendto_failures;                         // +0x340
    unsigned __int64 sendto_consecutive_failures;             // +0x348
    unsigned __int64 last_sendto_failed;                      // +0x350
    unsigned __int64 sendto_errno[152];                       // +0x358  layout only: our code never touches it (the hint only prints it)
    unsigned __int64 sendto_errno_big;                        // +0x818  layout only: the same
    unsigned __int64 sendto_errno_big_last;                   // +0x820  layout only: the same
    unsigned __int64 Unknown828[6];                           // +0x828  unknown: our code never touches it (the hint's rqd_* fields, written only in its debug build)
    unsigned __int64 shipping_tx;                             // +0x858
    unsigned __int64 shipping_tx_useless;                     // +0x860
    unsigned __int64 shipping_tx_not_ready;                   // +0x868
    unsigned __int64 Unknown870[2];                           // +0x870  unknown: past the hint's struct and never touched; rdplib_commons.c sizes the object 0x880
};

struct perf_stats_t {   // 0x28 bytes: what connection_get_perf_stats fills (DrawNetStatus, RealRender_World)
    unsigned int time_last_arrival;                           // +0x00
    unsigned __int64 recent_seqnum_history;                   // +0x08
    unsigned short highest_seqnum_received;                   // +0x10
    unsigned int average_rt_time;                             // +0x14
    unsigned int std_deviation;                               // +0x18
    unsigned int last_rt_time;                                // +0x1C
    unsigned int queue_size;                                  // +0x20
    unsigned int stall_time;                                  // +0x24
};

struct disconnect_info_t {   // 0xC bytes: what connection_get_disconnect_info fills
    unsigned int disconnect_reason;                           // +0x00
    unsigned char icmp_type;                                  // +0x04
    unsigned char icmp_code;                                  // +0x05
    unsigned int icmp_from;                                   // +0x08
};

struct fast_malloc_pool_t {   // 0x38 bytes: one of the four pools at 0x0080AFC0
    unsigned int raw_size;                                    // +0x00
    unsigned int avail_size;                                  // +0x04
    unsigned int chunks;                                      // +0x08
    list_t list;                                              // +0x0C
    umutex_t lock;                                            // +0x20
};

struct fast_malloc_block_header_t {   // 0x8 bytes, just before each pointer fast_malloc returns
    unsigned int pool;                                        // +0x00
    unsigned int size;                                        // +0x04
};

void __cdecl rdp_resort(connection_t* c, unsigned int forceUpdate) throw();                                    // 0x0055ba20
void __cdecl rdp_unlock(connection_t* c) throw();                                                              // 0x0055bb30
void __cdecl rdp_handle_complete_arrival(rdp_t* cs_param, connection_t* connection_handle, msg_arrival_t* message_data) throw(); // 0x0055bb90
unsigned int rdp_handle_data_recv(rdp_t* rdp, char* packet_data, int packet_size, unsigned char* sender_addr) throw(); // 0x0055be40
void __cdecl rdp_handle_icmp_recv(rdp_t* rdp, char* packet_data, int packet_size, int sender_addr) throw(); // 0x0055c600
void __cdecl rdp_destroy_internal(rdp_t* rdp) throw();                                                         // 0x0055ca10
void __cdecl rdp_io_thread(void* data) throw();                                                                // 0x0055cb80
void __cdecl rdp_init(rdp_t* r) throw();                                                                       // 0x0055d480
unsigned int __cdecl rdp_create(rdp_t** out_rdp, unsigned short port, unsigned int connection_type, unsigned int socket_flags) throw(); // 0x0055d560
void __cdecl rdp_destroy(rdp_t* rdp, int cleanup_mode) throw();                                                // 0x0055da50
void __cdecl format_sockaddr(char* outputBuffer, short* addressFamily) throw();                                // 0x0055db20
unsigned int __cdecl rdp_connection_create_internal(rdp_t* rdp, connection_t** outConnectionPtr, short* addressInfo, unsigned int connectionFlags) throw(); // 0x0055dbd0
unsigned int __cdecl rdp_connect(rdp_t* rdp_world_handle, connection_t** connection_handle_out, char* hostname_or_ip, unsigned short port, unsigned int connection_flags) throw(); // 0x0055dd50
void __cdecl rdp_connection_mark_for_delete(rdp_t* rdp, connection_t* c) throw();                              // 0x0055de70
unsigned int connection_close_wait(connection_t* c, unsigned int timeout_ms, unsigned int* all_acked) throw();  // 0x0055de90
msg_arrival_t* __cdecl rdp_receive(rdp_t* rdp, unsigned int timeout_ms) throw();                               // 0x0055def0
unsigned int __cdecl rdp_get_input_rate(rdp_t* rdp) throw();                                                   // 0x0055e080
unsigned int __cdecl rdp_serial_tx_ready(rdp_t* rdp) throw();                                                  // 0x0055e090
unsigned int __cdecl rdp_serial_get_time_empty(rdp_t* rdp) throw();                                            // 0x0055e0b0
unsigned int __cdecl rdp_get_serial_stall_time(rdp_t* rdp) throw();                                            // 0x0055e0d0
void __cdecl connection_init(connection_t* c, rdp_t* mgr, int addrInfo, unsigned int flags) throw();           // 0x0055e0f0
unsigned int __cdecl connection_create(connection_t* c) throw();                                               // 0x0055e160
void __cdecl connection_destroy(connection_t* c) throw();                                                      // 0x0055e180
void connection_recalc_event_timeout(connection_t* c, timeout_data* t) throw();                                // 0x0055e1a0
unsigned int __cdecl connection_parse_and_validate_arrival(connection_t* connectionPtr, unsigned short* packetData, unsigned short packetSize, rdp_header_t* pkt) throw(); // 0x0055e330
void __cdecl connection_record_arrival(connection_t* c, rdp_header_t* h, unsigned int* packet_processed) throw(); // 0x0055e5d0
void __cdecl connection_handle_icmp(connection_t* connection, unsigned char packet_type, unsigned char packet_subtype, unsigned char is_encrypted, unsigned char sequence_number, int* sender_addr) throw(); // 0x0055e7e0
void __cdecl connection_event_process(connection_t* c, unsigned int curTime, timeout_data* t) throw();         // 0x0055ea50
unsigned int __cdecl connection_close(connection_t* conn, unsigned int timeout_ms, unsigned int* statusOut, uevent_t* eventOut) throw();                // 0x0055eac0
unsigned int __cdecl connection_linger_expired(connection_t* c) throw();                                       // 0x0055ec60
void __cdecl connection_set_send_buffer_size(connection_t* c, unsigned int size) throw();                      // 0x0055ec90
unsigned int __cdecl connection_connected(connection_t* c) throw();                                            // 0x0055eca0
void** __cdecl connection_app_ptr(connection_t* c) throw();                                                    // 0x0055ecb0
void* __cdecl connection_get_remote_addr(connection_t* c) throw();                                             // 0x0055ecc0
void __cdecl connection_get_perf_stats(connection_t* c, perf_stats_t* out) throw();                            // 0x0055ecd0
void __cdecl connection_get_disconnect_info(connection_t* c, disconnect_info_t* o, unsigned int reason) throw(); // 0x0055ed80
void __cdecl tx_init(connection_t* c, rdp_t* rdp, short* addressInfo) throw();                                 // 0x0055edc0
unsigned int __cdecl tx_create(connection_t* c) throw();                                                       // 0x0055efc0
void __cdecl tx_destroy(connection_t* c) throw();                                                              // 0x0055f020
void __cdecl tx_handle_ack(connection_t* c, unsigned short sequence_number) throw();                           // 0x0055f0e0
unsigned int __cdecl tx_validate_ack_arrival(char* conn, rdp_header_t* packetHeader, unsigned int* headerDataSize) throw(); // 0x0055f280
void __cdecl tx_record_ack_arrival(connection_t* connection, rdp_header_t* packet_header) throw();             // 0x0055f5c0
void __cdecl tx_enqueue_outgoing(connection_t* c, msg_outgoing_t* packet) throw();                             // 0x0055f8f0
unsigned int __cdecl tx_send_fin(connection_t* conn) throw();                                                  // 0x0055fb50
unsigned int __cdecl tx_send_alive(connection_t* conn) throw();                                                // 0x0055fc20
unsigned int __cdecl trace_send(connection_t* connection) throw();                                             // 0x0055fcd0
unsigned int __cdecl connection_send(connection_t* conn, const char* data, unsigned int len, unsigned int flags, unsigned int reliable) throw();   // 0x0055fe20
unsigned int __cdecl connection_sendv(connection_t* connectionHandle, iov_t* iovecArray, unsigned int iovecCount, unsigned int sendFlags, unsigned int reliabilityFlag) throw();   // 0x0055fe60
void __cdecl tx_get_event_time(connection_t* conn, timeout_data* status) throw();                              // 0x005602b0
void __cdecl tx_abort_connection(connection_t* conn, unsigned int disconnectReason) throw();                   // 0x005603b0
void __cdecl tx_received_stopped(connection_t* conn) throw();                                                  // 0x00560630
void __cdecl tx_set_delayed_ack(connection_t* conn) throw();                                                   // 0x00560700
void __cdecl tx_tx(connection_t* connectionHandle) throw();                                                    // 0x00560730
unsigned int __cdecl tx_send_packet(connection_t* conn, char* packetData, unsigned int packetSize, unsigned short packetFlags) throw();   // 0x00560b70
unsigned int __cdecl trace_start(connection_t* conn) throw();                                                  // 0x00560dd0
unsigned int __cdecl connection_set_max_data_rate(connection_t* conn, unsigned int newRate) throw();           // 0x00560f90
unsigned int __cdecl tx_get_stall_time(connection_t* connection) throw();                                      // 0x00560fb0
void __cdecl fast_malloc_init(unsigned int requestedSize) throw();                                                   // 0x00561030
void __cdecl fast_malloc_destroy(void) throw();                                                                // 0x00561150
void* __cdecl fast_malloc(unsigned int size) throw();                                                       // 0x005611b0
char* __cdecl fast_malloc_raw(unsigned int poolIndex) throw();                                                 // 0x00561220
void __cdecl fast_free(void* ptr) throw();                                                                 // 0x005613b0
void __cdecl msg_arrival_init(msg_arrival_t* msg, unsigned short type) throw();                                // 0x00561410
void __cdecl msg_arrival_prepare_for_sequencer(msg_arrival_t* dataStruct) throw();                             // 0x00561440
void __cdecl msg_arrival_prepare_for_rxq(msg_arrival_t* messagePtr) throw();                                   // 0x00561450
unsigned int __cdecl msg_arrival_assemble(msg_arrival_t* buf, connection_t* conn_id, rdp_header_t* hdr, char* data) throw();   // 0x00561460
void __cdecl msg_arrival_init_disconnect_msg(msg_arrival_t* node, connection_t* conn) throw();                 // 0x00561510
unsigned int __cdecl msg_arrival_validate_fragment_arrival(msg_arrival_t* fragmentNodeDataPtr, rdp_header_t* packetHeaderPtr) throw();   // 0x00561530
unsigned int __cdecl msg_arrival_get_size(const msg_arrival_t* messageId) throw();                             // 0x00561570
char* __cdecl msg_arrival_get_data(const msg_arrival_t* message_ptr) throw();                                  // 0x00561580
connection_t* __cdecl msg_arrival_get_sender(const msg_arrival_t* message_id) throw();                         // 0x005615a0
unsigned int __cdecl msg_arrival_has_fin(const msg_arrival_t* messageID) throw();                              // 0x005615b0
unsigned int __cdecl pqueue_create(pqueue_t* q, unsigned int grow_size, keycmp_f keycmp) throw();               // 0x005615c0
unsigned int __cdecl pqueue_insert(pqueue_t* heap, qlink* newElement) throw();                                 // 0x00561600
void* __cdecl pqueue_remove_by_link(pqueue_t* heap, qlink* elementIndex) throw();                              // 0x005616b0
void __cdecl pqueue_siftdown(pqueue_t* heap, unsigned int startIndex) throw();                                 // 0x00561740
void __cdecl pqueue_resort_by_link(pqueue_t* heap, qlink* elementIndex) throw();                               // 0x00561820
void* __cdecl pqueue_remove_head(pqueue_t* heap) throw();                                                      // 0x00561890
void* __cdecl pqueue_peek_head(pqueue_t* heapPtr) throw();                                                     // 0x005618d0
void __cdecl connhash_init(connhash_t* counterPtr) throw();                                                    // 0x005618f0
int __cdecl sockaddr_cmp(void* key1, void* key2) throw();                                                      // 0x00561910
unsigned int __cdecl connhash_create(connhash_t* hashTable, unsigned short bucketSizeExponent) throw();          // 0x00561990
void __cdecl connhash_destroy(connhash_t* connHash) throw();                                                         // 0x00561a50
connection_t* __cdecl connhash_lock(connhash_t* hashTable, void* key) throw();                                 // 0x00561ab0
unsigned short __cdecl connhash_hash(connhash_t* hashTable, char* addressData) throw();                        // 0x00561b30
void __cdecl connhash_insert(connhash_t* hashTable, connection_t* connectionPtr) throw();                      // 0x00561bc0
connection_t* __cdecl connhash_subref(connhash_t* connHash, connection_t* c) throw();                          // 0x00561c20
void __cdecl usemaphore_destroy(usemaphore_t* sem) throw();                                                    // 0x00561cb0
unsigned int __cdecl usemaphore_create(usemaphore_t* sem) throw();                                             // 0x00561cd0
unsigned int __cdecl usemaphore_decrement(usemaphore_t* sem, unsigned int timeout) throw();                    // 0x00561d00
void __cdecl usemaphore_increment(usemaphore_t* sem) throw();                                                  // 0x00561d30
void __cdecl list_init(list_t* list) throw();                                                                  // 0x00561d50
void __cdecl list_create(list_t* list, unsigned int sorted, keycmp_f keycmp) throw();                          // 0x00561d70
void list_add_head(list_t* l, rdp_link_t* link) throw();                                                       // 0x00561d90
void __cdecl list_add_tail(list_t* l, rdp_link_t* link) throw();                                               // 0x00561dd0
void* __cdecl list_remove_head(list_t* l) throw();                                                             // 0x00561e10
void __cdecl list_insert(list_t* list, rdp_link_t* link) throw();                                              // 0x00561e50
rdp_link_t* __cdecl list_find_link_by_key(list_t* list, const void* searchKey) throw();                        // 0x00561f40
void* list_remove_by_link(list_t* list, rdp_link_t* link) throw();                                             // 0x00561f80
void __cdecl rx_init(connection_t* c) throw();                                                                 // 0x00562010
unsigned int __cdecl rx_create(connection_t* c) throw();                                                       // 0x00562130
void __cdecl rx_destroy(connection_t* c) throw();                                                              // 0x00562180
void __cdecl rx_flush_input_buffers(connection_t* c) throw();                                                  // 0x00562250
void __cdecl rx_record_packet_arrival(connection_t* c) throw();                                                // 0x005622d0
void __cdecl rx_record_seqnum_arrival(connection_t* c, rdp_header_t* h) throw();                               // 0x005622e0
unsigned int __cdecl rx_validate_seqnum_arrival(connection_t* c, unsigned short packetSequenceNumber) throw(); // 0x005624b0
unsigned int __cdecl rx_validate_msgid_arrival(connection_t* c, rdp_header_t* h) throw();                      // 0x00562580
unsigned int __cdecl rx_validate_fragment_arrival(connection_t* c, rdp_header_t* h) throw();                   // 0x00562680
unsigned int __cdecl rx_validate_stream_arrival(connection_t* c, rdp_header_t* h) throw();                     // 0x00562800
unsigned int __cdecl rx_record_msgid_arrival(connection_t* c, unsigned short seq) throw();                     // 0x00562880
unsigned int __cdecl rx_append_ack(connection_t* conn, unsigned short* buf, unsigned short* pflags) throw();   // 0x005629b0
void __cdecl rx_sort_into_sequence(connection_t* c, msg_arrival_t* message_data) throw();                      // 0x00562ac0
msg_arrival_t* __cdecl rx_get_next_in_sequence(connection_t* c, unsigned char message_sequence) throw();       // 0x00562af0
unsigned int __cdecl rx_in_sequence(connection_t* c, msg_arrival_t* m) throw();                                // 0x00562b50
msg_arrival_t* __cdecl rx_assemble(connection_t* c, rdp_header_t* h, char* packet_data) throw();               // 0x00562b80
msg_arrival_t* __cdecl rx_load_fin_arrival(connection_t* c) throw();                                           // 0x00562c40
void __cdecl rx_save_fin_arrival(connection_t* c, msg_arrival_t* m) throw();                                   // 0x00562c60
unsigned int rdp_crc(unsigned int initial_value, const char* data, unsigned int length) throw();               // 0x00562c90
void __cdecl rdp_cypher(unsigned int* blockData, unsigned int* keyData) throw();                               // 0x00562dd0
void __cdecl rdp_encode(void* data, int count) throw();                                                        // 0x00562f40
void __cdecl rdp_decode(void* data, int blockCount) throw();                                                   // 0x00562f90
unsigned int __cdecl time_get_ms() throw();                                                                    // 0x00562fe0
void __cdecl sleep_ms(unsigned int ms) throw();                                                                // 0x00562ff0
void __cdecl discard_log_append(char* format_string, ...) throw();                                             // 0x00563000
void __cdecl serial_init(serial_t* s) throw();                                                                 // 0x005630d0
unsigned int __cdecl serial_create(serial_t* s, int queueId) throw();                                          // 0x00563120
void __cdecl serial_destroy(serial_t* serial) throw();                                                         // 0x00563250
int __cdecl serial_recv_from(serial_t* s, char* packetBuffer, unsigned int maxBufferSize, sockaddr_com* senderAddr) throw(); // 0x00563340
unsigned int __cdecl serial_tx_write(serial_t* contextHandle, serial_tx_buf_t* node) throw();                   // 0x00563640
unsigned int __cdecl serial_send(serial_t* cs, iov_t* packetDataPtr, unsigned int packetSegmentCount, sockaddr_com* connectionInfo) throw();   // 0x00563730
void __cdecl serial_set_time_next_recv(serial_t* cs, unsigned int timestamp) throw();                          // 0x005639c0
unsigned int __cdecl serial_get_time_next_recv(serial_t* cs) throw();                                          // 0x005639e0
unsigned int __cdecl serial_tx_ready(serial_t* cs) throw();                                                    // 0x00563a00
unsigned int __cdecl serial_get_time_empty(serial_t* cs) throw();                                              // 0x00563a30
unsigned int __cdecl serial_get_stall_time(serial_t* cs) throw();                                              // 0x00563a90
unsigned int __cdecl uthread_wait_exit_code(uthread_t* threadHandle, unsigned int* exitCodePtr) throw();       // 0x00563b00
void __cdecl uthread_init(uthread_t* event_ptr) throw();                                                       // 0x00563b60
unsigned int __stdcall start_routine(void* threadContext) throw();                                             // 0x00563b70
unsigned int __cdecl uthread_create(uthread_t* threadInfo, uthread_f threadFunction, void* threadContext) throw();   // 0x00563b90
unsigned int eventq_create(eventq_t* arg, unsigned int size) throw();                                          // 0x00563be0
int __cdecl ascending_timeout_data_cmp(void* arg1, void* arg2) throw();                                        // 0x00563c10
timeval* __cdecl eventq_get_event_timeout(eventq_t* heap_id, timeval* timeout_value) throw();                  // 0x00563c50
char* __cdecl net_strerror(unsigned int errorCode) throw();                                                    // 0x00563cc0
unsigned int disable_blocking(int socket_handle) throw();                                                      // 0x00564030
unsigned int __cdecl usend(int socket, iov_t* segmentListPtr, unsigned int segmentCount, const void* destAddr, unsigned int usePadding, unsigned int useCrc) throw();   // 0x00564060
unsigned int __cdecl uevent_create(uevent_t* event_out) throw();                                               // 0x00564180
void __cdecl uevent_signal(uevent_t* event_handle) throw();                                                    // 0x005641a0
void __cdecl uevent_wait(uevent_t* event) throw();                                                             // 0x005641b0
unsigned int __cdecl rxq_flush_all_messages(rxq_t* linkedList, connection_t* connectionId) throw();            // 0x005641d0
void __cdecl timeout_init(timeout_t* s, unsigned int maxPacketRate, unsigned short) throw();                   // 0x00564220
void __cdecl timeout_add_sample(timeout_t* stats, unsigned int rtt, unsigned short weight_div) throw();        // 0x00564290
void __cdecl bandwidth_init(bandwidth_t* timerPtr) throw();                                                    // 0x00564420
void __cdecl bandwidth_enqueue_bytes(bandwidth_t* bandwidthQuota, unsigned int bytesToAdd) throw();            // 0x00564440
unsigned int __cdecl bandwidth_get_queue_size(bandwidth_t* bucket) throw();                                    // 0x005644c0
unsigned int __cdecl bandwidth_get_time_empty(bandwidth_t* timeInfo) throw();                                  // 0x00564540
void __cdecl bitarray_clear(bitarray_t* bufferPtr) throw();                                                    // 0x00564560
void __cdecl bitarray_copy(bitarray_t* bitfieldSource, unsigned char *destBuffer, unsigned int bitOffset, unsigned int byteCount) throw();   // 0x00564580
unsigned char __cdecl bitarray_setbit(bitarray_t* bit_array, unsigned int bit_index) throw();                  // 0x00564640
unsigned char __cdecl bitarray_clearbit(bitarray_t* bit_array, unsigned int bit_index) throw();                // 0x00564680
unsigned char getbit(unsigned char* bits, unsigned int bitnum) throw();                                        // 0x005646c0
msg_outgoing_t* __cdecl txq_remove_msgid(txq_t* packetList, unsigned short sequence) throw();                  // 0x005646e0
unsigned int __cdecl txq_get_oldest_time_sent(txq_t* packetList) throw();                                      // 0x00564740
void __cdecl msg_outgoing_init(msg_outgoing_t* msg) throw();                                                   // 0x005647a0
int __cdecl uint16_cmp(void* a, void* b) throw();                                                              // 0x00564870
int __cdecl uint8_cmp(void* a, void* b) throw();                                                               // 0x005648a0
void __cdecl serial_rx_init(serial_rx_t* ptr) throw();                                                         // 0x005648c0
unsigned int __cdecl serial_rx_create(serial_rx_t* bufferPtr, unsigned int bufferSize) throw();                // 0x005648e0
void __cdecl serial_rx_destroy(serial_rx_t* ptr) throw();                                                      // 0x00564920
void __cdecl serial_rx_fill(serial_rx_t* bufferInfo, void* fileHandle) throw();                                // 0x00564940
void __cdecl serial_rx_read(serial_rx_t* buf, void* dest, unsigned int bytesToRead) throw();                   // 0x00564a10
void __cdecl serial_rx_peek(serial_rx_t* buf, void* dest, unsigned int bytesToCopy) throw();                   // 0x00564aa0

// rdplib's globals by name: the link names stay g_0x...; the block
// at the end of this header declares them (g_world and g_rdp excepted: see their labels) and the code uses the readable names. Names are Mac's data symbols (the game's own log
// strings say g_world and g_rdp); s_discard_log and s_last_retire are rdp-main2's, as Mac has no symbol for them.
#define g_world               g_0x007952fc   // 0x007952FC  connection_t*: the game's connection (net_connect's rdp_connect)
// label: g_world's ~200 game files (CEverQuest, EQMisc, EQ_Main, ...) still declare it int / char: ~500 of its uses are
// send_message(&g_world, ...), GuildNetPhysics' send function, which they declare with int / void* parameters, so the
// connection_t* type comes with that row's connection_t** parameter (now it would need a cast at each call).
#define g_rdp                 g_0x00805ca8   // 0x00805CA8  rdp_t*: net_connect's rdp_create(&g_rdp, ...)
// label: g_rdp's 28 files still declare it int: rdp_create, rdp_destroy and rdp_get_input_rate take int** / char* / int,
// so the rdp_t* type comes when rdplib's API takes rdp_t* (now it would need a cast at each call).
#define g_rdp_stat            g_0x00627604   // 0x00627604  rdp_stat*: points at rdp_stat_struct
#define rdp_stat_struct       g_0x0080a740   // 0x0080A740  the rdp_stat object (rdplib_commons.c, char[0x880])
#define g_fast_malloc_pool    g_0x0080afc0   // 0x0080AFC0  four fast_malloc_pool_t (rdplib_commons.c, char[0xE0])
#define g_malloc_memory       g_0x0080b0a0   // 0x0080B0A0  a list_t of the big allocations (rdplib_commons.c, char[0x14])
#define g_fast_malloc_ready   g_0x00809494   // 0x00809494  fast_malloc_init stores its argument; fast_malloc_destroy clears it
#define g_next_local_port     g_0x006266cc   // 0x006266CC  1024; rdp_create passes it to serial_create and adds 1
#define rdp_crc_table         g_0x0062698c   // 0x0062698C  rdp_crc's 256-entry table
#define s_sync_cookie         g_0x005e9034   // 0x005E9034  the serial frame's sync string (serial_send writes it, serial_recv_from hunts for it)
#define net_error_string      g_0x008094a0   // 0x008094A0  net_strerror formats an unknown code here
#define s_discard_log         g_0x00809498   // 0x00809498  discard_log_append's FILE*, opened once
#define s_last_retire         g_0x0080949c   // 0x0080949C  the serial functions store the time on entry; nothing reads it
#define SP1                   g_0x00626d8c   // 0x00626D8C  rdp_cypher's eight 64-word tables, SP1 to SP8 in address order (rdp-main2's names)
#define SP2                   g_0x00626e8c   // 0x00626E8C
#define SP3                   g_0x00626f8c   // 0x00626F8C
#define SP4                   g_0x0062708c   // 0x0062708C
#define SP5                   g_0x0062718c   // 0x0062718C
#define SP6                   g_0x0062728c   // 0x0062728C
#define SP7                   g_0x0062738c   // 0x0062738C
#define SP8                   g_0x0062748c   // 0x0062748C
// label: the two keys keep their address names, g_0x0062758c (decode) and g_0x006275b0 (encode), the 36-byte data after SP8:
// rdp-main2's names are the single words decode and encode, which as macros here would rewrite every other "decode" or
// "encode" in the files that include this header; rdp_decode and rdp_encode say which key each one is.
// label: g_0x00809490 keeps its address name: neither Mac's symbols nor rdp-main2 name it (rdp_io_thread's exception
// handler sets it to 1, nothing reads it).
// rdplib data (defined once in rdplib_data.cpp; data_names.txt points at the line below so the name map knows its address):

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" rdp_stat* g_0x00627604;   // g_rdp_stat
extern "C" void* g_0x00809498;   // s_discard_log
extern "C" fast_malloc_pool_t g_0x0080afc0[4];   // g_fast_malloc_pool
extern "C" list_t g_0x0080b0a0;   // g_malloc_memory
extern "C" unsigned int g_0x0080949c;   // s_last_retire
extern "C" unsigned char g_0x008094a0[120];   // net_error_string
extern "C" char g_0x0080a740[0x880];   // rdp_stat_struct
extern "C" const char g_0x005e9034[];   // s_sync_cookie
extern "C" int g_0x006266cc;   // g_next_local_port
extern "C" unsigned int g_0x0062698c[];   // rdp_crc_table
extern "C" unsigned int g_0x00626d8c[];   // SP1
extern "C" unsigned int g_0x00626e8c[];   // SP2
extern "C" unsigned int g_0x00626f8c[];   // SP3
extern "C" unsigned int g_0x0062708c[];   // SP4
extern "C" unsigned int g_0x0062718c[];   // SP5
extern "C" unsigned int g_0x0062728c[];   // SP6
extern "C" unsigned int g_0x0062738c[];   // SP7
extern "C" unsigned int g_0x0062748c[];   // SP8
extern "C" int g_0x00809494;   // g_fast_malloc_ready

#endif // RDPLIB_H
