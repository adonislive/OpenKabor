#include "EQMisc.h"   // netphysicsinfo / tp_coords, for Packets.h's position records (first: EQ_Guide.h includes Packets.h); EqGetTime 0x004f35e0; _EverQuestinfo, g_EverQuestinfo
#include "EQ_Guide.h"
#include "Packets.h"   // the message records the inline cases read
#include "ChannelServerApi.h"   // ChannelServerApi::GetNextField 0x0049ce9f, a static member
#include "EQ_CharCreateS.h"
#include "EQ_CharSelS.h"
#include "EQ_Requestor.h"
#include "EQ_Book.h"
#include "EQ_HSlider2.h"
#include "EQ_HSlider.h"
#include "SoundManager.h"
#include "EqSoundManager.h"
#include "CDisplay.h"
#include "EQ_Container.h"
#include "CTradeWnd.h"
#include "CSpellBookWnd.h"
#include "CNoteWnd.h"
#include "CLootWnd.h"
#include "CMerchantWnd.h"
#include "CCharacterSelect.h"
#include "CBookWnd.h"
#include "EQ_Item.h"
#include "EQ_Note.h"
#include "EQ_PC.h"
extern "C" char g_0x007989c0;   // container of the data around 0x007989c0
extern "C" char g_0x007ce44c;   // container of the data around 0x007ce44c
extern "C" char g_0x007985f0;   // container of the data around 0x007985f0
#include <time.h>  // time (the real C runtime header)
#include <string.h>  // strlen, strcpy, strcmp, strcat, _stricmp (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include <stdlib.h>  // atoi, _itoa (the real C runtime header)
#include "zlib.h"    // zlib 1.1.3's (include/): z_stream, inflateInit2_ 0x00568020, inflate 0x00568150, inflateEnd 0x00567fd0
#include "EQSwitch.h"
// 0x004e829f CEverQuest_HandleWorldMessage
// Member function, ECX=this; args: (connection_t* conn, unsigned int opcode, char* data, unsigned int len)
// Large switch(opcode) -> binary-search comparison tree. Cases converge at exit 0x004ec831.
#include "EQMoneyList.h"
#include "EQPlayer.h"
#include "EQ_Main.h"
typedef unsigned int size_t;
#include "EQ_Overlay.h"
struct connection_t;
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member -- EQ_Note's dtor body here)
class UdpManager {
public:
    void ProcessIcmpErrors();
};
}

extern "C" {
    extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE (varargs) -- own pick-any copy
    // world-message sub-handlers (data arg)
    void  __cdecl msg_wldgroup(char*);   // 0x004dc47c; msg_wldgroup       (case 0x2026)
    void  __cdecl msg_inspect_answer(char*);   // 0x004e781c
// GENBODY_EXTERNS_BEGIN
    void  __cdecl msg_invite_guild(connection_t*, unsigned int, char*, unsigned int);   // 0x004dbfc5
    void  __cdecl msg_send_characters(connection_t*, int, char*, unsigned int);   // 0x004dd7a3
    void  __cdecl msg_levelup(connection_t*, unsigned int, char*, unsigned int);   // 0x004e06ef
    void  __cdecl msg_successful_hit(char*);   // 0x004e0907
    void  __cdecl msg_curhp(char*);   // 0x004e156c
    void  __cdecl msg_skillimprove(char*);   // 0x004e16b2
    void  __cdecl msg_apply_poison(char*);   // 0x004e1778
    void  __cdecl msg_yell(char*);   // 0x004e17cc
    void  __cdecl msg_ability_change(char*);   // 0x004e1a0c
    void  __cdecl msg_translocate(char*);   // 0x004e1c3e
    void  __cdecl msg_resurrect(char*);   // 0x004e1f5f
    void  __cdecl msg_resurrect_complete(char*);   // 0x004e212b
    void  __cdecl msg_trader(char*);   // 0x004e2415
    void  __cdecl msg_lfg(char*);   // 0x004e246a
    void  __cdecl msg_trap_location(char*);   // 0x004e24ae
    void  __cdecl msg_reset_pmoney(char*);   // 0x004e250c
    void  __cdecl msg_reset_activated_skill(char*);   // 0x004e2550
    void  __cdecl msg_new_text(char*);   // 0x004e25a1
    void  __cdecl msg_loot_slot(char*);   // 0x004e2ca2
    void  __cdecl msg_consent_verify(char*);   // 0x004e3314
    void  __cdecl msg_handle_bazaar(connection_t*, unsigned int, char*, unsigned int);   // 0x004e34b4
    void  __cdecl msg_expansion_info(char*);   // 0x004e3be1
    void  __cdecl msg_delete_imoney(char*);   // 0x004e3e97
    void  __cdecl msg_delete_bmoney(char*);   // 0x004e41ce
    void  __cdecl msg_view_petition_response(char*);   // 0x004e43f7
    void  __cdecl msg_expup(char*);   // 0x004e4458
    void  __cdecl msg_altexpup(char*);   // 0x004e44a0
    void  __cdecl msg_stop_casting(char*, unsigned int);   // 0x004e4509
    void  __cdecl msg_guild_added(char*);   // 0x004e45ab
    void  __cdecl msg_grant_title(char*);   // 0x004e45eb
    void  __cdecl msg_surname(char*);   // 0x004e46d5
    void  __cdecl msg_guild_removed(char*);   // 0x004e473f
    void  __cdecl msg_guild_list(char*);   // 0x004e483f
    void  __cdecl msg_make_war(char*);   // 0x004e48df
    void  __cdecl msg_guild_war(char*);   // 0x004e493c
    void  __cdecl msg_guild_peace(char*);   // 0x004e4b09
    void  __cdecl msg_trade_money(char*);   // 0x004e6f35
    void  __cdecl msg_cancel_trade(char*);   // 0x004e7075
    void  __cdecl msg_req_trade(char*);   // 0x004e7231
    void  __cdecl msg_refuse_trade(char*);   // 0x004e7554
    void  __cdecl msg_ready_trade(char*);   // 0x004e75e4
    void  __cdecl msg_do_trade();   // 0x004e7628
    void  __cdecl msg_inspect_answer(char*);   // 0x004e781c
    void  __cdecl msg_request_inspect_item(char*);   // 0x004e81c6
    void  __cdecl msg_spell_worn_off(char*);   // 0x004e81ef
// GENBODY_EXTERNS_END
}

// The definers' C++ declarations of the names the declarations above and below used to spell (B group):
__declspec(nothrow) void __cdecl msg_teleport_index(connection_t* conn, unsigned int opcode, char* data, unsigned int len);   // 0x00524560 (Mac's name)
struct Stamina_Struct;   // a definer parameter type (Packets.h)
struct msgCorpseXYZ;   // a definer parameter type (Packets.h)
struct DuelChallenge_Struct;   // a definer parameter type (Packets.h)
struct Inspect_Struct;   // a definer parameter type (Packets.h)
struct TradeRequest_Struct;   // a definer parameter type (Packets.h)
struct chngName;   // a definer parameter type (Packets.h)
struct MsgPetInfo;   // a definer parameter type (Packets.h)
struct ClientDiscipline_Struct;   // a definer parameter type (Packets.h)
struct nameInt;   // a definer parameter type (Packets.h)
struct sacrificeMsg;   // a definer parameter type (Packets.h)
struct req_merchant;   // a definer parameter type (Packets.h)
struct sell_msg;   // a definer parameter type (Packets.h)
struct petitionQtype;   // a definer parameter type (Packets.h)
struct stealMsg;   // a definer parameter type (Packets.h)
struct chestLock;   // a definer parameter type (Packets.h)
struct aaList;   // a definer parameter type (Packets.h)
struct req_guildmaster;   // a definer parameter type (Packets.h)
struct fileList;   // a definer parameter type (Packets.h)
struct send_eq2;   // a definer parameter type (Packets.h)
struct tradeitem;   // a definer parameter type (Packets.h)
struct particleMsg;   // a definer parameter type (Packets.h)
struct who_response;   // a definer parameter type (Packets.h)
struct clearSlot;   // a definer parameter type (Packets.h)
struct trademoney;   // a definer parameter type (Packets.h)
struct req_bzr_merchant;   // a definer parameter type (Packets.h)
struct bzrBuyMsg;   // a definer parameter type (Packets.h)
__declspec(nothrow) int __cdecl ProcessUpdateStats(unsigned short* movementPacket);   // definer's C++ declaration (?ProcessUpdateStats@@YAHPAG@Z; the callers below keep the old type void (char*)) // 0x004dbcf5
__declspec(nothrow) int __cdecl ParseNextLine(char *sourceText, char *outputBuffer, unsigned int *currentPosition, int maxOutputLength);   // definer's C++ declaration (?ParseNextLine@@YAHPAD0PAIH@Z; the callers below keep the old type int (char*, char*, int*, int)) // 0x004dbe80
__declspec(nothrow) int __cdecl stripfirstword(char* text);   // definer's C++ declaration (?stripfirstword@@YAHPAD@Z; the callers below keep the old type void (char*)) // 0x004dbf1c
__declspec(nothrow) void __cdecl msg_corpse_xyz(msgCorpseXYZ* msg);   // definer's C++ declaration (?msg_corpse_xyz@@YAXPAUmsgCorpseXYZ@@@Z; the callers below keep the old type void (char*)) // 0x004dcdd1
struct Petition;   // CEverQuest.h (included below) defines it
__declspec(nothrow) int __cdecl msg_pq_update(Petition* petition);   // definer's C++ declaration (?msg_pq_update@@YAHPAUPetition@@@Z) // 0x004dce71
__declspec(nothrow) int __cdecl msg_launchspell_info(int actionType, int spellSlot, int spellId);   // definer's C++ declaration (?msg_launchspell_info@@YAHHHH@Z; the callers below keep the old type void (int, int, int)) // 0x004dd19d
__declspec(nothrow) int __cdecl msg_move_item(int sourceSlotId, int destSlotId, int param3);   // definer's C++ declaration (?msg_move_item@@YAHHHH@Z; the callers below keep the old type int (int, int, int)) // 0x004dd564
__declspec(nothrow) void msg_eq_netplayer(connection_t* connection, unsigned int opcode, char* data, unsigned int dataLen);   // definer's C++ declaration (?msg_eq_netplayer@@YAXPAUconnection_t@@IPADI@Z) // 0x004dd8de
__declspec(nothrow) void __cdecl msg_eq_netplayerbuff(connection_t* connection, unsigned int opcode, char* data, unsigned int dataLen);   // definer's C++ declaration (?msg_eq_netplayerbuff@@YAXPAUconnection_t@@IPADI@Z) // 0x004ddc39
__declspec(nothrow) void __cdecl msg_merchant_sell(int messageId, int opCode, sell_msg* msg);   // definer's C++ declaration (?msg_merchant_sell@@YAXHHPAUsell_msg@@@Z; the callers below keep the old type void (connection_t*, unsigned int, char*, unsigned int)) // 0x004ddf48
__declspec(nothrow) void __cdecl msg_vehicle_reset();   // definer's C++ declaration (?msg_vehicle_reset@@YAXXZ; the callers below keep the old type void (connection_t*, unsigned int, char*, unsigned int)) // 0x004de593
__declspec(nothrow) void __cdecl msg_req_guildmaster(unsigned char messageType, unsigned char opCode, req_guildmaster* msg);   // definer's C++ declaration (?msg_req_guildmaster@@YAXEEPAUreq_guildmaster@@@Z; the callers below keep the old type void (connection_t*, int, char*, unsigned int)) // 0x004de70a
__declspec(nothrow) void msg_snd_trader_eq(int connection, int opcode, send_eq2* msg);   // definer's C++ declaration (?msg_snd_trader_eq@@YAXHHPAUsend_eq2@@@Z; the callers below keep the old type void (connection_t*, int, char*, unsigned int)) // 0x004de9ac
__declspec(nothrow) void msg_snd_merchant_eq(int connection, int opcode, fileList* msg, int length);   // definer's C++ declaration (?msg_snd_merchant_eq@@YAXHHPAUfileList@@H@Z; the callers below keep the old type void (connection_t*, unsigned int, char*, unsigned int)) // 0x004dec8f
__declspec(nothrow) void msg_send_corpse_eq(EQ_Equipment* param);   // definer's C++ declaration (?msg_send_corpse_eq@@YAXPAVEQ_Equipment@@@Z; its call below casts the record's bytes) // 0x004df03d
__declspec(nothrow) void msg_send_corpse_notes(void* param);   // definer's C++ declaration (?msg_send_corpse_notes@@YAXPAX@Z; the callers below keep the old type void (char*)) // 0x004df1f5
__declspec(nothrow) void msg_send_corpse_con(void* param);   // definer's C++ declaration (?msg_send_corpse_con@@YAXPAX@Z; the callers below keep the old type void (char*)) // 0x004df3ab
__declspec(nothrow) void __cdecl HandleSpawnAppearanceMessage(int callerContext, int OpCode, int packetDataPtr);   // definer's C++ declaration (?HandleSpawnAppearanceMessage@@YAXHHH@Z; the callers below keep the old type void (connection_t*, int, char*, unsigned int)) // 0x004df52a
__declspec(nothrow) void __cdecl msg_beg(unsigned char unused_param1, unsigned char unused_param2, stealMsg* msg);   // definer's C++ declaration (?msg_beg@@YAXEEPAUstealMsg@@@Z; the callers below keep the old type void (connection_t*, int, char*, unsigned int)) // 0x004dff87
__declspec(nothrow) void __cdecl msg_steal(unsigned char p1, unsigned char p2, stealMsg* msg);   // definer's C++ declaration (?msg_steal@@YAXEEPAUstealMsg@@@Z; the callers below keep the old type void (connection_t*, unsigned int, char*, unsigned int)) // 0x004e019a
__declspec(nothrow) char __cdecl AddItemToLimboBuffer(EQ_Item* itemPtr, unsigned char checkForDuplicates);   // definer's C++ declaration (?AddItemToLimboBuffer@@YADPAVEQ_Item@@E@Z; the callers below keep the old type char (void*, int)) // 0x004e0625
__declspec(nothrow) void __cdecl msg_npc_say_text(int messageType, int npcId, int messageFlag, char* messageText);   // definer's C++ declaration (?msg_npc_say_text@@YAXHHHPAD@Z; the callers below keep the old type void (int, int, char*, int)) // 0x004e07b9
__declspec(nothrow) void __cdecl msg_sacrifice(sacrificeMsg* msg);   // definer's C++ declaration (?msg_sacrifice@@YAXPAUsacrificeMsg@@@Z; the callers below keep the old type void (char*)) // 0x004e1afe
__declspec(nothrow) void __cdecl msg_snd_ieq(void* param);   // definer's C++ declaration (?msg_snd_ieq@@YAXPAX@Z; the callers below keep the old type void (char*)) // 0x004e2df9
__declspec(nothrow) void __cdecl msg_duel(DuelChallenge_Struct* msg);   // definer's C++ declaration (?msg_duel@@YAXPAUDuelChallenge_Struct@@@Z; the callers below keep the old type void (char*)) // 0x004e31b7
__declspec(nothrow) void __cdecl msg_change_form(chngForm* form);   // definer's C++ declaration (?msg_change_form@@YAXPAUchngForm@@@Z) // 0x004e33c0
__declspec(nothrow) void __cdecl msg_update_alt_abils(connection_t* connection, unsigned long opcode, char* data, unsigned long dataLen);   // definer's C++ declaration (?msg_update_alt_abils@@YAXPAUconnection_t@@KPADK@Z) // 0x004e33eb
__declspec(nothrow) void msg_snd_weq_wnotes(int itemData, int itemType);   // definer's C++ declaration (?msg_snd_weq_wnotes@@YAXHH@Z; the callers below keep the old type void (char*, int)) // 0x004e355d
__declspec(nothrow) void msg_chest_lock(chestLock* msg);   // definer's C++ declaration (?msg_chest_lock@@YAXPAUchestLock@@@Z; the callers below keep the old type void (char*)) // 0x004e38da
__declspec(nothrow) void msg_clear_world_con();   // definer's C++ declaration (?msg_clear_world_con@@YAXXZ; PPC's name) // 0x004e3b43
__declspec(nothrow) void __cdecl msg_discipline_change(const ClientDiscipline_Struct* msg);   // definer's C++ declaration (?msg_discipline_change@@YAXPBUClientDiscipline_Struct@@@Z; the callers below keep the old type void (char*)) // 0x004e3bc1
__declspec(nothrow) void __cdecl msg_delete_iitem(const nameInt* msg);   // definer's C++ declaration (?msg_delete_iitem@@YAXPBUnameInt@@@Z; the callers below keep the old type void (char*)) // 0x004e3c33
__declspec(nothrow) void __cdecl msg_delete_bitem(nameInt* msg);   // definer's C++ declaration (?msg_delete_bitem@@YAXPAUnameInt@@@Z; the callers below keep the old type void (char*)) // 0x004e3f98
__declspec(nothrow) void __cdecl msg_pq_checkout(const petitionQtype* msg, int dataSize);   // definer's C++ declaration (?msg_pq_checkout@@YAXPBUpetitionQtype@@H@Z; the callers below keep the old type void (char*, unsigned int)) // 0x004e42cf
__declspec(nothrow) void __cdecl msg_last_name(const chngName* msg);   // definer's C++ declaration (?msg_last_name@@YAXPBUchngName@@@Z; the callers below keep the old type void (char*)) // 0x004e4651
__declspec(nothrow) void __cdecl msg_stamina(const Stamina_Struct* pkt);   // definer's C++ declaration (?msg_stamina@@YAXPBUStamina_Struct@@@Z; the callers below keep the old type void (char*)) // 0x004e47a2
__declspec(nothrow) void __cdecl msg_who_response(who_response* msg);   // definer's C++ declaration (?msg_who_response@@YAXPAUwho_response@@@Z; the callers below keep the old type void (char*, unsigned int)) // 0x004e4d3d
__declspec(nothrow) void __cdecl msg_update_pet_info(MsgPetInfo* msg);   // definer's C++ declaration (?msg_update_pet_info@@YAXPAUMsgPetInfo@@@Z; the callers below keep the old type void (char*)) // 0x004e53df
__declspec(nothrow) void __cdecl msg_req_traderitems(req_bzr_merchant* msg);   // definer's C++ declaration (?msg_req_traderitems@@YAXPAUreq_bzr_merchant@@@Z; the callers below keep the old type void (char*)) // 0x004e54dc
__declspec(nothrow) void __cdecl msg_req_merchantitems(req_merchant* msg);   // definer's C++ declaration (?msg_req_merchantitems@@YAXPAUreq_merchant@@@Z; the callers below keep the old type void (char*)) // 0x004e5531
__declspec(nothrow) void __cdecl msg_buy_traderitem(bzrBuyMsg* data);   // definer's C++ declaration (?msg_buy_traderitem@@YAXPAUbzrBuyMsg@@@Z; the callers below keep the old type void (char*)) // 0x004e5679
__declspec(nothrow) void __cdecl msg_merchant_buy(sell_msg* msg);   // definer's C++ declaration (?msg_merchant_buy@@YAXPAUsell_msg@@@Z; the callers below keep the old type void (char*)) // 0x004e56d1
__declspec(nothrow) void __cdecl msg_begin_trade(TradeRequest_Struct* msg);   // definer's C++ declaration (?msg_begin_trade@@YAXPAUTradeRequest_Struct@@@Z; the callers below keep the old type void (char*)) // 0x004e590c
__declspec(nothrow) void msg_trade_ieq(tradeitem* param);   // definer's C++ declaration (?msg_trade_ieq@@YAXPAUtradeitem@@@Z; the callers below keep the old type void (char*)) // 0x004e5e25
__declspec(nothrow) void msg_trade_final_ieq(tradeitem* msg);   // definer's C++ declaration (?msg_trade_final_ieq@@YAXPAUtradeitem@@@Z; the callers below keep the old type void (char*)) // 0x004e6624
__declspec(nothrow) void __cdecl msg_trade_final_money(trademoney* msg);   // definer's C++ declaration (?msg_trade_final_money@@YAXPAUtrademoney@@@Z; the callers below keep the old type void (char*)) // 0x004e6fcd
__declspec(nothrow) void __cdecl msg_req_inspect(Inspect_Struct* msg);   // definer's C++ declaration (?msg_req_inspect@@YAXPAUInspect_Struct@@@Z; the callers below keep the old type void (char*)) // 0x004e769d
__declspec(nothrow) void __cdecl msg_merchant_clearslot(clearSlot* msg);   // definer's C++ declaration (?msg_merchant_clearslot@@YAXPAUclearSlot@@@Z; the callers below keep the old type void (char*)) // 0x004e7a18
__declspec(nothrow) void __cdecl msg_del_inventory(doPlayer* msg);   // definer's C++ declaration (?msg_del_inventory@@YAXPAUdoPlayer@@@Z) // 0x004e7ab9
__declspec(nothrow) void __cdecl msg_mod_inventory(doPlayer* msg);   // definer's C++ declaration (?msg_mod_inventory@@YAXPAUdoPlayer@@@Z) // 0x004e7d13
__declspec(nothrow) void __cdecl msg_spell_activate_particles(particleMsg* msg, int effectCount);   // definer's C++ declaration (?msg_spell_activate_particles@@YAXPAUparticleMsg@@H@Z; the callers below keep the old type void (char*, int)) // 0x004e8208
__declspec(nothrow) void __cdecl HearBabel(char* text, char* output, unsigned char skillLevel);   // definer's C++ declaration (?HearBabel@@YAXPAD0E@Z) // 0x005063a9
__declspec(nothrow) void __cdecl ConvertNameToLocal(char* nameString);   // definer's C++ declaration (?ConvertNameToLocal@@YAXPAD@Z; the callers below keep the old type void (char*)) // 0x00537b23
__declspec(nothrow) int FindGuildIndex(int guildId);   // definer's C++ declaration (?FindGuildIndex@@YAHH@Z; the callers below keep the old type int (int)) // 0x0054c5d5
__declspec(nothrow) int __cdecl ZoneAuthenticate(ZoneServerInfo_Struct& serverInfo);   // definer's C++ declaration (?ZoneAuthenticate@@YAHAAUZoneServerInfo_Struct@@@Z) // 0x0054c80d
__declspec(nothrow) void __cdecl doSort(short sortCriterion);   // definer's C++ declaration (?doSort@@YAXF@Z; the callers below keep the old type void (unsigned short)) // 0x0054e5de
__declspec(nothrow) void* __cdecl UTF8_strncpy(char* dest, char* src, int maxLen);   // definer's C++ declaration (?UTF8_strncpy@@YAPAXPAD0H@Z; the callers below keep the old type void (char*, char*, int)) // 0x00555b2a
__declspec(nothrow) void fillEvilProcessNames(struct prohibExe* nameList);   // definer's C++ declaration (?fillEvilProcessNames@@YAXPAUprohibExe@@@Z) // 0x0055890c
__declspec(nothrow) int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration (?fdebug@@YAHPBDZZ) // 0x00564b10
#include "CContainerMgr.h"

// StringTable::getString(int id, int)  -- ECX=this on g_0x007f9490 (2 stack args)

#include "StringTable.h"

// EQ_Container ctor/dtor  (ECX=this) -- real new-expression triggers __EH_prolog
// CEverQuest::dsp_chat 0x00537f99 (const char* text, short channel, bool flag)  -- ECX=this on g_0x00809478
#include "CEverQuest.h"
#include "rdplib.h"   // rdplib declarations (real names, one header)
// build_token_string(dst, tok, ...) -- cdecl varargs
extern "C" void __cdecl token_string_to_client_PARAM(int clientId, unsigned int stringId, int chatChannel, int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10);
// send_message(world, opcode, buf) -- cdecl
extern "C" int  __cdecl send_message(int world, int opcode, void* buf, int len, int flag);   // 0x0054e51a
// msg_send_characters 0x004dd7a3 (conn, opcode, data, len) -- cdecl
struct connection_t;
extern "C" void __cdecl msg_send_characters(connection_t* conn, int opcode, char* data, unsigned int len);   // 0x004dd7a3

extern "C" unsigned char g_0x008092d8;   // is_new_ui
extern "C" int  g_0x0079541c;   // int[] indexed by container->f_b6
extern "C" char g_0x00806154[]; // itoa scratch buffer
extern "C" char g_0x008060d4[];
extern "C" char g_0x008060f4[];
// 0x007985f1: read by its address in this file -- a datum at an address that is not a multiple of 4 (data placement)
extern "C" char g_0x00798634[];
extern "C" int g_0x007d0254;  // was extern "C" (was C++)
extern "C" int g_0x007d0258;
extern int  g_0x00799730;
extern int  g_0x007986b8;
extern int  g_0x007986bc;

