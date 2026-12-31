// 0x00536c36 CEverQuest::send_update_filters
extern "C" int g_0x00798bf4;
extern "C" void __cdecl send_message(int, int, void*, int, int);   // 0x0054e51a


#pragma optimize("y", off)
#include "CEverQuest.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQMisc.h"   // g_ServerFilter
extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
void CEverQuest::send_update_filters()   // 0x00536c36
{
    updateFilters pkt;   // message 0x41FF: the chat filters
    pkt.guild_chat = g_filter_guild_chat;
    pkt.socials = g_filter_socials;
    pkt.group_chat = g_filter_group_chat;
    pkt.shouts = g_filter_shouts;
    pkt.auctions = g_filter_auctions;
    pkt.oocs = g_filter_oocs;
    pkt.my_misses = g_filter_my_misses;
    pkt.other_miss = g_filter_other_miss;
    pkt.other_hit = g_filter_other_hit;
    pkt.atk_miss_me = g_filter_atk_miss_me;
    pkt.pcspells = g_filter_pcspells;
    pkt.bardsongs = g_filter_bardsongs;
    pkt.npcspells = g_filter_npcspells;
    pkt.dmgshields = g_filter_dmgshields;
    pkt.criticalspells = g_filter_criticalspells;
    pkt.criticalmelee = g_filter_criticalmelee;
    pkt.server_filter = g_ServerFilter;
    send_message((int)&g_world, OP_SetServerFilter, &pkt, sizeof(pkt), 1);   // 0x0054e51a
}
#pragma optimize("y", on)
