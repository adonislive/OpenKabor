#include "CEverQuest.h"
#include "Packets.h"   // the constants this file now names
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
// 0x004dd8de msg_eq_netplayer
// Mac and PPC name it, msg_eq_netplayer(connection_t*, ...); the label had it, the code had msg_new_spawn. Message 0x426B
// (NewSpawn): one EQNetPlayer.
// __cdecl, __EH_prolog SEH frame from `(EQPlayer_l*)new EQPlayer(...)` (state at [EBP-4]). ; 0x00506802
// GlobalAlloc 0x160 scratch buffer, decrypt/decompress/UnPackNetPlayer, patch
// existing entity OR construct EQPlayer_l, guild checks, material/face swaps,
// floor check, party-name match loop, pet logic, visibility update.

#include <string.h>  // strcpy, strcmp (the real C runtime header)
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(int, int);   // 0x005e3150 GlobalAlloc fnptr slot
extern "C" __declspec(dllimport) int   __stdcall GlobalFree(void*);       // 0x005e3158 GlobalFree  fnptr slot
extern int g_0x007952f8;   // ZoneInfoRecvd
#include "EQMissile.h"
#include "EQPlayer.h"
#include "CDisplay.h"
#include "EQ_PC.h"
#include "EQPMInfo.h"

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)

extern "C" {
    void  UnscrambleBuffer(void*, int);                // 0x004f25a7 (its old label: decryptNetworkBuffer)
    int   DecompressBuffer(int, void*, int, int);      // 0x004dbc8c; DecompressBuffer


    void  send_message(int, int, void*, int, int); // 0x0054e51a; send_message/OpCode
    void  FindPlayerPet(int);                       // 0x004dd88e
}
int FindGuildIndex(int guildId);   // definer's C++ declaration; 0x0054c5d5
#include "EQMisc.h"   // EQNetPlayer
extern "C" char g_0x0079140c[64];   // g_GroupLeader (EQMisc.h)
int __cdecl UnPackNetPlayer(EQPlayer* targetEntity, EQNetPlayer* net, int);   // UnPackNetPlayer 0x004f274b (Mac's types)




void msg_eq_netplayer(connection_t* connection, unsigned int opcode, char* data, unsigned int dataLen)   // 0x004dd8de; data's own slot also holds UnPackNetPlayer 0x004f274b's result and the guild id it sends, as the original does (two separate locals read 0 of 4)
{
    EQNetPlayer localBuf;
    void* buffer = GlobalAlloc(0x40, 0x160); // 0x005e3150
    EQPlayer* player = 0;
    if (buffer == 0)
        return;
    UnscrambleBuffer(data, dataLen);   // 0x004f25a7
    DecompressBuffer((int)data, (char*)&localBuf, dataLen, 0xe0);   // 0x004dbc8c
    *(int*)&data = UnPackNetPlayer((EQPlayer*)(buffer), &localBuf, 1);   // 0x004f274b
    if (g_pEntityList != 0) {
        unsigned short spawnId = ((EQPlayer*)buffer)->SpawnId;
        if (spawnId > 0 && spawnId < 5000)
            player = g_EntityArray[spawnId];
        else
            player = 0;
        if (player != 0) {
            strcpy(player->Name, ((EQPlayer*)buffer)->Name);  // 0x005c63c0
            player->Level = (char)((EQPlayer*)buffer)->Level;
            player->HpMax = ((EQPlayer*)buffer)->HpMax;
            player->HpCurrent = ((EQPlayer*)buffer)->HpCurrent;
            GlobalFree(buffer); // 0x005e3158
            return;
        }
    }
    player = (EQPlayer*)new EQPlayer((EQPlayer*)(buffer), 0, 0, 0, 0); // 0x00506802
    GlobalFree(buffer); // 0x005e3158
    if (player == 0) {
        g_pEverQuest->AbortRequested = 1;
        return;
    }
    if ((char)(player)->Type == 0 &&
        player->GuildId != -1 &&
        FindGuildIndex(player->GuildId) == -1) {   // 0x0054c5d5
        int gid1 = player->GuildId;
        send_message((int)&g_world, OP_GetGuildsList, &gid1, 4, 1);   // 0x0054e51a
    }
    if (player->Class == CLASS_MONK_GM) {
        player->Texture = 4;
        g_pDisplay->SwapNPCMaterials(player); // 0x0049f248
        if (player->Face > 0) {
            g_pDisplay->SwapFace( // 0x004a0e67
                player, player->Face, 0);
        }
    }
    if (*(int*)&data == 2) {
        EQPMInfo* actor = player->ActorInfo;
        if (actor != 0)
            actor->MovementRepeatCount = 1;
    }
    if (g_pDisplay->GameTimeMs - player->ActorInfo->LastRenderTime > 0x2ee0) {
        g_pDisplay->DoFloorCheck( // 0x005046cf
            player, player->Y,
            player->X, player->Z);
    }
    player->ActorInfo->LastRenderTime = g_pDisplay->GameTimeMs;
    g_pDisplay->UpdatePlayerActor(player); // 0x004af76e
    if ((char)(player)->Type == 0 && g_GroupLeader[0] != 0) {
        for (int member = 0; member < 5; member++) {
            if (g_GroupNames[member][0] != 0 &&
                strcmp(g_GroupNames[member], player->Name) == 0) {  // 0x005c6940
                g_GroupMembers[member] = player;
            }
        }
    }
    FindPlayerPet((int)player);   // 0x004dd88e
    if (g_pCharInfo != 0 &&
        strcmp(g_pCharInfo->Name, player->Name) == 0) {  // 0x005c6940
        g_pSelf = (EQPlayer*)(int)player;
        player->StandingState = 0x64;
        g_pCharInfo->StandingState = 0x64;
        g_pControlledMissile = 0;
        g_pControlledPlayer = g_pSelf;
        g_pDisplay->SetViewActor((int)(player)->ActorInfo->ActorInstance); // 0x004ac9f7
        g_0x007952f8 = 1;
    }
    if ((char)(player)->Type == 0 &&
        player->GuildId != -1 &&
        FindGuildIndex(player->GuildId) == -1) {   // 0x0054c5d5
        *(int*)&data = player->GuildId;
        send_message((int)&g_world, OP_GetGuildsList, &data, 4, 1);   // 0x0054e51a
    }
    if (player->IsUntexturedHorse() != 0) { // 0x0051fc6d
        player->ForceInvisible(1); // 0x0051fcc9
    }
    if (player->Race == RACE_HORSE) {
        EQPlayer* rider = player->ActorInfo->Rider;
        if (rider != 0 && rider->HasInvalidRiderTexture() != 0) { // 0x0051fca6
            player->ForceInvisible(1); // 0x0051fcc9
        }
    }
    g_pDisplay->UpdatePlayerVisibility(g_pSelf); // 0x004af894
}