// this->g_0x0052cbe7(void*)
extern "C" void __cdecl orderedStringExpansion(char*, const char*, char**, int, int);   // 0x004f7ea2
// 0x0079978a: read by its address in this file -- a datum at an address that is not a multiple of 4 (data placement)
// 0x0079998a: read by its address in this file -- a datum at an address that is not a multiple of 4 (data placement)
extern "C" void __cdecl msg_reset_modulation_timer(char*);   // 0x004e257d
extern int  g_0x007d01e0;
extern int  g_0x0079831c;
extern int  g_0x0079861c;
// 0x00799777: read by its address in this file -- a datum at an address that is not a multiple of 4 (data placement)
extern "C" int  __cdecl msg_move_charge(int, int, int);   // 0x004dd106
extern int  g_0x006ec740;
extern int  g_0x00763ba8;
extern int  g_0x00799758;
extern int  g_0x0079975c;
extern int  g_0x00799764;
extern int  g_0x00799768;
extern int  g_0x0079976c;
extern "C" char g_0x007f9c90[];
int __cdecl save_guilds(int);   // 0x0054c69b
extern "C" void __cdecl do_approval(EQPlayer*, char*);   // 0x004f9673
extern "C" void __cdecl do_lfg(EQPlayer*, char*);   // 0x004f9518
extern "C" void __cdecl msg_disarm(connection_t*, unsigned int, char*, unsigned int);   // 0x004dfc2a
extern char g_0x007520d8[];
extern "C" __declspec(dllimport) int __stdcall MessageBoxA(HWND__*, char*, char*, int); // 0x005e3284 MessageBoxA
extern "C" __declspec(dllimport) int __stdcall DestroyWindow(HWND__*); // 0x005e3280 DestroyWindow
extern "C" int  __cdecl DecompressBuffer(char*, char*, int, int);   // 0x004dbc8c
extern char g_0x00763bb0[];
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object
extern int  g_0x00798ab4;
extern int  g_0x00798abc;
extern int  g_0x00798ac0;
extern "C" void __cdecl updateAltAdvancementTimers(char*);   // 0x004e15c9
extern char  g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
extern "C" float g_0x00798908;   // g_ZoneInfo.fogBaseStart[0], by its own symbol on purpose (case 0x405b says why)
extern "C" float g_0x00798918;   // g_ZoneInfo.fogBaseEnd[0], likewise
extern "C" float g_0x00798980;   // g_ZoneInfo.MinClip, likewise
extern "C" float g_0x00798984;   // g_ZoneInfo.MaxClip, likewise
extern "C" char  g_0x007988fb;   // g_ZoneInfo.FogColorRed[0], likewise
extern "C" char  g_0x00798903;   // g_ZoneInfo.FogColorBlue[0], likewise
extern "C" unsigned char g_0x0079895e;   // g_ZoneInfo.SkyType, likewise
extern "C" int  __stdcall ntohs(int);   // 0x0056cf66 _ntohs@4 (library_names.h:140; WSOCK32 linker stub; this file's parameter types kept)
extern int   g_0x00798538;
extern "C" __declspec(dllimport) void __stdcall Sleep(int);   // 0x005e315c Sleep
extern int g_0x0061a344; // best guess: num_guilds, g_guildCount
extern int g_0x00798ab8; // best guess: g_resourceCapacity
extern "C" int g_0x00799770;  // best guess: languageId
extern int g_0x007f9488; // best guess: thegrey_ptr
extern int g_0x007f949c; // 0x004ed155 -> ebx
extern "C" int  __cdecl CreateArgumentText(formattedMsg*, unsigned long, argumentText*);   // 0x004e4cbf
extern "C" void __cdecl SpeakBabel(char*, char*, unsigned char, unsigned char, int);   // 0x00505cfd
class EQBBoard; extern "C" EQBBoard* g_0x007f94b0;   // g_pBBoardList (EQBBoard.h)
extern int  g_0x007f9484;
extern z_stream g_0x007520a0;             // 0x007520a0, 0x38 B zlib z_stream
extern int  g_0x006ec748;                 // inflate dest / checksum
extern "C" void __cdecl UnscrambleBuffer2(void*, int);   // 0x004f2672
extern "C" void __cdecl CheckForGroupChanges();   // 0x004dc9be
extern int  g_0x00798730;
extern "C" int  g_0x00798708[];
extern "C" int  g_0x007986e0[];
class CConfirmationDialog;
// 0x0050be3c -- ECX = [0x7f94cc]
extern "C" EQPlayer* __cdecl GetPlayerFromName(const char*);   // 0x005081db
#include "EQBBoard.h"   // EQBBoard (its members and constructor), g_pBBoardList

extern int  g_0x007cf1e4;

extern "C" int   g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" unsigned char g_0x007989e0[];   // container of the data around 0x007989e0 (g_SkillInUse, EQMisc.h)
extern int   g_0x0063beb0;
extern "C" char  g_0x0079140c;        // g_GroupLeader (EQMisc.h, char[64]), read as its first char; left on purpose (measured: read by name, through g_GroupNames as an index loop or as this walk, or with g_GroupLeader declared char[64], c2 swaps base and index in the Guide Entries memcpy of case 0x41d0, lea [eax + ecx + 0xDD0] for [ecx + eax + 0xDD0])
// 0x007912b5: read by its address in this file -- a datum at an address that is not a multiple of 4 (data placement) -- Party_ptr

extern int   g_0x007952f8;
unsigned int __cdecl crc32mem(char* buffer, long length);   // definer's C++ declaration; 0x0054ce78
extern "C" void  __cdecl CheckDupLoreItems(int);   // 0x004f13d2
extern "C" void* __cdecl memset(void*, int, unsigned int);
#pragma intrinsic(memset)
extern "C" void* __cdecl memcpy(void*, const void*, unsigned int);
#pragma intrinsic(memcpy)
typedef void* (__cdecl* memcpy_call_t)(void*, const void*, unsigned int);   // the library memcpy (0x005c6c50) called through a cast, so the intrinsic above does not inline it
typedef void* (__cdecl* memset_call_t)(void*, int, unsigned int);           // the library memset (0x005c6810), likewise
#include "EQ_Equipment.h"
extern int g_0x00798690;
class EQ_Item;
// (SpawnPair_hm was here: Packets.h's SpawnPair has the same two fields)

struct connection_t;

void __stdcall CEverQuest_UseCharge(unsigned long itemId);   // the definer's declaration (?CEverQuest_UseCharge@@YGXK@Z, 0x005287e7)

struct ObjE0 {
    char pad[0xe0]; };   // the variable type; its ctor 0x004eed9d / dtor 0x004eee66 are EQItemList's (EQItemList.h)
struct Cls949c {
};
#include "EQMissile.h"
struct Loc324 { char pad[0x10]; float f10; float f14; float f18;   // the sound position: Y, X, Z
                float f1c; float f20; char pad2[0x2c - 0x24]; void ctor(); };  // ctor 0x0054fb46


struct NearHi {            // NearBlk split around -0x87c: case-local buffers of 0x4015/0x4243/0x4236/0x4235 pool there
    char bigbuf[9][0x800];
    char buf1780[0x800];
    char buff80[0x204];
    char bufd7c[0x200];
    char bufb7c[0x100];
    char bufa7c[0x100];
    char buf97c[0x100];
};
struct NearLo {
    char buf67c[0x100];
    char buf57c[0x100];
    char b16a[0x20];
    char buf45c[0x14];
    char buf448[0x24];
    char buf424[0x7c];
    char blk3a8[0x84];
    char lc48[0x2c];
    char token[0x200];
    char buff8[0x20];
    char bufd8[8];
    char bufd0[0x38];
    char buf98[0xc];
    char buf8c[8];
    int  resp[0x17];
                            // Kept as ints on purpose: written through eq_exception (this member typed eq_exception, a union
                            // with it, casts or reference casts at each write, unsigned literals) c2 swaps base and index in
                            // case 0x41d0's Guide Entries memcpy, lea [eax + ecx + 0xDD0] for [ecx + eax + 0xDD0] (measured)
};

#define G94b (((int*)&g_0x007f9490)[1])          /* on purpose: g_pEQWorldData (0x007f9494) read as g_0x007f9490 + 4 (the same address); case 0x40f2 says why */

