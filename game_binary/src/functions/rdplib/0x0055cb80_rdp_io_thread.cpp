// 0x0055cb80 rdp_io_thread
// __cdecl, SEH __try/__except crash logger ("Vince's Thread"), network connection loop

#include <stdlib.h>  // free (the real C runtime header)
#include <stdio.h>  // fopen, fclose (the real C runtime header)
#include <time.h>  // ctime, time (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
// label: Winsock's timeval and fd_set and Win32's EXCEPTION_RECORD / EXCEPTION_POINTERS (their leading fields), declared here
// because the build declares its Win32 / Winsock calls itself (library_names.h) and includes no <windows.h>.
struct timeval_t { int tv_sec; int tv_usec; };                  // Winsock's timeval
struct fdset_t { unsigned int fd_count; int fd_array[64]; };    // Winsock's fd_set
// label: K_t, G_t, PktA, PktS and PktB group this function's locals so its frame keeps the original's slots (the Source shape note in
// the body); they are not data structures.
struct K_t { int stats_time; int timeout_ms; unsigned int elapsed; int current_connection; };
struct G_t { int select_result; rdp_t* cs; timeval_t* current_timeout; int max_socket; };
struct PktA { addr16 conn_id; int connection_info[4]; int addr_len; };
struct PktS { unsigned int psz; };
struct PktB { addr16 sender_addr; unsigned int packet_buffer[134]; };

struct ExcRecord { unsigned int ExceptionCode; unsigned int ExceptionFlags; void* prev; void* ExceptionAddress; };   // Win32's EXCEPTION_RECORD
struct ExcPointers { ExcRecord* ExceptionRecord; void* ContextRecord; };   // Win32's EXCEPTION_POINTERS

extern "C" unsigned long __cdecl _exception_code(void);
extern "C" void* __cdecl _exception_info(void);
extern "C" int __cdecl memcmp(const void*, const void*, unsigned int);
#pragma intrinsic(memcmp)
extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)

extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);  // 0x005e3138 EnterCriticalSection
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);  // 0x005e313c LeaveCriticalSection
extern "C" __declspec(dllimport) void __stdcall Sleep(int);    // 0x005e315c Sleep
extern "C" __declspec(dllimport) void __stdcall ExitThread(int);    // 0x005e31f0 ExitThread
extern int g_0x00809490; // label: no name in Mac's symbols or rdp-main2, so it keeps its address name; the handler below sets it to 1 and nothing reads it

// eventq_get_event_timeout 0x00563c50 (rdplib.h)
// serial_get_time_next_recv 0x005639e0 (rdplib.h)
// sleep_ms 0x00562ff0 (rdplib.h)
extern "C" int        __stdcall select(int, void*, void*, void*, void*);   // 0x0056cfde _select@20 (library_names.h:160; WSOCK32 linker stub; this file's types kept)
// serial_recv_from 0x00563340 (rdplib.h)
// rdp_handle_data_recv 0x0055be40 (rdplib.h)
// serial_set_time_next_recv 0x005639c0 (rdplib.h)
extern "C" int        __stdcall __WSAFDIsSet(int, void*);   // 0x0056cfd8 ___WSAFDIsSet@8 (library_names.h:159; WSOCK32 linker stub; this file's types kept)
extern "C" int        __stdcall recvfrom(int, char*, int, int, void*, int*);   // 0x0056cfc6 _recvfrom@24 (library_names.h:156; WSOCK32 linker stub; this file's types kept)
// rdp_handle_icmp_recv 0x0055c600 (rdplib.h)
// pqueue_peek_head 0x005618d0 (rdplib.h)
// connhash_lock 0x00561ab0 (rdplib.h)
// connection_event_process 0x0055ea50 (rdplib.h)
// connection_linger_expired 0x0055ec60 (rdplib.h)
// connhash_subref 0x00561c20 (rdplib.h)
// fast_malloc 0x005611b0 (rdplib.h)
// msg_arrival_init_disconnect_msg 0x00561510 (rdplib.h)
// fast_free 0x005613b0 (rdplib.h)
// msg_arrival_prepare_for_rxq 0x00561450 (rdplib.h)
// list_add_tail 0x00561dd0 (rdplib.h)
// usemaphore_increment 0x00561d30 (rdplib.h)
// pqueue_resort_by_link 0x00561820 (rdplib.h)
// pqueue_remove_by_link 0x005616b0 (rdplib.h)
// connection_destroy 0x0055e180 (rdplib.h)
// rdp_destroy_internal 0x0055ca10 (rdplib.h)

