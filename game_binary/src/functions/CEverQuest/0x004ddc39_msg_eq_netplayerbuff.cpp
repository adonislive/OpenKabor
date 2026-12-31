#include "CEverQuest.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
// 0x004ddc39 msg_eq_netplayerbuff
// Mac and PPC name it, msg_eq_netplayerbuff(connection_t*, ...); ours was msg_zone_spawns (its label and file name were
// msg_eq_netplayer, the name of 0x004dd8de). Message 0x415F (ZoneSpawns): a buffer of EQNetPlayers, the count from the size.
// __cdecl, EH-prolog (new EQPlayer_l ctor-guard), GlobalAlloc + zlib inflate + per-player loop.
// STRUCTURE FROM GHIDRA DECOMPILE: alloc-fail is a BREAK; ONE GlobalFree after the loop;
// whole body wrapped in if (tempEntity != 0) { ... }.

#include <string.h>  // strcmp (the real C runtime header)
#include "zlib.h"    // zlib 1.1.3's (include/): z_stream, inflateInit2_ 0x00568020, inflate 0x00568150, inflateEnd 0x00567fd0
extern "C" {

    // each "extern" line below that names a data file is defined there
    EQPlayer* g_EntityArray[];   // 0x0078c47c; EQP_IDArray
    extern int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World (CEverQuest_data.cpp)
    extern char g_0x0079140c[64];     // g_GroupLeader (EQMisc.h)

    __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int, unsigned int);  // 0x005e3150 GlobalAlloc
    __declspec(dllimport) int   __stdcall GlobalFree(void*);                       // 0x005e3158 GlobalFree

    void UnscrambleBuffer(void*, int);                 // 0x004f25a7 (its old label: decryptNetworkBuffer)



    void send_message(int*, int, void*, int, int); // 0x0054e51a; send_message
    void FindPlayerPet(void*);                      // 0x004dd88e
}
extern z_stream g_0x006ec708; // 0x006ec708, 0x38 B (was 7 int fields: g_0x006ec708 next_in, g_0x006ec70c avail_in, g_0x006ec710 total_in, g_0x006ec714 next_out, g_0x006ec718 avail_out, g_0x006ec71c total_out, g_0x006ec734 data_type)
extern int g_0x007952f8; // ZoneInfoRecvd
#include "EQMissile.h"
int FindGuildIndex(int guildId);   // definer's C++ declaration; 0x0054c5d5
#include "EQMisc.h"   // EQNetPlayer
int __cdecl UnPackNetPlayer(EQPlayer* targetEntity, EQNetPlayer* net, int);   // UnPackNetPlayer 0x004f274b (Mac's types)

#include "EQPMInfo.h"
extern "C" char g_0x0076ebb8[];   // 0x0076ebb8, its own symbol



void __cdecl msg_eq_netplayerbuff(connection_t* connection, unsigned int opcode, char* data, unsigned int dataLen)   // 0x004ddc39
{
    EQPlayer* ne;
    int result;
    EQPlayer* tempEntity = (EQPlayer*)GlobalAlloc(0x40, sizeof(EQPlayer)); // 0x005e3150 (0x160: a scratch spawn UnPackNetPlayer fills)
    if (tempEntity != 0)
    {
    UnscrambleBuffer(data, dataLen);   // 0x004f25a7
    g_0x006ec708.next_in = (Bytef*)data;
    g_0x006ec708.avail_in = dataLen;
    g_0x006ec708.total_in = 0;
    g_0x006ec708.next_out = (Bytef*)g_0x0076ebb8;   // 0x0076ebb8
    g_0x006ec708.avail_out = 0x15e00;
    g_0x006ec708.total_out = 0;
    g_0x006ec708.data_type = 0;
    inflateInit2(&g_0x006ec708, 0xf);  // inflateInit2_ 0x00568020; ZLIB_VERSION "1.1.3" 0x00609370, sizeof(z_stream) 0x38
    inflate(&g_0x006ec708, Z_FINISH);  // 0x00568150; Z_FINISH = 4
    unsigned int total = g_0x006ec708.total_out;
    inflateEnd(&g_0x006ec708);  // 0x00567fd0
    unsigned int count = total / 0xe0;
    if (count == 0)
        goto freemem;
    {
        EQNetPlayer* record = (EQNetPlayer*)g_0x0076ebb8;   // the inflated records (next_out above); 0x0076ebb8
        while (count != 0) {
            result = UnPackNetPlayer(tempEntity, record, 0);   // 0x004f274b
            if (g_pEntityList != 0) {
                unsigned short sid = tempEntity->SpawnId;
                EQPlayer* existing;
                if (sid > 0 && sid < 0x1388)
                    existing = g_EntityArray[sid];
                else
                    existing = 0;
                if (existing != 0)
                    break;
            }
            ne = (EQPlayer*)new EQPlayer(tempEntity, 0, 0, 0, 0); // 0x00506802
            if (ne == 0)
                goto allocfail;
            if ((char)(ne)->Type == 0 &&
                ne->GuildId != -1 &&
                FindGuildIndex(ne->GuildId) == -1) {   // 0x0054c5d5
                int guildId = ne->GuildId;
                send_message(&g_world, OP_GetGuildsList, &guildId, 4, 1);   // 0x0054e51a
            }
            if ((char)(ne)->Class == CLASS_MONK_GM) {
                ne->Texture = 4;
                (g_pDisplay)->SwapNPCMaterials(ne); // 0x0049f248
                unsigned char face = ne->Face;
                if (face > 0)
                    (g_pDisplay)->SwapFace(ne, face, 0); // 0x004a0e67
            }
            if (result == 2) {
                EQPMInfo* actor = ne->ActorInfo;
                if (actor != 0)
                    actor->MovementRepeatCount = 1;
            }
            if ((unsigned int)(g_pDisplay->GameTimeMs - (int)(ne)->ActorInfo->LastRenderTime) > 0x2ee0)
                (g_pDisplay)->DoFloorCheck(ne, // 0x005046cf
                    ne->Y,
                    ne->X,
                    ne->Z);
            ne->ActorInfo->LastRenderTime = g_pDisplay->GameTimeMs;
            (g_pDisplay)->UpdatePlayerActor(ne); // 0x004af76e
            if ((char)(ne)->Type == 0 && g_GroupLeader[0] != 0) {
                for (int member = 0; member < 5; member++) {
                    if (g_GroupNames[member][0] != 0 && strcmp(g_GroupNames[member], ne->Name) == 0)  // 0x005c6940
                        g_GroupMembers[member] = ne;
                }
            }
            FindPlayerPet(ne);   // 0x004dd88e
            if (g_pCharInfo != 0 &&
                strcmp(g_pCharInfo->Name, ne->Name) == 0) {  // 0x005c6940
                g_pSelf = (EQPlayer*)(int)ne;
                ne->StandingState = 0x64;
                g_pCharInfo->StandingState = 0x64;
                g_pControlledPlayer = g_pSelf;
                g_pControlledMissile = 0;
                (g_pDisplay)->SetViewActor((int)(ne)->ActorInfo->ActorInstance); // 0x004ac9f7
                g_0x007952f8 = 1;
            }
            --count;
            record++;
        }
    }
    goto freemem;
allocfail:
    g_pEverQuest->AbortRequested = 1;
    GlobalFree(tempEntity); // 0x005e3158
    return;
freemem:
    GlobalFree(tempEntity); // 0x005e3158
    }
}
