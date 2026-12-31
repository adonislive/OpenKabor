// COMPILE_FLAGS: /Og /Oy
// 0x0055fe60 connection_sendv
// connhash_lock 0x00561ab0 (rdplib.h)
// rdp_unlock 0x0055bb30 (rdplib.h)
// fast_malloc 0x005611b0 (rdplib.h)
// msg_outgoing_init 0x005647a0 (rdplib.h)
// tx_enqueue_outgoing 0x0055f8f0 (rdplib.h)
// bitarray_setbit 0x00564640 (rdplib.h)
#include "rdplib.h"   // rdplib declarations (real names, one header)
// rdp_resort 0x0055ba20 (rdplib.h)

extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)

// 0x0055fe60
unsigned int __cdecl connection_sendv(connection_t* connectionHandle, iov_t* iovecArray, unsigned int iovecCount, unsigned int sendFlags, unsigned int reliabilityFlag)
{
    int result = 0;
    int iovecArrayIndex;
    int isReliable;

    if (connectionHandle == 0) {
        return 6;
    }
    unsigned int totalDataSize = 0;
    if (iovecCount > 0) {
        int* p = (int*)&iovecArray->size;   // label: the walk points at each iov_t's size (the original's pointer)
        int n = (int)iovecCount;
        do {
            totalDataSize += *p;
            p += sizeof(iov_t) / sizeof(int);
            n -= 1;
        } while (n != 0);
    }
    if (totalDataSize <= 0xc800) {
    isReliable = reliabilityFlag & 1;
    if (isReliable != 0 || totalDataSize <= 0x200) {
    if ((sendFlags & 0xffffff00) != 0) {
        return 6;
    }
    if ((reliabilityFlag & 0xfffffffe) != 0) {
        return 6;
    }
    connection_t* c = connectionHandle;
    connhash_lock(&c->cn_rdp->addr_map, (void*)&c->tx_remote_addr);   // 0x00561ab0
    if (c->tx_connected == 0) {
        result = 0xd;
        goto unlock;
    }
    if (c->tx_stopped != 0) {
        result = 0x11;
        goto unlock;
    }
    if (c->tx_fin_sent != 0) {
        result = 0x10;
        goto unlock;
    }
    if (0x1000 <= (((unsigned short)((short)c->tx_next_msgid - (short)c->tx_acked_thru) - 1) & 0xffff) + 1) {
        result = 0xf;
        goto unlock;
    }
    if ((unsigned int)(c->tx_delayed_packets.queue_size + c->tx_virgin_packets.queue_size + c->tx_outstanding_packets.queue_size) >
        c->tx_send_buffer_size) {
        result = 0xe;
        goto unlock;
    }
    if (isReliable != 0) {
        int flags = 0x200;
        int fragIdx;
        unsigned short fragmentCount = (unsigned short)((totalDataSize + 0x1ff) >> 9);
        unsigned int remaining = totalDataSize;
        int offset;
        if (1 < fragmentCount) {
            flags = 0xa00;
        }
        iovecArrayIndex = 0;
        offset = 0;
        fragIdx = 0;
        while ((unsigned short)fragIdx < fragmentCount) {
                unsigned int fragmentSize;
                if (remaining < 0x200) {
                    fragmentSize = remaining;
                }
                else {
                    fragmentSize = 0x200;
                }
                msg_outgoing_t* msg = (msg_outgoing_t*)fast_malloc(fragmentSize + 0x3a);   // 0x005611b0
                if (msg == 0) {
                    result = 2;
                    goto unlock;
                }
                flags = flags & 0xefff;
                if ((sendFlags != 0) && ((short)fragIdx == 0)) {
                    flags = flags | 0x1000;
                }
                msg->options = (unsigned short)flags;
                bitarray_setbit(&c->tx_outstanding_packet_mask,(unsigned int)(int)((((unsigned short)((short)c->tx_next_msgid - (short)c->tx_acked_thru) - 1) & 0xffff)));   // 0x00564640
                c->tx_time_last_guaranteed_send = time_get_ms() /* 0x00562fe0 */;
                short seq = (short)c->tx_next_msgid;
                c->tx_next_msgid = seq + 1;
                msg->msgid = seq;
                short messageFlags = (short)c->tx_next_fragid;
                msg->fragid = messageFlags;
                msg->frag_number = (short)fragIdx;
                msg->frag_total = fragmentCount;
                msg->stream = (unsigned char)sendFlags;
                msg->stream_seqnum = c->tx_guaranteed_stream_seqnum[sendFlags];
                msg_outgoing_init(msg);   // 0x005647a0
                unsigned int remainingBytes = fragmentSize;
                if (fragmentSize > 0) {
                    int* currentIovec = (int*)&iovecArray[iovecArrayIndex].size;   // label: the walk points at each iov_t's size (the original's pointer); its data pointer is the word before
                    do {
                        unsigned int bytesToCopy = *currentIovec - offset;
                        if (bytesToCopy >= remainingBytes) {
                            bytesToCopy = remainingBytes;
                        }
                        void* src = (void*)(currentIovec[-1] + offset);
                        void* dst = (void*)(msg->size + sizeof(msg_outgoing_t) + (int)msg);   // the data follows the msg_outgoing_t
                        memcpy(dst, src, bytesToCopy);
                        msg->size += bytesToCopy;
                        offset += bytesToCopy;
                        if (offset == *currentIovec) {
                            offset = 0;
                            iovecArrayIndex += 1;
                            currentIovec += sizeof(iov_t) / sizeof(int);
                        }
                        remainingBytes -= bytesToCopy;
                    } while (remainingBytes != 0);
                }
                if ((flags & 0x1000) != 0) {
                    unsigned char* pc = &c->tx_guaranteed_stream_seqnum[sendFlags];
                    *pc = *pc + 1;
                }
                tx_enqueue_outgoing(connectionHandle, msg);   // 0x0055f8f0
                remaining -= fragmentSize;
                fragIdx += 1;
        }
        if (1 < fragmentCount) {
            c->tx_next_fragid = c->tx_next_fragid + 1;
        }
    }
    else {
        short msgFlags = 0;
        if (sendFlags != 0) {
            msgFlags = 0x1000;
        }
        msg_outgoing_t* msg = (msg_outgoing_t*)fast_malloc(totalDataSize + 0x34);   // 0x005611b0
        msg->options = msgFlags;
        msg->stream = (unsigned char)sendFlags;
        msg_outgoing_init(msg);   // 0x005647a0
        if (iovecCount > 0) {
            iov_t* iv = iovecArray;
            unsigned int len;
            sendFlags = (int)iovecCount;
            do {
                len = iv->size;
                void* dst = (void*)(msg->size + sizeof(msg_outgoing_t) + (int)msg);   // the data follows the msg_outgoing_t
                void* src = iv->data;
                memcpy(dst, src, len);
                msg->size = len + msg->size;
                iv++;
                sendFlags = sendFlags - 1;
            } while (sendFlags != 0);
        }
        tx_enqueue_outgoing(connectionHandle, msg);   // 0x0055f8f0
    }
    rdp_resort(connectionHandle, 1);   // 0x0055ba20
unlock:
    rdp_unlock(connectionHandle);   // 0x0055bb30
    return result;
    }
    }
    return 0x12;
}