// Source shape: a VARARGS callee declaration FLUSHES the pending __cdecl stack cleanup accumulated
// BEFORE it. c2 accumulates `add esp,K` across consecutive calls in one basic block, but a call
// whose prototype ends in `...` forces the pending amount to be flushed first, then starts its own
// accumulation. Measured on 0x0055cb80: `f1;f3;f2` with plain
// prototypes emits ONE `add esp,0x18`; the same calls with the middle callee declared varargs
// emits `add esp,4` then `add esp,0x14`. The way out: declare the callee with a FIXED arity, or call it
// through a cast to a fixed-arity function-pointer type at that one site (still a `call rel32`).
// Here: sprintf and fprintf are CRT varargs but the original was built with fixed arity.
typedef int (__cdecl* sprintf3_t)(char*, const char*, const char*);   // the fixed arity the original was built with (see the Source shape note above), for the real varargs sprintf


#pragma optimize("t", on)
static __inline int ReportException(ExcPointers* ep)
{
    char buf[256];
    ((sprintf3_t)sprintf)(buf, "%sVince_Exception.txt", "P:\\studio\\equest\\zonedata\\");  // 0x005c5f6c; 0x00626780; 0x006265cc
    void* f = fopen(buf, "at");  // 0x005c7486; 0x005fe6e4
    if (f) {
        if (ep) {
            fprintf((FILE*)f, "%s Code = %08x addr = %08x", "Exception in Vince's Thread",  // 0x005c7a06; 0x00626764; 0x006267c8
                         ep->ExceptionRecord->ExceptionCode,
                         ep->ExceptionRecord->ExceptionAddress);
        } else {
            fprintf((FILE*)f, "No exception data available");  // 0x005c7a06; 0x00626748
        }
        fclose((FILE *)(f));  // 0x005c72c1
    }
    return 1;
}

static __inline int HasMsg(int conn)   // disconnected, and the disconnect message not yet queued
{
    return ((connection_t*)conn)->tx_connected == 0 && ((connection_t*)conn)->tx_enqueued_disconnect_msg == 0;
}

static __inline void ReleaseConnection(int c)
{
    rdp_t* owner = ((connection_t*)c)->cn_rdp;
    LeaveCriticalSection(&((connection_t*)c)->cn_lock); // 0x005e313c
    c = (int)connhash_subref(&owner->addr_map, (connection_t*)(c));   // 0x00561c20; the (int) takes the dropped (int*)'s place, so this line keeps its cast count (this file's scope table's $T name)
    if (c != 0) {
        EnterCriticalSection(&owner->conn_eventq.lock); // 0x005e3138
        pqueue_remove_by_link((pqueue_t*)&owner->conn_eventq.q, (qlink*)&((connection_t*)c)->cn_event_queue_link);   // 0x005616b0; both same-type casts kept on purpose: this file's cast count places its scope table by its $T name (src/link_facts/scope_tables.txt)
        LeaveCriticalSection(&owner->conn_eventq.lock); // 0x005e313c
        connection_destroy((connection_t*)(c));   // 0x0055e180
        free((void*)c);  // 0x005c7bed
    }
}

