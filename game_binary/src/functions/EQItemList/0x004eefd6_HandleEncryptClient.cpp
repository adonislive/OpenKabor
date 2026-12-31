// 0x004eefd6 HandleEncryptClient (Mac's and PPC's HandleEncryptClient(char*, connection_t*), the handler of the server's encrypt-client message: it stores the server's public key, makes the session key and replies with OP_EncryptKey; ours was GenerateSessionKeys)
// __EH_prolog cookie 0x005daf74
// __cdecl, takes the message (char*, read as InputPacket_eefd6) via [EBP+8] and the connection via [EBP+0xC]

#include <stdlib.h>  // free, malloc (the real C runtime header)
#include "Packets.h"   // the message records this file uses
#include "EQMisc.h"
extern "C" void  __cdecl send_message(int, int, void*, int, int); // 0x0054e51a; send_message

struct RefObj_eefd6 {
    int field_0;
    int field_4;
    int field_8;
    int field_C;
};


struct Creator;

struct Creator {   // the ref-counted value class (BitArray family)
    RefObj_eefd6* rep;
    int           m_other;
    Creator(int initFlag, int initParam);              // 0x00556b47
    __declspec(nothrow) Creator(const Creator& src); // 0x00556b7c
    ~Creator();                                          // 0x00556bf1
    Creator& operator=(Creator rhs);             // 0x00556b92
};

struct KeyDataState_eefd6 {
    int* buffer;
    int  fieldLen;
    int  count;
    int  fieldC;
};

struct GlobalKeyState_eefd6 {
    KeyDataState_eefd6* state1;
    int                  field_4;
    KeyDataState_eefd6* state2;
    int                  field_C;
};

struct S_004b4bee { Creator initializeAndCallFunction(Creator* src); };   // definer's declaration (?initializeAndCallFunction@S_004b4bee@@QAE?AUCreator@@PAU2@@Z, 0x004b4bee)
extern "C" GlobalKeyState_eefd6 g_ServerPublicKey;   // 0x007870b0

struct connection_t;   // rdplib.h's record; the connection the reply goes out on

struct InputPacket_eefd6 {
    vlMsg block1;
    vlMsg block2;
};

int __cdecl HandleEncryptClient(char* data, connection_t* conn)   // 0x004eefd6
{
    InputPacket_eefd6* pkt = (InputPacket_eefd6*)data;   // the message: the server's public key, two vlMsg blocks
    Creator obj1(0, 0);
    Creator obj2(0, 0);

    g_SessionKey  = (__int64)(RandNbr() % 0x100);
    g_SessionKey |= (__int64)((RandNbr() % 0x100) << 8);
    g_SessionKey |= (__int64)((RandNbr() % 0x100) << 16);
    g_SessionKey |= (__int64)((RandNbr() % 0x100) << 24);
    g_SessionKey |= (__int64)(RandNbr() % 0x100) << 32;
    g_SessionKey |= (__int64)(RandNbr() % 0x100) << 40;
    g_SessionKey |= (__int64)(RandNbr() % 0x100) << 48;
    __int64 t7 = (__int64)(RandNbr() % 0x100) << 56;
    g_SessionKey |= t7;

    // Process block 1
    g_ServerPublicKey.field_4          = pkt->block1.negative;   // 0x007870b0
    g_ServerPublicKey.state1->fieldC   = pkt->block1.share;   // 0x007870b0
    g_ServerPublicKey.state1->count    = pkt->block1.n;   // 0x007870b0
    int cnt = g_ServerPublicKey.state1->count;   // 0x007870b0
    g_ServerPublicKey.state1->fieldLen = pkt->block1.z;   // 0x007870b0
    g_ServerPublicKey.state1->buffer   = (int*)malloc(0x100);  // 0x007870b0; 0x005c8414
    int j;
    for (j = 0; j < cnt; j++) {
        g_ServerPublicKey.state1->buffer[j] = pkt->block1.array[j];   // 0x007870b0
    }

    // Process block 2
    g_ServerPublicKey.field_C          = pkt->block2.negative;   // 0x007870b0
    g_ServerPublicKey.state2->fieldC   = pkt->block2.share;   // 0x007870b0
    g_ServerPublicKey.state2->count    = pkt->block2.n;   // 0x007870b0
    cnt = g_ServerPublicKey.state2->count;   // 0x007870b0
    g_ServerPublicKey.state2->fieldLen = pkt->block2.z;   // 0x007870b0
    g_ServerPublicKey.state2->buffer   = (int*)malloc(0x100);  // 0x007870b0; 0x005c8414
    int i;
    for (i = 0; i < cnt; i++) {
        g_ServerPublicKey.state2->buffer[i] = pkt->block2.array[i];   // 0x007870b0
    }

    // Third object built from session key
    Creator obj3((int)g_SessionKey, ((int*)&g_SessionKey)[1]);

    obj1 = ((S_004b4bee*)&g_ServerPublicKey)->initializeAndCallFunction(&obj3);   // 0x007870b0; 0x004b4bee

    // Build outgoing block from obj1
    vlMsg outBlock;   // message 0x41E5
    outBlock.negative  = obj1.m_other;
    outBlock.share  = obj1.rep->field_C;
    outBlock.n    = obj1.rep->field_8;
    outBlock.z = obj1.rep->field_4;
    int m = outBlock.n;
    for (int k = 0; k < m; k++) {
        outBlock.array[k] = ((int*)obj1.rep->field_0)[k];
    }

    send_message((int)&conn, OP_EncryptKey, &outBlock, sizeof(outBlock), 1);   // 0x0054e51a

    if (g_ServerPublicKey.state1->buffer)   // 0x007870b0
        free(g_ServerPublicKey.state1->buffer);  // 0x007870b0; 0x005c7bed
    if (g_ServerPublicKey.state2->buffer)   // 0x007870b0
        free(g_ServerPublicKey.state2->buffer);  // 0x007870b0; 0x005c7bed
    return 1;
}