#include "EQWorldData.h"
#include "EQ_Character.h"
#include "CRaid.h"
#include "CCharacterCreation.h"
#include "CConfirmationDialog.h"
#include "CSoulmarkWnd.h"
#include "EQItemList.h"
#include "EQPMInfo.h"
// Left on purpose (measured): 11 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char g_0x00799788[];   // 0x00799788 (the block; uses below at offsets into it)
extern "C" char g_0x00799774[];   // 0x00799774 (the block; uses below at offsets into it)
struct EQObject {   // definers' declarations (??1EQObject@@QAE@XZ; the ctor ??0EQObject@@QAE@PAU0@PAVEQPlayer@@PAD2@Z, 0x0050655e)
    char pad[0x58];
    ~EQObject();   // 0x0050677b
    EQObject(EQObject* src, EQPlayer* player, char* nm1, char* nm2);
};
struct SoundControl { public: SoundControl(); };   // definer's constructor (??0SoundControl@@QAE@XZ, 0x0054fb46)
bool CEverQuest::HandleWorldMessage(connection_t* conn, unsigned int opcode, char* data, unsigned int len)   // 0x004e829f
{
    NearHi nbh;
    NearLo nbl;
    char flag = 1;
    char*    m3;
    int      off;
    EQ_Item* tail4 = 0;                          // 0x004e82d1
    int      off3;
    int      bagIdx;
    union { void (__stdcall* f)(unsigned long); void (CEverQuest::*m)(int); } u;   // 0x005287e7: the definer's stdcall free function, called with this in ECX as before (function level: a block at the call changes the bytes)
    u.f = &::CEverQuest_UseCharge;   // 0x005287e7

    switch (opcode) {
    case OP_DeleteSpawn: {                                 // 0x004e860f  despawn
        SpawnPair pair;
        unsigned short despawnId = ((DeleteSpawn_Struct*)data)->spawn_id;
        EQPlayer* ent;
        if (despawnId <= 0 || despawnId >= 5000)
            ent = 0;
        else
            ent = g_EntityArray[despawnId];
        if (ent == 0) {
            EQTRACE((int)"Couldn't find player specified in delete data letter with id %d\n", despawnId);   // 0x00402314; 0x00609a70
            break;                                   // 0x004e863c -> 0x4ec831
        }
        if (ent->SpawnId == (unsigned short)g_DuelTarget) {
            if (g_InDuel != 0) {
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_DUEL_FLED), g_pSelf->Name, ent->Name, ent->Name, 0, 0, 0, 0, 0, 0);
                g_pEverQuest->dsp_chat(nbl.token, 0x10d, 1); // 0x00537f99
                pair.dead = ent->SpawnId;
                pair.killer = g_pSelf->SpawnId;
                send_message((int)&g_world, OP_ReportDeath, &pair, 4, 1);   // 0x0054e51a
            } else {
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_YOUR_CHALLENGE_TO_DUEL_HAS_BEEN_CANCELLED), ent->Name, 0, 0, 0, 0, 0, 0, 0, 0);
                g_pEverQuest->dsp_chat(nbl.token, 0xf, 1); // 0x00537f99
            }
            g_InDuel = 0;
            g_DuelTarget = 0;
            g_DuelChallenger = 0;
        }
        if (g_bNewUI != 0) {                     // 0x004e8720
            if (g_pTradeTarget != 0 && g_pTradeTarget == ent)
                g_pTradeWnd->Deactivate();
        } else {                                     // 0x004e8745
            EQ_Main* em = g_pEQMain;
            if (em != 0 && em->TradeOpen != 0 &&
                g_pTradeTarget != 0 && g_pTradeTarget == ent)
                g_pEQMain->cancelTrade(); // 0x00470ee3
        }
        if (g_GroupLeader != 0) {                     // 0x004e876e  group scan
            int*  gp = (int*)g_GroupMembers;
            // Left on purpose: g_GroupNames[i] (0x007912B5 + i * 64) read by address, the walk ending past g_GroupNames[4] at 0x007912B5 + 0x140
            // (measured: read by name, through g_GroupNames as an index loop or as this walk, or with g_GroupLeader declared char[64], c2 swaps base and index in the Guide Entries memcpy of case 0x41d0, lea [eax + ecx + 0xDD0] for [ecx + eax + 0xDD0])
            int   pp = (int)&(*(char*)0x007912b5);   // g_GroupNames[0], by address (see the label above)
            do {
                if (*(char*)pp != 0) {
                    EQPlayer* gm = (EQPlayer*)*gp;
                    if (gm != 0 && gm == ent) {
                        EQ_Main* em = g_pEQMain;
                        *gp = 0;
                        if (em != 0)
                            em->NeedsRedraw = 1;
                    }
                }
                pp += 0x40;
                gp += 1;
            } while (pp < (int)&(*(char*)0x007912b5) + 0x140);   // the end of g_GroupNames, by address (see the label above)
        }
        if (ent == g_pMerchant) {           // 0x004e87b2
            if (g_bNewUI != 0) {
                g_pMerchantWnd->Deactivate();
            } else if (g_pEQMain != 0) {
                g_pEQMain->ClearItems(); // 0x0047f0bb
                g_pEQMain->ReleaseMerchant(); // 0x0047f11d
            }
        }
        if (ent == g_pBanker)             // 0x004e87f0
            g_pEverQuest->LeaveBankMode(0); // 0x00528c88
        if (ent == g_pCorpse) {           // 0x004e8804
            if (g_bNewUI != 0) {
                g_pLootWnd->Deactivate(1); // 0x00426559
            } else {
                EQ_Main* em = g_pEQMain;
                if (em != 0 && em->LootOpen != 0) {
                    em->ClearLoot(); // 0x0047f279
                    g_pEQMain->ReleaseLoot(); // 0x0047f2bd
                }
            }
        }
        if (ent == g_pGMSpawn)             // 0x004e8846
            g_pEverQuest->LeaveGuildMaster(); // 0x00528b99
        if (g_SkillInUse != -1 && g_pTrackingHiddenTarget == ent) {   // 0x007989e2; 0x004e8859
            g_SkillInUse |= 0xffff;   // 0x007989e2
            g_pTrackingHiddenTarget = 0;
            g_pEverQuest->dsp_chat( // 0x005380fd
                g_pStringTable->getString(STR_YOU_HAVE_LOST_YOUR_TARGET, 0)); // 0x007f9490; 0x00550efe
        }
        if (ent == g_pTarget) {           // 0x004e8896
            ((_EverQuestinfo*)0x798540)->SetAutoAttack(0);   // g_EverQuestinfo by address, left on purpose (measured): through g_EverQuestinfo (the symbol), also with the group scans by name, c2 swaps base and index in the Guide Entries memcpy of case 0x41d0
            g_pTarget = 0;
            if (g_pEQMain == 0)
                goto L_4e89bf;
            g_pEQMain->NeedsRedraw = 1;
            if (g_pEQMain->InspectActive != 0) {   // 0x004e88c6 (nested: 0x4e889c jne 0x4e88f7)
                g_pEQMain->Deactivate();
                g_pEQMain->CurrentScreen = g_pEQMain->PreviousScreen;
                g_pEQMain->Activate();
            }
        }
        if (g_pEQMain == 0)                       // 0x004e88fd
            goto L_4e89bf;
        if (ent == g_pEQMain->InspectTarget) {
            if (g_0x0063beb0 == 2) {
                g_ScreenMode = 2;
                if (g_pDisplay != 0)
                    g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
                g_pEQMain->PreviousScreen = 0;
            }
            g_pEQMain->Deactivate();    // 0x004e8939
            { EQ_Main* m = g_pEQMain; m->CurrentScreen = m->PreviousScreen; }
            g_pEQMain->Activate();
        }
        {                                            // 0x004e8966  tracking table
            EQ_Main* em = g_pEQMain;
            int idx = 0;
            TrackEntry* te = em->TrackList;
            while (idx < 0x3e8) {
                if (te->Entity == ent)
                    goto L_4e8980;
                idx++;
                te += 1;
            }
            goto L_4e89bf;
        L_4e8980:
            em->TrackList[idx].Entity = 0;
            g_pEQMain->TrackList[idx].Distance = -1.0f;
            g_pEQMain->TrackList[idx].Index = -1;   // 0x004e8988 add ecx,0x5f33 ; shl ecx,4
            g_pEQMain->TrackList[idx].Flags = 0;
        }
    L_4e89bf:
        if (ent == g_pSelf)
            break;
        if (g_pDisplay->is_3dON() != 0) { // 0x004a3ca8
            if (ent->Race == 0x8cd) {   // a race id without a client text (GetRaceDesc names none): stays a number
                sprintf(nbl.token, "%s ppoint has been deleted.", ent->Name);  // 0x005c5f6c; 0x00609a54
                g_pEverQuest->dsp_chat(nbl.token); // 0x005380fd
            } else if (ent->Race >= 0x8ce) {
                sprintf(nbl.token, "%s zonecmd has been deleted.", ent->Name);  // 0x005c5f6c; 0x00609a34
                g_pEverQuest->dsp_chat(nbl.token); // 0x005380fd
            }
        }
        ent->EQPlayer::~EQPlayer();   /* 0x0050723d EQPlayer.h dtor, qualified (the unqualified call moved a register pick at +0x3ec9) */                         // 0x004e8a22
        ::operator delete(ent);                           // 0x004ea422 shared tail
        break;
    }
    case OP_SpellTextMessageStringID: {                                   // 0x004ec3a5  85B
        // blk3a8 + 0x58 gets CreateArgumentText 0x004e4cbf's argumentText (Packets.h; PPC's name): +0 source (the spawn id), +4 token (the string id), +8 the ten
        // parameter pointers. It is the client's own block, not a message (Server's
        // FormattedMessage_Struct is the wire record); it is read at its offsets here.
        CreateArgumentText((formattedMsg*)data, len, (argumentText*)(nbl.blk3a8 + 0x58));   // 0x004e4cbf
        orderedStringExpansion(((spellTextMsg*)nbh.buff80)->text,   // 0x004f7ea2; nbh.buff80 becomes a spellTextMsg (spawn id + text), shown as 0x41D3's below
                     g_pStringTable->getString(*(int*)(nbl.blk3a8 + 0x5c), 0), // 0x007f9490; 0x00550efe
                     (char**)(nbl.blk3a8 + 0x60), -1, 0);
        ((spellTextMsg*)nbh.buff80)->spawn_id = *(short*)(nbl.blk3a8 + 0x58);
        m3 = nbh.buff80;
        if (opcode == OP_SpellTextMessageStringID)
            goto L_spawn41;
    }
    case OP_SpellTextMessage:                                     // 0x004ec3fa  shared with 0x4241
        m3 = data;
    L_spawn41: {
        EQPlayer* e3;         int ec3, p3;
        {
            unsigned short id3 = *(unsigned short*)m3;
            if (id3 <= 0 || id3 >= 0x1388)
                e3 = 0;
            else
                e3 = g_EntityArray[id3];
        }
        if (e3 == 0)
            break;
        if ((char)(e3)->Class == CLASS_BARD) {              // 0x004ec423
            if (e3 == g_pSelf) {
                if (g_filter_bardsongs == 3)
                    break;
                goto L_printd3;
            }
            for (p3 = (int)g_GroupMembers; p3 < (int)&g_GroupMembers[5]; p3 += 4) {   // 0x004ec446
                if ((int)e3 == *(int*)p3) {
                    ec3 = g_filter_bardsongs;              // 0x004ec45d
                    goto L_foundA;
                }
            }
            if (g_filter_bardsongs != 0)
                break;
            goto L_printd3;
        L_foundA:
            if (ec3 == 0)
                goto L_pa8;
            if (ec3 != 2)
                break;
            goto L_pa8;
        }
        if (e3 == g_pSelf)                      // 0x004ec46c
            goto L_printd3;
        for (p3 = (int)g_GroupMembers; p3 < (int)&g_GroupMembers[5]; p3 += 4) {       // 0x004ec479
            if ((int)e3 == *(int*)p3) {
                ec3 = g_filter_pcspells;                  // 0x004ec4b4
                goto L_chkd3;
            }
        }
        if ((char)(e3)->Type != 0) {              // 0x004ec4bc (arms swapped: 0x799658 arm is the fall-through)
            if (g_filter_npcspells != 0)
                break;
        L_pa8:
            { this->dsp_chat(m3 + 2, 0x108, 1); break; } // 0x00537f99
        }
        if (g_filter_pcspells != 0)
            break;
        { this->dsp_chat(m3 + 2, 0x108, 1); break; } // 0x00537f99
    L_chkd3:
        if (ec3 == 0)                                // 0x004ec463
            { this->dsp_chat(m3 + 2, 0x108, 1); break; } // 0x00537f99
        if (ec3 != 2)
            break;
    L_printd3:
        this->dsp_chat(m3 + 2, 0x108, 1);        // 0x004ec49c ; 0x00537f99
        break;
    }
    L_4194:                                          // 0x004eb18f
        if (((guildPeace*)data)->status != -5) {            // 0x004eb195 cmp eax,-5 ; je 0x4eb1cd
            if (((guildPeace*)data)->status != -2)          // 0x004eb19a cmp eax,edi
                break;
            sprintf(nbl.token, "%s has denied your request for peace.", ((guildPeace*)data)->source);  // 0x005c5f6c; 0x006097c8
            g_pEverQuest->dsp_chat(nbl.token, 0x111, 1); // 0x00537f99
            break;
        }
        g_pEverQuest->dsp_chat("Could not sue for peace for that target's guild.  Try again.", 0x111, 1);  // 0x004eb1cd ; 0x00537f99; 0x00609788
        break;
    case OP_CorpsePosition:
        ((void (__cdecl*)(char*))msg_corpse_xyz)(data);   // 0x004dcdd1; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        break;
    case OP_ZoneRejectedPC:
        fdebug("Error:Zone Rejected this PC.. getting disconnected\n");   // 0x00564b10; 0x00609ab4
        break;
    case OP_PetitionQueueUpdate:
        msg_pq_update((Petition*)data);   // 0x004dce71
        break;
    case OP_GroupUpdate:
        if (g_pCharInfo != 0)
            msg_wldgroup(data);   // 0x004dc47c
        break;
    case OP_EvilProcessNames:
        fillEvilProcessNames((struct prohibExe*)data);   // 0x0055890c
        break;
    case OP_MerchantItemPacket:
        msg_snd_ieq(data);   // 0x004e2df9
        break;
    EQObject* q40f6;
    if (0) {
    L_40f6: {
        q40f6 = new EQObject((EQObject*)data, 0, data + 0xc, data + 0x20);   // 0x0050655e; message 0x40F6 (Server's opcodes.h: MSG_ADD_OBJECT): an EQObject image. Server's ObjectDisplayOnly_Struct (mac_structs.h, marked not implemented) names only +0x20, modelName; +0xC falls in its test1[32]; Zeal and MMOBUGS have no record and EQObject.h has no fields yet, so the two stay offsets
        goto L_40f6b;
    }
    L_4095: {
        EQSwitch* sw95 = new EQSwitch(0, 0, (DoorTable*)data, 0, 0);   // 0x00520f91
        if (sw95 == 0)
            break;
        if (sw95->Actor != 0)
            break;
        if (sw95->SwitchType == 0x35)
            break;
        sw95->~EQSwitch();   /* 0x00521434 */
        ::operator delete(sw95);                          // 0x004ea422
        break;
    }
    L_41f7: {
        int r41, cnt41, n41b;
        DoorTable* door41;
        r41 = DecompressBuffer(((doorList*)data)->compressed, g_0x00763bb0, (int)len - 2, 0xb000);   // 0x004dbc8c
        cnt41 = (int)((doorList*)data)->count;
        if (r41 != cnt41 * sizeof(DoorTable)) {
            ((doorList*)data)->count = (short)((unsigned int)r41 / sizeof(DoorTable));
            goto L_join;
        }
        n41b = 0;                                    // 0x004ec239
        if (cnt41 <= 0)
            break;
        door41 = (DoorTable*)g_0x00763bb0;
        do {                                         // 0x004ec247
            EQSwitch* sw41 = new EQSwitch(0, 0, door41, 0, 0);   // 0x00520f91
            if (sw41 == 0)
                break;
            if (sw41->Actor == 0 &&  // 0x004ec27a
                sw41->SwitchType != 0x35) {
                sw41->~EQSwitch();   /* 0x00521434 */
                ::operator delete(sw41);
            }
            n41b++;                                  // 0x004ec29c
            door41++;
        } while (n41b < (int)((doorList*)data)->count);
        break;
    }
    L_4028: {
        if (len != 0x164) {
            fdebug("ERROR: Corrupt addplayer, disconnecting.\n");   // 0x00564b10; 0x00609a08
            GameState = 0xff;
            Unknown38E48 = 1;
            g_GameLoopExit = 0xca;
            AbortRequested = 1;
            if (g_world != 0) {
                connection_close((connection_t*)g_world, 0x3e8, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
                g_world = 0;
            }
            fdebug("ERROR: in receive add player, LEN failure.\n");   // 0x00564b10; 0x006099dc
            break;
        }
        if (crc32mem((char*)&((newSpawn*)data)->spawn, 0x160) != ((int)((newSpawn*)data)->crc)) {    // 0x0054ce78; 0x004e8a91
            fdebug("ERROR: Corrupt addplayer, disconnecting.\n");   // 0x00564b10; 0x00609a08
            GameState = 0xff;
            Unknown38E48 = 1;
            g_GameLoopExit = 0xca;
            AbortRequested = 1;
            if (g_world != 0) {
                connection_close((connection_t*)g_world, 0x3e8, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
                g_world = 0;
            }
            fdebug("ERROR: in receive add player, CRC failure.\n");   // 0x00564b10; 0x006099b0
            break;
        }
        if (g_pEntityList != 0) {                     // 0x004e8b00
            unsigned short oldId = ((newSpawn*)data)->spawn.SpawnId;   // the spawn sent in newSpawn::spawn (checksummed above, passed to the ctor below)
            EQPlayer* old;
            if (oldId <= 0 || oldId >= 5000)
                old = 0;
            else
                old = g_EntityArray[oldId];
            if (old != 0) {
                fdebug("ERROR: in receive add player, player (%s) already exists.\n", old->Name);   // 0x00564b10; 0x00609974
                break;
            }
        }
        {                                            // 0x004e8b3d
            EQPlayer* np = (EQPlayer*)new EQPlayer(&((newSpawn*)data)->spawn, 0, 0, 0, 0); // 0x00506802
            if (np == 0) {                           // 0x004e8b67
                AbortRequested = 1;
                fdebug("ERROR: in receive zone info, couldn't create new player. (MEM1)\n");   // 0x00564b10; 0x00609930
                return 0;
            }
            if (np->Type == 0 && np->GuildId != -1 &&     // 0x004e8b8e
                FindGuildIndex(np->GuildId) == -1) {   // 0x0054c5d5
                int langId = np->GuildId;
                send_message((int)&g_world, OP_GetGuildsList, &langId, 4, 1);   // 0x0054e51a
            }
            {                                        // 0x004e8bd6
                EQPMInfo* actor = np->ActorInfo;
                if (actor != 0 && (int)(actor)->ActorInstance != 0) {
                    if ((unsigned int)(g_pDisplay->GameTimeMs-
                                       (int)(actor)->LastRenderTime) > 0x2ee0)
                        g_pDisplay->DoFloorCheck(np, np->Y, np->X, np->Z);
                    g_pDisplay->UpdatePlayerActor(np);
                    np->ActorInfo->LastRenderTime = g_pDisplay->GameTimeMs;
                }
            }
            if (np->Type == 0 && g_GroupLeader != 0) { // 0x004e8c3d
                int*  gp = (int*)g_GroupMembers;
                int   pp = (int)&(*(char*)0x007912b5);   // g_GroupNames[0], by address, left on purpose (the label at the first group scan, case 0x4029 above)
                do {
                    if (*(char*)pp != 0 && strcmp((char*)pp, np->Name) == 0)  // 0x005c6940
                        *gp = (int)np;
                    pp += 0x40;
                    gp += 1;
                } while (pp < (int)&(*(char*)0x007912b5) + 0x140);   // the end of g_GroupNames, by address (the same label)
            }
            if (g_pCharInfo == 0)                   // 0x004e8c8a
                break;
            if (strcmp(g_pCharInfo->Name, np->Name) != 0)  // 0x005c6940
                break;
            g_pSelf = (EQPlayer*)(int)np;
            np->StandingState = 0x64;
            g_pCharInfo->StandingState = 0x64;
            g_pControlledPlayer = g_pSelf;
            g_pControlledMissile = 0;
            g_pDisplay->SetViewActor((int)np->ActorInfo->ActorInstance); // 0x004ac9f7
            g_0x007952f8 = 1;
            fdebug("Zone info received.\n");   // 0x00564b10; 0x00609918
            break;
        }
    }
    L_410a: {
        if (g_pEQMain != 0) {
            EQBBoard* q = new EQBBoard(0)   /* 0x0049c140 */;
            if (q != 0) {
                q->id = ((short)((sendHdr*)data)->id);
                strcpy(q->time, ((sendHdr*)data)->time);  // 0x005c63c0
                strcpy(q->author, ((sendHdr*)data)->author);  // 0x005c63c0
                strcpy(q->subject, ((sendHdr*)data)->subject);  // 0x005c63c0
                q->language = *(char*)&((sendHdr*)data)->language;
                ++g_pEQMain->BoardEntryCount;
            }
        }
        break;
    }
    L_4112: {
        int off2, inBag2, bag2;
        if (g_pEQMain == 0)
            break;
        if (g_pEQMain->HouseBankOpen == 0)
            break;
        {
            EQ_HSlider2* w = g_pHSlider2;
            if (w != 0 && w->Active != 0)
                w->Deactivate();
        }
        {
            EQ_HSlider* w = g_pHSlider;
            if (w != 0 && w->Active != 0) {
                w->Cancelled = 1;
                g_pHSlider->Deactivate();
            }
        }
        switch ((int)((houseItem*)data)->type) {
        case 0: {                                    // 0x004ead67
            EQ_Equipment* ob = (EQ_Equipment*)new EQ_Equipment();   // EQ_Equipment ctor 0x004cd7e8
            if (ob == 0)
                goto L_4eae98;
            ((memcpy_call_t)memcpy)(ob, ((houseItem*)data)->item, 0x168);  // 0x005c6c50
            if (ob->ID == 0) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                ::operator delete(ob);
                goto L_4eae98;
            }
            if (ob->Skill == 0xd) {                    // 0x004eaddd
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                ::operator delete(ob);
                goto L_4eae98;
            }
            if (g_bNewUI == 0 && (&g_0x0079541c)[ob->IconID] == 0) {
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa((int)(short)ob->ID, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
                ob->IconID = 0x1f4;
            }
            {                                        // 0x004eae4d
                short sl = ob->EquipSlot;
                if (sl < 0x1e) {
                    g_pEQMain->HouseBankItems[sl] = (EQ_Item*)ob;
                    goto L_4eae98;
                }
                int off2 = (short)(sl - 0x1e);
                off = off2 / 10;
                inBag2  = off2 % 10;
                bag2 = (int)g_pEQMain->HouseBankItems[(short)off];
                if (bag2 == 0)
                    goto L_4eae98;
                ((EQ_Container*)bag2)->items[(short)inBag2] = (EQ_Item*)ob;
            }
            goto L_4eae98;
        }
        case 1: {                                    // 0x004eac4c
            EQ_Container* ct = new EQ_Container();
            if (ct == 0)
                goto L_4eae98;
            ((memcpy_call_t)memcpy)(ct, ((houseItem*)data)->item, 0x114);  // 0x005c6c50
            if (ct->ID == 0) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                ct->~EQ_Container();
                ::operator delete(ct);
                goto L_4eae98;
            }
            ct->isOpen = 0;                           // 0x004eacc9
            memset(ct->items, 0, 0x28);
            if (g_bNewUI == 0 && (&g_0x0079541c)[ct->IconID] == 0) {
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_IMAGE_NUMBER_ON_CON), (char*)(_itoa((int)(short)ct->ID, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
                ct->IconID = 0x1f4;
            }
            g_pEQMain->HouseBankItems[(short)ct->EquipSlot] = (EQ_Item*)ct;
            goto L_4eae98;
        }
        case 2: {                                    // 0x004eab2b
            EQ_Note*it = new EQ_Note();
            if (it == 0)
                goto L_4eae98;
            ((memcpy_call_t)memcpy)(it, ((houseItem*)data)->item, 0x108);  // 0x005c6c50
            if (it->ID == 0) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                ((UdpLibrary::UdpManager*)it)->ProcessIcmpErrors();   /* 0x0043777e */
                ::operator delete(it);
                goto L_4eae98;
            }
            if (g_bNewUI == 0 && (&g_0x0079541c)[it->IconID] == 0) {
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_IMAGE_NUMBER_ON_NOTE), (char*)(_itoa((int)(short)it->ID, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
                it->IconID = 0x1f4;
            }
            {                                        // 0x004eac10
                short sl = it->EquipSlot;
                if (sl < 0x1e) {
                    g_pEQMain->HouseBankItems[sl] = (EQ_Item*)it;
                    goto L_4eae98;
                }
                int off2 = (short)(sl - 0x1e);
                off = off2 / 10;
                inBag2  = off2 % 10;
                bag2 = (int)g_pEQMain->HouseBankItems[(short)off];
                if (bag2 == 0)
                    goto L_4eae98;
                ((EQ_Container*)bag2)->items[(short)inBag2] = (EQ_Item*)it;
            }
            goto L_4eae98;
        }
        }
    L_4eae98:
        CheckDupLoreItems((int)g_pCharInfo);   // 0x004f13d2
        if (g_pEQMain != 0)
            g_pEQMain->NeedsRedraw = 1;
        break;
    }
    }
    case OP_TradeBookIn: {                                   // 0x004e8cfe  item-to-slot (842B)
        int res34;
        EQ_Note*it = new EQ_Note();
        if (it == 0)
            break;
        ((memcpy_call_t)memcpy)(it, data, 0x108);  // 0x005c6c50
        unsigned short slot = it->ID;
        if (slot == 0) {                             // 0x004e8d4a
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            ((UdpLibrary::UdpManager*)it)->ProcessIcmpErrors();   /* 0x0043777e */
            ::operator delete(it);
            nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0x19;
            send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), 1); goto L_join;   // 0x0054e51a
        }
        if (g_bNewUI == 0 && GameState == 5 &&  // 0x004e8d91
            (&g_0x0079541c)[it->IconID] == 0) {
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_IMAGE_NUMBER_ON_NOTE), (char*)(_itoa((int)(short)slot, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
            it->IconID = 0x1f4;
        }
        {                                            // 0x004e8e04
            EQ_HSlider2* w = g_pHSlider2;
            if (w != 0 && w->Active != 0)
                w->Deactivate();
        }
        res34 = 1;
        {                                            // 0x004e8e18
            EQ_HSlider* w = g_pHSlider;
            if (w != 0 && w->Active != 0) {
                w->Cancelled = 1;
                g_pHSlider->Deactivate();
            }
        }
        {                                            // 0x004e8e3b
            int inBag; EQ_Container* bag;
            short sl = it->EquipSlot;
            short* pslot = &it->EquipSlot;
            if (sl < 0x1e) {
                g_pCharInfo->Inventory[(int)sl] = (EQ_Item*)it;
                if (*pslot > 0) {                        // 0x004e8e61 jle 0x4ebda9 SKIPS the block
                    g_pEqSoundManager->WavePlay(0x92, 0); // 0x004d518b
                }
                goto L_bexit34;                          // was goto L_refresh4e (0x004e8e78 jmp 0x4ebda9)
            }
            if (sl <= 0x154) {                       // 0x004e8e7d
                off = (int)sl;
                bagIdx = (off - 0x1e) / 10;
                inBag  = (off - 0x1e) % 10;
                if ((short)bagIdx == 0x1e)
                    bagIdx = 0;
                bag = (EQ_Container*)(g_pCharInfo->Inventory[(int)(short)bagIdx]);
                if (bag == 0 || bag->Type != 1) {
                    ((UdpLibrary::UdpManager*)it)->ProcessIcmpErrors();   /* 0x0043777e */              // 0x004e8efc
                    ::operator delete(it);
                    nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0x1a;
                    send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res34); goto L_join;   // 0x0054e51a
                }
                bag = (EQ_Container*)(g_pCharInfo->Inventory[(int)(short)bagIdx]);
                if (bag != 0) {
                    bag->items[(int)(short)inBag] = it;
                    g_pEqSoundManager->WavePlay(0x92, 0); // 0x004d518b
                    goto L_refresh4e;
                }
                ((UdpLibrary::UdpManager*)it)->ProcessIcmpErrors();   /* 0x0043777e */                  // 0x004e8ed7
                ::operator delete(it);
                nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0x1b;
                send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res34); goto L_join;   // 0x0054e51a
            }
            if (sl >= 0x7d0 && sl < 0x7d9) {         // 0x004e8f21
                g_pCharInfo->InventoryBankItem[(int)(short)(sl - 0x7d0)] = (EQ_Item*)it;
                goto L_refresh4e;                        // 0x004e8f42 jmp 0x4ebda9
            }
            if (sl >= 0x7ee) {                       // 0x004e8f47
                off3 = (int)(short)(sl - 0x7d0);
                bagIdx = (off3 - 0x1e) / 10;
                inBag  = (off3 - 0x1e) % 10;
                bag = (EQ_Container*)(g_pCharInfo->InventoryBankItem[(int)(short)bagIdx]);
                if (bag == 0 || bag->Type != 1) {
                    ((UdpLibrary::UdpManager*)it)->ProcessIcmpErrors();   /* 0x0043777e */              // 0x004e8fc4
                    ::operator delete(it);
                    nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0x1c;
                    send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res34); goto L_join;   // 0x0054e51a
                }
                bag = (EQ_Container*)(g_pCharInfo->InventoryBankItem[(int)(short)bagIdx]);
                if (bag != 0) {
                    bag->items[(int)(short)inBag] = it;
                    goto L_refresh4e;                    // 0x004e8f9a jmp 0x4ebda9
                }
                ((UdpLibrary::UdpManager*)it)->ProcessIcmpErrors();   /* 0x0043777e */                  // 0x004e8f9f
                ::operator delete(it);
                nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0x1d;
                send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res34); goto L_join;   // 0x0054e51a
            }
            ((UdpLibrary::UdpManager*)it)->ProcessIcmpErrors();   /* 0x0043777e */                      // 0x004e8fe9
            ::operator delete(it);
            nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0x1e;
            send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res34); goto L_join;   // 0x0054e51a
        }
    }
    case OP_TradeContainerIn: {                                   // 0x004e83d1  574B
        EQ_Container* c30 = new EQ_Container();
        if (c30 == 0)
            break;                                   // JZ 0x4ec831
        ((memcpy_call_t)memcpy)(c30, data, 0x114);  // 0x005c6c50
        if (c30->ID == 0) {                        // 0x004e841a
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            c30->~EQ_Container();
            ::operator delete(c30);
            nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0x1f;
            send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), 1); goto L_join;   // 0x0054e51a
        }
        if (g_bNewUI == 0 && GameState == 5 &&  // 0x004e846c
            (&g_0x0079541c)[c30->IconID] == 0) {
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_IMAGE_NUMBER_ON_CON), (char*)(_itoa((int)(short)c30->ID, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
            c30->IconID = 0x1f4;
        }
        c30->isOpen = 0;                              // 0x004e84e2
        memset(c30->items, 0, 0x28);
        {                                            // 0x004e84f8
            EQ_HSlider2* w = g_pHSlider2;
            if (w != 0 && w->Active != 0)
                w->Deactivate();
        }
        {                                            // 0x004e850f
            EQ_HSlider* w = g_pHSlider;
            if (w != 0 && w->Active != 0) {
                w->Cancelled = 1;
                g_pHSlider->Deactivate();
            }
        }
        {                                            // 0x004e8535
            short sl = c30->EquipSlot;
            if (sl < 0x1e) {
                EQ_Item** p30 = &g_pCharInfo->Inventory[(int)sl];
                if (*p30 == 0) {
                    *(int*)p30 = (int)c30;                 // 0x004e855b
                    if (c30->EquipSlot > 0)               // 0x004e8e61
                        g_pEqSoundManager->WavePlay(0x92, 0); // 0x004d518b
                    goto L_refresh4e;
                }
                c30->~EQ_Container();                // 0x004e8569
                ::operator delete(c30);
                nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0x20;
                send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), 1); goto L_join;   // 0x0054e51a
            }
            if (sl >= 0x7d0 && sl < 0x7d9) {         // 0x004e8591
                EQ_Item** q30 = &g_pCharInfo->InventoryBankItem[(int)(short)(sl - 0x7d0)];
                if (*q30 == 0) {                     // 0x004ebda7
                    *(int*)q30 = (int)c30;
                    goto L_refresh4e;
                }
                c30->~EQ_Container();                // 0x004e85bf
                ::operator delete(c30);
                nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0x21;
                send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), 1); goto L_join;   // 0x0054e51a
            }
            c30->~EQ_Container();                    // 0x004e85e7
            ::operator delete(c30);
            nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0x22;
            send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), 1); goto L_join;   // 0x0054e51a
        }
    }
    L_refresh4e:                                     // 0x004ebda9
        CheckDupLoreItems((int)g_pCharInfo);   // 0x004f13d2
        if (g_pCharInfo->Inventory[0] != 0)
            g_pDisplay->CursorHasItem= 1;
        break;
            L_bexit34:
                goto L_refresh4e;                        // jump-only block: threading retargets B exit LAST
    case OP_ZoneEntry: goto L_4028;
    case OP_GMFind: goto L_4069;
    case OP_NewZone:                                     // 0x004e90f5  229B
        // The zone header (GAMEZONEINFO, EQMisc.h's g_ZoneInfo). Its fields fogBaseStart[0], fogBaseEnd[0], FogColorRed[0],
        // FogColorBlue[0], MinClip, MaxClip and SkyType are read here by their own symbols on purpose: as g_ZoneInfo members (any one
        // of them, plain or through a cast, with or without its declaration) c2 swaps base and index in case 0x41d0's Guide Entries
        // memcpy, lea [eax + ecx + 0xDD0] for [ecx + eax + 0xDD0] (measured). FogColorGreen[0] and the copy itself are fine.
        ((memcpy_call_t)memcpy)(&g_ZoneInfo, data, 0x23c);  // 0x00798784; 0x005c6c50
        if (g_0x00798908 == 0.0f && g_0x00798918 == 0.0f) {
            g_0x00798908 = 500.0f;
            g_0x00798918 = 600.0f;
            g_0x007988fb = (char)0xc0;
            g_ZoneInfo.FogColorGreen[0] = (char)0xc0;   // 0x007988ff
            g_0x00798903 = (char)0xc0;
        }
        if (g_0x00798980 < 50.0f)                    // 0x004e9153
            g_0x00798980 = 50.0f;
        if (g_0x00798984 < 51.0f)                    // 0x004e9170
            g_0x00798984 = g_0x00798918 * 4.0f;
        if (g_0x00798984 < g_0x00798980)             // 0x004e9195
            g_0x00798984 = g_0x00798980 * 4.0f;
        g_pDisplay->SkyType= (int)g_0x0079895e - 1;
        g_pDisplay->SetSkyBackground(); // 0x004b19f3
        g_SkyValuesSet = 1;   // 0x007989c0
        break;
    L_415f:
        msg_eq_netplayerbuff(conn, opcode, data, len);   // 0x004ddc39
        break;
    case OP_SendCharInfo:
        msg_send_characters(conn, OP_SendCharInfo, data, len);   // 0x004dd7a3
        break;
    case OP_PlayerProfile: {                                   // 0x004e91f0  395B
        unsigned int n36 = len;                      // 0x004e91f0  -> EDI
        g_0x007f9484 = 0;
        g_0x007f9488 = 0;
        if (n36 <= 4) {                              // 0x004e91f9
            fdebug("ERROR: Corrupt PC [1], disconnecting.\n");              // 0x00564b10; 0x004e9207; 0x006098f0
            goto L_4e92a3;
        }
        UnscrambleBuffer2(data, n36);                     // 0x004f2672; 0x004e920e
        g_0x007520a0.next_in = (Bytef*)data;
        g_0x007520a0.avail_in = n36;                 // 0x004e9215
        g_0x007520a0.total_in = 0;
        g_0x007520a0.next_out = (Bytef*)&g_0x006ec748;   // 0x006ec748
        g_0x007520a0.avail_out = 0x4000;
        g_0x007520a0.total_out = 0;
        g_0x007520a0.data_type = 0;
        inflateInit2(&g_0x007520a0, 0xf);  // inflateInit2_ 0x00568020; ZLIB_VERSION "1.1.3" 0x00609370, sizeof(z_stream) 0x38
        inflate(&g_0x007520a0, Z_FINISH);  // 0x00568150; Z_FINISH = 4
        len = g_0x007520a0.total_out;
        inflateEnd(&g_0x007520a0);  // 0x00567fd0
        if (len != 0x210c) {                         // 0x004e927c
            fdebug("ERROR: Corrupt PC [2], disconnecting.\n");   // 0x00564b10; 0x006098c8
            goto L_4e92a3;
        }
        if (crc32mem((char*)0x6ec74c, 0x2104) != g_0x006ec748) {   // 0x0054ce78; 0x004e9284
            fdebug("ERROR: Corrupt PC [3], disconnecting.\n");   // 0x00564b10; 0x006098a0
        L_4e92a3:
            Unknown38E48 = 1;
            GameState = 0xff;
            g_GameLoopExit = 0xca;
            AbortRequested = 1;
            if (g_world != 0) {
                connection_close((connection_t*)g_world, 0x3e8, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
                g_world = 0;
            }
            break;
        }
        memcpy(g_pCharInfo, (void*)0x6ec74c, 0x2104);          // 0x004e92f7
        if (g_pCharInfo->ZoneId == 0x47)
            g_0x007f9484 = 1;
        else if (g_pCharInfo->ZoneId == 0xab)
            g_0x007f9488 = 1;
        {
            int offset = EQ_OFFSET(EQ_Character, Inventory);                         // 0x004e9333; Inventory and InventoryBankItem cleared by byte offset on purpose (measured): index loops change the code
            do {
                *(int*)(offset + (int)g_pCharInfo) = 0;
                offset += 4;
            } while (offset < EQ_OFFSET(EQ_Character, Inventory) + 30 * 4);
            offset = EQ_OFFSET(EQ_PC, InventoryBankItem);
            do {
                *(int*)(offset + (int)g_pCharInfo) = 0;
                offset += 4;
            } while (offset < EQ_OFFSET(EQ_PC, InventoryBankItem) + 8 * 4);
        }
        CheckForGroupChanges();   // 0x004dc9be
        g_pCharInfo->StunnedState = 0;
        break;
    }
    case OP_FreezeClientControl: {
        if (strcmp(data, g_pSelf->Name) == 0) {  // 0x005c6940
            g_pSelf->StandingState = 0x66;
            g_pCharInfo->StunnedState = 2;
            g_pSelf->MovementSpeed = 0.0f;
            g_pSelf->MovementSpeedHeading = 0.0f;
        }
        break;
    }
    case OP_GMGoto:                                     // 0x004e93e4  342B
        if (g_pSelf == 0) {                     // 0x004e90cc
            sprintf(nbl.token, g_pStringTable->getString(STR_COULD_NOT_LOCATE_PLAYER_WITH_THAT, 0));  // 0x007f9490; 0x005c5f6c; 0x00550efe
            g_pEverQuest->dsp_chat(nbl.token, 0xa, 1); // 0x00537f99
            break;
        }
        if (g_pControlledPlayer != g_pSelf) {
            if ((int)g_pSelf->ActorInfo->Mount == 0)
                break;
        }
        if ((char)g_pCharInfo->StunnedState > 0)
            break;
        if ((char)g_pControlledPlayer->StandingState == 0x66)
            break;
        g_pSelf->ActorInfo->AttachedEntity = (EQPlayer*)(0);   // 0x004e940d
        g_pCharInfo->VehicleName[0] = 0;
        g_pSelf->Y = (float)((wherePlayer*)data)->x;
        g_pSelf->X = (float)((wherePlayer*)data)->y;
        g_pSelf->Z = (float)((wherePlayer*)data)->z;
        g_pSelf->MovementSpeedY = 0;
        g_pSelf->MovementSpeedX = 0;
        g_pSelf->MovementSpeedZ = 0;
        g_pSelf->MovementSpeedHeading = 0;
        g_pSelf->MovementSpeedPitch = 0;
        g_pSelf->MovementSpeed = 0;
        if (((wherePlayer*)data)->zoneid == g_pCharInfo->ZoneId) {   // 0x004e9524
            {
                float r6e = ((g_pDisplay)->*(float (CDisplay::*)(int, float, float, float, int))&CDisplay::GetPlayerFloorHeight)(   // 0x004b3a84 (re-typed: the caller's types kept)
                                (int)g_pSelf,
                                (float)((wherePlayer*)data)->x,
                                (float)((wherePlayer*)data)->y,
                                (float)((wherePlayer*)data)->z + 1.0f, 1);
                if (r6e != -1.0e27f) {
                    g_pSelf->ActorInfo->FloorZ = r6e;
                    g_pSelf->Z = r6e + g_pSelf->ModelHeightOffset;
                }
            }
            g_pDisplay->UpdatePlayerActor(g_pSelf); // 0x004af76e
            goto L_406e_exit;                        // 0x004e951f
        }
        MoveToZone(((wherePlayer*)data)->zoneid, "goto player", 0, 5);   // 0x00546081; 0x00609894
        break;
    L_4069: {                                 // 0x004e9048  173B
        if (((char)((wherePlayer*)data)->found) != 0) {
            g_pEQWorldData->GetZoneNameFromIndex(((wherePlayer*)data)->zoneid, nbl.buff8);
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_PLAYER_IS_IN_ZONE_AT_X), (char*)(nbl.buff8), (char*)(_itoa(((wherePlayer*)data)->x, g_0x00806154, 0xa)), (char*)(_itoa(((wherePlayer*)data)->y, g_0x008060d4, 0xa)), (char*)(_itoa(((wherePlayer*)data)->z, g_0x008060f4, 0xa)), 0, 0, 0, 0, 0) /* 0x005d65ab */ /* 0x005d65ab */ /* 0x005d65ab */;
        } else {                                     // 0x004e90cc
            sprintf(nbl.token,  // 0x005c5f6c
                         g_pStringTable->getString(STR_COULD_NOT_LOCATE_PLAYER_WITH_THAT, 0)); // 0x007f9490; 0x00550efe
        }
        g_pEverQuest->dsp_chat(nbl.token, 0xa, 1);   // 0x004e90ec ; 0x00537f99
        break;
    }
    case OP_GMKick:                                     // 0x004e953a  101B
        if (_stricmp(g_pSelf->Name, data) != 0)  // 0x005ca3d0
            break;
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_THOU_HAST_BEEN_EXPELLED_BY_THE, 0), 0xa, 1); // 0x007f9490; 0x00550efe
        fdebug("*** DISCONNECTING: %s\n",   // 0x00564b10; 0x0060987c
                     g_pStringTable->getString(STR_THOU_HAST_BEEN_EXPELLED_BY_THE, 0)); // 0x007f9490; 0x00550efe
        (*(char*)0x00799777) = 1;   // by address: 0x00799777 (data placement)
        Unknown38E48 = 1;                            // 0x004e92af
        GameState = 0xff;
        g_GameLoopExit = 0xca;
        AbortRequested = 1;
        if (g_world != 0) {
            connection_close((connection_t*)g_world, 0x3e8, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
            g_world = 0;
        }
        break;
    case OP_GMKill:                                     // 0x004e959f  151B
        if (_stricmp(g_pSelf->Name, data) != 0)  // 0x005ca3d0
            break;
        build_token_string_PARAM((char*)(nbl.token), (int)(STR_HAS_BEEN_STRUCK_DOWN_BY_THE), (char*)(g_pEverQuest->trimName(data)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        g_pEverQuest->dsp_chat(nbl.token, 0xa, 1); // 0x00537f99
        g_pEqSoundManager->WavePlay(0x8f, 0); // 0x004d518b
        g_pCharInfo->CurHPWithoutItems = (short)0xd8f0;
        g_pSelf->HpCurrent = (int)0xffffd8f0;
        g_pSelf->ActorInfo->DeathTimer = 0;
        break;
    case OP_HarmlessOn:
        if (strcmp(data, g_pSelf->Name) == 0)  // 0x005c6940
            g_Harmless = 1;   // 0x007985f0
        break;
    L_41cf:
        if (g_bNewUI != 0) {
            g_pConfirmationDialog->Activate( // 0x0063d5d4; 0x00415a80
                1, 0x4e20, g_pStringTable->getString(STR_ARE_YOU_SURE_YOU_WISH_TO_BE_PLAYER, 0)); // 0x007f9490; 0x00550efe
            break;
        }
        g_pRequestor->Deactivate(1);            // 0x004ebfc7
        g_pRequestor->RequestType = 1;
        g_pRequestor->Activate();
        g_pRequestor->ExpireTime = g_pDisplay->GameTimeMs+ 0x4e20;
        strcpy(g_pRequestor->Message,  // 0x005c63c0
                     g_pStringTable->getString(STR_ARE_YOU_SURE_YOU_WISH_TO_BE_PLAYER, 0)); // 0x007f9490; 0x00550efe
        break;
    case OP_Approve: {                                   // 0x004e9676  454B
        if (g_bNewUI != 0) {
            build_token_string_PARAM((char*)(nbh.bufb7c), (int)(STR_PLAYER_HANDLE_HAS_REQUESTED_NAME_APPROVAL), (char*)((approve*)data)->handle, (char*)((approve*)data)->name, 0, 0, 0, 0, 0, 0, 0);
            build_token_string_PARAM((char*)(nbl.buf67c), (int)(STR_THE_PLAYER_IS_A), (char*)(g_pEverQuest->GetRaceDesc(*(short*)&((approve*)data)->race)), (char*)(g_pEverQuest->GetClassDesc(*(short*)&((approve*)data)->cclass)), 0, 0, 0, 0, 0, 0, 0) /* 0x0052db3a */ /* 0x0052d5f1 */;   // 0x0052db3a
            sprintf((nbh.buf1780 + 0x400), "%s<BR>%s", nbh.bufb7c, nbl.buf67c);  // 0x005c5f6c; 0x00609870
            g_pConfirmationDialog->SetNameApprovalData(data, ((approve*)data)->name, // 0x0063d5d4; 0x004162b8
                                                    ((approve*)data)->race,
                                                    ((approve*)data)->cclass,
                                                    ((approve*)data)->sysop);
            g_pConfirmationDialog->Activate(0x20, 0x61a8, (nbh.buf1780 + 0x400)); // 0x0063d5d4; 0x00415a80
            break;
        }
        {                                            // 0x004e972b
            EQ_Guide* w8c = g_pGuide;
            if (w8c == 0)
                break;
            if (g_pSelf == 0)
                break;
            if ((char)g_pSelf->IsGameMaster == 0)
                break;
            if (g_pEverQuest->GameState != 5)
                break;
            if (w8c->Active != 0) {
                if (w8c->Page == 3)
                    break;
                if (w8c->Page == 4)
                    break;
            }
            strcpy(w8c->ApprovalHandle, data);  // 0x005c63c0; 0x004e9782
            strcpy(g_pGuide->ApprovalName, ((approve*)data)->name);  // 0x005c63c0
            g_pGuide->ApprovalRace = ((approve*)data)->race;
            g_pGuide->ApprovalClass = ((approve*)data)->cclass;
            strcpy(g_pGuide->Unknown0F8, ((approve*)data)->sysop);  // 0x005c63c0
            g_pGuide->Unknown116 = 0;
            g_pGuide->ApprovalTime = EqGetTime();
            {
                EQ_Guide* v = g_pGuide;
                if (v->Active != 0) {
                    v->PreviousPage = v->Page;
                    g_pGuide->Deactivate();     // 0x004e9811 (THEN arm only)
                    g_pGuide->Page = 3;
                    g_pGuide->Activate();
                    break;
                } else {
                    v->PreviousPage = -1;                   // 0x004e9833 -> jmp 0x4e9814
                    g_pGuide->Page = 3;
                    g_pGuide->Activate();
                    break;
                }
            }
        }
        break;
    }
    case OP_ApproveName: {                                   // 0x004e983c  159B
        char t8b;
        if (g_bNewUI != 0) {
            g_pCharacterCreation->HandleNameApprovalResponse(((NameApprovalReply_Struct*)data)->approval); // 0x0040c7a7
            break;
        }
        if (g_pCharCreateS == 0)                       // 0x004e9858
            break;
        if (g_pCharCreateS->IsActive() == 0) // 0x0049cdab
            break;
        t8b = (char)((NameApprovalReply_Struct*)data)->approval;
        if (t8b == 2) {
            g_pCharCreateS->CreationState = 0xb;
        } else if (t8b == 3) {                       // 0x004e9889
            g_pCharCreateS->CreationState = 0xc;
        } else if (t8b != 0) {                       // 0x004e989d
            g_pCharCreateS->CreationState = 6;
            goto L_4e98cb;
        } else {
            g_pCharCreateS->CreationState = 7;    // 0x004e98b1
        }
        g_pCharCreateS->StateTime = EqGetTime();   // 0x004e98ba
    L_4e98cb:
        g_pCharCreateS->WaitingForApproval = 0;
        break;
    }
    case OP_Reward: {                                   // 0x004e98db  loot-split (584B)
        EQPlayer* ent80;
        if (g_bNewUI == 0) {
            if (g_pEQMain != 0)
                g_pEQMain->NeedsRedraw = 1;
            {
                EQ_HSlider2* w = g_pHSlider2;
                if (w != 0 && w->Active != 0)
                    w->Deactivate();
            }
            {
                EQ_HSlider* w = g_pHSlider;
                if (w != 0 && w->Active != 0) {
                    w->Cancelled = 1;
                    g_pHSlider->Deactivate();
                }
            }
        }
        {                                            // 0x004e992d
            unsigned short id80 = ((reward_MacMsg*)data)->sendId;
            if (id80 <= 0 || id80 >= 0x1388)
                ent80 = 0;
            else
                ent80 = g_EntityArray[id80];
        }
        if (ent80 != 0)                              // 0x004e9949
            build_token_string_PARAM((char*)((nbl.blk3a8 + 0x44)), (int)(STR_FROM), (char*)(g_pEverQuest->trimName(ent80->Name)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        else
            *(nbl.blk3a8 + 0x44) = 0;                          // 0x004e9979
        g_pCharInfo->DetermineQuestExpGained(((reward_MacMsg*)data)->exp_reward); // 0x004d0565
        if (((reward_MacMsg*)data)->copper > 0) {              // 0x004e9995
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_YOU_RECEIVE_COPPER), (char*)(_itoa(((reward_MacMsg*)data)->copper, g_0x00806154, 0xa)), (char*)((nbl.blk3a8 + 0x44)), 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(nbl.token, 0x111, 1); // 0x00537f99
            g_pCharInfo->Copper += ((reward_MacMsg*)data)->copper;
        }
        if (((reward_MacMsg*)data)->silver > 0) {              // 0x004e99f6
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_YOU_RECEIVE_SILVER), (char*)(_itoa(((reward_MacMsg*)data)->silver, g_0x00806154, 0xa)), (char*)((nbl.blk3a8 + 0x44)), 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(nbl.token, 0x111, 1); // 0x00537f99
            g_pCharInfo->Silver += ((reward_MacMsg*)data)->silver;
        }
        if (((reward_MacMsg*)data)->gold > 0) {              // 0x004e9a53
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_YOU_RECEIVE_GOLD), (char*)(_itoa(((reward_MacMsg*)data)->gold, g_0x00806154, 0xa)), (char*)((nbl.blk3a8 + 0x44)), 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(nbl.token, 0x111, 1); // 0x00537f99
            g_pCharInfo->Gold += ((reward_MacMsg*)data)->gold;
        }
        if (((reward_MacMsg*)data)->platinum > 0) {              // 0x004e9ab0
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_YOU_RECEIVE_PLATINUM), (char*)(_itoa(((reward_MacMsg*)data)->platinum, g_0x00806154, 0xa)), (char*)((nbl.blk3a8 + 0x44)), 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(nbl.token, 0x111, 1); // 0x00537f99
            g_pCharInfo->Platinum += ((reward_MacMsg*)data)->platinum;
        }
        g_pEqSoundManager->WavePlay(0x8d, 0);   // 0x004e9b0d ; 0x004d518b
        break;
    }
    case OP_DeleteInventory:
        msg_del_inventory((doPlayer*)data);   // 0x004e7ab9
        break;
    case 0x4079:   // an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        if (strcmp(data, g_pSelf->Name) == 0)  // 0x005c6940
            (*(char*)((char*)&g_0x007985f0 + 1)) = 1;   // by address: 0x007985f1 (data placement)
        break;
    case 0x407a:   // an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        if (strcmp(data, g_pSelf->Name) == 0)  // 0x005c6940
            strcpy(g_0x00798634, ((doPlayer*)data)->source);  // 0x005c63c0
        break;
    case OP_SendZonepoints:
        msg_teleport_index(conn, opcode, data, len);
        break;
    case OP_ReturnClientControl:
        g_pSelf->ChangeStance(0x64); // 0x0050be3c
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_PLAYER_REGAIN, 0), 4, 1); // 0x007f9490; 0x00550efe
        g_WaitingForServerAck = 0;
        g_WaitingForNPC = 0;
        break;
    case OP_MoveDoor: {
        EQSwitch* sw = g_pSwitchList->get_switch_with_id((unsigned char)((char)((doorState*)data)->id), 0); // 0x005214d5
        if (sw != 0)
            sw->ChangeState(((doorState*)data)->state, 0, 0);   /* 0x00521815 */
        break;
    }
    case OP_DespawnDoor:
        while (g_pSwitchList != 0) {
            EQSwitch* sw = g_pSwitchList;
            sw->~EQSwitch();   /* 0x00521434 (unlinks it) */
            ::operator delete(sw);
        }
        break;
    case OP_ClientSwitch: goto L_4095;
    case 0x409a:                                     // 0x004e9c6f  58B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        if (*(int*)(data + 4) <= 0)   // message 0x409A (Server's opcodes.h: MSG_PARTY_EXPERIENCE): an int at +4; no record in Server, Zeal, MMOBUGS or the sheet
            break;
        if (g_pCharInfo == 0)
            break;
        sprintf(nbl.token, g_pStringTable->getString(STR_YOU_GAIN_PARTY_EXPERIENCE, 0));  // 0x007f9490; 0x005c5f6c; 0x00550efe
        g_pEverQuest->dsp_chat(nbl.token, 0xf, 1);   // 0x004eb48b ; 0x00537f99
        break;
    case OP_Illusion: msg_change_form((chngForm*)data);                             break;   // 0x004e33c0; 0x004e9ca9
    case OP_Bind_Wound: {                                   // 0x004e9cb4  113B
        short t93;
        if (g_pCharInfo == 0)
            break;
        if (g_pSelf == 0)
            break;
        t93 = ((BindWound_Struct*)data)->type;
        if (t93 != 0 && t93 != 3) {
            g_SkillInUse = -1;   // 0x007989e2
            g_pTrackingHiddenTarget = 0;
            g_pSelf->ChangeStance(0x64); // 0x0050be3c
        }
        t93 = ((BindWound_Struct*)data)->type;                   // 0x004e9cf2
        if (t93 == 0 || t93 == 1) {                  // 0x004e9d94
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_THE_BANDAGING_IS_COMPLETE, 0), 0xf, 1); // 0x007f9490; 0x00550efe
            break;
        }
        if (t93 == 3) {
            if (g_WaitingForNPC > 0)
                g_WaitingForNPC--;
            else
                g_WaitingForNPC = 0;                    // 0x004e9d1f
            if (g_WaitingForServerAck > 0)                    // 0x004e9d25
                g_WaitingForServerAck--;
            else
                g_WaitingForServerAck = 0;
            break;
        }
        if (t93 == 4) {                              // 0x004e9d3c
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_THE_PERSON_YOU_WERE_BANDAGING_HAS_DIED, 0), 0xf, 1); // 0x007f9490; 0x00550efe
            break;
        }
        if (t93 == 5) {                              // 0x004e9d51
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_THE_PERSON_YOU_WERE_BANDAGING_HAS_LEFT, 0), 0xf, 1); // 0x007f9490; 0x00550efe
            break;
        }
        if (t93 == 6) {                              // 0x004e9d66
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_THE_PERSON_YOU_WERE_BANDAGING_HAS_MOVED, 0), 0xf, 1); // 0x007f9490; 0x00550efe
            break;
        }
        if (t93 == 7) {                              // 0x004e9d7b
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOU_HAVE_MOVED_AND_YOUR_ATTEMPT, 0), 0xf, 1); // 0x007f9490; 0x00550efe
            break;
        }
        break;
    }
    case OP_InspectRequest: ((void (__cdecl*)(char*))msg_req_inspect)(data);                                break;   // 0x004e769d; 0x004e9da3; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    case OP_ModInventory: msg_mod_inventory((doPlayer*)data);                                break;   // 0x004e7d13; 0x004e9dae
    case OP_LootItem: msg_loot_slot(data);                                break;   // 0x004e2ca2; 0x004e9db9
    case OP_BeginCast:                                     // 0x004e9dc4  38B
        ((memcpy_call_t)memcpy)(nbl.bufd8, data, 8);  // 0x005c6c50
        StartCasting(nbl.bufd8);
        break;
    case OP_ShipZone:                                     // 0x004e9dea  179B
        ((memcpy_call_t)memcpy)((nbl.blk3a8 + 0x40), data, sizeof(shipZone));  // 0x005c6c50; message 0x40A2 (shipZone) copied into the frame block
        if (_stricmp(StripShipName(g_pCharInfo->VehicleName, nbl.buf57c),  // 0x005ca3d0
                         StripShipName(((shipZone*)(nbl.blk3a8 + 0x40))->shipName, nbh.bufa7c)) != 0)
            break;
        if (IHaveTicket(StripShipName(((shipZone*)(nbl.blk3a8 + 0x40))->shipName, nbl.buf57c)) < 0)   // IHaveTicket 0x00535ec3; StripShipName 0x00537acf
            break;
        g_VehicleFound = 1;   // 0x007ce44c
        MoveToZone(((shipZone*)(nbl.blk3a8 + 0x40))->zoneId, "vehicle xfr", 0, 2);   // 0x00546081; 0x00609864
        g_pDisplay->ShowDisplay();   // 0x004aa8b7
        g_pDisplay->ShowDisplay();   // 0x004aa8b7
        break;
    case OP_InspectAnswer:
        msg_inspect_answer(data);   // 0x004e781c
        break;
    case OP_LogoutWorld: goto L_4134;                                                // 0x004e9ec5 label (D12b)
    case OP_SetTitle: msg_grant_title(data);                                break;   // 0x004e45eb; 0x004e9ed4
    case OP_GuildDisband: msg_guild_removed(data);                                break;   // 0x004e473f; 0x004e9edf
    case OP_GuildInvite: msg_invite_guild(conn, opcode, data, len);             break;   // 0x004dbfc5; 0x004e9eea
    case OP_GuildList: msg_guild_list(data);                                break;   // 0x004e483f; 0x004e9efe
    case OP_TradeSkillCombine:                                     // 0x004e9d25  (shared tail)
        if (g_WaitingForServerAck > 0)
            g_WaitingForServerAck--;
        else
            g_WaitingForServerAck = 0;
        break;
    L_8004: {
        ((memcpy_call_t)memcpy)((nbl.blk3a8), data, sizeof(ZoneServerInfo_Struct));  // 0x005c6c50; message 0x8004 copied into the frame block
        ntohs(*(int*)&((ZoneServerInfo_Struct*)nbl.blk3a8)->port);   // 0x0056cf66; the port is loaded as a dword here (the call compiles that way), hence the read through its address
        fdebug("Zone addr [%s:%d] received...", ((ZoneServerInfo_Struct*)nbl.blk3a8)->ip,   // 0x00564b10; 0x006096bc
                     (unsigned short)ntohs(*(int*)&((ZoneServerInfo_Struct*)nbl.blk3a8)->port));   // 0x0056cf66
        int r8004 = ZoneAuthenticate(*(ZoneServerInfo_Struct*)nbl.blk3a8);   // 0x0054c80d
        if (r8004 == 0) {
            *((int*)connection_app_ptr((connection_t*)(g_world))) = 0x300;     // 0x004ec766; 0x0055ecb0 connection_app_ptr
            connection_set_max_data_rate((connection_t*)(g_world), 0x1400);   // 0x00560f90
            connection_set_send_buffer_size((connection_t*)(g_world), 0x40000);   // 0x0055ec90
            g_0x00798538 = 1;
            fdebug("Connected to %s:%d...\n", ((ZoneServerInfo_Struct*)nbl.blk3a8)->ip,   // 0x00564b10; 0x006096a4
                         (unsigned short)ntohs(*(int*)&((ZoneServerInfo_Struct*)nbl.blk3a8)->port));   // 0x0056cf66
            break;
        }
        g_0x00798538 = 0;                            // 0x004ec7c7
        fdebug("Failed to connect to zoneserver (%s, port %d), result = %d, for MSG_ZONE_ADDRESS.\n", ((ZoneServerInfo_Struct*)nbl.blk3a8)->ip, (int)(short)((ZoneServerInfo_Struct*)nbl.blk3a8)->port, r8004);   // 0x00564b10; 0x00609650
        DisplayScreen("Respond.bmp");   // 0x00609644
        Sleep(0x7d0); // 0x005e315c
        break;
    }
    case OP_Buff: {                                   // 0x004e9f14  132B
        int i32;
        if (g_pCharInfo == 0)
            break;
        if (((msgChangePCAffect*)data)->change_type == 3) {
            ((memcpy_call_t)memcpy)(g_pCharInfo->GetBuff(*(short*)&((msgChangePCAffect*)data)->slot), // 0x005c6c50; 0x004c465a
                         &((msgChangePCAffect*)data)->affect, 0xa);
            break;
        }
        for (i32 = 0; i32 < 0xf; i32++) {            // 0x004e9f48
            _GAMEBUFFINFO* p32 = g_pCharInfo->GetBuff((short)i32); // 0x004c465a
            if (p32->BuffType == 0)
                continue;
            if ((char)p32->BuffType != *(char*)&((msgChangePCAffect*)data)->affect)
                continue;
            if (p32->SpellId != ((msgChangePCAffect*)data)->affect.SpellId)
                continue;
            if (((msgChangePCAffect*)data)->change_type == 1) {
                g_pCharInfo->RemovePCAffectex(p32, 0); // 0x004cb0e2
                continue;
            }
            ((memcpy_call_t)memcpy)(p32, &((msgChangePCAffect*)data)->affect, 0xa);        // 0x005c6c50; 0x004e9f81
        }
        break;
    }
    case OP_RequestDuel: ((void (__cdecl*)(char*))msg_duel)(data);                                break;   // 0x004e31b7; 0x004e9f98; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    case OP_DuelResponse: {                                   // 0x004e9fa3  178B
        unsigned short idd0 = ((cancelDuel*)data)->source;
        EQPlayer* ed0;
        char td0;
        if (idd0 <= 0 || idd0 >= 0x1388)
            ed0 = 0;
        else
            ed0 = g_EntityArray[idd0];
        if (ed0 == 0)
            break;
        if ((short)(ed0)->SpawnId != g_DuelTarget)
            break;
        td0 = ((char)((cancelDuel*)data)->reason);
        if (td0 == 0) {
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_DUEL_DECLINE), ed0->Name, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(nbl.token, 0xf, 1); // 0x00537f99
        } else if (td0 == 1) {                       // 0x004e9ff4
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_DUEL_ACCEPTED), ed0->Name, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(nbl.token, 0xf, 1); // 0x00537f99
        } else if (td0 == 2) {                       // 0x004ea00a
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_DUEL_CONSIDERING), ed0->Name, 0, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(nbl.token, 0xf, 1); // 0x00537f99
        }
        g_InDuel = 0;                            // 0x004ea043
        g_DuelTarget = 0;
        break;
    }
    case OP_LogoutPlayer:                                     // 0x004ea055  87B
        fdebug("****MSG_LOGOUT_PLAYER RECVD:DISCONNECTING (RECV_PKT)");   // 0x00564b10; 0x00609810
        if (g_world != 0) {
            connection_close((connection_t*)g_world, 0x3e8, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
            g_world = 0;
        }
        MessageBoxA(hWnd, "Logout", "Window", 0); // 0x005e3284; 0x00609800; 0x00609808
        DestroyWindow(hWnd); // 0x005e3280
        break;
    case 0x40be:   // an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        if (strcmp(data, g_pSelf->Name) == 0) {  // 0x005c6940
            g_pSelf->StandingState = 0x66;
            g_pCharInfo->StunnedState = 2;
            g_pSelf->MovementSpeed = 0.0f;
            g_pSelf->MovementSpeedHeading = 0.0f;
            g_0x007cf1e4 = 1;
        }
        break;
    case OP_UnfreezeClientControl:
    case 0x40c1:                                     // 0x004ea0fe  73B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        if (strcmp(data, g_pSelf->Name) == 0) {  // 0x005c6940
            if (g_pCharInfo->Cur_HP(0) > 0) // 0x004b912f
                g_pCharInfo->StunnedState = 0;
            g_pSelf->StandingState = 0x64;    // 0x004ea130
            g_0x007cf1e4 = 0;
        }
        break;
    case OP_MoveItem:
        if (msg_move_item(((moveItem*)data)->from, ((moveItem*)data)->to, ((moveItem*)data)->qty) == 0)   // 0x004dd564
            g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_MOVE_ITEM_CHARGE_FAILED_IN_CLIENT, 0), 0xf, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        break;
    case OP_GMSummon:                                     // 0x004ea16e  351B
        if (g_pSelf == 0)
            break;
        g_pSelf->ActorInfo->AttachedEntity = (EQPlayer*)(0);
        g_pCharInfo->VehicleName[0] = 0;
        g_pSelf->Y = (float)((wherePlayer*)data)->x;
        g_pSelf->X = (float)((wherePlayer*)data)->y;
        g_pSelf->Z = (float)((wherePlayer*)data)->z;
        if (((wherePlayer*)data)->zoneid == g_pCharInfo->ZoneId) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_BEEN_SUMMONED, 0), 0xf, 1); // 0x007f9490; 0x00550efe
            {
                float r5 = ((g_pDisplay)->*(float (CDisplay::*)(int, float, float, float, int))&CDisplay::GetPlayerFloorHeight)(   // 0x004ea20a; 0x004b3a84 (re-typed: the caller's types kept)
                               (int)g_pSelf,
                               (float)((wherePlayer*)data)->x,
                               (float)((wherePlayer*)data)->y,
                               (float)((wherePlayer*)data)->z + 1.0f, 1);
                if (r5 != -1.0e27f) {
                    g_pSelf->ActorInfo->FloorZ = r5;
                    g_pSelf->Z = r5 + g_pSelf->ModelHeightOffset;
                }
            }
            g_pSelf->MovementSpeedY = 0;                     // 0x004ea255
            g_pSelf->MovementSpeedX = 0;
            g_pSelf->MovementSpeedZ = 0;
            g_pSelf->MovementSpeedHeading = 0;
            g_pSelf->MovementSpeedPitch = 0;
            g_pSelf->MovementSpeed = 0;
            g_pDisplay->UpdatePlayerActor(g_pSelf); // 0x004af76e
            break;
        }
        g_pEverQuest->dsp_chat(                     // 0x004ea2a9 ; 0x00537f99
            g_pStringTable->getString(STR_BEEN_SUMMONED, 0), 0xf, 1); // 0x007f9490; 0x00550efe
        MoveToZone(((wherePlayer*)data)->zoneid, "summon player", 0, 3);   // 0x00546081; 0x006097f0
        break;
        L_406e_exit:                                 // jump-only block: threading re-binds 0x406e exit
            break;
    case OP_HarmlessOff:
        if (strcmp(data, g_pSelf->Name) == 0)  // 0x005c6940
            g_Harmless = 0;   // 0x007985f0
        break;
    case 0x40c7:   // an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        if (strcmp(data, g_pSelf->Name) == 0)  // 0x005c6940
            (*(char*)((char*)&g_0x007985f0 + 1)) = 0;   // by address: 0x007985f1 (data placement)
        break;
    case 0x4102:   // an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        if (strcmp(data, g_pSelf->Name) == 0)  // 0x005c6940
            g_0x00798634[0] = 0;
        break;
    case OP_GMNameChange: {
        char* p = (char*)GetPlayerFromName(data);   // 0x005081db
        if (p != 0 && ((short)((chngName*)data)->changed) != 0) {
            if (g_pEQMain != 0)
                g_pEQMain->NeedsRedraw = 1;
            strcpy(((EQPlayer*)p)->Name, ((chngName*)data)->newname);  // 0x005c63c0
            if ((short)((EQPlayer*)p)->SpawnId == (short)g_pSelf->SpawnId)
                strcpy(g_pCharInfo->Name, ((chngName*)data)->newname);  // 0x005c63c0
            g_pDisplay->UpdateNameSprite((EQPlayer*)(p)); // 0x004b0b8c
        }
        break;
    }
    case OP_RezzRequest: msg_resurrect(data);                                break;   // 0x004e1f5f; 0x004ea3b4
    case OP_Weather:
        g_0x00799730 = 1;
        g_WeatherType = ((weatherMsg*)data)->type;   // 0x007986b8
        g_WeatherIntensity = ((weatherMsg*)data)->intensity;   // 0x007986bc
        break;
    case OP_EQObject: goto L_40f6;
    L_40f6b:
        if (q40f6 != 0 && *(int*)((char*)q40f6 + 0x54) == 0) {
            q40f6->~EQObject();   // 0x0050677b
            ::operator delete(q40f6);
        }
        break;
    case OP_TimeOfDay: {                                   // 0x004ea42d  193B
        // message 0x40F2, Packets.h's eq_time: buf8c[0] cur_hour, [1] cur_minute, [2] cur_day, [3] cur_month, +4 cur_year. Read at
        // its offsets on purpose: two or more reads through eq_time (casts, or a reference on buf8c) make c2 swap base and index in
        // case 0x41d0's Guide Entries memcpy, lea [eax + ecx + 0xDD0] for [ecx + eax + 0xDD0] (measured)
        ((memcpy_call_t)memcpy)(nbl.buf8c, data, sizeof(eq_time));  // 0x005c6c50
        g_pEQWorldData->Hour = nbl.buf8c[0];
        g_pEQWorldData->Minute = nbl.buf8c[1];
        g_pEQWorldData->Day = nbl.buf8c[2];
        // On purpose: from here the world pointer is read as G94b, the string table's symbol + 4 (the same address,
        // 0x007f9494). With g_pEQWorldData on these lines too the function is 1 byte shorter (measured).
        ((EQWorldData*)G94b)->Month = nbl.buf8c[3];   // G94b on purpose, see above
        ((EQWorldData*)G94b)->Year = *(short*)(nbl.buf8c + 4);   // G94b on purpose, see above
        ((EQWorldData*)G94b)->BaseHour = ((EQWorldData*)G94b)->Hour;   // G94b on purpose, see above
        ((EQWorldData*)G94b)->BaseMinute = ((EQWorldData*)G94b)->Minute;   // G94b on purpose, see above
        ((EQWorldData*)G94b)->BaseDay = ((EQWorldData*)G94b)->Day;   // G94b on purpose, see above
        ((EQWorldData*)G94b)->BaseMonth = ((EQWorldData*)G94b)->Month;   // G94b on purpose, see above
        ((EQWorldData*)G94b)->BaseYear = ((EQWorldData*)G94b)->Year;   // G94b on purpose, see above
        ((EQWorldData*)G94b)->BaseTime = time(0);  // 0x005c664d; G94b on purpose, see above
        ((EQWorldData*)G94b)->LastUpdateTime = EqGetTime();   // G94b on purpose, see above
        g_pDisplay->SetSkyBackground(); // 0x004b19f3
        break;
    }
    case OP_BindResponse: {
        if (((bindResponse*)data)->value != 0) {
            if (strcmp(g_pSelf->Name, ((bindResponse*)data)->name) == 0)  // 0x005c6940
                break;
            if (((bindResponse*)data)->value != 0) {
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_THE_NEW_PLAYER_GUILD_WAS_CREATED, 0), 0xf, 1); // 0x007f9490; 0x00550efe
                break;
            }
        }
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_FAILED_TO_CREATE_NEW_PLAYER_GUILD, 0), 0xf, 1); // 0x007f9490; 0x00550efe
        break;
    }
    case OP_KeyNum: {                                   // 0x004ea536  396B
        int found, j;
        EQ_Item** p15;
        if (g_pEQMain == 0)
            break;
        {
            EQ_HSlider2* w = g_pHSlider2;
            if (w != 0 && w->Active != 0)
                w->Deactivate();
        }
        {
            EQ_HSlider* w = g_pHSlider;
            if (w != 0 && w->Active != 0) {
                w->Cancelled = 1;
                g_pHSlider->Deactivate();
            }
        }
        if (((keynumMsg*)data)->keynum == 0)
            break;
        found = 0;
        off = EQ_OFFSET(EQ_Character, Inventory);   // Inventory walked by byte offset in the shared off on purpose (measured): an index (Inventory[off], off++) changes the code
        g_pEQMain->UpdatedItemId = ((keynumMsg*)data)->recnum;
        g_pEQMain->UpdatedItemValue = *(short*)&((keynumMsg*)data)->keynum;
        while (off < EQ_OFFSET(EQ_Character, Inventory) + 30 * 4) {                        // 0x004ea5ac
            EQ_Item* item;
            if ((short)found != 0)
                break;
            item = (EQ_Item*)(*(int*)((int)g_pCharInfo + off));   // Inventory[] by byte offset on purpose (measured, see off above)
            if (item != 0) {
                if (item->Type == 1) {
                    j = 0;
                    if (((EQ_Container*)item)->Capacity > 0) {
                        p15 = &((EQ_Container*)item)->items[0];
                        do {                         // 0x004ea5f0
                            if ((short)found == 0) {
                                EQ_Equipment* sub = (EQ_Equipment*)*p15;
                                if (sub != 0 && sub->Type == 0 &&
                                    sub->ID == g_pEQMain->UpdatedItemId) {
                                    sub->SpellId = -1;
                                    sub->EffectBuffType = 1;
                                    sub->StackCount = 0;
                                    found = 1;
                                    sub->HouseLockID = g_pEQMain->UpdatedItemValue;
                                }
                            }
                            j++;
                            p15++;
                        } while (j < ((EQ_Container*)item)->Capacity);
                    }
                } else if (item->Type == 0) {     // 0x004ea662
                    if (item->ID == g_pEQMain->UpdatedItemId) {
                        ((EQ_Equipment*)item)->SpellId = -1;
                        ((EQ_Equipment*)item)->EffectBuffType = 1;
                        ((EQ_Equipment*)item)->StackCount = 0;
                        found = 1;
                        ((EQ_Equipment*)item)->HouseLockID = g_pEQMain->UpdatedItemValue;
                    }
                }
            }
            off += 4;                                // 0x004ea6ac
        }
        break;
    }
    case OP_ReadBook: {                                   // 0x004ea6c2  238B
        char* pce;
        if (g_bNewUI != 0) {
            char* pce1 = ((bookRequest*)data)->text;                    // 0x004ea6cc
            if (((bookRequest*)data)->type == 0) {
                if (g_pNoteWnd == 0)
                    break;
                g_pNoteWnd->SetNote(pce1); // 0x0042956e
                g_pNoteWnd->Activate(); // 0x004294f4
                break;
            }
            if (((bookRequest*)data)->type != 1)                   // 0x004ea6f7
                break;
            if (g_pBookWnd == 0)
                break;
            g_pBookWnd->SetBook(pce1); // 0x00408635
            g_pBookWnd->Activate(); // 0x0040860b
            break;
        }
        pce = data;                                  // 0x004ea723
        if (((bookRequest*)data)->type < 2)
            pce = ((bookRequest*)data)->text;
        if (g_pBook == 0)                       // 0x004ea72d
            break;
        if (g_pBook->Item == 0)
            break;
        if (g_pBook->Active != 0)
            break;
        {
            EQ_HSlider2* w = g_pHSlider2;
            if (w != 0 && w->Active != 0)
                w->Deactivate();
        }
        {
            EQ_HSlider* w = g_pHSlider;
            if (w != 0 && w->Active != 0) {
                w->Cancelled = 1;
                g_pHSlider->Deactivate();
            }
        }
        UTF8_strncpy(g_pBook->BookText, pce, 0x1000);   // 0x00555b2a
        g_pBook->Activate();
        break;
    }
    case OP_ConsentResponse: msg_consent_verify(data);                                break;   // 0x004e3314; 0x004ea7b0
    case OP_MBRetrievalResponse: goto L_410a;
    case OP_MBRetrievalFin: goto L_410e;                        // 0x004ea83f
    case OP_MBRetrievalDetailResponse: goto L_410b;                        // 0x004ea947
    case OP_Ding:
        if (g_pSelf != 0 && g_pCharInfo != 0 &&
            ((dingMsg*)data)->spawn_id == (short)g_pSelf->SpawnId) {
            LevelUpAffects(g_pCharInfo, (unsigned char)((char)((dingMsg*)data)->level));   // 0x004eff2d
            g_pSelf->Level = (char)g_pCharInfo->Level;
            g_pSelf->InitSneakMod(); // 0x0051f72c
        }
        break;
    L_410b: {                                        // 0x004ea947
        int e0b;
        if (g_pEQMain == 0)
            break;
        e0b = (int)g_pEQMain->BoardEntries[g_pEQMain->BoardSelectedIndex];
        if (e0b != 0 && *(unsigned char*)(e0b + 0x38) < 0x20) {
            HearBabel(data, g_pEQMain->BoardBody,   // 0x005063a9
                         g_pCharInfo->Languages[*(unsigned char*)(e0b + 0x38)]);
        } else {                                     // 0x004ea990
            strcpy(g_pEQMain->BoardBody, data);  // 0x005c63c0
        }
        g_pEQMain->Deactivate();         // 0x004ea99e
        g_pEQMain->CurrentScreen = 0xa;
        g_pEQMain->BoardPostIsMine = 0;
        {
            int e0e = (int)g_pEQMain->BoardEntries[g_pEQMain->BoardSelectedIndex];
            if (e0e != 0 &&
                strcmp((char*)e0e + 0x1a, g_pCharInfo->Name) == 0)  // 0x005c6940
                g_pEQMain->BoardPostIsMine = 1;
        }
        g_pEQMain->BoardRequestPending = 0;           // 0x004ea931
        g_pEQMain->Activate();
        break;
    }
    L_410e:                                          // 0x004ea83f  264B (case 0x410e BODY)
        if (g_pEQMain == 0)
            break;
        if (g_ScreenMode == 2) {
            g_0x0063beb0 = 2;
            g_ScreenMode = 1;
            g_pEQMain->NeedsRedraw = 1;
            g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
        }
        g_pEQMain->Deactivate();        // 0x004ea880
        g_pEQMain->CurrentScreen = 9;
        doSort((unsigned short)g_pEQMain->BoardSortColumn);   // 0x0054e5de
        g_pEQMain->BoardTopIndex = 0;
        g_pEQMain->BoardSelectedIndex = 0;
        {
            int i0e = 0;
            EQBBoard* p0e = g_pBBoardList;           // 0x007f94b0; 0x004ea8c1  mov eax,[0x7f94b0]
            do {                                     // 0x004ea8c6
                g_pEQMain->BoardEntries[i0e] = 0;
                if (p0e != 0) {                      // 0x004ea8d1  je 0x4ea8df
                    g_pEQMain->BoardEntries[i0e] = (int)p0e;
                    p0e = p0e->next;
                }
                i0e++;
            } while (i0e < 20);
        }
        g_pEQMain->BoardPostIsMine = 0;
        {
            int e0e = (int)g_pEQMain->BoardEntries[g_pEQMain->BoardSelectedIndex];
            if (e0e != 0 &&
                strcmp((char*)e0e + 0x1a, g_pCharInfo->Name) == 0)  // 0x005c6940
                g_pEQMain->BoardPostIsMine = 1;
        }
        g_pEQMain->BoardRequestPending = 0;           // 0x004ea931
        g_pEQMain->Activate();
        break;
    case OP_HouseMoney: {                                   // 0x004eaa19  119B
        int i11;
        if (g_pEQMain == 0)
            break;
        if (g_pEQMain->HouseBankOpen == 0)
            break;
        {
            EQ_HSlider2* w = g_pHSlider2;
            if (w != 0 && w->Active != 0)
                w->Deactivate();
        }
        {
            EQ_HSlider* w = g_pHSlider;
            if (w != 0 && w->Active != 0) {
                w->Cancelled = 1;
                g_pHSlider->Deactivate();
            }
        }
        i11 = 0;
        do {                                         // 0x004eaa6e
            g_pEQMain->HouseBankMoney[i11] = ((int*)data)[i11];   // message 0x4111 in (Server's opcodes.h: MSG_HOUSE_MONEY): four ints, copied whole; Packets.h's retHouseMoney (the out form: id, sernbr, type, qty) does not fit an int array, so the reads stay ints
            i11++;
        } while (i11 < 4);
        break;
    }
    case OP_CorpseDrag:                                     // 0x004eaa90  43B
        build_token_string_PARAM((char*)(nbl.token), (int)(STR_HAS_PERMISSION_TO_DRAG_CORPSE), (char*)((CorpseDrag_Struct*)data)->stationNum, (char*)((CorpseDrag_Struct*)data)->DraggerName, 0, 0, 0, 0, 0, 0, 0);
        g_pEverQuest->dsp_chat(nbl.token, 0xf, 1);   // 0x004eb48b ; 0x00537f99
        break;
    case OP_HouseItem: goto L_4112;
    case OP_ClickObjectAction: ((void (__cdecl*)(char*))msg_chest_lock)(data);                                break;   // 0x004e38da; 0x004eaec0; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    case OP_ObjectItemPacket: goto L_40fb;                        // 0x004eaecb
    case 0x40fc: goto L_40fc;                        // 0x004eaed7; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
    case OP_DoorValue: {                                   // 0x004eaedb  35B
        EQSwitch* sw22 = g_pSwitchList->get_switch_with_id(((doorValue*)data)->id, 0); // 0x005214d5
        if (sw22 == 0)
            break;
        sw22->Param = ((doorValue*)data)->value;
        break;
    }
    L_40fc: ((void (__cdecl*)(char*, int))msg_snd_weq_wnotes)(data, 2);                   break;   // 0x004e355d; rC_fb2: bodies in REVERSE text order -- the text-later body (0x40fb) keeps push esi;call;jmp (the original +0x2c2d), 0x40fc +0x2c3a jmps back; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    L_40fb: ((void (__cdecl*)(char*, int))msg_snd_weq_wnotes)(data, 0);                   break;   // 0x004e355d; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    case OP_ControlBoat: {                                   // 0x004eaefe  128B
        EQPlayer* e26;
        {
            unsigned short id26 = ((controlRequest*)data)->spawn_id;
            if (id26 <= 0 || id26 >= 0x1388)
                e26 = 0;
            else
                e26 = g_EntityArray[id26];
        }
        if (e26 == 0)
            break;
        if (((controlRequest*)data)->granted != 1)
            break;
        if (g_pControlledPlayer != 0) {
            g_pControlledPlayer->MovementSpeed = 0.0f;
            g_pControlledPlayer->MovementSpeedHeading = 0.0f;
        }
        if ((short)(e26)->Race == RACE_BOAT) {         // 0x004eaf44
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_YOU_HAVE_THE_HELM_CAPTAIN, 0), 0x111, 1); // 0x007f9490; 0x00550efe
        }
        g_pControlledPlayer = e26;                          // 0x004eaf73
        break;
    }
    case OP_RequestPlayed:                                     // 0x004eaf7e  126B
        if (g_pCharInfo == 0)
            break;
        if (((int)((reqplayed*)data)->created) != 0)
            break;
        if (((int)((reqplayed*)data)->minutes_played) != 0)
            break;
        strcpy(data, ((reqplayed*)data)->source);  // 0x005c63c0
        strcpy(((reqplayed*)data)->source, g_pCharInfo->Name);  // 0x005c63c0
        ((reqplayed*)data)->created = g_pCharInfo->CreationTime;
        ((reqplayed*)data)->minutes_played = g_pCharInfo->MinutesPlayed;
        send_message((int)&g_world, OP_RequestPlayed, data, 0x88, 1);   // 0x0054e51a
        break;
    case OP_ChannelMessage: msg_new_text(data);                                break;   // 0x004e25a1; 0x004eaffc
    case OP_Consider: {                                   // 0x004eb007  102B
        EQPlayer* e37;
        {
            unsigned short id37 = ((msgNpcReaction*)data)->npcid;
            if (id37 <= 0 || id37 >= 0x1388)
                e37 = 0;
            else
                e37 = g_EntityArray[id37];
        }
        if (e37 == 0)
            break;
        Consider(e37, data);
        break;
    }
    case OP_ApplyPoison: msg_apply_poison(data);                                break;   // 0x004e1778; 0x004eb06d
    case OP_DeleteItem: ((void (__cdecl*)(char*))msg_delete_iitem)(data);                                break;   // 0x004e3c33; 0x004eb078; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    case OP_DeleteMoney: msg_delete_imoney(data);                                break;   // 0x004e3e97; 0x004eb083
    case OP_DeleteBankItem: ((void (__cdecl*)(char*))msg_delete_bitem)(data);                                break;   // 0x004e3f98; 0x004eb08e; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    case OP_DeleteBankMoney: msg_delete_bmoney(data);                                break;   // 0x004e41ce; 0x004eb099
    case OP_PetitionCheckout: ((void (__cdecl*)(char*, unsigned int))msg_pq_checkout)(data, len);                           break;   // 0x004e42cf; 0x004eb0a4; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    case OP_SkillUpdate: msg_skillimprove(data);                                break;   // 0x004e16b2; 0x004eb0b2
    case OP_BindWound: msg_curhp(data);                                          break;   // 0x004e156c; 0x004eb0bd
    case OP_ExpUpdate: msg_expup(data);                                break;   // 0x004e4458; 0x004eb0c8
    case OP_LevelUpdate: msg_levelup(conn, opcode, data, len);                  break;   // 0x004e06ef; 0x004eb0d3
    case OP_ExpendItemCharge:                                     // 0x004eb0e7  33B
        if (g_pCharInfo == 0)
            break;
        g_pCharInfo->ExpendItemCharge(((itemCharge*)data)->slot, ((itemCharge*)data)->amount); // 0x004c36dc
        break;
    case OP_MemorizeSpell:                                     // 0x004eb108  18B
        msg_launchspell_info(((launchSpellInfo*)data)->type, ((launchSpellInfo*)data)->slot, ((launchSpellInfo*)data)->spell);   // 0x004dd19d
        break;
    case OP_Stun:                                     // 0x004eb11a  26B
        if (g_pCharInfo == 0)
            break;
        g_pCharInfo->StunMe((int)((Stun_Struct*)data)->duration); // 0x004c0001
        break;
    case OP_ManaChange: msg_stop_casting(data, len);                           break;   // 0x004e4509; 0x004eb134
    case OP_GuildAdded: msg_guild_added(data);                                break;   // 0x004e45ab; 0x004eb142
    case OP_GMLastName: ((void (__cdecl*)(char*))msg_last_name)(data);                                break;   // 0x004e4651; 0x004eb14d; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    case OP_Surname: msg_surname(data);                                break;   // 0x004e46d5; 0x004eb158
    case OP_Stamina: ((void (__cdecl*)(char*))msg_stamina)(data);                                break;   // 0x004e47a2; 0x004eb163; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    case OP_GuildWarAnswer: msg_make_war(data);                                break;   // 0x004e48df; 0x004eb16e
    case OP_GuildWar: msg_guild_war(data);                                break;   // 0x004e493c; 0x004eb179
    case OP_GuildPeace: msg_guild_peace(data);                                break;   // 0x004e4b09; 0x004eb184
    case OP_GuildPeaceAnswer: goto L_4194;
    case OP_ClientUseCharge:                                     // 0x004eb1de  95B
        if (g_pCharInfo == 0)
            break;
        g_pCharInfo->Hunger = (int)((clientUseCharge*)data)->hunger;
        g_pCharInfo->Thirst = (int)((clientUseCharge*)data)->thirst;
        if (g_pCharInfo->Hunger < 0)
            g_pCharInfo->Hunger = 0;
        if (g_pCharInfo->Thirst < 0)
            g_pCharInfo->Thirst = 0;
        if (((clientUseCharge*)data)->expend == 0)
            break;
        (this->*u.m)(((int)((clientUseCharge*)data)->inv_refnum));
        break;
    case OP_GMBecomeNPC:                                     // 0x004eb23d  51B
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_YOU_ARE_NOW_ABLE_TO_KILL, 0), 0xd, 1); // 0x007f9490; 0x00550efe
        g_pCharInfo->Unknown0D14 = 1;
        break;
    case OP_CancelSneakHide:                                     // 0x004eb270  13B
        CancelSneakHide();
        break;
    case OP_SwapSpell:                                     // 0x004eb27d  146B
        if (g_bNewUI != 0) {
            g_pSpellBookWnd->SwapSpellBookSlots(((spellSwap*)data)->slotA, ((spellSwap*)data)->slotB); // 0x004351b9
            break;
        }
        if (((spellSwap*)data)->slotA >= 0 && ((spellSwap*)data)->slotB >= 0) {    // 0x004eb29a
            int tmpce;
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_SWAPPING_SPELL_BOOK_SCRIBE_SLOTS, 0), 0xf, 1); // 0x007f9490; 0x00550efe
            tmpce = g_pCharInfo->SpellBook[((spellSwap*)data)->slotA];
            g_pCharInfo->SpellBook[((spellSwap*)data)->slotA] =
                g_pCharInfo->SpellBook[((spellSwap*)data)->slotB];
            g_pCharInfo->SpellBook[((spellSwap*)data)->slotB] = tmpce;
        }
        g_pEQMain->SelectedSpellbookSlot = -1;           // 0x004eb2f9
        g_pEQMain->NeedsRedraw = 1;            // 0x004eaeb1
        break;
    case OP_DeleteCharge:                                     // 0x004eb30f  39B
        if (msg_move_charge(((moveItem*)data)->from, ((moveItem*)data)->to, ((moveItem*)data)->qty) != 0)   // 0x004dd106
            break;
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_MOVE_ITEM_FAILED_IN_CLIENT_APPLICATION, 0), 0xf, 1); // 0x007f9490; 0x00550efe
        break;
    case OP_LogServer:                                     // 0x004eb336  64B
        g_0x006ec740 = ((rpServer*)data)->pk_active;
        g_0x00763ba8 = ((rpServer*)data)->rp_active;
        g_0x00799758 = g_0x006ec740;
        g_0x0079975c = g_0x00763ba8;
        g_AutoIdentify = ((rpServer*)data)->AutoIdentify;   // 0x00799764
        g_NameGen = ((rpServer*)data)->NameGen;   // 0x00799768
        g_Gibberish = ((rpServer*)data)->Gibberish;   // 0x0079976c
        g_test_server = ((rpServer*)data)->test_server;
        break;
    case OP_GuildsList:                                     // 0x004eb376  119B
        if (len <= 4)
            break;
        g_0x0061a344 = (int)((len - 4) / 0x60);
        if (g_0x0061a344 > 0x200) {
            fdebug("ERROR: num guilds (%d) exceeded max!\n", g_0x0061a344);   // 0x00564b10; 0x00609760
            g_0x0061a344 = 0x200;
        }
        if (g_0x0061a344 <= 0)                       // 0x004eb3af
            break;
        ((memset_call_t)memset)(g_0x007f9c90, 0, 0xc000);  // 0x005c6810
        ((memcpy_call_t)memcpy)(g_0x007f9c90, (char*)((guildTable*)data)->guilds, g_0x0061a344 * 0x60);  // 0x005c6c50
        save_guilds(-1);   // 0x0054c69b
        break;
    case OP_BerserkStart:                                     // 0x004eb3ed  42B
        if (g_pSelf == 0)
            break;
        if ((int)g_pSelf->ActorInfo == 0)
            break;
        g_pSelf->ActorInfo->IsBerserk = 1;
        break;
    case OP_BerserkEnd:                                     // 0x004eb417  38B
        if (g_pSelf == 0)
            break;
        if ((int)g_pSelf->ActorInfo == 0)
            break;
        g_pSelf->ActorInfo->IsBerserk = 0;
        break;
    case OP_ZoneSpawns: goto L_415f;                        // 0x004eb43d; BODY before 0x4047 (R-B: 0x415f keeps add esp,0x10)
    case OP_GMSearchCorpse:                                     // 0x004eb454  64B
        g_pEQWorldData->GetZoneNameFromIndex(((searchCorpse*)data)->zoneid, nbl.buff8);
        sprintf(nbl.token, "Corpse: %s in zone: %s", ((searchCorpse*)data)->corpsename, nbl.buff8);  // 0x005c5f6c; 0x00609748
        g_pEverQuest->dsp_chat(nbl.token, 0xf, 1); // 0x00537f99
        break;
    case 0x416d:                                     // 0x004eb494  48B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        fdebug("Disconnected from zone (bc2).\n");   // 0x00564b10; 0x00609728
        if (g_pCharInfo != 0)
            fdebug("Character is %s.\n", g_pCharInfo->Name);  // 0x00564b10; 0x00609714
        (*(char*)(g_0x00799774 + 3)) = 1;   // by address: 0x00799777 (data placement)
        Unknown38E48 = 1;                            // 0x004e92a9
        GameState = 0xff;
        g_GameLoopExit = 0xca;
        AbortRequested = 1;
        if (g_world != 0) {
            connection_close((connection_t*)g_world, 0x3e8, (unsigned int*)(0), (uevent_t*)(0));   // 0x0055eac0
            g_world = 0;
        }
        break;
    case OP_ItemPacket: {                                   // 0x004eb4c4  item-create (953B)
        int inBag3; EQ_Container* bag3;
        EQ_Item** slotp;
        int res3;
        EQ_Equipment* ob = (EQ_Equipment*)new EQ_Equipment();   // EQ_Equipment ctor 0x004cd7e8
        if (ob == 0)
            break;
        ((memcpy_call_t)memcpy)(ob, data, 0x168);  // 0x005c6c50
        int chk = g_0x00798690;
        if (g_0x00799730 == 0 && chk == 0) {        // 0x004eb86c -> 0x4ebe47
        if (ob->Skill == 0xd || ob->ID < 1) {                 // 0x004eb82d
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            ::operator delete(ob);
            nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 1;
            send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), 1); goto L_join;   // 0x0054e51a
        }
        if (g_bNewUI == 0 && GameState == 5 &&
            (&g_0x0079541c)[ob->IconID] == 0) {
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa((int)(short)ob->ID, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
            ob->IconID = 0x1f4;
        }
        if (ob->EffectBuffType != 0) {                                 // 0x004eb5af
            g_pReceivedItem = (EQ_Item*)(int)ob;
            if (IsStackable(ob) != 0) {   // 0x004f0bd4
                if (ob->StackCount > 0)     // 0x004eb5d2  ja
                    goto L_4eb63c;
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_CHARGES_ON_STACKABLE_DELETING), (char*)(_itoa((int)(short)ob->ID, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
                ::operator delete(ob);
                nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 2;
                send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), 1); goto L_join;   // 0x0054e51a
            }
        }
    L_4eb63c:
        {                                                    // 0x004eb63c
            EQ_HSlider2* w = g_pHSlider2;
            if (w != 0 && w->Active != 0)
                w->Deactivate();
        }
        res3 = 1;
        {                                                    // 0x004eb650
            EQ_HSlider* w = g_pHSlider;
            if (w != 0 && w->Active != 0) {
                w->Cancelled = 1;
                g_pHSlider->Deactivate();
            }
        }
        {                                                    // 0x004eb673
            short sl = ob->EquipSlot;
            if (sl < 0x1e) {
                g_pCharInfo->Inventory[(int)sl] = (EQ_Item*)ob;
                goto L_4eb7b7;
            }
            if (sl <= 0x154) {                               // 0x004eb695
                bagIdx = ((int)sl - 0x1e) / 10;
                inBag3  = ((int)sl - 0x1e) % 10;
                if ((short)bagIdx == 0x1e)
                    bagIdx = 0;
                bag3 = (EQ_Container*)(g_pCharInfo->Inventory[(int)(short)bagIdx]);
                if (bag3 == 0 || bag3->Type != 1)
                    goto L_eb718;
                bag3 = (EQ_Container*)(g_pCharInfo->Inventory[(int)(short)bagIdx]);
                if (bag3 == 0 ||                                  // 0x004eb6df
                    (int)bag3->items[(int)(short)inBag3] != 0) {
                    ::operator delete(ob);                        // 0x004eb6fa
                    nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 4;
                    send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res3); goto L_join;   // 0x0054e51a
                }
                slotp = &bag3->items[(int)(short)inBag3];     // 0x004eb6ed lea
                goto L_4eb7b5;
            L_eb718:
                ::operator delete(ob);                            // 0x004eb718
                nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 3;
                send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res3); goto L_join;   // 0x0054e51a
            }
            if (sl >= 0x7d0 && sl < 0x7d9) {                 // 0x004eb736
                g_pCharInfo->InventoryBankItem[(int)(short)(sl - 0x7d0)] = (EQ_Item*)ob;
                goto L_4eb7b7;
            }
            if (sl >= 0x7ee) {                               // 0x004eb759
                off3 = (int)(short)(sl - 0x7d0);
                bagIdx = (off3 - 0x1e) / 10;
                inBag3  = (off3 - 0x1e) % 10;
                bag3 = (EQ_Container*)(g_pCharInfo->InventoryBankItem[(int)(short)bagIdx]);
                if (bag3 == 0 || bag3->Type != 1) {   // 0x004eb791
                    ::operator delete(ob);                       // 0x004eb7f1
                    nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 5;
                    send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res3); goto L_join;   // 0x0054e51a
                }
                bag3 = (EQ_Container*)(g_pCharInfo->InventoryBankItem[(int)(short)bagIdx]);
                if (bag3 == 0 ||                                 // 0x004eb79e
                    (int)bag3->items[(int)(short)inBag3] != 0) {   // 0x004eb7b3
                    ::operator delete(ob);                       // 0x004eb7d3
                    nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 6;
                    send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res3); goto L_join;   // 0x0054e51a
                }
                slotp = &bag3->items[(int)(short)inBag3];    // 0x004eb7ac lea
                goto L_4eb7b5;
            }
            ::operator delete(ob);                           // 0x004eb80f
            nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 7;
            send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res3); goto L_join;   // 0x0054e51a
        L_4eb7b5:
            *(int*)slotp = (int)ob;
        }
    L_4eb7b7:
        CheckDupLoreItems((int)g_pCharInfo);   // 0x004f13d2
        UpdateLight(g_pCharInfo);
        if (g_pCharInfo->Inventory[0] != 0)
            g_pDisplay->CursorHasItem= 1;
        break;
        }
        nbl.resp[0] = -2; nbl.resp[1] = -2;
        nbl.resp[2] = 0x3e8;
        if (chk != 0)
            nbl.resp[2] = 0x7d0;
        send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), 1); goto L_join;   // 0x0054e51a; S3
    }
    case OP_BookPacket: {                                   // 0x004eb87d  item-create-2 (821B)
        int res4;
        int off4, inBag4; EQ_Container* bag4; int slotp4;
        EQ_Note*it2 = new EQ_Note();
        if (it2 == 0)
            break;
        ((memcpy_call_t)memcpy)(it2, data, 0x108);  // 0x005c6c50
        int chk = g_0x00798690;
        if (g_0x00799730 != 0 || chk != 0) {        // 0x004ebe3e
            nbl.resp[0] = -2; nbl.resp[1] = -2;
            nbl.resp[2] = 0x3e8;
            if (chk != 0)
                nbl.resp[2] = 0x7d0;
            send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), 1); goto L_join;   // 0x0054e51a
        }
        if (it2->ID == 0) {                                 // 0x004eb8ff
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            ((UdpLibrary::UdpManager*)it2)->ProcessIcmpErrors();   /* 0x0043777e */
            ::operator delete(it2);
            nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 8;
            send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), 1); goto L_join;   // 0x0054e51a
        }
        if (g_bNewUI == 0 && GameState == 5 &&          // 0x004eb931
            (&g_0x0079541c)[it2->IconID] == 0) {
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_IMAGE_NUMBER_ON_NOTE), (char*)(_itoa((int)(short)it2->ID, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
            it2->IconID = 0x1f4;
        }
        {                                                    // 0x004eb9a9
            EQ_HSlider2* w = g_pHSlider2;
            if (w != 0 && w->Active != 0)
                w->Deactivate();
        }
        res4 = 1;
        {                                                    // 0x004eb9c0
            EQ_HSlider* w = g_pHSlider;
            if (w != 0 && w->Active != 0) {
                w->Cancelled = 1;
                g_pHSlider->Deactivate();
            }
        }
        {                                                    // 0x004eb9e6
            short sl = it2->EquipSlot;
            if (sl < 0x1e) {
                g_pCharInfo->Inventory[(int)sl] = (EQ_Item*)it2;
                goto L_refresh4e; 
            }
            if (sl <= 0x154) {                               // 0x004eba08
                off4 = (int)sl;
                bagIdx = (off4 - 0x1e) / 10;
                inBag4  = (off4 - 0x1e) % 10;
                if ((short)bagIdx == 0x1e)
                    bagIdx = 0;
                bag4 = (EQ_Container*)(g_pCharInfo->Inventory[(int)(short)bagIdx]);
                if (bag4 == 0 || bag4->Type != 1) {
                    ((UdpLibrary::UdpManager*)it2)->ProcessIcmpErrors();   /* 0x0043777e */                     // 0x004eba92
                    ::operator delete(it2);
                    nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 9;
                    send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res4); goto L_join;   // 0x0054e51a
                }
                bag4 = (EQ_Container*)(g_pCharInfo->Inventory[(int)(short)bagIdx]);
                if (bag4 == 0 || (int)bag4->items[(int)(short)inBag4] != 0) {
                    ((UdpLibrary::UdpManager*)it2)->ProcessIcmpErrors();   /* 0x0043777e */                     // 0x004eba6d
                    ::operator delete(it2);
                    nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0xa;
                    send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res4); goto L_join;   // 0x0054e51a
                }
                slotp4 = (int)&bag4->items[(int)(short)inBag4];
                goto L_4ebb39;
            }
            if (sl >= 0x7d0 && sl < 0x7d9) {                 // 0x004ebab7
                g_pCharInfo->InventoryBankItem[(int)(short)(sl - 0x7d0)] = (EQ_Item*)it2;
                goto L_refresh4e; 
            }
            if (sl >= 0x7ee) {                               // 0x004ebadd
                off3 = (int)(short)(sl - 0x7d0);
                bagIdx = (off3 - 0x1e) / 10;
                inBag4  = (off3 - 0x1e) % 10;
                bag4 = (EQ_Container*)(g_pCharInfo->InventoryBankItem[(int)(short)bagIdx]);
                if (bag4 == 0 || bag4->Type != 1) {
                    ((UdpLibrary::UdpManager*)it2)->ProcessIcmpErrors();   /* 0x0043777e */                     // 0x004ebb68
                    ::operator delete(it2);
                    nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0xb;
                    send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res4); goto L_join;   // 0x0054e51a
                }
                bag4 = (EQ_Container*)(g_pCharInfo->InventoryBankItem[(int)(short)bagIdx]);
                if (bag4 == 0 || (int)bag4->items[(int)(short)inBag4] != 0) {
                    ((UdpLibrary::UdpManager*)it2)->ProcessIcmpErrors();   /* 0x0043777e */                     // 0x004ebb43
                    ::operator delete(it2);
                    nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0xc;
                    send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res4); goto L_join;   // 0x0054e51a
                }
                slotp4 = (int)&bag4->items[(int)(short)inBag4];
                goto L_4ebb39;
            }
            ((UdpLibrary::UdpManager*)it2)->ProcessIcmpErrors();   /* 0x0043777e */                             // 0x004ebb8d
            ::operator delete(it2);
            nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0xd;
            send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res4); goto L_join;   // 0x0054e51a
        L_4ebb39:
            *(int*)slotp4 = (int)it2;
        }
        goto L_refresh4e;                            // 0x004ebb3e jmp 0x4ebda9
    }
    case OP_ContainerPacket: {                                   // 0x004ebbb2  container-create (713B)
        int res6;
        int slotp6;
        EQ_Container* ct6;
        int chk;
        short sl;
        ct6 = new EQ_Container();
        if (ct6 == 0)
            break;
        ((memcpy_call_t)memcpy)(ct6, data, 0x114);  // 0x005c6c50
        chk = g_0x00798690;
        if (g_0x00799730 != 0 || chk != 0) {        // 0x004ebe3e
            nbl.resp[0] = -2; nbl.resp[1] = -2;
            nbl.resp[2] = 0x3e8;
            if (chk != 0)
                nbl.resp[2] = 0x7d0;
            send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), 1); goto L_join;   // 0x0054e51a
        }
        if (ct6->ID == 0) {                                // 0x004ebc0c
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
            ct6->~EQ_Container();
            ::operator delete(ct6);
            nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0xe;
            send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), 1); goto L_join;   // 0x0054e51a
        }
        if (g_bNewUI == 0 && GameState == 5 &&          // 0x004ebc66
            (&g_0x0079541c)[ct6->IconID] == 0) {
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_IMAGE_NUMBER_ON_CON), (char*)(_itoa((int)(short)ct6->ID, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
            ct6->IconID = 0x1f4;
        }
        ct6->isOpen = 0;                                      // 0x004ebcdc
        memset(ct6->items, 0, 0x28);
        {
            EQ_HSlider2* w = g_pHSlider2;
            if (w != 0 && w->Active != 0)
                w->Deactivate();
        }
        res6 = 1;
        {
            EQ_HSlider* w = g_pHSlider;
            if (w != 0 && w->Active != 0) {
                w->Cancelled = 1;
                g_pHSlider->Deactivate();
            }
        }
        {
            sl = ct6->EquipSlot;                                  // 0x004ebd2f
            if (sl < 0x1e) {
                if (g_pCharInfo->Inventory[(int)sl] == 0) {
                    slotp6 = (int)&g_pCharInfo->Inventory[(int)sl];
                    goto L_4ebda7;
                }
                ct6->~EQ_Container();                        // 0x004ebd63
                ::operator delete(ct6);
                nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0xf;
                send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res6); goto L_join;   // 0x0054e51a
            }
            if (sl >= 0x7d0 && sl < 0x7d9) {                 // 0x004ebd7d
                if (((int)g_pCharInfo->InventoryBankItem[(int)(short)(sl - 0x7d0)]) == 0) {
                    slotp6 = (int)&g_pCharInfo->InventoryBankItem[(int)(short)(sl - 0x7d0)];
                L_4ebda7:
                    *(int*)slotp6 = (int)ct6;                // 0x004ebda7
                    goto L_refresh4e;
                }
                ct6->~EQ_Container();                        // 0x004ebdd4
                ::operator delete(ct6);
                nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0x10;
                send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res6); goto L_join;   // 0x0054e51a
            }
            ct6->~EQ_Container();                            // 0x004ebdf9
            ::operator delete(ct6);
            nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0x11;
            send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), res6); break;   // 0x0054e51a
        }
    }
    case OP_ZoneRejectedAddPlayer:                                     // 0x004ebe7b  10B
        fdebug("Error:Zone Rejected add player.. getting disconnected\n");   // 0x00564b10; 0x006096dc
        break;
    L_4134: fdebug("World disconnecting (bc).\n");                    break;   // 0x00564b10; 0x4134 body (D12b); 0x00609848
    case OP_LimboMoney:                                     // 0x004ebe85  40B
        g_LimboPlat += ((msgLimboMoney*)data)->plat;   // 0x00798ab4
        g_LimboGold += ((msgLimboMoney*)data)->gold;   // 0x00798ab8
        g_LimboSilver += ((msgLimboMoney*)data)->silver;   // 0x00798abc
        g_LimboCopper += ((msgLimboMoney*)data)->copper;   // 0x00798ac0
        break;
    case OP_GMZoneRequest:                                     // 0x004ebead  233B
        if (g_pCharInfo == 0)
            break;
        if (_stricmp(g_pCharInfo->Name, data) == 0 &&  // 0x005ca3d0
            g_ZoneRequestId == ((msgGetSafeCoords*)data)->zoneid) {
            int safeCoordsStatus = ((msgGetSafeCoords*)data)->status;
            if (safeCoordsStatus == 1) {
            g_pSelf->ActorInfo->AttachedEntity = (EQPlayer*)(0);   // 0x004ebedd
            g_pCharInfo->VehicleName[0] = 0;
            g_pSelf->Y = ((msgGetSafeCoords*)data)->x;
            g_pSelf->X = ((msgGetSafeCoords*)data)->y;
            g_pSelf->Z = ((msgGetSafeCoords*)data)->z;
            g_pSelf->Heading = ((msgGetSafeCoords*)data)->hdg;
            g_pSelf->ViewActorPitch = 0;
            g_pSelf->MovementSpeedY = 0;
            g_pSelf->MovementSpeedX = 0;
            g_pSelf->MovementSpeedZ = 0;
            g_pSelf->MovementSpeedHeading = 0;
            g_pSelf->MovementSpeedPitch = 0;
            g_pSelf->MovementSpeed = 0;
            g_ZoneRequestStatus = 1;
            break;
            }
            g_ZoneRequestStatus = safeCoordsStatus;                     // 0x004ebf86
            g_ZoneRequestId = 0;
            break;
        }
        g_ZoneRequestStatus = ((msgGetSafeCoords*)data)->status;         // 0x004ebf83
        g_ZoneRequestId = 0;
        break;
    case OP_BecomePK: goto L_41cf;                        // 0x004ebf96  195B  R7: label stays (layout); BODY text moved before 0x408c (R-B owner)
    case OP_BazaarSearch:
    case OP_Trader: msg_handle_bazaar(conn, opcode, data, len);             break;   // 0x004e34b4; 0x004ec059
    case OP_RespondAA:                                     // 0x004ec06d  20B
        msg_update_alt_abils(conn, opcode, data, len);   // 0x004e33eb
    L_4215s:
        if (g_bNewUI == 0)                       // 0x004ec0c9
            g_pEQMain->cacheAltAdvance(); // 0x00453976
        break;
    case OP_ClearObject: msg_clear_world_con();   /* 0x004e3b43 */                                    break;   // 0x004ec081
    case OP_SpellBookSettings: msg_reset_pmoney(data);                               break;   // 0x004e250c; 0x004ec08b
    case OP_Bearing: msg_trap_location(data);                                break;   // 0x004e24ae; 0x004ec096
    case OP_DisciplineChange: ((void (__cdecl*)(char*))msg_discipline_change)(data);                                break;   // 0x004e3bc1; 0x004ec0a1; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    case OP_LFGCommand: msg_lfg(data);                                        break;   // 0x004e246a; 0x004ec0ac
    case OP_ExpansionInfo: msg_expansion_info(data);                                break;   // 0x004e3be1; 0x004ec0b7
    case OP_AAAction:                                     // 0x004ec0c2  35B
        updateAltAdvancementTimers(data);   // 0x004e15c9
        goto L_4215s;
    case OP_SoulMarkUpdate: {                                   // 0x004ec0e5  204B
        int n41, i41, r41, o41;
        if (g_bNewUI != 0) {
            if (g_pSoulmarkWnd == 0)   // 0x0063d6b0
                break;
            g_pSoulmarkWnd->UpdateSoulmarks((soulMarkList*)data); // 0x004334bc
            break;
        }
        if (g_pGuide->Active != 0 &&     // 0x004ec106
            g_pGuide->Page >= 2) {
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_UNABLE_TO_RETRIEVE_SOULMARK_INFORMATION_BECAUSE, 0), 0xf, 1); // 0x007f9490; 0x00550efe
            break;
        }
        n41 = 0;                                     // 0x004ec128
        r41 = -1;
        while (n41 < 0xc) {
            if (((soulMarkList*)data)->marks[n41].category != 0) {
                r41 = n41;
                break;
            }
            n41++;
        }
        if (r41 < 0) {                               // 0x004ec147
            g_pEverQuest->dsp_chat( // 0x00537f99
                g_pStringTable->getString(STR_THAT_ID_HAS_NO_SOUL_MARK, 0), 0xf, 1); // 0x007f9490; 0x00550efe
            break;
        }
        for (o41 = 0; o41 < 0x1560; o41 += 0x1c8)          // on purpose: one byte offset walks Entries (0x1C8 each) and the packet together;
            ((memcpy_call_t)memcpy)((char*)g_pGuide->Entries + o41,  // 0x005c6c50; the index form compiles differently (measured)
                         (char*)((soulMarkList*)data)->marks + o41, 0x1c8);
        g_pGuide->Page = 4;
        g_pGuide->EntryIndex = r41;
        g_pGuide->Activate();
        break;
    }
    case OP_RezzAlreadyPending:
        g_pEverQuest->dsp_chat( // 0x00537f99
            g_pStringTable->getString(STR_REZZ_ALREADY_PENDING, 0), 0x108, 1); // 0x007f9490; 0x00550efe
        break;
    case OP_Translocate: msg_translocate(data);                                break;   // 0x004e1c3e; 0x004ec1b1
    case OP_Sacrifice: ((void (__cdecl*)(char*))msg_sacrifice)(data);                                break;   // 0x004e1afe; 0x004ec1bc; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    case OP_RezzComplete: msg_resurrect_complete(data);                                break;   // 0x004e212b; 0x004ec1c7
    case OP_SkyType:                                     // 0x004ec1d2  46B
        g_pDisplay->SkyType= *(int*)data;   // message 0x41E2 (Server's opcodes.h: MSG_ZONE_SKY): one int, the sky type; no record in Server, Zeal, MMOBUGS or the sheet
        if ((unsigned int)g_pDisplay->SkyType> 0x10)
            g_pDisplay->SkyType= 0x10;
        g_0x0079895e = (char)((char)g_pDisplay->SkyType + 1);   // g_ZoneInfo.SkyType, by its own symbol on purpose (case 0x405b says why)
        g_pDisplay->SetSkyBackground(); // 0x004b19f3
        break;
    case OP_SpawnDoor: goto L_41f7;
    case OP_Assist: {                                   // 0x004ec2b0  71B
        unsigned short id00 = ((unsigned short)((EntityId_Struct*)data)->entity_id);
        EQPlayer* e00;
        if (id00 <= 0 || id00 >= 0x1388)
            e00 = 0;
        else
            e00 = g_EntityArray[id00];
        if (e00 == 0)
            break;
        g_pTarget = e00;
        if (attack_on_assist == 1)
            g_EverQuestinfo.SetAutoAttack(1);
        break;
    }
    case OP_TargetCommand: {                                   // 0x004ec2f7  46B
        unsigned short idfe = ((ClientTarget_Struct*)data)->new_target;
        EQPlayer* efe;
        if (idfe <= 0 || idfe >= 0x1388)
            efe = 0;
        else
            efe = g_EntityArray[idfe];
        if (efe == 0)
            break;
        g_pTarget = efe;
        break;
    }
    case OP_YellForHelp: msg_yell(data);                                break;   // 0x004e17cc; 0x004ec325
    case OP_CharInventory:                                     // 0x004ec330  17B
        HandleCompressedItems((short*)(data), len);
        break;
    case OP_BecomeTrader: msg_trader(data);                                       break;   // 0x004e2415; 0x004ec341
    case OP_Charm: ((void (__cdecl*)(char*))msg_update_pet_info)(data);                                break;   // 0x004e53df; 0x004ec39a; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    case OP_ResetSkill: msg_reset_activated_skill(data);                         break;   // 0x004e2550; 0x004ec4c4
    case OP_AAExpUpdate: msg_altexpup(data);                                break;   // 0x004e44a0; 0x004ec4cf
    case 0x4247:                                     // 0x004ec4da  41B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        g_pEverQuest->dsp_chat(data, 0x145, 1); // 0x00537f99
        break;
    case OP_PetitionText: msg_view_petition_response(data);                                break;   // 0x004e43f7; 0x004ec503
    case OP_RaidUpdate:                                     // 0x004ec50e  28B
        if (g_bNewUI == 0)
            break;
        g_RaidInfo.HandleS2CRaidMessage((RaidGeneral_Struct*)data); // 0x0049cfcf
        break;
    case OP_RaidInvite:                                     // 0x004ec52a  28B
        if (g_bNewUI == 0)
            break;
        g_RaidInfo.HandleC2SRaidMessage((RaidGeneral_Struct*)data); // 0x0049d1fa
        break;
    case OP_DeleteSpell:                                     // 0x004ec546  33B
        if (g_bNewUI == 0)
            break;
        g_pSpellBookWnd->DeleteSpellFromBook(((spellSwap*)data)->slotA, ((spellSwap*)data)->slotB); // 0x004356d9
        break;
    case OP_ItemLinkResponse: msg_request_inspect_item(data);                                break;   // 0x004e81c6; 0x004ec567
    case OP_ResetModulationTimer:                                     // 0x004ec590  7B
        msg_reset_modulation_timer(data);   // 0x004e257d
        /* FALL THROUGH into 0x4222 */
    case 0x4222:                                     // 0x004ec597  15B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        g_0x007d01e0 = 1;
        break;
    case 0x4267:                                     // 0x004ec5a6  9B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        ((void (__cdecl*)(char*, int))msg_spell_activate_particles)(data, (int)(len >> 2));   // 0x004e8208; 0x004ec5b1; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        break;
    case 0x4266: ((void (__cdecl*)(char*, int))msg_spell_activate_particles)(data, 1);                             break;   // 0x004e8208; 0x004ec5af; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664); an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
    case OP_DestroyParticleEmitters: msg_spell_worn_off(data);                                break;   // 0x004e81ef; 0x004ec5bc
    case OP_NewSpawn:                                     // 0x004ec5c7  62B
        msg_eq_netplayer(conn, opcode, data, len);   // 0x004dd8de
        break;
    case OP_SetChatServer: {                                   // 0x004ec605  162B
        int fieldCursor;
        nbl.buf57c[0] = 0;
        nbh.buf97c[0] = 0;
        nbl.buf424[0] = 0;
        nbh.bufa7c[0] = 0;
        fieldCursor = (int)data;
        ((void (__cdecl*)(char* d, int n, int* pp, int c))ChannelServerApi::GetNextField)(nbl.buf57c, 0x100, &fieldCursor, 0x2c);   // 0x0049ce9f; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        ((void (__cdecl*)(char* d, int n, int* pp, int c))ChannelServerApi::GetNextField)(nbh.bufa7c, 0x100, &fieldCursor, 0x2c);   // 0x0049ce9f; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        ((void (__cdecl*)(char* d, int n, int* pp, int c))ChannelServerApi::GetNextField)(nbh.buf97c, 0x100, &fieldCursor, 0x2c);   // 0x0049ce9f; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        ((void (__cdecl*)(char* d, int n, int* pp, int c))ChannelServerApi::GetNextField)(nbl.buf424, 0x100, &fieldCursor, 0x2c);   // 0x0049ce9f; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        g_pEverQuest->ChatServerConnect( // 0x00524cae
            nbl.buf57c, atoi(nbh.bufa7c), nbh.buf97c, nbl.buf424);  // 0x005c67f6
        break;
    }
    case OP_ZoneUnavail:                                     // 0x004ec6a7  104B
        g_0x0079831c = 1;
        g_0x0079861c = 0;
        if (g_bNewUI != 0 && g_pCharacterSelect != 0) {
            if (g_pCharacterSelect->SelectIndex != 0x4e20)
                break;
            g_pCharacterSelect->SelectCharacter(0x3ea, 1); // 0x0040f56d
            break;
        }
        if (g_pCharSelS == 0)                       // 0x004ec6ea
            break;
        if (g_pCharSelS->SelectedCharacter != 0x4e20)
            break;
        g_pCharSelS->SelectedCharacter = 0;
        break;
    case OP_ZoneServerInfo: goto L_8004;                        // 0x004ec70f; BODY moved before 0x4132 (R-B: 0x8004 keeps the add esp,0xc tail)
    case OP_ExpansionSettings:                                     // 0x004ec804  45B
        sprintf(nbl.buf67c, "The expansion settings for %s are %d.", data + 4, *(int*)(data + 0x44));  // 0x005c5f6c; message 0x426D: a name at +4 and an int at +0x44; no name or record for it in Server, Zeal, MMOBUGS or the sheet; 0x0060961c
        g_pEverQuest->dsp_chat(nbl.buf67c); // 0x005380fd
        break;
    case 0x4097: break;                                   // 0x004ec831 join; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
    case 0x4110: break;                                   // 0x004ec831 join; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
    case OP_DuelAccept: break;                                   // 0x004ec831 join
    default:
        flag = 0;                                    // 0x004ec5f9
        break;
    }