static __inline void ServiceConnection(rdp_t* cs, int conn, int last_process_time_ms, int* connection_info)
{
    void* memory_block;
    connection_event_process((connection_t*)(conn), last_process_time_ms, (timeout_data*)(connection_info));   // 0x0055ea50; keep both casts: this object's scope table is placed by its $T name (src/link_facts/scope_tables.txt), and dropping a cast here renames it (measured, $T2704 -> $T2703: 0 of 4)
    if (connection_linger_expired((connection_t*)conn) != 0) {   // 0x0055ec60; this cast is offset by the same-type cast DrainPending dropped, which keeps this file's cast count
        memory_block = (void*)connhash_subref((connhash_t*)&cs->addr_map, (connection_t*)(conn));   // 0x00561c20; the same-type (connhash_t*) takes the dropped (int*)'s place, so this line keeps its cast count (this file's scope table's $T name)
    } else {
        if (HasMsg(conn)) {
            void* entry = fast_malloc((unsigned int)(sizeof(msg_arrival_t)));   // 0x005611b0; the same-type (unsigned int) cast is kept and the (void*) one dropped, offsetting the (connection_t*) cast two lines down: this file's cast count places its scope table by its $T name (src/link_facts/scope_tables.txt)
            int headItem;
            msg_arrival_init_disconnect_msg((msg_arrival_t*)(entry), (connection_t*)conn);   // 0x00561510
            if (((msg_arrival_t*)entry)->sender == 0
                    || ((msg_arrival_t*)entry)->sender->cn_closed == 0) {
                msg_arrival_prepare_for_rxq((msg_arrival_t*)(entry));   // 0x00561450
                EnterCriticalSection(&cs->message_rxq_mutex); // 0x005e3138

                list_t* listHead = &cs->message_rxq.list;
                headItem = (listHead->head != 0) ? (int)listHead->head->item : 0;
                ((msg_arrival_t*)entry)->enqueue_time = 0;
                list_add_tail((list_t*)(listHead), (rdp_link_t*)(entry));   // 0x00561dd0; the same-type (list_t*) keeps this file's cast count
                if (headItem == 0) usemaphore_increment((usemaphore_t*)&cs->receive_semaphore);   // 0x00561d30; the same-type cast keeps this file's cast count (its scope table's $T name)
                LeaveCriticalSection(&cs->message_rxq_mutex); // 0x005e313c
            } else {
                fast_free(entry);
            }
            ((connection_t*)conn)->tx_enqueued_disconnect_msg = 1;
        }
        EnterCriticalSection(&cs->conn_eventq.lock); // 0x005e3138
        if (memcmp(&((connection_t*)conn)->cn_event_time, connection_info, 8) != 0) {
            ((connection_t*)conn)->cn_event_time = *(timeout_data*)connection_info;
            pqueue_resort_by_link((pqueue_t*)&cs->conn_eventq.q, (qlink*)&((connection_t*)conn)->cn_event_queue_link);   // 0x00561820; both same-type casts kept on purpose, as at ReleaseConnection's call
        }
        LeaveCriticalSection(&cs->conn_eventq.lock); // 0x005e313c
    }

    ReleaseConnection(conn);
}

static __inline void DrainPending(rdp_t* cs)
{
    int bytes_received;
    unsigned char pending_addr[16];
    unsigned int pending_data[134];
    do {
        bytes_received = serial_recv_from(&cs->serial, (char*)(pending_data), 0x218, (sockaddr_com*)(pending_addr));   // 0x00563340; two casts, as before (this file's cast count)
        ((int)rdp_handle_data_recv(cs, (char*)(pending_data), (int)(int)(bytes_received), (unsigned char*)(pending_addr)));   // 0x0055be40; both (int) casts on bytes_received are its own type, kept on purpose: the outer one gives the callee's int packet_size, and without the inner one the scope table is $T2703, not $T2704 (measured, same as line 116)
    } while (bytes_received != -1);
}

// Link-steering item, NOT recovered source: a never-called function that names OutputDebugStringA, so the
// link resolves it at eqgame's place in its DLL's import order; /OPT:REF drops the function itself.
extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char*);
void tu_context_0055cb80_1() { OutputDebugStringA(0); }

