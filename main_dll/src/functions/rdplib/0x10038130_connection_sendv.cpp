#include "rdplib.h"

// 0x10038130 connection_sendv (the Mac client's name) -- sends a message made of count pieces: reliable (1) up to 0xC800 bytes, in parts of 0x200
// (with 0 bytes nothing is sent), otherwise (0) up to 0x200. The messages of a stream above 0 are handed over in order. Returns 0, 2, 6 or 0xe to
// 0x13 (rdplib.h). Mistake of the DLL: it takes streams up to 255 but has numbers for 20
unsigned int __cdecl connection_sendv(connection_t* conn, iov_t* iov, unsigned int count, unsigned int stream, unsigned int reliable)
{
    int result = 0;
    int iovecArrayIndex;
    int isReliable;

    if (conn == 0) {
        return 6;
    }
    unsigned int totalDataSize = 0;
    if (count > 0) {
        int* pieceSize = (int*)&iov->size;
        int piecesLeft = count;
        do {
            totalDataSize += *pieceSize;
            pieceSize += sizeof(iov_t) / sizeof(int);
            piecesLeft -= 1;
        } while (piecesLeft != 0);
    }
    if (totalDataSize <= 0xc800) {
        isReliable = reliable & 1;
        if (isReliable != 0 || totalDataSize <= RDP_PART_SIZE) {
            if ((stream & 0xffffff00) != 0) {
                return 6;
            }
            if ((reliable & 0xfffffffe) != 0) {
                return 6;
            }
            connhash_lock(&conn->cn_rdp->addr_map, &conn->tx_remote_addr);
            if (conn->tx_connected == 0) {
                result = 0xe;
            } else if (conn->tx_stopped != 0) {
                result = 0x12;
            } else if (conn->tx_fin_sent != 0) {
                result = 0x11;
            } else if (0x400 <= (((unsigned short)(conn->tx_next_msgid - conn->tx_acked_thru) - 1) & 0xffff) + 1) {
                result = 0x10;   // tx_outstanding_packet_mask has 0x400 bits
            } else if ((conn->tx_delayed_packets.queue_size + conn->tx_virgin_packets.queue_size + conn->tx_outstanding_packets.queue_size) >
                       conn->tx_send_buffer_size) {
                result = 0xf;
            } else {
                if (isReliable != 0) {
                    int flags = RDP_FLAG_MSGID;
                    int fragIdx;
                    unsigned short fragmentCount = (unsigned short)((totalDataSize + RDP_PART_SIZE - 1) / RDP_PART_SIZE);
                    unsigned int remaining = totalDataSize;
                    int offset;
                    if (1 < fragmentCount) {
                        flags = RDP_FLAG_MSGID | RDP_FLAG_FRAGMENT;
                    }
                    iovecArrayIndex = 0;
                    offset = 0;
                    fragIdx = 0;
                    while ((unsigned short)fragIdx < fragmentCount) {
                        unsigned int fragmentSize;
                        if (remaining < RDP_PART_SIZE) {
                            fragmentSize = remaining;
                        } else {
                            fragmentSize = RDP_PART_SIZE;
                        }
                        msg_outgoing_t* msg = (msg_outgoing_t*)fast_malloc(fragmentSize + sizeof(msg_outgoing_t) + 0xa);
                        if (msg == 0) {
                            result = 2;
                            break;
                        }
                        flags = flags & 0xefff;   // without RDP_FLAG_SEQUENCED
                        if ((stream != 0) && ((short)fragIdx == 0)) {
                            flags = flags | RDP_FLAG_SEQUENCED;
                        }
                        msg->options = (unsigned short)flags;
                        bitarray_setbit(&conn->tx_outstanding_packet_mask,
                                        (((unsigned short)(conn->tx_next_msgid - conn->tx_acked_thru) - 1) & 0xffff));
                        conn->tx_time_last_guaranteed_send = time_get_ms();
                        short msgid = conn->tx_next_msgid;
                        conn->tx_next_msgid = msgid + 1;
                        msg->msgid = msgid;
                        short fragid = conn->tx_next_fragid;
                        msg->fragid = fragid;
                        msg->frag_number = (short)fragIdx;
                        msg->frag_total = fragmentCount;
                        msg->stream = (unsigned char)stream;
                        msg->stream_seqnum = conn->tx_guaranteed_stream_seqnum[stream];
                        msg_outgoing_init(msg);
                        unsigned int remainingBytes = fragmentSize;
                        if (fragmentSize > 0) {
                            int* currentIovec = (int*)&iov[iovecArrayIndex].size;
                            do {
                                unsigned int bytesToCopy = *currentIovec - offset;
                                if (bytesToCopy >= remainingBytes) {
                                    bytesToCopy = remainingBytes;
                                }
                                void* src = (void*)(currentIovec[-1] + offset);
                                void* dst = (void*)(msg->size + sizeof(msg_outgoing_t) + (int)msg);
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
                        if ((flags & RDP_FLAG_SEQUENCED) != 0) {
                            unsigned char* streamSeqnum = &conn->tx_guaranteed_stream_seqnum[stream];
                            *streamSeqnum = *streamSeqnum + 1;
                        }
                        tx_enqueue_outgoing(conn, msg);
                        remaining -= fragmentSize;
                        fragIdx += 1;
                    }
                    if (result == 0 && 1 < fragmentCount) {
                        conn->tx_next_fragid = conn->tx_next_fragid + 1;
                    }
                } else {
                    short msgFlags = 0;
                    if (stream != 0) {
                        msgFlags = RDP_FLAG_SEQUENCED;
                    }
                    msg_outgoing_t* msg = (msg_outgoing_t*)fast_malloc(totalDataSize + sizeof(msg_outgoing_t) + 4);
                    msg->options = msgFlags;
                    msg->stream = (unsigned char)stream;
                    msg_outgoing_init(msg);
                    if (count > 0) {
                        iov_t* piece = iov;
                        unsigned int len;
                        stream = count;   // from here on stream counts the pieces
                        do {
                            len = piece->size;
                            void* dst = (void*)(msg->size + sizeof(msg_outgoing_t) + (int)msg);
                            void* src = piece->data;
                            memcpy(dst, src, len);
                            msg->size = len + msg->size;
                            piece++;
                            stream = stream - 1;
                        } while (stream != 0);
                    }
                    tx_enqueue_outgoing(conn, msg);
                }
                if (result == 0)
                    rdp_resort(conn, 1);
            }
            rdp_unlock(conn);
            return result;
        }
    }
    return 0x13;
}