L_join:
    // 0x004ec831 -- post-switch join
    if (g_pDisplay->is_3dON() == 0) { // 0x004a3ca8
        if (flag != 0)
            EQTRACE(2, "Received msg %i (0x%x) size: %i\n", opcode, opcode, len);   // 0x00402314; 0x006095f8
        return 1;
    }
    {
        switch (opcode) {                    // 0x004ec863 -- SECOND dispatch on opcode
        case OP_SpecialMesg: {                               // 0x004ee274  164B
            char* p80 = ((specialMesg*)data)->text; int d80;
            d80  = 0;                                // 0x004ee277 [ebp+0x14]
            int c80 = 0;                             // 0x004ee27b [ebp+8]  D19c: block-local pooled on conn's home
            stripfirstword(p80);   // 0x004dbf1c
            do {                                     // 0x004ee284
                if (((int (__cdecl*)(char*, char*, int*, int))ParseNextLine)(p80, nbh.buf1780, &c80, 0x800) != 0) {   // 0x004dbe80; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                    g_pEverQuest->dsp_chat( // 0x00537f99
                        nbh.buf1780, (int)((specialMesg*)data)->color, 1);
                } else {                             // 0x004ee2bb
                    if (strlen(nbh.buf1780) != 0)  // 0x005c69d0
                        g_pEverQuest->dsp_chat( // 0x00537f99
                            nbh.buf1780, (int)((specialMesg*)data)->color, 1);
                    d80 = 1;                         // 0x004ee2e4
                }
            } while (d80 == 0);
            return 1;
        }
        case OP_NpcSayText: {                               // 0x004ee508  36B
            int sayType = ((npcSayMsg*)data)->type;                  // 0x004ee508 movsx edi
            int b5e = ((npcSayMsg*)data)->language;            // 0x004ee50b movsx ebx
            data = ((npcSayMsg*)data)->name;         // 0x004ee50f inc esi; inc esi
            ((void (__cdecl*)(int, int, char*, int))msg_npc_say_text)(sayType, b5e, data,   // 0x004e07b9; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                         (int)(data + strlen(data) + 1));  // 0x005c69d0
            return 1;
        }
        case 0x4243: {                               // 0x004ee52c  282B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
            char b87[0x200];
            int c43 = 0;
            int done43 = 0;
            CreateArgumentText((formattedMsg*)data, len, (argumentText*)(nbl.blk3a8 + 0x58));   // 0x004e4cbf
            orderedStringExpansion(b87,   // 0x004f7ea2
                         g_pStringTable->getString(*(int*)(nbl.blk3a8 + 0x5c), 0), // 0x007f9490; 0x00550efe
                         (char**)(nbl.blk3a8 + 0x60), -1, 0);
            if (g_pEverQuest->BeingIgnored(b87) != 0) // 0x0053767e
                return 1;
            if (g_LocaleIndex == 0)                   // 0x004ee587
                SpeakBabel(b87, nbh.bufd7c, 0, 0x64, kDisableBadWordFilter);   // 0x00505cfd
            else                                     // 0x004ee5b3
                strcpy(nbh.bufd7c, b87);  // 0x005c63c0
            stripfirstword(b87);                    // 0x004dbf1c; 0x004ee5c8
            do {                                     // 0x004ee5da
                if (((int (__cdecl*)(char*, char*, int*, int))ParseNextLine)(nbh.bufd7c, b87, &c43, 0x800) != 0) {   // 0x004dbe80; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                    g_pEverQuest->dsp_chat(b87, 0x107, 1); // 0x00537f99
                } else {                             // 0x004ee614
                    if (strlen(b87) != 0)  // 0x005c69d0
                        g_pEverQuest->dsp_chat(b87, 0x107, 1); // 0x00537f99
                    done43 = 1;                      // 0x004ee63a
                }
            } while (done43 == 0);
            return 1;
        }
        case OP_FormattedMessage: {                               // 0x004ee646  232B
            char b87[0x200];
            short offsetValue; short* offset = &offsetValue;          // 0x004ee648 lea [ebp+0xa]  D19c: block-local short pooled on conn's hi half
            short w36; short* b36 = &w36;
            int   c36, len36;
            char* p36;
            char* big36;
            // message 0x4236, Packets.h's stringMsg (flag, stringId, color, then params), copied out a field at a time by stepping p36
            // on purpose: through stringMsg's fields the function compiles 3 bytes longer (measured)
            p36 = data;
            ((memcpy_call_t)memcpy)(offset, p36, 2);  // 0x005c6c50
            p36 += 2;
            ((memcpy_call_t)memcpy)(b36, p36, 2);  // 0x005c6c50
            p36 += 2;
            ((memcpy_call_t)memcpy)(&c36, p36, 2);  // 0x005c6c50
            p36 += 2;
            opcode = (unsigned int)(nbl.blk3a8 + 0x60);   // 0x004ee679 -> [ebp+0xc]
            big36 = nbh.bigbuf[0];
            data = (char*)9;                            // 0x004ee682 -> [ebp+0x10] = 9
            do {                                     // 0x004ee689
                len36 = strlen(p36);  // 0x005c69d0
                strcpy(big36, p36);  // 0x005c63c0
                *(char**)opcode = big36;             // 0x004ee699/9d
                p36 += len36 + 1;
                ConvertNameToLocal(big36);   // 0x00537b23
                opcode += 4;                         // 0x004ee6ab
                big36 += 0x800;
            } while (--data != 0);                   // 0x004ee6b8  dec [ebp+0x10]
            {
                char* sres = g_pStringTable->getString((int)*b36, 0); // 0x007f9490; 0x00550efe
                if (sres != 0)                       // 0x004ee6c8
                    orderedStringExpansion(b87, sres, (char**)(nbl.blk3a8 + 0x60), -1, 0);   // 0x004f7ea2
                else if (*offset == 1)                  // 0x004ee6ee
                    sprintf(b87, "* Error: Can't find string #%d from worldserver.", (int)*b36);  // 0x005c5f6c; 0x00609580
                else
                    sprintf(b87, "* Error: Can't find string #%d from zone server.", (int)*b36);  // 0x005c5f6c; 0x0060954c
            }
            g_pEverQuest->dsp_chat(b87, c36, 1); // 0x00537f99
            return 1;
        }
        case OP_TokenText: {                               // 0x004ee72e  92B
            char b87[0x200];
            char* s35 = g_pStringTable->getString((int)((tokenStringMsg*)data)->string_token, 0); // 0x007f9490; 0x00550efe
            if (s35 != 0)
                strcpy(b87, s35);  // 0x005c63c0
            else if (((tokenStringMsg*)data)->fromWorld == 1)       // 0x004ee753
                sprintf(b87, "* Error: Can't find string #%d from world server.", (int)((tokenStringMsg*)data)->string_token);  // 0x005c5f6c; 0x00609518
            else                                     // 0x004ee765
                sprintf(b87, "* Error: Can't find string #%d from zone server.", (int)((tokenStringMsg*)data)->string_token);  // 0x005c5f6c; 0x0060954c
            g_pEverQuest->dsp_chat(     // 0x004ee779 ; 0x00537f99
                b87, (int)((tokenStringMsg*)data)->string_color, 1);
            goto L_r41;
        }
        case OP_MoneyUpdate: {                               // 0x004ec8dd  580B
            void* ent08;
            short s08;
            if (g_pSelf == 0)
                return 1;
            s08 = ((groundDelete*)data)->SpawnID;
            if (s08 != 0 && s08 == (short)g_pSelf->SpawnId) {
                if (g_WaitingForServerAck > 0)
                    g_WaitingForServerAck--;
                else
                    g_WaitingForServerAck = 0;                // 0x004ec90d
                g_0x00798730++;                      // 0x004ec913
                if (g_0x00798730 > 9)
                    g_0x00798730 = 0;
                g_0x00798708[g_0x00798730] = 9;      // 0x004ec92a
                g_0x007986e0[g_0x00798730] = time(0);  // 0x005c664d
            }
            ent08 = EQMoneyList::top->get_money(((groundDelete*)data)->DropID);  // 0x004ec94b; top 0x007f94a0, get_money 0x00503a27
            if (ent08 == 0)
                return 1;
            s08 = ((groundDelete*)data)->SpawnID;
            if (s08 != 0 && s08 == (short)g_pSelf->SpawnId) {
                if (g_bNewUI == 0) {             // 0x004ec97a
                    {
                        EQ_HSlider2* w = g_pHSlider2;
                        if (w != 0 && w->Active != 0)
                            w->Deactivate();
                    }
                    {
                        EQ_HSlider* w = g_pHSlider;
                        if (w != 0 && w->Active != 0) {
                            w->Cancelled = 1;
                            g_pHSlider->Deactivate();
                        }
                    }
                }
                if (g_pDisplay->CursorMoneyType== 0 &&      // 0x004ec9c4
                    g_pCharInfo->CursorPlatinum == 0 &&
                    g_pCharInfo->CursorGold == 0 &&
                    g_pCharInfo->CursorSilver == 0 &&
                    g_pCharInfo->CursorCopper == 0) {
                    g_pDisplay->CursorMoneyType= 0;
                    if (*(int*)((char*)ent08 + 8) != 0)        // 0x004eca0b
                        g_pCharInfo->CursorPlatinum = *(int*)((char*)ent08 + 8);
                    else if (*(int*)((char*)ent08 + 0xc) != 0) // 0x004eca20
                        g_pCharInfo->CursorGold = *(int*)((char*)ent08 + 0xc);
                    else if (*(int*)((char*)ent08 + 0x10) != 0)
                        g_pCharInfo->CursorSilver = *(int*)((char*)ent08 + 0x10);
                    else if (*(int*)((char*)ent08 + 0x14) != 0)
                        g_pCharInfo->CursorCopper = *(int*)((char*)ent08 + 0x14);
                    if (g_pCharInfo->CursorPlatinum > 0)     // 0x004eca5d
                        g_pDisplay->CursorMoneyType= 1;
                    else if (g_pCharInfo->CursorGold > 0)
                        g_pDisplay->CursorMoneyType= 2;
                    else if (g_pCharInfo->CursorSilver > 0)
                        g_pDisplay->CursorMoneyType= 3;
                    else if (g_pCharInfo->CursorCopper > 0)
                        g_pDisplay->CursorMoneyType= 4;
                    if (g_bNewUI == 0 && g_pEQMain != 0) {   // 0x004ecaac
                        if (g_ScreenMode == 2 && g_mouse_screen_res_x == 0x280) {
                            g_0x0063beb0 = 2;
                            g_ScreenMode = 1;
                            g_pEQMain->NeedsRedraw = 1;     // 0x004ecaf8
                            g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
                        }
                        g_pEQMain->Deactivate();
                        g_pEQMain->CurrentScreen = 4;
                        g_pEQMain->Activate();
                    }
                }
            }
            ((EQMoneyList*)ent08)->~EQMoneyList();             // 0x004ecb14; ~EQMoneyList 0x005039c6
            ::operator delete(ent08);
            break;
        }
        case OP_DropCoins: {                               // 0x004ecb21  197B
            EQMoneyList* ob07 = new EQMoneyList();  // EQMoneyList ctor 0x0050394e
            if (ob07 == 0)
                return 1;
            {
                int sv07  = (int)EQMoneyList::top;                       // 0x004ecb59 -> eax; top 0x007f94a0
                int t0_07 = *(int*)ob07;                        // 0x004ecb63 -> edx
                unsigned int s07 = *(unsigned int*)((char*)ob07 + 4);
                memcpy(ob07, data, 0x70);
                EQMoneyList::top = (EQMoneyList*)sv07;  // top 0x007f94a0
                *(int*)ob07 = t0_07;
                *(int*)((char*)ob07 + 4) = (int)s07;
            }
            float r07 = g_pDisplay->GetFloorHeight(   // 0x004ecb73 fld [ebx+0x40] hoisted ; 0x004b395c
                            *(float*)((char*)ob07 + 0x38),
                            *(float*)((char*)ob07 + 0x3c),
                            *(float*)((char*)ob07 + 0x40) + 1.0f) + 0.5f;
            *(int*)((char*)ob07 + 0x34) =
                ((g_pDisplay)->*(int (CDisplay::*)(float*, float, float, float, float, float, float, int, int))&CDisplay::CreateActor)(   // 0x004b0120 (re-typed: the caller's float types kept)
                    (float*)((char*)ob07 + 0x50),
                    *(float*)((char*)ob07 + 0x38),
                    *(float*)((char*)ob07 + 0x3c),
                    r07,
                    *(float*)((char*)ob07 + 0x44),
                    0.0f, 0.0f, 1, 1);
            return 1;
        }
        case OP_GroupFollow:                                 // 0x004ecbe6  14B
            InviteOk(data);   // 0x005301ea
            return 1;
        case OP_WhoAllResponse:                                 // 0x004ecbf4  16B
            ((void (__cdecl*)(char*, unsigned int))msg_who_response)(data, len);   // 0x004e4d3d; cast kept on purpose (measured): without it the argument count does not match the declaration (C2660)
            goto L_dflt2;                            // 0x004ecbff  jmp 0x4ee4f2
        case OP_ShopRequest: ((void (__cdecl*)(char*))msg_req_merchantitems)(data);                                break;   // 0x004e5531; 0x004ecc04; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        case OP_RandomReply: {                               // 0x004ecc35  161B
            char* p16 = ((ranReturnMsg*)data)->name;
            if (g_pEverQuest->BeingIgnored(p16) != 0) // 0x0053767e
                return 1;
            _itoa(((ranReturnMsg*)data)->from, nbl.blk3a8 + 0x64, 0xa);  // 0x005d65ab
            _itoa(((ranReturnMsg*)data)->to, nbl.b16a, 0xa);  // 0x005d65ab
            _itoa(((ranReturnMsg*)data)->result, nbl.buff8, 0xa);  // 0x005d65ab
            token_string_to_client_PARAM((int)g_pCharInfo, STR_A_MAGIC_DIE_IS_ROLLED_BY, 0x11f, (int)p16,   // 0x004ef33d
                         0, 0, 0, 0, 0, 0, 0, 0, 0);
            token_string_to_client_PARAM((int)g_pCharInfo, STR_IT_COULD_HAVE_BEEN_ANY_NUMBER, 0x11f, (int)(nbl.blk3a8 + 0x64), (int)nbl.b16a, (int)nbl.buff8,   // 0x004ef33d
                         0, 0, 0, 0, 0, 0, 0);
            return 1;
        }
        case OP_Emote: {                               // 0x004eccd6  229B
            char b87[0x200];
            int d15; int n15;
            char* d2 = ((idText*)data)->text;
            n15 = 0;
            d15 = 0;
            g_pEverQuest->CopyFirstWord(d2, b87); // 0x00545b7d
            if (g_pEverQuest->BeingIgnored(b87) != 0) // 0x0053767e
                return 1;
            if (g_LocaleIndex == 0)
                SpeakBabel(d2, nbh.bufd7c, 0, 0x64, kDisableBadWordFilter);   // 0x00505cfd
            else
                strcpy(nbh.bufd7c, d2);  // 0x005c63c0
            stripfirstword(b87);   // 0x004dbf1c
            do {
                if (((int (__cdecl*)(char*, char*, int*, int))ParseNextLine)(nbh.bufd7c, b87, &n15, 0x800) != 0) {   // 0x004dbe80; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                    g_pEverQuest->dsp_chat(b87, 0x107, 1); // 0x00537f99
                } else {
                    if (strlen(b87) != 0)  // 0x005c69d0
                        g_pEverQuest->dsp_chat(b87, 0x107, 1); // 0x00537f99
                    d15 = 1;
                }
            } while (d15 == 0);
            return 1;
        }
        case OP_MultiLineMsg: {                               // 0x004ecdbb  137B
            int d14; int n14;
            if (g_bNewUI != 0) {
                g_pEverQuest->dsp_chat(data, 0x145, 1); // 0x00537f99
                return 1;
            }
            d14 = 0;
            n14 = 0;
            stripfirstword(data);   // 0x004dbf1c
            do {
                if (((int (__cdecl*)(char*, char*, int*, int))ParseNextLine)(data, nbh.buf1780, &n14, 0x800) != 0) {   // 0x004dbe80; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                    g_pEverQuest->dsp_chat(nbh.buf1780, 0xa, 1); // 0x00537f99
                } else {
                    if (strlen(nbh.buf1780) != 0)  // 0x005c69d0
                        g_pEverQuest->dsp_chat(nbh.buf1780, 0xa, 1); // 0x00537f99
                    d14 = 1;
                }
            } while (d14 == 0);
            return 1;
        }
        case OP_ShopInventoryPacket:                                 // 0x004ece44  18B
            ((void (__cdecl*)(connection_t*, unsigned int, char*, unsigned int))msg_snd_merchant_eq)(conn, opcode, data, len);   // 0x004dec8f; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
            break;
        case 0x4017: {                               // 0x004ece56  122B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
            EQPlayer* e17;
            {
                unsigned short id17 = ((unsigned short)((idText*)data)->id);
                if (id17 <= 0 || id17 >= 0x1388)
                    e17 = 0;
                else
                    e17 = g_EntityArray[id17];
            }
            if (e17 == 0)
                return 1;
            if (g_filter_group_chat == 0)
                return 1;
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_TELLS_THE_PARTY), e17->Name, (char*)((idText*)data)->text, 0, 0, 0, 0, 0, 0, 0);
            g_pEverQuest->dsp_chat(nbl.token, 0x102, 1); // 0x00537f99
            break;
        }
        case OP_GroupInvite:
        case OP_GroupInvite2:                                 // 0x004eced0  15B
            doInvite(opcode, data);
            return 1;
        case 0x403f: {                               // 0x004ecedf  436B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
            {
                EQ_HSlider2* w = g_pHSlider2;
                if (w != 0 && w->Active != 0)
                    w->Deactivate();
            }
            {
                EQ_HSlider* w = g_pHSlider;
                if (w != 0 && w->Active != 0) {
                    w->Cancelled = 1;
                    g_pHSlider->Deactivate();
                }
            }
            ((memcpy_call_t)memcpy)(nbl.bufd0, data, sizeof(money_MacMsg));  // 0x005c6c50
            if (((money_MacMsg*)nbl.bufd0)->platinum > 0)
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_RECEIVED_PLATINUM), (char*)(_itoa(((money_MacMsg*)nbl.bufd0)->platinum, g_0x00806154, 0xa)), (char*)(g_pEverQuest->trimName(((money_MacMsg*)nbl.bufd0)->name)), 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */ /* 0x00537d39 */;
            else if (((money_MacMsg*)nbl.bufd0)->gold > 0)
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_RECEIVED_GOLD), (char*)(_itoa(((money_MacMsg*)nbl.bufd0)->gold, g_0x00806154, 0xa)), (char*)(g_pEverQuest->trimName(((money_MacMsg*)nbl.bufd0)->name)), 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */ /* 0x00537d39 */;
            else if (((money_MacMsg*)nbl.bufd0)->silver > 0)
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_RECEIVED_SILVER), (char*)(_itoa(((money_MacMsg*)nbl.bufd0)->silver, g_0x00806154, 0xa)), (char*)(g_pEverQuest->trimName(((money_MacMsg*)nbl.bufd0)->name)), 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */ /* 0x00537d39 */;
            else if (((money_MacMsg*)nbl.bufd0)->copper > 0)
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_RECEIVED_COPPER), (char*)(_itoa(((money_MacMsg*)nbl.bufd0)->copper, g_0x00806154, 0xa)), (char*)(g_pEverQuest->trimName(((money_MacMsg*)nbl.bufd0)->name)), 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */ /* 0x00537d39 */;
            g_pEverQuest->dsp_chat(nbl.token, 2, 1); // 0x00537f99
            g_pCharInfo->Platinum += ((money_MacMsg*)nbl.bufd0)->platinum;
            g_pCharInfo->Gold += ((money_MacMsg*)nbl.bufd0)->gold;
            g_pCharInfo->Silver += ((money_MacMsg*)nbl.bufd0)->silver;
            g_pCharInfo->Copper += ((money_MacMsg*)nbl.bufd0)->copper;
            return 1;
        }
        case 0x402a: {                               // 0x004ed093  142B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
            EQPlayer* saveG; EQPMInfo* o2a; EQPlayer* s2a; EQPlayer* c2a;
            EQPlayer* foundPlayer;
            if (((EQPlayer*)data)->Type >= 2)
                return 1;
            foundPlayer = GetPlayerFromName(((EQPlayer*)data)->Name);   // 0x005081db
            if (foundPlayer == 0)
                return 1;
            saveG  = g_pEntityList;                          // 0x004ed0bc -> ebx
            s2a    = foundPlayer->Prev;    // 0x004ed0b0 -> [ebp+0x14]
            c2a    = foundPlayer->Next;   // 0x004ed0b9 -> [ebp+8]
            o2a    = foundPlayer->ActorInfo;    // 0x004ed0c5 -> [ebp+0xc]
            EQ_Character** p88 = &foundPlayer->CharInfo;            // 0x004ed0cb lea edx
            EQ_Character* t2a = *p88;                                 // 0x004ed0da -> [ebp-0x28]
            memcpy(foundPlayer, data, 0x160);                        // 0x004ed0de rep movsd
            g_pEntityList = saveG;
            foundPlayer->Prev = s2a;
            foundPlayer->Next = c2a;
            foundPlayer->ActorInfo = o2a;
            *p88 = t2a;                                     // 0x004ed0fe
            if (GameState != 5)
                return 1;
            g_pDisplay->UpdatePlayerActor(foundPlayer); // 0x004af76e
            return 1;
        }
        case OP_GroundSpawn: {                               // 0x004ed121  227B
            ObjE0* ob2c = (ObjE0*)new EQItemList();   /* 0x004eed9d */
            if (ob2c == 0)
                return 1;
            {
                int sv2c; unsigned int s2c;
                sv2c = g_pEQItemList;                            // 0x007f949c; 0x004ed155 -> ebx
                s2c  = *(unsigned int*)ob2c;                    // 0x004ed15b -> [ebp+0x14]
                conn = *(connection_t**)((char*)ob2c + 4);      // 0x004ed168 -> [ebp+8]
                ((memcpy_call_t)memcpy)(ob2c, data, 0xe0);  // 0x005c6c50
                g_pEQItemList = sv2c;   // 0x007f949c
                *(int*)ob2c = (int)s2c;
                *(int*)((char*)ob2c + 4) = (int)conn;
            }
            float r2c = g_pDisplay->GetFloorHeight(   // 0x004ed179 fld [edi+0x90] hoisted ; 0x004b395c
                            *(float*)((char*)ob2c + 0x98),
                            *(float*)((char*)ob2c + 0x94),
                            *(float*)((char*)ob2c + 0x90) + 1.0f) + 0.5f;
            *(int*)((char*)ob2c + 0x14) =
                ((g_pDisplay)->*(int (CDisplay::*)(float*, float, float, float, float, float, float, int, int))&CDisplay::CreateActor)(   // 0x004b0120 (re-typed: the caller's float types kept)
                    (float*)((char*)ob2c + 0x9c),
                    *(float*)((char*)ob2c + 0x98),
                    *(float*)((char*)ob2c + 0x94),
                    r2c,
                    *(float*)((char*)ob2c + 0x8c),
                    0.0f, 0.0f, 1, 1);
            return 1;
        }
        case OP_ClickObject: {                               // 0x004ed204  241B
            int   ent2b;
            short s2b;
            if (g_pSelf == 0)
                return 1;
            s2b = ((groundDelete*)data)->SpawnID;
            if (s2b == 0 || s2b == (short)g_pSelf->SpawnId) {
                g_0x00798730++;                      // 0x004ed228
                if (g_0x00798730 > 9)
                    g_0x00798730 = 0;
                g_0x00798708[g_0x00798730] = 8;
                ((int*)0x7986e0)[g_0x00798730] = time(0);  // 0x005c664d
                if (g_WaitingForServerAck > 0)                // 0x004ed263
                    g_WaitingForServerAck--;
                else
                    g_WaitingForServerAck = 0;
                if (g_WaitingForNPC > 0)                // 0x004ed277
                    g_WaitingForNPC--;
                else
                    g_WaitingForNPC = 0;
                g_0x00798730++;                      // 0x004ed28d
                if (g_0x00798730 > 9)
                    g_0x00798730 = 0;
                g_0x00798708[g_0x00798730] = 0xa;
                g_0x007986e0[g_0x00798730] = time(0);  // 0x005c664d
            }
            ent2b = ((EQItemList*)(((Cls949c*)g_pEQItemList)))->get_item(((groundDelete*)data)->DropID);   // 0x007f949c; 0x004ed2c6 ; 0x004eeec7
            if (ent2b == 0)
                return 1;
            if (*(int*)(ent2b + 0xd4) < 0)
                return 1;
            ((EQItemList*)ent2b)->EQItemList::~EQItemList();   /* 0x004eee66 */
            ::operator delete((void*)ent2b);
            break;
        }
        case OP_ShopDelItem: ((void (__cdecl*)(char*))msg_merchant_clearslot)(data);                                break;   // 0x004e7a18; 0x004ed2f5; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        case OP_ShopPlayerSell: ((void (__cdecl*)(connection_t*, unsigned int, char*, unsigned int))msg_merchant_sell)(conn, opcode, data, len);             break;   // 0x004ddf48; 0x004ed300; cast kept on purpose (measured): without it the argument count does not match the declaration (C2660)
        case OP_ShopEnd:                                 // 0x004ed312  51B
            if (g_bNewUI != 0) {
                g_pMerchantWnd->Deactivate();
                break;
            }
            if (g_pEQMain == 0)                   // 0x004ed32d
                return 1;
            g_pEQMain->ClearItems(); // 0x0047f0bb
            return 1;
        case OP_ShopPlayerBuy: ((void (__cdecl*)(char*))msg_merchant_buy)(data);                                break;   // 0x004e56d1; 0x004ed345; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        case OP_VendorItem:                                 // 0x004ed350  370B
            switch (((vendorItem*)data)->type) {
            case 0: {                                // 0x004ed445
                EQ_Equipment* ob3e = (EQ_Equipment*)new EQ_Equipment();   // EQ_Equipment ctor 0x004cd7e8
                if (ob3e != 0) {
                    ((memcpy_call_t)memcpy)(ob3e, ((vendorItem*)data)->item, 0x168);  // 0x005c6c50
                    if (ob3e->Skill == 0xd) {              // 0x004ed48c
                        g_pEverQuest->dsp_chat( // 0x00537f99
                            g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                        ::operator delete(ob3e);
                    } else {
                        if (g_bNewUI == 0 &&
                            (&g_0x0079541c)[ob3e->IconID] == 0) {
                            build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa((int)(short)ob3e->ID, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                            g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
                            ob3e->IconID = 0x1f4;
                        }
                        tail4 = (EQ_Item*)ob3e;
                    }
                }
                break;
            }
            case 2: {                                // 0x004ed35d
                EQ_Note*it3e = new EQ_Note();
                if (it3e != 0) {
                    ((memcpy_call_t)memcpy)(it3e, ((vendorItem*)data)->item, 0x108);  // 0x005c6c50
                    if (g_bNewUI == 0 &&             // 0x004ed3ad
                        (&g_0x0079541c)[it3e->IconID] == 0) {
                        build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa((int)(short)it3e->ID, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                        g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
                        it3e->IconID = 0x1f4;
                    }
                    tail4 = (EQ_Item*)it3e;     // 0x004ed418 mov [ebp-0x28],edi
                }
                break;
            }
            }
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_YOU_RECEIVED_A_FROM), tail4->Name, (char*)((vendorItem*)data)->text, 0, 0, 0, 0, 0, 0, 0) /* 0x004ed41b */;
            g_pEverQuest->dsp_chat(nbl.token, 4, 1); // 0x00537f99
            if (g_pEQMain != 0)
                g_pEQMain->NeedsRedraw = 1;
            return 1;
        case OP_GroupCancelInvite:                                 // 0x004ed4c2  62B
            doUnInvite(data);
            return 1;
        case OP_CorpseContainer: msg_send_corpse_con(data);                                break;   // 0x004df3ab; 0x004ed500
        case OP_CorpseNote: msg_send_corpse_notes(data);                                break;   // 0x004df1f5; 0x004ed50b
        case OP_LootItemPacket: {                               // 0x004ed516  190B
            int r52, i52;
            itemRecord* p52;
            r52 = DecompressBuffer(((fileList*)data)->compressed, g_0x007520d8, (int)len - 2, 0x11ad0);   // 0x004dbc8c
            if (r52 != (int)((fileList*)data)->count * sizeof(itemRecord))
                ((fileList*)data)->count = (short)((unsigned int)r52 / sizeof(itemRecord));
            i52 = 0;
            if (((fileList*)data)->count <= 0)                  // 0x004ed54c
                return 1;
            p52 = (itemRecord*)g_0x007520d8;
            do {                                     // 0x004ed55d
                int t52 = (int)p52->type;
                if (g_bNewUI != 0) {
                    switch (t52) {
                    case 2:                          // 0x004ed573
                        g_pLootWnd->AddNoteToLootArray((EQ_Note*)p52->item); // 0x004268e3
                        break;
                    case 1:                          // 0x004ed581
                        g_pLootWnd->AddContainerToLootArray((EQ_Container*)p52->item); // 0x00426a15
                        break;
                    case 0:                          // 0x004ed58f
                        g_pLootWnd->AddEquipmentToLootArray((EQ_Equipment*)p52->item); // 0x004267b8
                        break;
                    }
                } else {                             // 0x004ed59d
                    switch (t52) {
                    case 2:                          // 0x004ed5a7
                        msg_send_corpse_notes(p52->item);   // 0x004df1f5
                        break;
                    case 1:                          // 0x004ed5af
                        msg_send_corpse_con(p52->item);   // 0x004df3ab
                        break;
                    case 0:                          // 0x004ed5b7
                        msg_send_corpse_eq((EQ_Equipment*)p52->item);   // 0x004df03d
                        break;
                    }
                }
                i52++;                               // 0x004ed5be
                p52++;
            } while (i52 < (int)((fileList*)data)->count);
            return 1;
        }
        case OP_MoneyOnCorpse:                                 // 0x004ed5d4  90B
            if (g_pCorpse == 0)
                return 1;
            if (g_bNewUI != 0) {
                g_pLootWnd->Activate( // 0x00426308
                    ((char)((ww_MacMsg*)data)->iflock), ((ww_MacMsg*)data)->platinum, ((ww_MacMsg*)data)->gold,
                    ((ww_MacMsg*)data)->silver, ((ww_MacMsg*)data)->copper);
                return 1;
            }
            if (g_pEQMain == 0)                   // 0x004ed607
                return 1;
            g_pEQMain->DoLoot( // 0x0047f42b
                ((char)((ww_MacMsg*)data)->iflock), ((ww_MacMsg*)data)->platinum, ((ww_MacMsg*)data)->gold,
                ((ww_MacMsg*)data)->silver, ((ww_MacMsg*)data)->copper);
            return 1;
        case OP_Projectile: {                               // 0x004ed62e  44B
            new EQMissile(0, 0, (EQMissile*)data, 0, 0, 0);   // 0x00502540: another client's missile, rebuilt from the packet (not sent again)
            return 1;
        }
        case OP_Action: {                               // 0x004ed65a  81B
            EQPlayer* e46;
            ((memcpy_call_t)memcpy)(nbl.buf448, data, sizeof(Action_Struct));  // 0x005c6c50
            {
                unsigned short id46 = ((Action_Struct*)nbl.buf448)->target;
                if (id46 <= 0 || id46 >= 0x1388)
                    e46 = 0;
                else
                    e46 = g_EntityArray[id46];
            }
            if (e46 == 0)
                return 1;
            e46->IWasHit((Action_Struct*)nbl.buf448);   // 0x0050b408
            return 1;
        }
        case OP_PlaySound: {                               // 0x004ed6ab  136B
            short m48[2];
            EQPlayer* e48;
            ((memcpy_call_t)memcpy)(m48, data, 4);  // 0x005c6c50
            {
                unsigned short id48 = *(unsigned short*)m48;
                if (id48 <= 0 || id48 >= 0x1388)
                    e48 = 0;
                else
                    e48 = g_EntityArray[id48];
            }
            if (e48 == 0)
                return 1;
            {
                Loc324* lc48 = (Loc324*)nbl.lc48;     // -0x324
                ((SoundControl*)(lc48))->SoundControl::SoundControl();                        // 0x0054fb46
                lc48->f10 = e48->Y;
                lc48->f14 = e48->X;
                lc48->f18 = e48->Z;
                lc48->f1c = 100.0f;
                lc48->f20 = 100.0f;
                g_pEqSoundManager->WavePlay((int)m48[1], (void*)((int)lc48)); // 0x004d518b
            }
            return 1;
        }
        case OP_Death: {                               // 0x004ed733  38B
            ((memcpy_call_t)memcpy)(nbl.buf45c, data, 0x14);  // 0x005c6c50
            ReportDeath((Death_Struct*)(nbl.buf45c));
            return 1;
        }
        case 0x404c: {                               // 0x004ed759  90B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
            EQPlayer* msgPlayer = GetPlayerFromName(data);   // 0x005081db
            if (msgPlayer == 0)
                return 1;
            if ((int)msgPlayer == (int)g_pCorpse) {
                if (g_bNewUI != 0) {
                    g_pLootWnd->Deactivate();
                } else {                             // 0x004ed78a
                    if (g_pEQMain != 0 &&
                        g_pEQMain->LootOpen != 0)
                        g_pEQMain->ClearLoot(); // 0x0047f279
                }
            }
            msgPlayer->~EQPlayer();         // 0x004ed7a1 ; 0x0050723d
            ::operator delete(msgPlayer);
            return 1;
        }
        case OP_Damage: msg_successful_hit(data);                                break;   // 0x004e0907; 0x004ed7b3
        case 0x405e:                                 // 0x004ed7be  115B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
            if (g_WaitingForServerAck > 0)
                g_WaitingForServerAck--;
            else
                g_WaitingForServerAck = 0;
            g_0x00798730++;
            if (g_0x00798730 > 9)
                g_0x00798730 = 0;
            g_0x00798708[g_0x00798730] = 0xb;
            g_0x007986e0[g_0x00798730] = time(0);  // 0x005c664d; 0x004eda18
            return 1;
        case OP_Animation: {                               // 0x004ed831  102B
            EQPlayer* ent;
            ((memcpy_call_t)memcpy)(nbl.buf98, data, sizeof(Animation_Struct));  // 0x005c6c50
            {
                unsigned short id = ((Animation_Struct*)nbl.buf98)->spawnid;
                if (id <= 0 || id >= 0x1388)
                    ent = 0;
                else
                    ent = g_EntityArray[id];
            }
            if (ent == 0)
                return 1;
            ((g_pDisplay)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(ent, ((Animation_Struct*)nbl.buf98)->action, 1, 0,   // 0x004d933a (overload selected, then re-typed)
                                                  ((Animation_Struct*)nbl.buf98)->anim_speed, 1);
            return 1;
        }
        case OP_MobUpdate: {                               // 0x004ed897  50B
            positionUpdate* q9f = ((positionList*)data)->updates;
            unsigned int cap9f = (len - 4) / sizeof(positionUpdate);
            if (cap9f > ((positionList*)data)->count)
                ((positionList*)data)->count = cap9f;
            if (((positionList*)data)->count <= 0)           // 0x004ed8ad
                return 1;
            {
                unsigned int i9f = 0;
                do {                                 // 0x004ed8b5
                    ((void (__cdecl*)(char*))ProcessUpdateStats)((char*)q9f);   // 0x004dbcf5; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                    q9f++;
                    i9f++;
                } while (i9f < ((positionList*)data)->count);
            }
            return 1;
        }
        case OP_GMTraining: ((void (__cdecl*)(connection_t*, int, char*, unsigned int))msg_req_guildmaster)(conn, OP_GMTraining, data, len);             break;   // 0x004de70a; 0x004ed8c9; cast kept on purpose (measured): without it the argument count does not match the declaration (C2660)
        case OP_WearChange: {                               // 0x004ed8df  193B
            unsigned short id92 = ((WearChange_Struct*)data)->spawn_id;
            EQPlayer* e92;
            char t92;
            if (id92 <= 0 || id92 >= 0x1388)
                e92 = 0;
            else
                e92 = g_EntityArray[id92];
            if (e92 == 0)
                return 1;
            t92 = ((char)((WearChange_Struct*)data)->wear_slot_id);
            if (t92 == 7 || t92 == 8) {              // 0x004ed969
                sprintf(nbl.token, "IT%u",  // 0x005c5f6c; 0x006095f0
                             (unsigned int)((WearChange_Struct*)data)->material);
                g_pDisplay->UpdateItemSlot(e92, ((char)((WearChange_Struct*)data)->wear_slot_id), nbl.token, 1); // 0x004a9eb3
                return 1;
            }
            if (e92->Texture != 0xff)
                return 1;
            if (t92 == 9) {                          // 0x004ed91b
                g_pDisplay->SwapFace( // 0x004a0e67
                    e92, ((WearChange_Struct*)data)->material,
                    e92->Face);
                return 1;
            }
            g_pDisplay->HandleMaterialEx(   // 0x004ed93d ; 0x004a2a7a
                e92, ((WearChange_Struct*)data)->wear_slot_id, ((WearChange_Struct*)data)->material,
                e92->GetArmorType((unsigned char)t92), ((int)((WearChange_Struct*)data)->color), 1); // 0x00520020
            return 1;
        }
        case 0x407f:                                 // 0x004ed9a0  61B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
            if (g_WaitingForServerAck > 0)
                g_WaitingForServerAck--;
            else
                g_WaitingForServerAck = 0;
            g_0x00798730++;
            if (g_0x00798730 > 9)
                g_0x00798730 = 0;
            g_0x00798708[g_0x00798730] = 0xf;
            g_0x007986e0[g_0x00798730] = time(0);  // 0x005c664d; 0x004eda18
            return 1;
        case 0x407e:                                 // 0x004ed9dd  84B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
            if (g_WaitingForServerAck > 0)
                g_WaitingForServerAck--;
            else
                g_WaitingForServerAck = 0;
            g_0x00798730++;
            if (g_0x00798730 > 9)
                g_0x00798730 = 0;
            g_0x00798708[g_0x00798730] = 0xe;
            g_0x007986e0[g_0x00798730] = time(0);  // 0x005c664d
            return 1;
        case OP_Disarm:                                 // 0x004eda31  112B
            msg_disarm(conn, opcode, data, len);   // 0x004dfc2a
            break;
        case OP_TradeRefused: msg_refuse_trade(data);                                break;   // 0x004e7554; 0x004edaa1
        case OP_TradeRequest: msg_req_trade(data);                                break;   // 0x004e7231; 0x004edaac
        case OP_HPUpdate: {                               // 0x004edab7  175B
            EQPlayer* eb2;
            {
                unsigned short idb2 = ((SpawnHPUpdate_Struct*)data)->spawn_id;
                if (idb2 <= 0 || idb2 >= 0x1388)
                    eb2 = 0;
                else
                    eb2 = g_EntityArray[idb2];
            }
            if (eb2 == 0)
                return 1;
            if (eb2 == g_pSelf) {               // 0x004edadb
                eb2->HpCurrent = ((SpawnHPUpdate_Struct*)data)->cur_hp;
                if (g_pCharInfo == 0)
                    return 1;
                g_pCharInfo->CurHPWithoutItems = *(short*)&((SpawnHPUpdate_Struct*)data)->cur_hp;
                return 1;
            }
            if ((char)(eb2)->Type == 1 &&         // 0x004edb09
                ((SpawnHPUpdate_Struct*)data)->cur_hp <= 0x64 &&
                ((SpawnHPUpdate_Struct*)data)->max_hp == 0x64) {
                eb2->HpCurrent = ((SpawnHPUpdate_Struct*)data)->cur_hp;   // 0x004edb20
            } else {
                int vb2 = ((SpawnHPUpdate_Struct*)data)->cur_hp;         // 0x004edb28
                if (vb2 <= 0) {
                    if (vb2 < -0x7e)
                        eb2->HpCurrent = -0x7e;
                    else
                        eb2->HpCurrent = vb2;
                } else {
                    int qb2 = vb2 * 0x64 / ((SpawnHPUpdate_Struct*)data)->max_hp;   // 0x004edb3e
                    eb2->HpCurrent = qb2;
                    if (qb2 <= 0)
                        eb2->HpCurrent = 1;
                }
            }
            eb2->HpMax = 0x64;              // 0x004edb57
            return 1;
        }
        case OP_PickPocket:                                 // 0x004edb66  25B
            ((void (__cdecl*)(connection_t*, unsigned int, char*, unsigned int))msg_steal)(conn, OP_PickPocket, data, len);   // 0x004e019a; cast kept on purpose (measured): without it the argument count does not match the declaration (C2660)
            break;
        case OP_FeignDeath: {                               // 0x004edb7f  168B
            EQPlayer* eac;             int e2ac;
            {
                unsigned short idac = ((feignMsg*)data)->id;
                if (idac <= 0 || idac >= 0x1388)
                    eac = 0;
                else
                    eac = g_EntityArray[idac];
            }
            if (eac == 0)
                return 1;
            if (((feignMsg*)data)->status != 0) {           // 0x004edba7
                unsigned short id2ac = ((feignMsg*)data)->fake;
                if (id2ac <= 0 || id2ac >= 0x1388)
                    e2ac = 0;
                else
                    e2ac = (int)g_EntityArray[id2ac];
                if (e2ac == 0)
                    return 1;
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_HAS_BEEN_SLAIN_BY), (char*)(stripName(eac->Name)), (char*)(stripName(((EQPlayer*)e2ac)->Name)), 0, 0, 0, 0, 0, 0, 0);
            } else {                                 // 0x004edbf2
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_STRING_FEIGNFAILED), eac->Name, 0, 0, 0, 0, 0, 0, 0, 0);
            }
            g_pEverQuest->dsp_chat(nbl.token); // 0x005380fd
            return 1;
        }
        case OP_SendExpZonein:                                 // 0x004edc27  110B
            in_game = 1;
            if (g_Approval == 1)
                do_approval(0, g_pStringTable->getString(STR_OFF, 0)); // 0x004f9673; 0x007f9490; 0x00550efe
            if (g_LFG != 1)                   // 0x004edc52
                return 1;
            do_lfg(0, g_pStringTable->getString(STR_ON, 0)); // 0x004f9518; 0x007f9490; 0x00550efe
            break;
        case OP_TradeItemPacket: ((void (__cdecl*)(char*))msg_trade_ieq)(data);                                return 1;   // 0x004e5e25; 0x004edc95; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        case OP_FinishTrade: msg_do_trade();                                    return 1;   // 0x004e7628; 0x004edc9d
        case OP_CancelTrade: msg_cancel_trade(data);                                return 1;   // 0x004e7075; 0x004edca7
        case OP_TradeAcceptClick: msg_ready_trade(data);                                return 1;   // 0x004e75e4; 0x004edcaf
        case OP_TradeCoins: msg_trade_money(data);                                return 1;   // 0x004e6f35; 0x004edcb7
        case OP_Begging: ((void (__cdecl*)(connection_t*, int, char*, unsigned int))msg_beg)(conn, OP_Begging, data, len);             return 1;   // 0x004dff87; 0x004edcf2; cast kept on purpose (measured): without it the argument count does not match the declaration (C2660)
        case 0x4116:                                 // 0x004edd08  44B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_THE_DOOR_SAYS), data, 0, 0, 0, 0, 0, 0, 0, 0);   // message 0x4116 (Server's opcodes.h: MSG_REQ_SWITCHNAME): the whole message is the text; no record in Server, Zeal, MMOBUGS or the sheet
            g_pEverQuest->dsp_chat(nbl.token, 0xf, 1); // 0x00537f99
            return 1;
        case OP_SpawnAppearance: ((void (__cdecl*)(connection_t*, int, char*, unsigned int))HandleSpawnAppearanceMessage)(conn, OP_SpawnAppearance, data, len);             return 1;   // 0x004df52a; 0x004edd34; cast kept on purpose (measured): without it the argument count does not match the declaration (C2660)
        case OP_ClientUpdate: ((void (__cdecl*)(char*))ProcessUpdateStats)(data);                                return 1;   // 0x004dbcf5; 0x004edd4a; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        case OP_TradeRequestAck: ((void (__cdecl*)(char*))msg_begin_trade)(data);                                return 1;   // 0x004e590c; 0x004edd55; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        case OP_TradeMoneyUpdate: ((void (__cdecl*)(char*))msg_trade_final_money)(data);                                return 1;   // 0x004e6fcd; 0x004edd60; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        case OP_ShopEndConfirm:                                 // 0x004edd87  36B
            if (g_bNewUI != 0) {
                g_pMerchantWnd->Deactivate();    // 0x004ed31a
                return 1;
            }
            if (g_pEQMain == 0)
                return 1;
            g_pEQMain->ReleaseMerchant(); // 0x0047f11d
            return 1;
        case OP_EndLootRequest:
        case OP_LootComplete:                                 // 0x004eddab  50B
            if (g_bNewUI != 0) {
                g_pLootWnd->Deactivate(1); // 0x00426559
                return 1;
            }
            if (g_pEQMain == 0)                   // 0x004eddc5
                return 1;
            g_pEQMain->ReleaseLoot(); // 0x0047f2bd
            return 1;
        case OP_TradeFinalItem: ((void (__cdecl*)(char*))msg_trade_final_ieq)(data);                                return 1;   // 0x004e6624; 0x004edddd; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        case OP_VehicleReset:                                 // 0x004edde8  98B
            ((void (__cdecl*)(connection_t*, unsigned int, char*, unsigned int))msg_vehicle_reset)(conn, opcode, data, len);   // 0x004de593; cast kept on purpose (measured): without it the argument count does not match the declaration (C2660)
            return 1;
        EQ_Equipment* ob78;
        if (0) {
        L_4178: {
            ob78 = (EQ_Equipment*)new EQ_Equipment();   // EQ_Equipment ctor 0x004cd7e8
            goto L_4178b;
        }
        }
        case OP_Container: {                               // 0x004edf1f  213B
            EQ_Container* ct79 = new EQ_Container();
            if (ct79 == 0)
                return 1;
            ((memcpy_call_t)memcpy)(ct79, data, 0x114);  // 0x005c6c50
            if (g_bNewUI == 0 && GameState == 5 &&
                (&g_0x0079541c)[ct79->IconID] == 0) {
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_IMAGE_NUMBER_ON_CON), (char*)(_itoa((int)(short)ct79->ID, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
                ct79->IconID = 0x1f4;
            }
            if (((char (__cdecl*)(void*, int))AddItemToLimboBuffer)(ct79, 0) != 0)          // 0x004e0625; 0x004edfd7; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                return 1;
            ct79->~EQ_Container();
            ::operator delete(ct79);
            return 1;
        }
        case OP_Note: {                               // 0x004ede4a  213B
            EQ_Note*it7a = new EQ_Note();
            if (it7a == 0)
                return 1;
            ((memcpy_call_t)memcpy)(it7a, data, 0x108);  // 0x005c6c50
            if (g_bNewUI == 0 && GameState == 5 &&
                (&g_0x0079541c)[it7a->IconID] == 0) {
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_IMAGE_NUMBER_ON_NOTE), (char*)(_itoa((int)(short)it7a->ID, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
                it7a->IconID = 0x1f4;
            }
            if (((char (__cdecl*)(void*, int))AddItemToLimboBuffer)(it7a, 0) != 0)          // 0x004e0625; 0x004edf02; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                return 1;
            ((UdpLibrary::UdpManager*)it7a)->ProcessIcmpErrors();   /* 0x0043777e */
            ::operator delete(it7a);
            return 1;
        }
        case OP_SummonedItem: goto L_4178;
        L_4178b: {
            if (ob78 == 0)
                return 1;
            ((memcpy_call_t)memcpy)(ob78, data, 0x168);  // 0x005c6c50
            if (ob78->Skill == 0xd || ob78->ID < 1) {         // 0x004ee163
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_GOT_A_BOGUS_ITEM_DELETING_IT, 0), 0xd, 1); // 0x007f9490; 0x00550efe
                ::operator delete(ob78);
                nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0x12;
                send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), 1);   // 0x0054e51a
                return 1;
            }
            if (g_bNewUI == 0 && GameState == 5 &&      // 0x004ee056
                (&g_0x0079541c)[ob78->IconID] == 0) {
                build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_IMAGE_NUMBER_ON_EQ), (char*)(_itoa((int)(short)ob78->ID, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
                ob78->IconID = 0x1f4;                           // 0x004ee0be (then-arm end; join 0x004ee0c7)
            }
            if (ob78->EffectBuffType != 0) {
                g_pReceivedItem = (EQ_Item*)(int)ob78;
                if (IsStackable(ob78) != 0) {   // 0x004f0bd4
                    if (ob78->StackCount > 0)
                        goto L_4ee14d;
                    build_token_string_PARAM((char*)(nbl.token), (int)(STR_BAD_CHARGES_ON_STACKABLE_DELETING), (char*)(_itoa((int)(short)ob78->ID, g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                    g_pEverQuest->dsp_chat(nbl.token, 0xd, 1); // 0x00537f99
                    ::operator delete(ob78);
                    nbl.resp[0] = -2; nbl.resp[1] = -2; nbl.resp[2] = 0x13;
                    send_message((int)&g_world, OP_ClientError, nbl.resp, sizeof(eq_exception), 1);   // 0x0054e51a
                    return 1;
                }
            }
L_4ee14d:
            if (((char (__cdecl*)(void*, int))AddItemToLimboBuffer)(ob78, 0) != 0)                  // 0x004e0625; 0x004ee14d; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
                return 1;
            ::operator delete(ob78);
            return 1;
        }
        case OP_RequestClientZoneChange: {                               // 0x004ee1bf  120B
            g_pEQWorldData->GetZoneNameFromIndex(((msgTeleportPC*)data)->zoneid, (nbl.blk3a8 + 0x04));
            strcat((nbl.blk3a8 + 0x04), ".s3d");  // 0x005c63d0; 0x006046d4
            if (DoesFileExist((const char*)((nbl.blk3a8 + 0x04))) != 1)
                return 1;
            g_pDisplay->DoTeleportB( // 0x004b43e1
                g_pSelf, ((msgTeleportPC*)data)->zoneid,
                ((msgTeleportPC*)data)->x, ((msgTeleportPC*)data)->y,
                ((msgTeleportPC*)data)->z, ((msgTeleportPC*)data)->hdg,
                "MSG_TELEPORT_PC", ((msgTeleportPC*)data)->reason);   // 0x006095e0
            return 1;
        }
        case 0x414b: {                               // 0x004ee237  61B; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
            int t4b = (int)*(short*)data;   // message 0x414B (Server's opcodes.h: MSG_SUCCESSFUL_SKILL_USE): a short, the skill; no record in Server, Zeal, MMOBUGS or the sheet
            if (t4b != 0x11) {
                if (t4b != 0x23)
                    return 1;
                g_pEverQuest->dsp_chat( // 0x00537f99
                    g_pStringTable->getString(STR_DOORS_SUCCESSFUL_PICK, 0), 0x10e, 1); // 0x007f9490; 0x00550efe
                return 1;
            }
            g_pEverQuest->dsp_chat(   // 0x004ee265 ; 0x00537f99
                g_pStringTable->getString(STR_YOU_SUCCESSFULLY_DISARMED_THE_TRAP, 0), 0x10e, 1); // 0x007f9490; 0x00550efe
            return 1;
        }
        case OP_SetLevel:                                 // 0x004ee318  180B
            if (((setLevel*)data)->spawn_id != (short)g_pSelf->SpawnId)
                return 1;
            if (((setLevel*)data)->level < 1.0f)
                return 1;
            if (!(((setLevel*)data)->level < 51.0f))
                goto L_r41;
            { union { int (SoundManager::*m)(); void (__cdecl* f)(int, float); } rt; rt.m = &SoundManager::ReturnTrueOr1; rt.f((int)g_pCharInfo, ((setLevel*)data)->level); }   // 0x0054f548, called as before (cdecl, no ECX set)
            build_token_string_PARAM((char*)(nbl.token), (int)(STR_YOU_ARE_NOW_LEVEL_MESSAGE), (char*)(_itoa(g_pCharInfo->Level,   
                                      g_0x00806154, 0xa)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
            g_pEverQuest->dsp_chat(nbl.token, 0xf, 1); // 0x00537f99
            if (g_pEQMain == 0)
                return 1;
            g_pEQMain->NeedsRedraw = 1;
            return 1;
        case OP_AbilityChange: msg_ability_change(data);                                return 1;   // 0x004e1a0c; 0x004ee3cc
        case OP_SkillUpdate2:                                 // 0x004ee3d7  74B
            if (((short)((chngSkill*)data)->target) != (short)g_pSelf->SpawnId)
                return 1;
            if (((chngSkill*)data)->value < 0)
                return 1;
            if (((chngSkill*)data)->skill < 0)
                return 1;
            if (((chngSkill*)data)->skill >= 0x4a)
                return 1;
            g_pCharInfo->Skills[((chngSkill*)data)->skill] =
                *(short*)&((chngSkill*)data)->value;
            return 1;
        case OP_MOTD:                                 // 0x004ee421  94B
            if (len > 0)
                *(char*)(data + len - 1) = 0;
            else
                *data = 0;                    // 0x004ee42e; message 0x41DD (MOTD): text, ended at len - 1; no record in Server, Zeal, MMOBUGS or the sheet
            if (((g_0x00799788 + 2))[0] == 0x7e)             // 0x004ee430   // by address: 0x0079978a (data placement)
                strcpy(((char*)0x0079978a), data);  // 0x005c63c0; by address: 0x0079978a (data placement)
            else
                ((g_0x00799788 + 2))[0] = 0;                 // 0x004ee449   // by address: 0x0079978a (data placement)
            strcpy(((g_0x00799788 + 514)), ((char*)0x0079978a));  // 0x005c63c0; 0x004ee44f   // by address: 0x0079978a, 0x0079998a (data placement)
            return 1;
        case OP_ManaUpdate:                                 // 0x004ee47f  29B
            if (g_pCharInfo == 0)
                return 1;
            g_pCharInfo->Mana = (short)((ManaUpdate_Struct*)data)->cur_mana;
            return 1;
        case OP_TraderItems: ((void (__cdecl*)(connection_t*, int, char*, unsigned int))msg_snd_trader_eq)(conn, OP_TraderItems, data, len);             return 1;   // 0x004de9ac; 0x004ee49c; cast kept on purpose (measured): without it the argument count does not match the declaration (C2660)
        case OP_TraderShop: ((void (__cdecl*)(char*))msg_req_traderitems)(data);                                return 1;   // 0x004e54dc; 0x004ee4b2; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        case OP_GuildMOTD:                                 // 0x004ee4bd  12B
            g_pEverQuest->dsp_chat(((guildmotdSet*)data)->message, 0xf, 1); // 0x00537f99
            return 1;
        case OP_TraderBuy: ((void (__cdecl*)(char*))msg_buy_traderitem)(data);                                return 1;   // 0x004e5679; 0x004ee4c9; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        L_r41:
            return 1;
        case 0x4043: return 1;                            // 0x004ee78a; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        case OP_GroupDisband: return 1;                            // 0x004ee78a
        case 0x4144: return 1;                            // 0x004ee78a; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        case 0x41c1: return 1;                            // 0x004ee78a; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
        default:                                     // 0x004ee4f2
        L_dflt2:
            if (flag == 0)
                EQTRACE(2, "Received unknown message #%i (0x%x) (%s)!\n", opcode, opcode, data);   // 0x00402314; 0x006095b4
            break;
        }
        return 1;
    }

}