// 0x0055cb80
void __cdecl rdp_io_thread(void* data)
{
    int remaining_time_ms;
    fdset_t socket_set;
    int last_process_time_ms;
    __try {
        G_t g;
        timeval_t timeout_value;


        K_t k;

        unsigned int tsp;
        int loop_start_time_ms;

        g.cs = (rdp_t*)data;
        g.current_timeout = 0;
        last_process_time_ms = ((int)time_get_ms() /* 0x00562fe0 */);
        remaining_time_ms = ((int)time_get_ms() /* 0x00562fe0 */);
        g.max_socket = 1;
        if (g.cs->udp_socket + 1 > g.max_socket) g.max_socket = g.cs->udp_socket + 1;
        if (g.cs->icmp_socket + 1 > g.max_socket) g.max_socket = g.cs->icmp_socket + 1;
        if (g.cs->ipx_socket + 1 > g.max_socket) g.max_socket = g.cs->ipx_socket + 1;
        do {
            if (g.cs->io_thread_running == 0) goto do_cleanup;

            socket_set.fd_count = 0;
            if (g.cs->udp_socket != -1) {
                socket_set.fd_array[0] = g.cs->udp_socket;
                socket_set.fd_count = 1;
            }
            if (g.cs->ipx_socket != -1 && socket_set.fd_count < 0x40) {
                socket_set.fd_array[socket_set.fd_count] = g.cs->ipx_socket;
                socket_set.fd_count++;
            }
            if (g.cs->icmp_socket != -1 && socket_set.fd_count < 0x40) {
                socket_set.fd_array[socket_set.fd_count] = g.cs->icmp_socket;
                socket_set.fd_count++;
            }

            EnterCriticalSection(&g.cs->conn_eventq.lock); // 0x005e3138
            g.current_timeout = ((timeval_t*)eventq_get_event_timeout((eventq_t*)&g.cs->conn_eventq, (timeval*)(&timeout_value)));   // 0x00563c50; its now same-type (eventq_t*) cast is kept for this file's cast count (its scope table is placed by its $T name, src/link_facts/scope_tables.txt)
            if (g.current_timeout != 0)
                k.timeout_ms = g.current_timeout->tv_usec / 1000 + g.current_timeout->tv_sec * 1000;
            else
                k.timeout_ms = -1;
            g.cs->wake_sent = 0;
            LeaveCriticalSection(&g.cs->conn_eventq.lock); // 0x005e313c

            if (g.cs->serial.file != (void*)-1) {   // a serial port is open
                loop_start_time_ms = serial_get_time_next_recv(&g.cs->serial) - ((int)time_get_ms() /* 0x00562fe0 */);
                loop_start_time_ms = loop_start_time_ms > 0 ? loop_start_time_ms * 1000 : 0;
                if (g.current_timeout == 0 || g.current_timeout->tv_usec > loop_start_time_ms
                        || g.current_timeout->tv_sec != 0) {
                    g.current_timeout = &timeout_value;
                    timeout_value.tv_sec = 0;
                    timeout_value.tv_usec = loop_start_time_ms;
                    k.timeout_ms = loop_start_time_ms / 1000;
                }
            }

            if (g.cs->serial.file == (void*)-1 || g.cs->ipx_socket != -1 || g.cs->udp_socket != -1) {
                if (g.current_timeout == 0 || g.current_timeout->tv_usec != 0 || g.current_timeout->tv_sec != 0) {
                    if (g.cs->ipx_socket == -1 && g.cs->udp_socket == -1) {
                        g.select_result = 0;
                        sleep_ms((unsigned int)(int)(100));
                    } else {
                        g.select_result = select(g.max_socket, &socket_set, 0, 0, g.current_timeout);   // 0x0056cfde
                    }
                } else {
                    tsp = ((int)time_get_ms() /* 0x00562fe0 */) - last_process_time_ms;
                    if (tsp < 4) {
                        k.timeout_ms = 4 - tsp;
                        sleep_ms((unsigned int)(int)(k.timeout_ms));
                    }
                    g.select_result = 2;
                }
            } else {
                sleep_ms((unsigned int)(int)(k.timeout_ms));
            }

            remaining_time_ms = ((int)time_get_ms() /* 0x00562fe0 */);
            if (g.cs->serial.file != (void*)-1) {
                
                
                if ((int)(((int)time_get_ms() /* 0x00562fe0 */) - serial_get_time_next_recv(&g.cs->serial)) > 0) {
                    DrainPending(g.cs);
                    serial_set_time_next_recv(&g.cs->serial, ((int)time_get_ms() /* 0x00562fe0 */) + 100);
                }
            }

            {
            PktS ps;
            PktB pb;
            {
            PktA pa;
            if (g.select_result > 0) {
                // Source shape: EVERY named local in this function is memory-class -- it gets a home
                // store at EVERY definition (measured on -0x124 last_process: 2 defs -> 2 stores).
                // So a 2-def constant carrier costs 2 surplus home stores. A SINGLE-def
                // carrier that REUSES an already-dead variable's slot costs 1 store and no new
                // slot, and the frame stays exact at 0x7f0. Do not give the carrier its
                // own name -- a fresh local takes a 14th slot (frame 0x7f4) wherever it is scoped
                // (region -> -0x3ac, try -> -0x20, function-scope -> disp8 slot; all measured).

                if (g.cs->udp_socket != -1 && __WSAFDIsSet(g.cs->udp_socket, &socket_set)) {   // 0x0056cfd8
                    do {
                        pa.addr_len = 0x10;
                        ps.psz = recvfrom(g.cs->udp_socket, (char*)pb.packet_buffer, 0x218, 0, &pb.sender_addr, &pa.addr_len);   // 0x0056cfc6
                        pa.connection_info[3] = ((int)rdp_handle_data_recv((rdp_t*)(g.cs), (char*)(pb.packet_buffer), (int)(int)(ps.psz), (unsigned char*)(&pb.sender_addr)));   // 0x0055be40
                        if (pa.connection_info[3] != 0) break;
                    } while (ps.psz != 0xffffffff);
                }

                if (g.cs->ipx_socket != -1 && __WSAFDIsSet(g.cs->ipx_socket, &socket_set)) {   // 0x0056cfd8
                    do {
                        memset(&pb.sender_addr, 0, 0x10);
                        pa.addr_len = 0x10;
                        ps.psz = recvfrom(g.cs->ipx_socket, (char*)pb.packet_buffer, 0x218, 0, &pb.sender_addr, &pa.addr_len);   // 0x0056cfc6
                        pa.connection_info[2] = ((int)rdp_handle_data_recv((rdp_t*)(g.cs), (char*)(pb.packet_buffer), (int)(int)(ps.psz), (unsigned char*)(&pb.sender_addr)));   // 0x0055be40
                        if (pa.connection_info[2] != 0) break;
                    } while (ps.psz != 0xffffffff);
                }
                if (g.cs->icmp_socket != -1 && __WSAFDIsSet(g.cs->icmp_socket, &socket_set)) {   // 0x0056cfd8
                    do {
                        pa.addr_len = 0x10;
                        memset(&pb.sender_addr, 0, 0x10);
                        ps.psz = recvfrom(g.cs->icmp_socket, (char*)pb.packet_buffer, 0x218, 0, &pb.sender_addr, &pa.addr_len);   // 0x0056cfc6
                        rdp_handle_icmp_recv((rdp_t*)(g.cs), (char*)(pb.packet_buffer), (int)(int)(ps.psz), (int)(&pb.sender_addr));   // 0x0055c600
                    } while (ps.psz != 0xffffffff);
                }
            } else {
                g_rdp_stat->retx_timeouts += 1;   // select timed out
            }

            k.stats_time = ((int)time_get_ms() /* 0x00562fe0 */);
            k.elapsed = k.stats_time - g.cs->last_sample;
            if (k.elapsed > 1000) {
                g.cs->bytes_per_second = (unsigned int)(g.cs->bytes_recvd * 1000) / k.elapsed;
                g.cs->duplicate_bytes_per_second = (unsigned int)(g.cs->duplicate_bytes_recvd * 1000) / k.elapsed;
                g.cs->bytes_recvd = 0;
                g.cs->duplicate_bytes_recvd = 0;
                g.cs->last_sample = k.stats_time;
            }
            last_process_time_ms = ((int)time_get_ms() /* 0x00562fe0 */);

            do {
                EnterCriticalSection(&g.cs->conn_eventq.lock); // 0x005e3138
                k.current_connection = (int)pqueue_peek_head(&g.cs->conn_eventq.q);   // 0x005618d0; the one cast moved from the argument to the result, which keeps this file's cast count (its scope table is placed by its $T name, src/link_facts/scope_tables.txt)
                if (k.current_connection == 0 || ((connection_t*)k.current_connection)->cn_event_time.infinite != 0
                        || (int)(last_process_time_ms - ((connection_t*)k.current_connection)->cn_event_time.time) < 0) {
                    k.current_connection = 0;
                } else {
                    pa.conn_id = ((connection_t*)k.current_connection)->tx_remote_addr;
                }
                LeaveCriticalSection(&g.cs->conn_eventq.lock); // 0x005e313c
                if (k.current_connection == 0) break;

                k.current_connection = (int)connhash_lock(&g.cs->addr_map, &pa.conn_id);   // 0x00561ab0; the one cast moved from the argument to the result, as at pqueue_peek_head's (0x005618d0) call above
                if (k.current_connection != 0) {
                    ServiceConnection(g.cs, k.current_connection, last_process_time_ms, pa.connection_info);
                }
            } while (1);
            }
            }
        } while (1);
do_cleanup:
        rdp_destroy_internal((rdp_t*)(g.cs));   // 0x0055ca10
        return;
    }
    __except (ReportException((ExcPointers*)_exception_info())) {
        void* f;
        char handler_buf[256];
        {
        int t = time(0);  // 0x005c664d
        ((sprintf3_t)sprintf)(handler_buf, "%sVince_Exception.txt", "P:\\studio\\equest\\zonedata\\");  // 0x005c5f6c; 0x00626780; 0x006265cc
        f = fopen(handler_buf, "at");  // 0x005c7486; 0x005fe6e4
        if (f) {
            ((int (__cdecl*)(void*, const char*, unsigned long, char*))fprintf)(f, "FATAL ERROR IN vinces thread : Code = %08x %s", _exception_code(), ctime((const time_t *)(&t)));  // 0x005c7a06; 0x005c788d; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); 0x00626798
            fclose((FILE *)(f));  // 0x005c72c1
        }
        g_0x00809490 = 1;
        Sleep(200); // 0x005e315c
        ExitThread(0); // 0x005e31f0
        }
    }
}


