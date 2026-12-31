// COMPILE_FLAGS: /Og /Ot /Oy /Ob1 /Gf /Gs
// 0x00563640 serial_tx_write
// __cdecl; ESI=node(saved), EDI=contextHandle; EBX=0 return cache; param slot reused as bytesWritten
// real struct members instead of (base+offset) int arithmetic -- different IL tree,
// no ADD to CSE, so the LEA[node+0x24] address-CSE should never form.

#include "rdplib.h"   // rdplib declarations (real names, one header)

extern "C" __declspec(dllimport) int __stdcall WriteFile(void* hFile, const void* buf, unsigned long len,
                                    unsigned long* written, void* overlapped);   // 0x005e31d8 WriteFile
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* h);   // 0x005e3214 CloseHandle
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError(void);   // 0x005e314c GetLastError

// fast_free 0x005613b0 (rdplib.h)
// list_add_tail 0x00561dd0 (rdplib.h)

#pragma optimize("t", on)
// 0x00563640
unsigned int __cdecl serial_tx_write(serial_t* contextHandle, serial_tx_buf_t* node)
{
    unsigned long bytesWritten;
    int result = 0;

    if (WriteFile(contextHandle->file, // 0x005e31d8
                     (char*)(node + 1),   // the frame follows the serial_tx_buf_t
                     node->write_size,
                     &bytesWritten,
                     node->o) != 0) {
        if (bytesWritten == node->write_size)
            ++contextHandle->stats.instant_writes;
        else
            ++contextHandle->stats.partial_writes;
        CloseHandle((void*)node->o[4]); // the OVERLAPPED's hEvent // 0x005e3214
        fast_free(node);
    } else {
        unsigned long err = GetLastError(); // 0x005e314c
        if (err == 0x3e5) {   // ERROR_IO_PENDING: keep it on tx_in_progress
            node->link.item = node;
            node->start_time = time_get_ms() /* 0x00562fe0 */;
            tx_bufq_t* list = &contextHandle->tx_in_progress;
            list->bytes += node->write_size;
            list_add_tail((list_t*)(list), (rdp_link_t*)(node));   // 0x00561dd0
        } else {
            if (err == 0x6f8 || err == 8) {   // ERROR_INVALID_USER_BUFFER, ERROR_NOT_ENOUGH_MEMORY
                ++contextHandle->stats.try_again;
                result = 5;
            } else {
                ++contextHandle->stats.failed_writes;
                contextHandle->stats.fail_error = err;
                contextHandle->file = (void*)0xffffffff;
                result = 1;
            }
            CloseHandle((void*)node->o[4]); // the OVERLAPPED's hEvent // 0x005e3214
            fast_free(node);
        }
    }
    return result;
}
