// Packets.h -- the game messages' records. One
// struct per record the client reads in CEverQuest::HandleWorldMessage (0x004e829f) or sends through send_message (0x0054E51A);
// a whole class image sent alone (EQ_Equipment, EQ_PC, ...) or a plain string is not a record here. Names: our code first,
// then Zeal, MMOBUGS and Mac as hints, in that order. Each struct's comment gives its size and the opcodes it travels in; a
// row our code never touches, or one whose name our code does not show, carries the sheet's evidence. Natural alignment,
// except the records inside #pragma pack(1). Included only by the files that use a record; no <windows.h>.
// positionUpdate, positionList and tpList hold EQMisc's netphysicsinfo and tp_coords: they are at the end of this file, defined
// only where EQMisc.h was included first (a type added to EQMisc.h itself changed CEverQuest::CEverQuest's code, measured).
#ifndef PACKETS_H
#define PACKETS_H

// Message opcodes (send_message's opcode, HandleWorldMessage's cases). Names: the Server's patch_Mac.conf for this
// client (its current copy writes them in the client's byte order; older copies had them byte-swapped, 0x4021 as 0x2140). Where it has no name, the define's
// comment gives the source (ShowEQ's list, or our own handler / sender / record). Opcodes nothing names stay numbers.
#define OP_SessionReady                  0x0100
#define OP_Login                         0x0200
#define OP_ServerListRequest             0x0400
#define OP_PlayEverquestRequest          0x0D00
#define OP_EnterChat                     0x0F00
#define OP_ApproveWorld                  0x1007
#define OP_PollResponse                  0x1100
#define OP_ChatMessage                   0x1600
#define OP_LoginAccepted                 0x1700
#define OP_ServerListResponse            0x1800
#define OP_SendLoginInfo                 0x1858
#define OP_WhoAllResponse                0x200B
#define OP_IFoundMyVehicle               0x200E   // named from our code: sender CEverQuest::IFoundMyVehicle
#define OP_GroupUpdate                   0x2026
#define OP_GroupFollow                   0x203D
#define OP_GroupInvite                   0x203E
#define OP_PlayEverquestResponse         0x2100
#define OP_DeletePetition                0x2264
#define OP_Poll                          0x2900
#define OP_DropCoins                     0x4007   // ShowEQ's DropCoinsCode (the Server's utils/structs/seq/opcodes.h); our sender: DropHeldMoneyOnGround
#define OP_MoneyUpdate                   0x4008
#define OP_ReqClientSpawn                0x400A
#define OP_ShopRequest                   0x400B
#define OP_ShopInventoryPacket           0x400C
#define OP_Petition                      0x400E
#define OP_PetitionQueueUpdate           0x400F   // named from our code: handler msg_pq_update, record petitionQstatus
#define OP_TradeReset                    0x4010
#define OP_PetitionRefresh               0x4011
#define OP_MultiLineMsg                  0x4014
#define OP_Emote                         0x4015   // was OP_EmoteText (the older patch_Mac.conf gave 0x4015 both OP_Emote and OP_EmoteText; the Network packets sheet had picked OP_EmoteText)
#define OP_RandomReply                   0x4016
#define OP_ZoneRejectedPC                0x401D   // named from our code: handler text "Zone Rejected this PC"
#define OP_EnvDamage                     0x401E
#define OP_SetRunMode                    0x401F
#define OP_Jump                          0x4020
#define OP_CorpsePosition                0x4021
#define OP_RezzAlreadyPending            0x4022   // named from our code: the handler shows STR_REZZ_ALREADY_PENDING
#define OP_WorldLogout                   0x4023
#define OP_SafePoint                     0x4024
#define OP_EvilProcessNames              0x4025   // named from our code: handler fillEvilProcessNames
#define OP_ShopPlayerSell                0x4027
#define OP_ZoneEntry                     0x4028
#define OP_DeleteSpawn                   0x4029
#define OP_ClickObject                   0x402B
#define OP_GroundSpawn                   0x402C
#define OP_Save                          0x402E
#define OP_TradeContainerIn              0x4030   // ShowEQ's TradeContainerInCode; our record: EQ_Container
#define OP_MerchantItemPacket            0x4031
#define OP_TradeBookIn                   0x4034   // ShowEQ's TradeBookInCode; our record: EQ_Note
#define OP_ShopPlayerBuy                 0x4035
#define OP_PlayerProfile                 0x4036
#define OP_ShopEnd                       0x4037
#define OP_ShopDelItem                   0x4038
#define OP_VendorItem                    0x403E   // named from our code: record vendorItem
#define OP_GroupInvite2                  0x4040
#define OP_GroupCancelInvite             0x4041
#define OP_AcceptGroupInvite             0x4042   // named from our code: sender CEverQuest::AcceptGroupInvite
#define OP_GroupDisband                  0x4044
#define OP_Projectile                    0x4045
#define OP_Action                        0x4046
#define OP_SendCharInfo                  0x4047
#define OP_PlaySound                     0x4048
#define OP_CharacterCreate               0x4049
#define OP_Death                         0x404A
#define OP_LootRequest                   0x404E
#define OP_EndLootRequest                0x404F
#define OP_MoneyOnCorpse                 0x4050
#define OP_LootItemPacket                0x4052
#define OP_CorpseContainer               0x4053   // named from our code: handler msg_send_corpse_con, record EQ_Container
#define OP_CorpseNote                    0x4056   // named from our code: handler msg_send_corpse_notes, record EQ_Note
#define OP_Damage                        0x4058
#define OP_DeleteCharacter               0x405A
#define OP_NewZone                       0x405B
#define OP_ReqNewZone                    0x405D
#define OP_GMFind                        0x4069
#define OP_FreezeClientControl           0x406A
#define OP_UnfreezeClientControl         0x406B
#define OP_GMKill                        0x406C
#define OP_GMKick                        0x406D
#define OP_GMGoto                        0x406E
#define OP_ZoneInAvatarSet               0x406F
#define OP_RequestChannel                0x4071   // named from our code: sender CEverQuest::reqChannel
#define OP_HarmlessOn                    0x4078   // named from our code: the handler sets g_Harmless = 1 for us
#define OP_ModInventory                  0x407B   // named from our code: handler msg_mod_inventory
#define OP_ModInventoryReply             0x407C   // named from our code: msg_mod_inventory's reply, record modInven
#define OP_DeleteInventory               0x407D   // named from our code: handler msg_del_inventory
#define OP_Reward                        0x4080
#define OP_ApproveName                   0x408B
#define OP_Approve                       0x408C   // named from our code: record approve (sent by CConfirmationDialog yes / no)
#define OP_ClickDoor                     0x408D
#define OP_MoveDoor                      0x408E
#define OP_Illusion                      0x4091
#define OP_WearChange                    0x4092
#define OP_Bind_Wound                    0x4093
#define OP_Forage                        0x4094
#define OP_ClientSwitch                  0x4095   // named from our code: record EQClientSwitch
#define OP_UpdateDoor                    0x4098
#define OP_DespawnDoor                   0x409B
#define OP_GMTraining                    0x409C
#define OP_GMEndTraining                 0x409D
#define OP_MobUpdate                     0x409F
#define OP_LootItem                      0x40A0
#define OP_Animation                     0x40A1
#define OP_ShipZone                      0x40A2   // named from our code: record shipZone
#define OP_ZoneChange                    0x40A3
#define OP_GMServers                     0x40A8
#define OP_BeginCast                     0x40A9
#define OP_Disarm                        0x40AA
#define OP_FeignDeath                    0x40AC
#define OP_PickPocket                    0x40AD
#define OP_ReturnClientControl           0x40B0
#define OP_HPUpdate                      0x40B2
#define OP_Bug                           0x40B3
#define OP_SendZonepoints                0x40B4
#define OP_InspectRequest                0x40B5
#define OP_InspectAnswer                 0x40B6
#define OP_Consent                       0x40B7
#define OP_GMSummon                      0x40C5
#define OP_HarmlessOff                   0x40C9   // named from our code: the handler sets g_Harmless = 0 for us
#define OP_GMNameChange                  0x40CB
#define OP_ReadBook                      0x40CE
#define OP_RequestDuel                   0x40CF
#define OP_DuelResponse                  0x40D0
#define OP_TradeRequest                  0x40D1
#define OP_Ding                          0x40D2   // named from our code: record dingMsg
#define OP_SetTitle                      0x40D4
#define OP_ConsentResponse               0x40D5
#define OP_TradeRefused                  0x40D6
#define OP_ClickObjectAction             0x40D7
#define OP_SendExpZonein                 0x40D8
#define OP_LogoutPlayer                  0x40D9   // named from our code: handler text "MSG_LOGOUT_PLAYER"
#define OP_TradeAcceptClick              0x40DA
#define OP_CancelTrade                   0x40DB
#define OP_FinishTrade                   0x40DC
#define OP_TradeItemPacket               0x40DF
#define OP_TradeCoins                    0x40E4
#define OP_TradeRequestAck               0x40E6
#define OP_TimeOfDay                     0x40F2
#define OP_ClientUpdate                  0x40F3
#define OP_WhoAllRequest                 0x40F4
#define OP_SpawnAppearance               0x40F5
#define OP_EQObject                      0x40F6   // named from our code: record EQObject
#define OP_ObjectItemPacket              0x40FB
#define OP_WorldAuthenticate             0x40FD   // named from our code: sender WorldAuthenticate, record loginKey
#define OP_ModMoneyReply                 0x4104   // named from our code: msg_mod_inventory's reply, record modMoney
#define OP_TradeSkillCombine             0x4105
#define OP_HitBySpell                    0x4106   // named from our code: sender EQ_Character::HitBySpell
#define OP_ChannelMessage                0x4107
#define OP_MBRetrievalRequest            0x4108   // the Server's patch_Mac.conf, a commented-out line (our senders: bboardReq)
#define OP_MBRetrievalDetailRequest      0x4109   // the Server's patch_Mac.conf, a commented-out line (our sender: bboardReq)
#define OP_MBRetrievalResponse           0x410A   // the Server's patch_Mac.conf, a commented-out line (our record: sendHdr)
#define OP_MBRetrievalDetailResponse     0x410B   // the Server's patch_Mac.conf, a commented-out line (our handler: HearBabel)
#define OP_MBRetrievalPostRequest        0x410C   // the Server's patch_Mac.conf, a commented-out line (our record: dopostMsg)
#define OP_MBRetrievalEraseRequest       0x410D   // the Server's patch_Mac.conf, a commented-out line (our sender: bboardReq)
#define OP_MBRetrievalFin                0x410E   // the Server's patch_Mac.conf, a commented-out line
#define OP_ClickSwitch                   0x410F   // named from our code: sender CEverQuest::ClickedSwitch, record switchClick
#define OP_HouseMoney                    0x4111   // named from our code: record retHouseMoney
#define OP_HouseItem                     0x4112   // named from our code: records retHouseItem / houseItem
#define OP_ClearHouseBank                0x4113   // named from our code: sender EQ_Main::ClearHouseBank
#define OP_CorpseDrag                    0x4114
#define OP_KeyNum                        0x4115   // named from our code: record keynumMsg
#define OP_GuildInvite                   0x4117
#define OP_GuildInviteAccept             0x4118
#define OP_GuildRemove                   0x4119
#define OP_GuildDelete                   0x411A
#define OP_GuildList                     0x411E   // named from our code: handler msg_guild_list, record guildReply
#define OP_DoorValue                     0x4122   // named from our code: record doorValue
#define OP_Begging                       0x4125
#define OP_ControlBoat                   0x4126
#define OP_GuildDisband                  0x4127   // named from our code: its handler's old label HandleWorldMessage_GuildDisband (msg_guild_removed 0x004e473f)
#define OP_GetGuildsList                 0x4128
#define OP_RezzRequest                   0x412A
#define OP_BindResponse                  0x412B   // named from our code: record bindResponse
#define OP_MoveItem                      0x412C
#define OP_MoveCoin                      0x412D
#define OP_RequestPlayed                 0x4130   // named from our code: record reqplayed
#define OP_Split                         0x4131
#define OP_Buff                          0x4132
#define OP_SnoopText                     0x4133   // named from our code: record snooptext (senders msg_new_text, CEverQuest::SendNewText)
#define OP_LogoutWorld                   0x4134
#define OP_ChecksumSpell                 0x4135
#define OP_Weather                       0x4136
#define OP_Consider                      0x4137
#define OP_ChecksumExe                   0x4139
#define OP_Taunt                         0x413B
#define OP_Feedback                      0x413C
#define OP_TradeMoneyUpdate              0x413D
#define OP_TradeFinalItem                0x413E   // named from our code: handler msg_trade_final_ieq, record tradeitem
#define OP_GMTrainSkill                  0x4140
#define OP_ZoneEntryResend               0x4141
#define OP_GMEndTrainingResponse         0x4143
#define OP_LootComplete                  0x4145
#define OP_ShopEndConfirm                0x4146
#define OP_DeleteCharge                  0x4147
#define OP_ClientError                   0x4148
#define OP_VehicleReset                  0x414A   // named from our code: handler msg_vehicle_reset
#define OP_RequestClientZoneChange       0x414D
#define OP_GMZoneRequest                 0x414F
#define OP_Logout                        0x4150
#define OP_AutoAttack                    0x4151
#define OP_ClientUseCharge               0x4152   // named from our code: record clientUseCharge
#define OP_SaveOnZoneReq                 0x4155
#define OP_Consume                       0x4156
#define OP_Stamina                       0x4157
#define OP_Medding                       0x4158
#define OP_LogoutReply                   0x4159
#define OP_CancelSneakHide               0x415A
#define OP_Stun                          0x415B
#define OP_DuelAccept                    0x415D
#define OP_ReportDeath                   0x415E   // named from our code: sender CEverQuest::ReportDeath
#define OP_ZoneSpawns                    0x415F
#define OP_CombatAbility                 0x4160
#define OP_AutoAttack2                   0x4161
#define OP_TargetMouse                   0x4162
#define OP_ItemPacket                    0x4164
#define OP_BookPacket                    0x4165
#define OP_ContainerPacket               0x4166
#define OP_GMLastName                    0x416E
#define OP_GuildWar                      0x416F
#define OP_SummonedItem                  0x4178
#define OP_Container                     0x4179   // named from our code: record EQ_Container
#define OP_Note                          0x417A   // named from our code: record EQ_Note
#define OP_GuildAdded                    0x417B
#define OP_CastSpell                     0x417E
#define OP_ManaChange                    0x417F
#define OP_SpecialMesg                   0x4180
#define OP_ZoneRejectedAddPlayer         0x4181   // named from our code: handler text "Zone Rejected add player"
#define OP_MemorizeSpell                 0x4182
#define OP_BindWound                     0x4183   // ShowEQ's BindWoundCode; our record: SpawnHPUpdate_Struct
#define OP_Track                         0x4184
#define OP_Sneak                         0x4185
#define OP_Hide                          0x4186
#define OP_SenseHeading                  0x4187
#define OP_SenseTraps                    0x4188
#define OP_SkillUpdate                   0x4189
#define OP_Weather2                      0x418A
#define OP_GMBecomeNPC                   0x418C
#define OP_PetitionCheckout              0x418E
#define OP_Fishing                       0x418F
#define OP_ExpendItemCharge              0x4190   // named from our code: handler ExpendItemCharge, record itemCharge
#define OP_GuildPeace                    0x4191
#define OP_GuildsList                    0x4192
#define OP_GuildWarAnswer                0x4193   // named from our code: the answer to msg_guild_war's dialog 8 (CConfirmationDialog), record guildPeace
#define OP_GuildPeaceAnswer              0x4194   // named from our code: the answer to msg_guild_peace's dialog 9 (CConfirmationDialog), record guildPeace
#define OP_GuildLeader                   0x4195
#define OP_LevelUpdate                   0x4198
#define OP_ExpUpdate                     0x4199
#define OP_LimboMoney                    0x419A   // named from our code: record msgLimboMoney
#define OP_RezzAnswer                    0x419B
#define OP_InstillDoubt                  0x419C
#define OP_Mend                          0x419D
#define OP_PetitionCheckIn               0x419E
#define OP_PetitionUndoCheckout          0x419F   // named from our code: sender CPetitionQWnd::UndoCheckout
#define OP_PetitionDelete                0x41A0
#define OP_GMSearchCorpse                0x41A7
#define OP_BerserkStart                  0x41A9
#define OP_BerserkEnd                    0x41AA
#define OP_SafeFallSuccess               0x41AB
#define OP_DeleteInventoryReply          0x41AD   // named from our code: msg_del_inventory's reply
#define OP_DeleteItem                    0x41AE   // named from our code: handler msg_delete_iitem 0x004e3c33 (ours was msg_delete_item)
#define OP_DeleteMoney                   0x41B0   // named from our code: handler msg_delete_imoney
#define OP_DeleteItemReply               0x41B2   // named from our code: msg_delete_iitem 0x004e3c33's reply (ours was msg_delete_item), record nameInt
#define OP_DeleteMoneyReply              0x41B3   // named from our code: msg_delete_imoney's reply, record changeMoney
#define OP_DeleteBankItem                0x41B4   // named from our code: handler msg_delete_bitem
#define OP_DeleteBankMoney               0x41B5   // named from our code: handler msg_delete_bmoney
#define OP_DeleteBankItemReply           0x41B6   // named from our code: msg_delete_bitem's reply
#define OP_DeleteBankMoneyReply          0x41B7   // named from our code: msg_delete_bmoney's reply
#define OP_ApplyPoison                   0x41BA
#define OP_BoardBoat                     0x41BB
#define OP_LeaveBoat                     0x41BC
#define OP_SkillUpdate2                  0x41BE
#define OP_AbilityChange                 0x41BF   // named from our code: handler msg_ability_change, record chngAbility
#define OP_SetLevel                      0x41C2   // named from our code: record setLevel
#define OP_LogServer                     0x41C3
#define OP_Surname                       0x41C4
#define OP_FriendsWho                    0x41C5
#define OP_SwapSpell                     0x41CE
#define OP_BecomePK                      0x41CF   // named from our code: sent when the player confirms becoming player kill (STR_PVP_ON)
#define OP_SoulMarkUpdate                0x41D0
#define OP_SoulMarkList                  0x41D1
#define OP_SoulMarkAdd                   0x41D2
#define OP_SpellTextMessage              0x41D3
#define OP_GMHideMe                      0x41D4
#define OP_ExpansionInfo                 0x41D8
#define OP_YellForHelp                   0x41DA
#define OP_MOTD                          0x41DD
#define OP_GMToggle                      0x41DE
#define OP_SkyType                       0x41E2   // named from our code: the handler sets CDisplay::SkyType
#define OP_GMEmoteZone                   0x41E3
#define OP_MoveLog                       0x41E4   // named from our code: sender do_movelog
#define OP_EncryptKey                    0x41E5   // was OP_SessionKey (named from our code: sender HandleEncryptClient 0x004eefd6, record vlMsg)
#define OP_Discipline                    0x41E6
#define OP_RandomReq                     0x41E7
#define OP_DataRate                      0x41E8
#define OP_GMDelCorpse                   0x41E9
#define OP_Sacrifice                     0x41EA
#define OP_RezzComplete                  0x41EC
#define OP_ApprovalCommand               0x41EF   // named from our code: sender do_approval
#define OP_LFGCommand                    0x41F0
#define OP_DisciplineChange              0x41F2
#define OP_DisarmTraps                   0x41F3
#define OP_Bearing                       0x41F4   // named from our code: handler get_bearing
#define OP_CharInventory                 0x41F6
#define OP_SpawnDoor                     0x41F7
#define OP_SpellBookSettings             0x41F9   // named from our code's old handler label UpdateSpellBookSettings; the handler is msg_reset_pmoney 0x004e250c (it sets the player's money)
#define OP_TargetCommand                 0x41FE
#define OP_SetServerFilter               0x41FF
#define OP_Assist                        0x4200
#define OP_SetGuildMOTD                  0x4203
#define OP_GuildMOTD                     0x4204
#define OP_ClearObject                   0x4205
#define OP_Translocate                   0x4206
#define OP_Camp                          0x4207
#define OP_GMZoneRequest2                0x4208
#define OP_BazaarSearch                  0x4211
#define OP_Trader                        0x4212
#define OP_AAAction                      0x4214
#define OP_RespondAA                     0x4215
#define OP_TraderShop                    0x4216
#define OP_TraderItems                   0x4217   // named from our code: handler msg_snd_trader_eq
#define OP_BecomeTrader                  0x4218
#define OP_ManaUpdate                    0x4219
#define OP_TGB                           0x4220
#define OP_AAExpUpdate                   0x4223
#define OP_TraderBuy                     0x4224
#define OP_FaceChange                    0x4225
#define OP_ConsiderCorpse                0x4234
#define OP_TokenText                     0x4235   // was OP_InterruptCast (the older patch_Mac.conf's name)
#define OP_FormattedMessage              0x4236
#define OP_WebUpdate                     0x423C   // named from our code: sender do_webupdate
#define OP_ResetSkill                    0x423D
#define OP_SpellTextMessageStringID      0x4241   // was OP_SpellInterrupted (ShowEQ's sSpellInterruptedCode)
#define OP_Charm                         0x4244
#define OP_PetCommands                   0x4245
#define OP_DeleteSpell                   0x424A
#define OP_Shielding                     0x424B
#define OP_Report                        0x425A
#define OP_Key                           0x425D
#define OP_NpcSayText                    0x425E   // named from our code: handler msg_npc_say_text, record npcSayMsg
#define OP_RaidInvite                    0x425F
#define OP_RaidUpdate                    0x4260
#define OP_PetitionViewPetition          0x4261
#define OP_DeletePetitionCommand         0x4262   // named from our code: sender do_deletepetition (the Server's OP_DeletePetition is 0x2264)
#define OP_PetitionText                  0x4263   // named from our code: its handler's old label HandleWorldMessage_PetitionText (msg_view_petition_response 0x004e43f7)
#define OP_ItemLinkResponse              0x4264
#define OP_DestroyParticleEmitters       0x4265   // named from our code: the handler msg_spell_worn_off 0x004e81ef (PPC; Mac calls the message MSG_SPELLWORNOFF) destroys the tagged particle emitters through the engine's t3dParticleSystemDestroyTaggedEmitters 0x007f9c40
#define OP_ResetModulationTimer          0x426A
#define OP_NewSpawn                      0x426B
#define OP_ExpansionSettings             0x426D   // named from our code: handler text "The expansion settings for %s"
#define OP_EnterWorld                    0x8001
#define OP_ZoneServerInfo                0x8004
#define OP_ZoneUnavail                   0x8005
#define OP_SetChatServer                 0x8009
#define OP_ExploreUnknown                0x9202

#include "EQ_PC.h"      // EQ_PC (pcSave); _GAMEBUFFINFO, the buff slot (msgChangePCAffect, retHouseItem)
#include "EQPlayer.h"   // EQPlayer, the spawn image (newSpawn)
struct moveItem {   // 0xC bytes; in 0x412C, 0x4147; out 0x412C, 0x4147
    int from;                                 // +0x00
    int to;                                   // +0x04
    int qty;                                  // +0x08
};

struct moveMoney {   // 0x14 bytes; out 0x412D
    int from;                                 // +0x00
    int to;                                   // +0x04
    int typeFrom;                             // +0x08
    int typeTo;                               // +0x0C
    int amt;                                  // +0x10
};

struct foodItem {   // 0x10 bytes; out 0x4156
    int from;                                 // +0x00
    int to;                                   // +0x04
    int qty;                                  // +0x08
    int foodwater;                            // +0x0C
};

struct msgLimboMoney {   // 0x10 bytes; in 0x419A, 0x41F9; out 0x419A
    long plat;                                // +0x00
    long gold;                                // +0x04
    long silver;                              // +0x08
    long copper;                              // +0x0C
};

struct changeMoney {   // 0x48 bytes; in 0x41B0, 0x41B5; out 0x41B3, 0x41B7
    char name[64];                            // +0x00
    int type;                                 // +0x40
    int qty;                                  // +0x44
};

struct money_MacMsg {   // 0x38 bytes; in 0x403F
    char name[40];                            // +0x00
    long platinum;                            // +0x28
    long gold;                                // +0x2C
    long silver;                              // +0x30
    long copper;                              // +0x34
};

struct reward_MacMsg {   // 0x30 bytes; in 0x4080
    unsigned short sendId;                    // +0x00
    unsigned short targetId;                  // +0x02  Mac's slot. No access found in our code
    int exp_reward;                           // +0x04
    int faction;                              // +0x08  Mac's slot. No access found in our code
    int faction_mod;                          // +0x0C  Mac's slot. No access found in our code
    int copper;                               // +0x10
    int silver;                               // +0x14
    int gold;                                 // +0x18
    int platinum;                             // +0x1C
    short items[8];                           // +0x20  Mac's slot. No access found in our code
};

struct ww_MacMsg {   // 0x14 bytes; in 0x4050
    unsigned char iflock;                     // +0x00
    long platinum;                            // +0x04
    long gold;                                // +0x08
    long silver;                              // +0x0C
    long copper;                              // +0x10
};

struct groundDelete {   // 0x8 bytes; in 0x402B, 0x4008; out 0x402B, 0x4008
    int DropID;                               // +0x00
    short SpawnID;                            // +0x04
};

struct Animation_Struct {   // 0xC bytes; in 0x40A1; out 0x40A1
    unsigned short spawnid;                   // +0x00
    int action;                               // +0x04
    float anim_speed;                         // +0x08
};

struct msgCorpseXYZ {   // 0x10 bytes; in 0x4021; out 0x4024
    unsigned short id;                        // +0x00
    float x;                                  // +0x04
    float y;                                  // +0x08
    float z;                                  // +0x0C
};

struct msgTeleportPC {   // 0x18 bytes; in 0x414D
    int zoneid;                               // +0x00
    float x;                                  // +0x04
    float y;                                  // +0x08
    float z;                                  // +0x0C
    float hdg;                                // +0x10
    int reason;                               // +0x14
};

struct msgGetSafeCoords {   // 0x58 bytes; in 0x414F; out 0x414F
    char name[64];                            // +0x00
    int zoneid;                               // +0x40
    float x;                                  // +0x44
    float y;                                  // +0x48
    float z;                                  // +0x4C
    float hdg;                                // +0x50
    int status;                               // +0x54
};

struct wherePlayer {   // 0x98 bytes; in 0x4069, 0x406E, 0x40C5; out 0x4069, 0x406E, 0x40C5
    char target[64];                          // +0x00
    char source[64];                          // +0x40
    unsigned char found;                      // +0x80
    int zoneid;                               // +0x84
    long x;                                   // +0x88
    long y;                                   // +0x8C
    long z;                                   // +0x90
    long data;                                // +0x94  Mac's slot. No access found in our code
};

struct chngForm {   // 0x14 bytes; in 0x4091; out 0x4091. Mac's name, already in our link name ?do_change_form@EQPlayer@@QAEXPAUchngForm@@@Z (Zeal's and Server's Illusion_Struct)
    unsigned short spawnid;                   // +0x00
    short race;                               // +0x02
    unsigned char gender;                     // +0x04
    char texture;                             // +0x05
    char helmtexture;                         // +0x06
    short face;                               // +0x08
    unsigned char hairstyle;                  // +0x0A
    unsigned char haircolor;                  // +0x0B
    unsigned char beard;                      // +0x0C
    unsigned char beardcolor;                 // +0x0D
    int size;                                 // +0x10  do_change_form: 0 keeps the height, -1 sets -1.0, anything else is the new Height
};

struct WearChange_Struct {   // 0xC bytes; in 0x4092; out 0x4092
    unsigned short spawn_id;                  // +0x00
    unsigned char wear_slot_id;               // +0x02
    unsigned short material;                  // +0x04
    unsigned long color;                      // +0x08
};

struct SpawnHPUpdate_Struct {   // 0xC bytes; in 0x40B2, 0x4183
    unsigned short spawn_id;                  // +0x00
    int cur_hp;                               // +0x04
    int max_hp;                               // +0x08
};

struct chngAbility {   // 0xC bytes; in 0x41BF
    unsigned short target;                    // +0x00
    int ability;                              // +0x04
    int value;                                // +0x08
};

struct chngSkill {   // 0xC bytes; in 0x41BE
    unsigned short target;                    // +0x00
    int skill;                                // +0x04
    int value;                                // +0x08
};

struct levelUpMsg {   // 0xC bytes; in 0x4198
    int level;                                // +0x00
    int highestlevel;                         // +0x04
    int experience;                           // +0x08
};

struct Stamina_Struct {   // 0x6 bytes; in 0x4157
    short food;                               // +0x00
    short water;                              // +0x02
    signed char fatigue;                      // +0x04
};

struct clientUseCharge {   // 0x7 bytes on the wire (sizeof 0x8: natural alignment pads the end); in 0x4152
    unsigned long inv_refnum;                 // +0x00
    char hunger;                              // +0x04
    char thirst;                              // +0x05
    char expend;                              // +0x06
};

struct AltexpUpMsg {   // 0x7 bytes on the wire (sizeof 0x8: natural alignment pads the end); in 0x4223
    unsigned long experience;                 // +0x00
    short ability_pts;                        // +0x04
    unsigned char alt;                        // +0x06
};

struct AltTimerMsg {   // 0xC bytes; in 0x4214
    int time_last_used;                       // +0x00
    short ability;                            // +0x04
    unsigned long current_time;               // +0x08
};

struct spawnAppearance {   // 0x8 bytes; in 0x40F5; out 0x40F5, 0x41D4
    unsigned short spawn_id;                  // +0x00
    short type;                               // +0x02
    int value;                                // +0x04
};

struct controlRequest {   // 0x4 bytes; in 0x4126; out 0x4126
    unsigned short spawn_id;                  // +0x00
    char granted;                             // +0x02
};

struct setLevel {   // 0x8 bytes; in 0x41C2; out 0x41C2
    short spawn_id;                           // +0x00
    float level;                              // +0x04  SetLevelPkt; 1 to 51 here, and passed to SoundManager::ReturnTrueOr1 as spelled, which is a fold
};

struct dingMsg {   // 0x4 bytes; in 0x40D2; out 0x40D2
    short spawn_id;                           // +0x00
    unsigned char level;                      // +0x02
};

struct _EQSuccessfulHit {   // 0x18 bytes; in 0x4058; out 0x4058. Mac's name, which our code already uses (ReportSuccessfulHit's parameter and link name); Zeal and Server call it Damage_Struct
    unsigned short target;                    // +0x00
    unsigned short source;                    // +0x02
    unsigned char type;                       // +0x04
    short spellid;                            // +0x06
    int damage;                               // +0x08
    float force;                              // +0x0C
    float hit_heading;                        // +0x10
    float pushup_angle;                       // +0x14
};

struct Death_Struct {   // 0x14 bytes; in 0x404A; out 0x404A
    unsigned short spawn_id;                  // +0x00
    unsigned short killer_id;                 // +0x02
    unsigned short corpseid;                  // +0x04
    unsigned char spawn_level;                // +0x06
    short spell_id;                           // +0x08
    unsigned char attack_skill;               // +0x0A
    int damage;                               // +0x0C
    unsigned char is_PC;                      // +0x10
};

struct Action_Struct {   // 0x24 bytes; in 0x4046; out 0x401E
    unsigned short target;                    // +0x00
    unsigned short source;                    // +0x02
    unsigned short level;                     // +0x04  Zeal's slot. Mac's attack_rating. HitBySpell: for spells 0x4E4..0x4F2, a value of 1 to 0x3C replaces the caster's level (its low byte)
    unsigned short target_level;              // +0x06  Zeal's slot. No access found in our code
    int base_damage;                          // +0x08  Mac's name (Zeal's instrument_mod). Our code: TakeFallDamage, ProcessEnvironment and ProcessAirSupply put the damage here; TriggerSpellEffect shows the effect for a bard only when it is over 10
    float force;                              // +0x0C
    float hit_heading;                        // +0x10
    float pushup_angle;                       // +0x14
    unsigned char type;                       // +0x18
    unsigned short spell_id_unused;           // +0x1A  Zeal's and Server's name (Server: "extra spell_id, not used by client"). Mac's min_damage. HitBySpell reads it as a spell id and looks it up in SpellManager when it is not 0, but both outcomes keep the same spell (si = spellInfo either way), so the value changes nothing: "unused" holds for our code too
    unsigned short tap_amount;                // +0x1C  Zeal's slot. Mac's tohit. HitBySpell: a signed 16-bit amount (sign-extended from bit 15, negated when the effect's attribute is set) for TargetType 0x14 / 0xD spells we cast
    short spell;                              // +0x1E
    unsigned char spell_lvl;                  // +0x20  Mac's name. Our code only writes it (TouchingSwitch stores 0); no reader found
    unsigned char misc_info;                  // +0x21  Mac's name (Zeal's and Server's buff_unknown, Server: "1 to start then 4 for success"). IWasHit calls HitBySpell only when bit 0x4 is set; TouchingSwitch, ~EQMissile and DoPassageOfTime store 0
};

struct msgDoAttack {   // 0xC bytes; out 0x4160
    unsigned short id;                        // +0x00
    int slot;                                 // +0x04
    int skill;                                // +0x08
};

struct disarmMsg {   // 0x8 bytes; in 0x40AA; out 0x40AA
    unsigned short source;                    // +0x00
    unsigned short target;                    // +0x02
    short skill;                              // +0x04
    char status;                              // +0x06
};

struct stealMsg {   // 0x80C bytes; in 0x40AD, 0x4125; out 0x40AD, 0x4125
    unsigned short target;                    // +0x00
    unsigned short source;                    // +0x02
    short skill;                              // +0x04
    char status;                              // +0x06
    long money;                               // +0x08
    char data[2048];                          // +0x0C
};

struct feignMsg {   // 0x6 bytes; in 0x40AC; out 0x40AC (EQ_Character::UseSkill, skill 0x19)
    unsigned short id;                        // +0x00
    unsigned short fake;                      // +0x02
    char status;                              // +0x04
};

struct BeginCast_Struct {   // 0x8 bytes; in 0x40A9
    unsigned short caster_id;                 // +0x00
    short spell_id;                           // +0x02
    int cast_time;                            // +0x04
};

struct castspellmsg {   // 0xC bytes; out 0x417E
    short which_slot;                         // +0x00
    short spell_nbr;                          // +0x02
    short item_slot;                          // +0x04
    unsigned short target_id;                 // +0x06
    int crc32;                                // +0x08
};

struct launchSpellInfo {   // 0xC bytes; in 0x4182; out 0x4182
    int slot;                                 // +0x00
    int spell;                                // +0x04
    int type;                                 // +0x08
};

struct msgChangePCAffect {   // 0x14 bytes; in 0x4132; out 0x4132
    unsigned short id;                        // +0x00
    _GAMEBUFFINFO affect;                         // +0x02
    int slot;                                 // +0x0C
    int change_type;                          // +0x10
};

struct tokenStringMsg {   // 0x6 bytes; in 0x4235
    short string_token;                       // +0x00
    short string_color;                       // +0x02
    short fromWorld;                          // +0x04  Mac. 1 picks the first fallback format, which doesn't show what it is
};

struct ChannelMessage_Struct {   // 0x88 bytes and more; in 0x4107; out 0x4107
    char targetname[64];                      // +0x00
    char sender[64];                          // +0x40
    short language;                           // +0x80
    short chan_num;                           // +0x82
    unsigned char unused_align132;            // +0x84  Server's name ("struct alignment padding"). Our code only writes it (SendNewText stores 0); no reader found
    short skill_in_language;                  // +0x86
    char message[1];                          // +0x88
};

struct snooptext {   // 0xC2 bytes and more; out 0x4133
    char snooper[64];                         // +0x00
    char target[64];                          // +0x40
    char source[64];                          // +0x80
    short type;                               // +0xC0
    char text[1];                             // +0xC2
};

struct spellTextMsg {   // 0x2 bytes and more; in 0x41D3; out 0x41D3
    unsigned short spawn_id;                  // +0x00
    char text[1];                             // +0x02
};

struct idText {   // 0x2 bytes and more; in 0x4017, 0x4015; out 0x4015
    short id;                                 // +0x00
    char text[1];                             // +0x02
};

struct specialMesg {   // 0x4 bytes and more; in 0x4180
    short color;                              // +0x00
    short Unknown02;                          // +0x02  unknown: the upper half of Server's 4-byte msg_type (SpecialMesg_Struct); our code reads only the low short, the color, and nothing touches this half; Zeal, MMOBUGS and Mac's tables have no record for 0x4180
    char text[1];                             // +0x04
};

struct npcSayMsg {   // 0x2 bytes and more; in 0x425E
    char type;                                // +0x00
    char language;                            // +0x01
    char name[1];                             // +0x02
};

#pragma pack(push, 1)
struct formattedMsg {   // 0x6 bytes and more; in 0x4241, 0x4243
    short spawn_id;                           // +0x00
    int stringId;                             // +0x02
    char params[1];                           // +0x06
};
#pragma pack(pop)

struct argumentText {   // 0x30 bytes; the client's own form of formattedMsg (0x4241, 0x4243), not sent: CreateArgumentText 0x004e4cbf fills it, HandleWorldMessage 0x004e829f reads it at its offsets. PPC's name (CreateArgumentText__FPcUlP12argumentText); Mac's table gives source and token. Outside formattedMsg's pack(1) block, so token is at +4
    unsigned short source;                    // +0x00  Mac's name; formattedMsg's spawn_id
    int token;                                // +0x04  Mac's name; formattedMsg's stringId
    char* param[10];                          // +0x08  ours (Mac's table stops at token): the text, then each 0-separated parameter; 0 past the last
};

struct stringMsg {   // 0x6 bytes and more; in 0x4236
    short flag;                               // +0x00
    short stringId;                           // +0x02
    short color;                              // +0x04
    char params[1];                           // +0x06
};

struct bookRequest {   // 0x1 bytes and more; in 0x40CE; out 0x40CE
    char type;                                // +0x00
    char text[1];                             // +0x01
};

struct nameInt {   // 0x44 bytes; in 0x41AE, 0x41B4; out 0x41B2, 0x41B6, 0x41F0, 0x41EF, 0x41DE
    char name[64];                            // +0x00
    int value;                                // +0x40
};

struct idValue {   // 0x8 bytes; in 0x4218, 0x41F0
    unsigned short spawn_id;                  // +0x00
    int value;                                // +0x04
};

struct invite {   // 0xC1 bytes; in 0x4040, 0x203E; out 0x4040, 0x203E
    char target[64];                          // +0x00
    char name[64];                            // +0x40
    char party[64];                           // +0x80
    unsigned char pkill;                      // +0xC0
};

struct joinStatus {   // 0x81 bytes; in 0x4041; out 0x4041
    char target[64];                          // +0x00
    char name[64];                            // +0x40
    unsigned char answer;                     // +0x80
};

struct wldgroupMsg {   // 0x88 bytes; in 0x2026; out 0x2026
    int cmd;                                  // +0x00
    char name[64];                            // +0x04
    char member[64];                          // +0x44
    unsigned long strToken;                   // +0x84
};

struct groupList {   // 0x1C4 bytes; in 0x2026: command 7 carries the whole list, command 3 uses member[0] / member[1] for the old and new leader (msg_wldgroup)
    int cmd;                                  // +0x00
    char name[64];                            // +0x04  Mac's name; unread here
    char member[5][64];                       // +0x44
    char leader[64];                          // +0x184
};

struct guildInvite {   // 0x88 bytes; in 0x4117; out 0x4117
    char target[64];                          // +0x00
    char source[64];                          // +0x40
    short guild;                              // +0x80
    int level;                                // +0x84
};

struct guildReply {   // 0x88 bytes; in 0x411E; out 0x4118
    char target[64];                          // +0x00
    char source[64];                          // +0x40
    int status;                               // +0x80
    short guild;                              // +0x84
};

struct guildRemove {   // 0x88 bytes; out 0x4119
    char target[64];                          // +0x00
    char source[64];                          // +0x40
    short guild;                              // +0x80
    int level;                                // +0x84
};

struct guildPeace {   // 0x8C bytes; in 0x416F, 0x4191, 0x4193, 0x4194; out 0x416F, 0x4191, 0x4193, 0x4194
    char target[64];                          // +0x00
    char source[64];                          // +0x40
    int warWith;                              // +0x80
    int days;                                 // +0x84
    int status;                               // +0x88
};

struct pcGuildMsg {   // 0x48 bytes; in 0x4127
    int guild;                                // +0x00
    int status;                               // +0x04
    char name[64];                            // +0x08  Mac's slot. No access found in our code
};

struct guildmotdSet {   // 0x244 bytes; in 0x4204; out 0x4203 (0x4204 is Server's GuildMOTD, GuildMOTD_Struct: the same layout; HandleWorldMessage prints message)
    char name[64];                            // +0x00
    int guild;                                // +0x40
    char message[512];                        // +0x44
};

struct guild_dat {   // 0x60 bytes; the guild table g_0x007f9c90 holds 0x200 (0x4192 fills it, 0x417B replaces one, load_guilds_ex reads the guilds file into it)
    int faction_num;                          // +0x00  Mac's name. Our code's guild id: FindGuildIndex matches it, FindGuildIndexName returns it; load_guilds_ex clears it to -1
    char name[64];                            // +0x04  FindGuildIndexName 0x0054c56e matches it; GetPlayerGuildName 0x0054c7e1, displayUserText 0x00484eee, HandleSpawnAppearanceMessage 0x004df52a, msg_guild_peace 0x004e4b09 and msg_guild_war 0x004e493c show it
    int warguild;                             // +0x44  Mac's name. load_guilds_ex clears it to -1; no reader found
    int active;                               // +0x48  Mac's name. FindGuildIndex and FindGuildIndexName skip the guild while it is 0; load_guilds_ex clears it
    unsigned long endWardate;                 // +0x4C  Mac's name. load_guilds_ex clears it; no reader found
    int warRequest;                           // +0x50  Mac's name. load_guilds_ex clears it to -1; no reader found
    int extdat1;                              // +0x54  Mac's name. load_guilds_ex clears it; no reader found
    int extdat2;                              // +0x58  Mac's name. load_guilds_ex clears it; no reader found
    int guildId;                              // +0x5C  Mac's slot. No access found in our code
};

struct guildEntry {   // 0x64 bytes; in 0x417B
    int index;                                // +0x00
    guild_dat guild;                          // +0x04
};

struct guildTable {   // 0x4 bytes and more; in 0x4192; out 0x4192
    int checksum;                             // +0x00
    guild_dat guilds[1];                      // +0x04
};

struct refuseTrade {   // 0x6 bytes; in 0x40D6; out 0x40D6
    unsigned short target;                    // +0x00
    unsigned short source;                    // +0x02
    unsigned char reason;                     // +0x04
};

struct cancelDuel {   // 0x6 bytes; in 0x40D0; out 0x40D0
    unsigned short target;                    // +0x00
    unsigned short source;                    // +0x02
    unsigned char reason;                     // +0x04
};

struct tradeitem {   // 0x5 bytes and more; in 0x40DF, 0x413E
    unsigned short id;                        // +0x00
    short slot;                               // +0x02
    unsigned char type;                       // +0x04
    char item[1];                             // +0x05
};

struct _readyTrade {   // 0x4 bytes; in 0x40DA; out 0x40DA. PPC's name (msg_ready_trade__FP11_readyTrade) and Mac's table
    unsigned short id;                        // +0x00  Mac's name; the trade partner's spawn id, as our senders write it (CTradeWnd::ClickedTradeButton 0x0043964e, EQ_Main::ProcessButton 0x00471a6a / 0x00476f70)
    unsigned char flag;                       // +0x02  Mac's name; the ready byte: msg_ready_trade 0x004e75e4 reads only this
};

struct trademoney {   // 0x8 bytes; in 0x40E4, 0x413D
    unsigned short id;                        // +0x00
    unsigned char type;                       // +0x02
    long amt;                                 // +0x04
};

struct req_merchant {   // 0xC bytes; in 0x400B; out 0x400B
    unsigned short merchant;                  // +0x00
    unsigned short me;                        // +0x02
    unsigned char ok;                         // +0x04
    float greed;                              // +0x08
};

struct req_bzr_merchant {   // 0x10 bytes; in 0x4216; out 0x4216
    unsigned short bzr_merc_id;               // +0x00
    int item_id;                              // +0x04  Mac's slot. No access found in our code
    float bzr_greed;                          // +0x08  Mac's slot. No access found in our code
    unsigned char ok;                         // +0x0C
};

struct sell_msg {   // 0x10 bytes; in 0x4027, 0x4035; out 0x4027, 0x4035
    unsigned short merchant;                  // +0x00
    unsigned short me;                        // +0x02
    short slot;                               // +0x04
    int quantity;                             // +0x08
    long value;                               // +0x0C
};

struct clearSlot {   // 0x5 bytes on the wire (sizeof 0x6: natural alignment pads the end); in 0x4038
    unsigned short merchant;                  // +0x00  Mac's slot. No access found in our code
    unsigned short me;                        // +0x02  Mac's slot. No access found in our code
    char slot;                                // +0x04
};

struct bzrBuyMsg {   // 0x50 bytes; in 0x4224, 0x4212; out 0x4224
    short msg_type;                           // +0x00
    unsigned short bzr_merc_id;               // +0x02
    int item_id;                              // +0x04
    unsigned long ask_price;                  // +0x08
    short quantity;                           // +0x0C
    short slot;                               // +0x0E
    char item_name[64];                       // +0x10
};

struct send_eq2 {   // 0xB bytes and more; in 0x4217
    unsigned long ask_price;                  // +0x00  Mac's slot. No access found in our code
    int location;                             // +0x04
    unsigned short me;                        // +0x08  Mac's slot. No access found in our code
    char type;                                // +0x0A
    char item[1];                             // +0x0B
};

struct req_guildmaster {   // 0xF4 bytes; in 0x409C; out 0x409C
    unsigned short guildmaster;               // +0x00
    unsigned short me;                        // +0x02
    short skill[100];                         // +0x04
    float greed;                              // +0xCC
    unsigned char ok;                         // +0xD0
    unsigned char lang[32];                   // +0xD1
};

struct trainMsg {   // 0xC bytes; out 0x4140
    unsigned short gMasterId;                 // +0x00
    int language;                             // +0x04
    int skill;                                // +0x08
};

struct loot_msg {   // 0xC bytes; in 0x40A0; out 0x40A0
    unsigned short target;                    // +0x00
    unsigned short me;                        // +0x02
    short slot;                               // +0x04
    int autoInven;                            // +0x08
};

struct keynumMsg {   // 0xC bytes; in 0x4115
    int keynum;                               // +0x00
    short recnum;                             // +0x04
    int rent;                                 // +0x08  Mac's slot. No access found in our code
};

struct chestLock {   // 0x14 bytes; in 0x40D7; out 0x40D7
    unsigned short id;                        // +0x00
    unsigned long sernbr;                     // +0x04
    short status;                             // +0x08
    short type;                               // +0x0A
    int capacity;                             // +0x0C
    int image_nbr;                            // +0x10
};

struct doCombine {   // 0x20 bytes; out 0x4105
    unsigned char type;                       // +0x00
    short skill;                              // +0x02  Mac. HandleCombine and EQ_Bag::ProcessButton store 0
    short location;                           // +0x04
    short item[10];                           // +0x06
    short product;                            // +0x1A  Mac. HandleCombine and EQ_Bag::ProcessButton store -1
    short difficulty;                         // +0x1C  Mac's slot. No access found in our code
    short itemrefnum;                         // +0x1E
};

struct retHouseItem {   // 0x1C bytes; out 0x4112
    unsigned short id;                        // +0x00
    long sernbr;                              // +0x04
    _GAMEBUFFINFO affect;                         // +0x08
    short recnum;                             // +0x12
    short slot;                               // +0x14
    short type;                               // +0x16  Mac. The senders (EQ_Main::ProcessButton, EQ_HSlider2::Activate) copy the item's Type
    long value;                               // +0x18
};

struct retHouseMoney {   // 0x10 bytes; out 0x4111 (the 0x4111 that comes in is four ints, which HandleWorldMessage copies whole into EQ_Main::HouseBankMoney: not this layout)
    unsigned short id;                        // +0x00
    long sernbr;                              // +0x04
    int type;                                 // +0x08
    int qty;                                  // +0x0C
};

struct houseItem {   // 0x3 bytes and more; in 0x4112 (Server's utils\structs\opcodes.h: MSG_HOUSE_ITEM)
    short Unknown00;                          // +0x00  unknown: the handler reads type and item and never this short; Zeal, MMOBUGS, Mac's tables and Server have no record for 0x4112
    char type;                                // +0x02
    char item[1];                             // +0x03
};

struct doPlayer {   // 0x81 bytes; in 0x406C, 0x406D, 0x406A, 0x406B, 0x40BE, 0x40C1, 0x4078, 0x4079, 0x407A, 0x40C9, 0x40C7, 0x4102, 0x407B, 0x407D, 0x203D, 0x4044; out 0x406C, 0x406D, 0x41E9, 0x203D, 0x4042, 0x4044
    char target[64];                          // +0x00
    char source[64];                          // +0x40
    char found;                               // +0x80  Mac. KickPacket and the rest leave it
};

struct CorpseDrag_Struct {   // 0xA2 bytes; in 0x4114
    char CorpseName[64];                      // +0x00  Zeal's slot. Mac's target. No access found in our code
    char DraggerName[64];                     // +0x40  Zeal's name. Mac's source. Printed by 0x57D, which doesn't show what the name is
    char stationNum[32];                      // +0x80  Mac. Printed by 0x57D, as text, so Zeal's Unknown128[24] doesn't fit
    char found;                               // +0xA0  Mac's slot. No access found in our code
    char dir;                                 // +0xA1  Mac's slot. No access found in our code
};

struct modInven {   // 0x83 bytes and more; out 0x407C
    char target[64];                          // +0x00
    char source[64];                          // +0x40
    short index;                              // +0x80
    unsigned char type;                       // +0x82
    char item[1];                             // +0x83
};

struct modMoney {   // 0x88 bytes; out 0x4104
    char target[64];                          // +0x00
    char source[64];                          // +0x40
    unsigned char type;                       // +0x80
    long amount;                              // +0x84
};

struct msg_who_req {   // 0x8C bytes; out 0x40F4
    char name[64];                            // +0x00
    short race;                               // +0x40
    short cclass;                             // +0x42
    short lolvl;                              // +0x44
    short hilvl;                              // +0x46
    short gm;                                 // +0x48
    short guild;                              // +0x4A
    char req_name[64];                        // +0x4C  Mac's slot. No access found in our code
};

struct who_response {   // 0x3A bytes and more; in 0x200B
    unsigned long playerSerialNumber;         // +0x00  Mac's slot. No access found in our code
    unsigned short beginTextToken;            // +0x04
    char separator[30];                       // +0x06  Mac. Printed, which doesn't show what it is
    unsigned short endTextToken;              // +0x24
    int filteredCount;                        // +0x28  Mac. Printed in the summary string, the local fourthCountString
    int noActiveCharCount;                    // +0x2C  Mac. The third number in the summary string
    int count;                                // +0x30
    int totalPlayers;                         // +0x34  Mac. The first number in the summary string
    short totalLines;                         // +0x38
    char lines[1];                            // +0x3A
};

struct inspect {   // 0x6D0 bytes; in 0x40B6; out 0x40B6
    unsigned short target;                    // +0x00
    unsigned short source;                    // +0x02
    char name[22][64];                        // +0x04
    short image[22];                          // +0x584
    char text[256];                           // +0x5B0
    char title[32];                           // +0x6B0
};

// 0x400F (in, 0xB8 bytes; Mac's petitionQstatus) has its one definition in CEverQuest.h: Petition. msg_pq_update takes the
// message as a Petition* and keeps the 0x200 Petitions under that type, so the record is not repeated here.

struct petitionQtype {   // 0x8AC bytes (Server's Petition_Struct; Mac's table stops at 0x4AC, before GmText); in 0x418E; out 0x419E, 0x41A1, 0x41A2, 0x41A3, each sent up to GmText's end (strlen(GmText) + 0x4B0, GmText's offset plus 4). CPetitionQWnd::Petition and EQ_Guide::Petition hold one (new and old UI)
    int id_num;                               // +0x00  shown as ID NUMBER (string 0x868); 0x419F / 0x41A0 send only this
    int urgency;                              // +0x04  Mac's name. 0 normal, 1 urgent, 2 emergency: shown (strings 0x869 .. 0x86B), raised and lowered by the windows
    char user_handle[32];                     // +0x08  Mac's name. Shown as USER HANDLE (string 0x86D)
    char guide_handle[32];                    // +0x28  Mac's name. Shown as LAST GUIDE (string 0x86E)
    int zoneid;                               // +0x48  Mac's name. Shown as ZONE through GetZoneNameFromIndex
    char char_name[64];                       // +0x4C  Mac's name. Shown as CHARACTER; GetCurrentPetitionersName returns it
    int level;                                // +0x8C  Mac's name. Shown as LEVEL
    int cclass;                               // +0x90  Mac's name. Shown as CLASS (GetClassDesc)
    int race;                                 // +0x94  Mac's name. Shown as RACE (GetRaceDesc)
    int cur_state;                            // +0x98  Mac's slot. No access found in our code
    int num_checkouts;                        // +0x9C  Mac's name. Shown as CHECKOUTS
    int unavailable;                          // +0xA0  Mac's name. Shown as UNAVAILABLE; the windows add and take 1
    unsigned long time_in;                    // +0xA4  Mac's name. Shown as TIME (ctime)
    unsigned long last_checkin_time;          // +0xA8  Mac's slot. No access found in our code
    char user_text[1024];                     // +0xAC  shown as USER TEXT (string 0x55D)
    char GmText[1024];                        // +0x4AC  our code's name (EQ_Guide, CPetitionQWnd); Server's gmtext, not in Mac's table: the GMs' notes, which AddGMText / ProcessButton add to and the sends carry
};

struct sMark {   // 0x1C8 bytes; out 0x41D2; 12 of them in soulMarkList (in 0x41D0, out 0x41D1); CSoulmarkWnd::Marks (new UI) and EQ_Guide::Entries (old UI) keep the 12 (this is the only definition)
    char Name[64];                            // +0x00  FillFields 0x00433afb shows it in Name
    char stationNum[32];                      // +0x40  Mac. The player's station id: CSoulmarkWnd::AddMark copies PidBuffer, EQ_Guide::Praise / Warn the second word typed; CSoulmarkWnd shows it in ID
    char gmName[64];                          // +0x60  the GM who made it: the senders copy their own name; FillFields 0x00433afb shows it in GM
    char gmstationNum[32];                    // +0xA0  Mac. The GM's station id: the senders store a 0 byte; CSoulmarkWnd shows the server's in GMID
    unsigned long timeStamp;                  // +0xC0  Mac. The senders store 0; UpdateList 0x00433536 and FillFields 0x00433afb print the server's (ctime)
    int category;                             // +0xC4  1 praise, 2 a warning (AddMark's first argument; EQ_Guide::Praise / Warn); CSoulmarkWnd shows 2 red and the rest green; 0 is an empty slot (UpdateSoulmarks clears it, WndNotification's Remove sets 0); 3 a note (EQ_Guide::draw shows 0 .. 3 with strings 0x881 .. 0x884, and its ProcessButton steps 0, 1, 2, 3, 0)
    char text[256];                           // +0xC8  the mark's text: the list's column 1; WndNotification's Edit writes it
};

struct soulMarkReqMsg {   // 0xC0 bytes; out 0x41D0
    char gmName[64];                          // +0x00
    char gmstationNum[32];                    // +0x40  Mac. The senders (CSoulmarkWnd::Inquire 0x00433e1d, EQ_Guide::Inquire 0x0044f85a) store a 0 byte
    char name[64];                            // +0x60
    char stationNum[32];                      // +0xA0  Mac. The player's station id: CSoulmarkWnd::Inquire 0x00433e1d copies its second argument (kept as PidBuffer), EQ_Guide::Inquire 0x0044f85a the text after the name, cut at 31 characters
};

struct soulMarkList {   // 0x15A0 bytes; in 0x41D0; out 0x41D1
    char name[64];                            // +0x00
    sMark marks[12];                          // +0x40
};

struct LoginMsg {   // 0xC4 bytes; out 0x1858. Mac's name and fields in TAKPv0.1's form, as our WorldAuthenticate sends it (196 bytes). The sheet's
                    // Mac table and v22 / EQMule send 200 bytes: an int lreason at +0xC0 and version at +0xC4; this form has no lreason
    char unistring[186];                      // +0x00  the account name and password (FillInLogin 0x004ef72a)
    char port;                                // +0xBA  our sender stores a 0 byte here (Mac: a short port)
    char Unknown0BB;                          // +0xBB  unknown: our sender never writes it (Mac: the high byte of port)
    unsigned int zone_server;                 // +0xBC  the flag from g_0x00799776, stored as an int (Mac: a byte)
    short version;                            // +0xC0  our sender stores 0xC2 (Mac: the same value, at +0xC4)
};

struct loginKey {   // 0x182 bytes; out 0x40FD
    char name[64];                            // +0x00
    char pword[32];                           // +0x40
    char keycode[32];                         // +0x60
    char hostname[256];                       // +0x80  Mac's slot. No access found in our code
    short port;                               // +0x180  Mac's slot. No access found in our code
};

struct vlMsg {   // 0x110 bytes; out 0x41E5 (Server's utils\structs\opcodes.h: MSG_ENCRYPTKEY; HandleEncryptClient 0x004eefd6 sends it and reads two of them)
    int negative;                             // +0x00  Mac. Creator::m_other, copied only
    int share;                                // +0x04  Mac. rep->field_C, copied only
    int array[64];                            // +0x08
    int z;                                    // +0x108  Mac. rep->field_4, copied only
    int n;                                    // +0x10C
};

struct zoneRequest {   // 0x44 bytes; out 0x4028
    int checksum;                             // +0x00
    char name[64];                            // +0x04
};

struct zserver_statmsg {   // 0x4C bytes; in 0x40A3 (the reply IsZoneAvailable waits for); out 0x40A3
    char playername[64];                      // +0x00
    int zoneid;                               // +0x40
    int reason;                               // +0x44
    int status;                               // +0x48  Mac. The sender stores 0; in the reply, 1 means the zone is available (IsZoneAvailable returns it)
};

struct shipZone {   // 0x44 bytes; in 0x40A2
    char shipName[64];                        // +0x00
    int zoneId;                               // +0x40
};

struct newSpawn {   // 0x164 bytes; in 0x4028
    unsigned int crc;                         // +0x00
    EQPlayer spawn;                           // +0x04
};

struct pcSave {   // 0x210C bytes; in 0x4036; out 0x402E
    unsigned int crc;                         // +0x00
    EQ_PC pc;                                 // +0x04
    unsigned char saveReason;                 // +0x2108
};

struct fileList {   // 0x2 bytes and more; in 0x4052, 0x400C, 0x41F6
    short count;                              // +0x00
    char compressed[1];                       // +0x02
};

struct itemRecord {   // 0x16A bytes
    short type;                               // +0x00
    char item[0x168];                         // +0x02
};

struct doorList {   // 0x2 bytes and more; in 0x41F7
    short count;                              // +0x00
    char compressed[1];                       // +0x02
};

struct EQClientSwitch {   // 0x2C bytes; in 0x4095
    char actor_tag[16];                       // +0x00
    float beg_x;                              // +0x10
    float beg_y;                              // +0x14
    float beg_z;                              // +0x18
    float beg_h;                              // +0x1C
    short beg_p;                              // +0x20
    short scale;                              // +0x22
    unsigned short player_id;                 // +0x24  Mac's slot. No access found in our code
    unsigned char id;                         // +0x26
    unsigned char type;                       // +0x27
    unsigned char state;                      // +0x28
    unsigned char beg_state;                  // +0x29
    short spell;                              // +0x2A
};

struct EQToggleSwitch {   // 0x8 bytes; out 0x408D
    unsigned char id;                         // +0x00
    short picking_skill;                      // +0x02
    short record_nbr;                         // +0x04
    unsigned short player_id;                 // +0x06
};

struct doorState {   // 0x2 bytes; in 0x408E
    unsigned char id;                         // +0x00
    char state;                               // +0x01
};

struct doorValue {   // 0x6 bytes on the wire (sizeof 0x8: natural alignment pads the end); in 0x4122
    int id;                                   // +0x00
    short value;                              // +0x04
};

struct GAMEZONEINFO {   // 0x23C bytes; in 0x405B
    char PlayerName[64];                      // +0x00
    char ShortName[32];                       // +0x40
    char LongName[128];                       // +0x60
    char desc[150];                           // +0xE0  Mac's slot. Only CEverQuest's ctor touches it
    unsigned char Type;                       // +0x176  Zeal's slot. Mac's fogOn. Only CEverQuest's ctor touches it
    unsigned char FogColorRed[4];             // +0x177
    unsigned char FogColorGreen[4];           // +0x17B
    unsigned char FogColorBlue[4];            // +0x17F
    float fogBaseStart[4];                    // +0x184
    float fogBaseEnd[4];                      // +0x194
    float Gravity;                            // +0x1A4
    unsigned char TimeType;                   // +0x1A8
    unsigned char rainchance[4];              // +0x1A9  Mac's slot. No access found in our code
    unsigned char rainduration[4];            // +0x1AD  Mac's slot. No access found in our code
    unsigned char snowchance[4];              // +0x1B1  Mac's slot. No access found in our code
    unsigned char snowduration[4];            // +0x1B5  Mac's slot. No access found in our code
    unsigned char specialdates[16];           // +0x1B9  Mac's slot. No access found in our code
    unsigned char specialcodes[16];           // +0x1C9  Mac's slot. No access found in our code
    char timezone;                            // +0x1D9  Mac's slot. No access found in our code
    unsigned char SkyType;                    // +0x1DA
    short water_music;                        // +0x1DC  Mac's slot. Only CEverQuest's ctor touches it
    short normal_music_day;                   // +0x1DE  Mac's slot. Only CEverQuest's ctor touches it
    short normal_music_night;                 // +0x1E0  Mac's slot. Only CEverQuest's ctor touches it
    float ExperienceMultiplier;               // +0x1E4  Zeal's slot. Mac's exp_modifier. Only CEverQuest's ctor touches it
    float SafeCoordsY;                        // +0x1E8
    float SafeCoordsX;                        // +0x1EC
    float SafeCoordsZ;                        // +0x1F0
    float Ceiling;                            // +0x1F4  MMOBUGS's slot. Mac's max_z. Only CEverQuest's ctor touches it
    float Floor;                              // +0x1F8
    float MinClip;                            // +0x1FC
    float MaxClip;                            // +0x200
    int forage_novice;                        // +0x204  Mac's slot. No access found in our code
    int forage_medium;                        // +0x208  Mac's slot. No access found in our code
    int forage_advanced;                      // +0x20C  Mac's slot. No access found in our code
    int fishing_novice;                       // +0x210  Mac's slot. No access found in our code
    int fishing_medium;                       // +0x214  Mac's slot. No access found in our code
    int fishing_advanced;                     // +0x218  Mac's slot. No access found in our code
    int sky_lock;                             // +0x21C
    unsigned short graveyard_tme;             // +0x220  Mac's slot. No access found in our code
    int scriptPeriodicHour;                   // +0x224  Mac's slot. No access found in our code
    int scriptPeriodicMinute;                 // +0x228  Mac's slot. No access found in our code
    int scriptPeriodicFast;                   // +0x22C  Mac's slot. No access found in our code
    int scriptPlayerDead;                     // +0x230  Mac's slot. No access found in our code
    int scriptNpcDead;                        // +0x234  Mac's slot. No access found in our code
    int scriptPlayerEntering;                 // +0x238  Mac's slot. No access found in our code
};

struct PINFO {   // 0x654 bytes; in 0x4047
    char name[10][64];                        // +0x00
    unsigned char level[10];                  // +0x280
    unsigned char cclass[10];                 // +0x28A
    unsigned short race[10];                  // +0x294
    int cur_zone_id[10];                      // +0x2A8
    unsigned char sex[10];                    // +0x2D0  Mac's slot. No access found in our code
    unsigned char face[10];                   // +0x2DA  Mac's slot. No access found in our code
    int type[90];                             // +0x2E4  Mac's slot. No access found in our code
    unsigned long tint[90];                   // +0x44C  Mac's slot. No access found in our code
    short deity[10];                          // +0x5B4
    int primActor[10];                        // +0x5C8
    int secdActor[10];                        // +0x5F0
    unsigned char HairColor[10];              // +0x618  Mac's slot. No access found in our code
    unsigned char BeardColor[10];             // +0x622  Mac's slot. No access found in our code
    unsigned char LeftEye[10];                // +0x62C  Mac's slot. No access found in our code
    unsigned char RightEye[10];               // +0x636  Mac's slot. No access found in our code
    unsigned char Hair[10];                   // +0x640  Mac's slot. No access found in our code
    unsigned char Beard[10];                  // +0x64A  Mac's slot. No access found in our code
};

struct eq_time {   // 0x6 bytes; in 0x40F2
    unsigned char cur_hour;                   // +0x00
    unsigned char cur_minute;                 // +0x01
    unsigned char cur_day;                    // +0x02
    unsigned char cur_month;                  // +0x03
    short cur_year;                           // +0x04
};

struct weatherChgMsg {   // 0x10 bytes; out 0x418A
    int rain;                                 // +0x00
    int snow;                                 // +0x04
    int severity;                             // +0x08
    int duration;                             // +0x0C
};

struct weatherMsg {   // 0x8 bytes; in 0x4136
    int type;                                 // +0x00
    int intensity;                            // +0x04  to g_0x007986bc
};

struct translocateMsg {   // 0x5C bytes; in 0x4206; out 0x4206
    int zoneid;                               // +0x00
    int trans_spell;                          // +0x04
    int response;                             // +0x08  Mac's slot. No access found in our code
    char caster[64];                          // +0x0C
    float dest_x;                             // +0x4C
    float dest_y;                             // +0x50
    float dest_z;                             // +0x54
    int is_ok;                                // +0x58
};

struct resurrectMsg {   // 0xE4 bytes; in 0x412A, 0x41EC; out 0x412A, 0x419B
    unsigned short id;                        // +0x00
    int zoneid;                               // +0x04
    float x;                                  // +0x08
    float y;                                  // +0x0C
    float z;                                  // +0x10
    int percentback;                          // +0x14
    char name[64];                            // +0x18
    unsigned long explost;                    // +0x58
    char caster[64];                          // +0x5C
    short spellnum;                           // +0x9C
    char corpsename[64];                      // +0x9E
    int consent;                              // +0xE0
};

struct sacrificeMsg {   // 0xC bytes; in 0x41EA; out 0x41EA
    int necroID;                              // +0x00
    int playerID;                             // +0x04
    int response;                             // +0x08
};

struct ConsentResponse_Struct {   // 0xA1 bytes; in 0x40D5
    char grantname[64];                       // +0x00
    char ownername[64];                       // +0x40
    char permission;                          // +0x80
    char zonename[32];                        // +0x81  Zeal's slot. msg_consent_verify stops at +0x80, and Mac's table does too
};

struct searchCorpse {   // 0x84 bytes; in 0x41A7; out 0x41A7
    char name[64];                            // +0x00  Mac's slot. No access found in our code
    char corpsename[64];                      // +0x40  Mac. Printed
    int zoneid;                               // +0x80
};

struct newSurname {   // 0x64 bytes; in 0x41C4; out 0x41C4
    char name[64];                            // +0x00
    int status;                               // +0x40
    char lastName[32];                        // +0x44
};

struct chngName {   // 0xC4 bytes; in 0x40CB, 0x416E, 0x40D4; out 0x416E
    char target[64];                          // +0x00
    char source[64];                          // +0x40
    char newname[64];                         // +0x80
    unsigned short badName;                   // +0xC0  Mac's slot. No access found in our code
    unsigned short changed;                   // +0xC2
};

struct reqplayed {   // 0x88 bytes; in 0x4130; out 0x4130
    char target[64];                          // +0x00
    char source[64];                          // +0x40
    unsigned int created;                     // +0x80
    unsigned long minutes_played;             // +0x84
};

struct updateFaceMsg {   // 0x7 bytes; out 0x4225
    unsigned char HairColor;                  // +0x00
    unsigned char BeardColor;                 // +0x01
    unsigned char LeftEye;                    // +0x02
    unsigned char RightEye;                   // +0x03
    unsigned char Hair;                       // +0x04
    unsigned char Beard;                      // +0x05
    unsigned char face;                       // +0x06
};

struct updateFilters {   // 0x44 bytes; out 0x41FF
    int dmgshields;                           // +0x00  Mac. g_0x00799670, which do_filter toggles with string 0x53D. ReportSuccessfulHit reads it
    int npcspells;                            // +0x04  Mac. g_0x00799658, which do_filter toggles with string 0x539. ReportSuccessfulHit and StartCasting read it
    int pcspells;                             // +0x08  Mac. g_0x00799654, which do_filter toggles with string 0x538, through 0 to 2
    int bardsongs;                            // +0x0C  Mac. g_0x0079965c, which do_filter toggles with string 0x53B, through 0 to 3
    int server_filter;                        // +0x10
    int guild_chat;                           // +0x14  Mac. g_0x00798bf4, which do_filter toggles with string 0x525. msg_new_text reads it
    int socials;                              // +0x18  Mac. g_0x00798bf8, which do_filter toggles with string 0x527
    int group_chat;                           // +0x1C  Mac. g_0x00798bfc, which do_filter toggles with string 0x529
    int shouts;                               // +0x20  Mac. g_0x00798c00, which do_filter toggles with string 0x52B
    int auctions;                             // +0x24  Mac. g_0x00798c04, which do_filter toggles with string 0x52E
    int oocs;                                 // +0x28  Mac. g_0x00798c08, which do_filter toggles with string 0x52F
    int my_misses;                            // +0x2C  Mac. g_0x00798c0c, which do_filter toggles with string 0x531
    int other_miss;                           // +0x30  Mac. g_0x00798c10, which do_filter toggles with string 0x533
    int other_hit;                            // +0x34  Mac. g_0x00798c14, which do_filter toggles with string 0x548
    int atk_miss_me;                          // +0x38  Mac. g_0x00798c18, which do_filter toggles with string 0x535
    int criticalspells;                       // +0x3C  Mac. g_0x0079967c, which do_filter toggles with string 0x53F, through 0 to 2
    int criticalmelee;                        // +0x40  Mac. g_0x00799680, which do_filter toggles with string 0x541, through 0 to 2
};

struct sp_chksum {   // 0x808 bytes; out 0x4135, 0x4139
    int cksum;                                // +0x00
    unsigned long size;                       // +0x04
    unsigned long wordnum[256];               // +0x08
    unsigned long wordval[256];               // +0x408
};

struct msgNpcReaction {   // 0x18 bytes; in 0x4137; out 0x4137, 0x4234
    unsigned short id;                        // +0x00
    unsigned short npcid;                     // +0x02
    int reaction;                             // +0x04
    int level;                                // +0x08
    int cur_hp;                               // +0x0C  Mac's slot. No access found in our code
    int max_hp;                               // +0x10  Mac's slot. No access found in our code
    int server_type;                          // +0x14
};

struct MsgPetInfo {   // 0x5 bytes on the wire (sizeof 0x6: natural alignment pads the end); in 0x4244
    unsigned short Owner_ID;                  // +0x00
    unsigned short Pet_ID;                    // +0x02
    unsigned char flag;                       // +0x04
};

struct submit {   // 0x4C bytes; out 0x408B
    char name[64];                            // +0x00
    int race;                                 // +0x40
    int cclass;                               // +0x44
    int deity;                                // +0x48
};

struct approve {   // 0xAC bytes; in 0x408C; out 0x408C
    char handle[32];                          // +0x00  string 0x877's first value ("Player handle %1 ... name %2"); SetNameApprovalData and EQ_Guide::ApprovalHandle (+0xB4) copy it. Mac's table leaves it out
    char name[64];                            // +0x20
    int race;                                 // +0x60
    int cclass;                               // +0x64
    char sysop[64];                           // +0x68  Mac. SetNameApprovalData's third name; EQ_Guide +0xF8
    unsigned char status;                     // +0xA8
};

struct sendHdr {   // 0x74 bytes; in 0x410A
    unsigned short id;                        // +0x00
    char time[16];                            // +0x02
    char author[64];                          // +0x12
    short language;                           // +0x52  Mac. HandleWorldMessage copies its low byte into the new EQBBoard entry (+0x38)
    char subject[32];                         // +0x54
};

struct dopostMsg {   // 0x96 bytes and more; out 0x410C
    unsigned short source;                    // +0x00
    char time[16];                            // +0x02
    char author[64];                          // +0x12
    short language;                           // +0x52  Mac. EQ_Main::ProcessButton stores SkillList[DefaultLanguage], a byte
    char subject[64];                         // +0x54
    short type;                               // +0x94
    char body[1];                             // +0x96
};

struct BazaarSearchRequestPacket {   // 0x58 bytes; out 0x4211
    short BSRCommand;                         // +0x00
    unsigned short BSRTraderID;               // +0x02
    short BSRClass;                           // +0x04
    short BSRRace;                            // +0x06
    short BSRStat;                            // +0x08
    short BSRSlot;                            // +0x0A
    short BSRType;                            // +0x0C
    char BSRName[64];                         // +0x0E
    int BSRPriceL;                            // +0x50
    int BSRPriceH;                            // +0x54
};

struct bzrItemUpdateMsg {   // 0xC bytes; in 0x4212; out 0x4212
    short msg_type;                           // +0x00
    int item_id;                              // +0x04
    unsigned long ask_price;                  // +0x08
};

struct bzrItemArrayMsg {   // 0x284 bytes; in 0x4212; out 0x4212
    short msg_type;                           // +0x00
    int bzrItem[80];                          // +0x04
    unsigned long bzrPrice[80];               // +0x144
};

struct BazaarSearchResponsePacket {   // 0x14 bytes and more; in 0x4211
    short BSSmsg;                             // +0x00
    int BSSItemID;                            // +0x04
    unsigned short BSSTraderID;               // +0x08
    int BSSPrice;                             // +0x0C
    int BSSQuantity;                          // +0x10
    char BSSName[1];                          // +0x14
};

struct RaidGeneral_Struct {   // 0x88 bytes; in 0x4260, 0x425F; out 0x425F
    int action;                               // +0x00
    char player_name[64];                     // +0x04
    char leader_name[64];                     // +0x44
    unsigned int parameter;                   // +0x84
};

struct bazaarCmd {   // 0x14 bytes; in 0x4211, 0x4212; out 0x4211, 0x4212
    short type;                               // +0x00
    int a;                                    // +0x04  merchant id at type 4
    int b;                                    // +0x08  our id at type 4
    char Unknown0C[8];                        // +0x0C  unknown: no reader or writer in our code; Zeal and Mac's tables have no bazaar command, MMOBUGS has only the search request and response, and Server's 0x14-byte bazaar forms leave the same 8 bytes unknown (BazaarWelcome_Struct::Unknown012[8])
};

struct ItemViewRequest_Struct {   // 0x42 bytes; out 0x4264
    unsigned short item_id;                   // +0x00
    char item_name[64];                       // +0x02
};

struct TradeRequest_Struct {   // 0x4 bytes; in 0x40D1, 0x40E6; out 0x40D1, 0x40E6 (0x40E6 is Server's TradeRequestAck, which uses this struct too)
    unsigned short to_id;                     // +0x00
    unsigned short from_id;                   // +0x02
};

struct EntityId_Struct {   // 0x2 bytes; in 0x4200, 0x41DA; out 0x4200. 0x41DA is Server's YellForHelp, which sends the yeller's id here
    short entity_id;                          // +0x00
};

struct ClientTarget_Struct {   // 0x2 bytes; in 0x41FE; out 0x4162, 0x413B, 0x41FE (Server's Taunt handler takes it too; UseSkill sends it) 0x41FE is Server's TargetCommand (patch_Mac.conf; Handle_OP_TargetCommand reads ClientTarget_Struct): do_target sends it.
    unsigned short new_target;                // +0x00
};

struct buffTimer {   // 0x8 bytes; in 0x423D
    short abilityId;                          // +0x00
    int duration;                             // +0x04
};

struct hpManaPair {   // 0x4 bytes; in 0x417F
    short mana;                               // +0x00
    short color;                              // +0x02  StopSpellCast's second argument, read when len is 4
};

struct itemCharge {   // 0x6 bytes; in 0x4190 (Server's utils\structs\opcodes.h: MSG_EXPENDITEMCHARGE)
    short slot;                               // +0x00
    short Unknown02;                          // +0x02  unknown: ExpendItemCharge reads slot and amount and never this short; Zeal, MMOBUGS, Mac's tables and Server have no record for 0x4190
    short amount;                             // +0x04
};

struct spellSwap {   // 0x8 bytes; in 0x41CE, 0x424A; out 0x41CE, 0x424A
    int slotA;                                // +0x00
    int slotB;                                // +0x04
};

struct ZoneServerInfo_Struct {   // 0x82 bytes; in 0x8004 (Server's utils\patches\patch_Mac.conf: OP_ZoneServerInfo). Server's name and fields (eq_packet_structs.h)
    char ip[128];                             // +0x00  the zone server's address: ZoneAuthenticate connects to it
    unsigned short port;                      // +0x80  in network byte order: HandleWorldMessage and ZoneAuthenticate pass it through ntohs
};

struct rpServer {   // 0xF4 bytes; in 0x41C3
    int rp_active;                            // +0x00  Mac. WorldAuthenticate and HandleWorldMessage keep it in g_0x00763ba8 and g_0x0079975c
    int pk_active;                            // +0x04  Mac. Kept in g_0x006ec740 (our code's pk_server) and g_0x00799758; CEverQuest::Invite compares it with 4, then the players must share a deity
    int AutoIdentify;                         // +0x08
    int NameGen;                              // +0x0C
    int Gibberish;                            // +0x10
    int test_server;                          // +0x14
    int Locale;                               // +0x18  Mac's slot. No access found in our code
    int ProfanityFilter;                      // +0x1C  Mac's slot. No access found in our code
    char ServerName[64];                      // +0x20  Mac's slot. No access found in our code
    char loggingServerPassword[16];           // +0x60  Mac's slot. No access found in our code
    char loggingServerAddress[64];            // +0x70  Mac's slot. No access found in our code
    int loggingServerPort;                    // +0xB0  Mac's slot. No access found in our code
    char localizedEmailAddress[64];           // +0xB4  Mac's slot. No access found in our code
};

struct ranReturnMsg {   // 0x4C bytes; in 0x4016
    int from;                                 // +0x00  Mac. Printed by 0x43F, in this order
    int to;                                   // +0x04  Mac. The same
    int result;                               // +0x08  Mac. The same
    char name[64];                            // +0x0C
};

struct eq_exception {   // 0x5C bytes; out 0x4148
    unsigned int oldNum;                      // +0x00
    unsigned int newNum;                      // +0x04
    unsigned int msg;                         // +0x08
    long decr_msg[10];                        // +0x0C  Mac's slot. No access found in our code
    long decr_time[10];                       // +0x34  Mac's slot. No access found in our code
};

struct bindResponse {   // 0x88 bytes; in 0x412B (Server's utils\structs\opcodes.h: MSG_CREATE_GUILD; no record there). Label: the name bindResponse has no support in our code or the hints (Zeal, MMOBUGS, Mac's tables, Server); kept until one turns up
    char Unknown00[68];                       // +0x00  unknown: the handler (HandleWorldMessage's 0x412B case) never reads it; Server's utils\structs\opcodes.h names opcode 0x412B MSG_CREATE_GUILD but has no record for it; Zeal, MMOBUGS and Mac's tables name neither (the sheet's Open)
    char name[64];                            // +0x44  compared with our own name: when it is ours the handler prints nothing
    int value;                                // +0x84  nonzero (and name not ours): string 0x574; zero: string 0x575. The strings' text is not in our code
};

struct skillUpdate {   // 0x8 bytes; in 0x4189
    int skill;                                // +0x00
    int value;                                // +0x04
};

struct switchClick {   // 0x6 bytes; out 0x410F
    unsigned short id;                        // +0x00
    unsigned short itemId;                    // +0x02
    unsigned short skill;                     // +0x04
};

struct moneySplit {   // 0x10 bytes; out 0x4131
    int platinum;                             // +0x00
    int gold;                                 // +0x04
    int silver;                               // +0x08
    int copper;                               // +0x0C
};

struct randomReq {   // 0x8 bytes; out 0x41E7
    int low;                                  // +0x00
    int high;                                 // +0x04
};

struct BecomeNpcPacket {   // 0x8 bytes; out 0x418C (the sender's own struct name)
    unsigned short spawn_id;                  // +0x00
    int level;                                // +0x04  do_becomenpc stores the same value in ActorInfo->BecomeNpcLevel; 0x41 without an argument. Server: maxlevel
};

struct soundMsg {   // 0x4 bytes; in 0x4048
    unsigned short spawn_id;                  // +0x00
    short sound;                              // +0x02
};

struct particleMsg {   // 0x4 bytes; in 0x4266, 0x4267
    unsigned short spawn_id;                  // +0x00
    short spell;                              // +0x02
};

struct SpellWornOffMessage {   // 0x4 bytes; in 0x4265. PPC's name (msg_spell_worn_off__FP19SpellWornOffMessage); no hint gives its fields, so they are named from our code: msg_spell_worn_off 0x004e81ef joins them into one particle tag
    short tagHigh;                            // +0x00  the tag's high half
    short tagLow;                             // +0x02  the tag's low half
};

struct aaList {   // 0xE3 bytes; in 0x4215
    unsigned char ability[0xE3];              // +0x00
};

struct vendorItem {   // 0x84 bytes and more; in 0x403E
    char text[128];                           // +0x00
    int type;                                 // +0x80
    char item[1];                             // +0x84
};

struct petCmd {   // 0x8 bytes; out 0x4245; IssuePetCommand's own PetCmdPkt is pack(2)
    int cmd;                                  // +0x00
    short targetId;                           // +0x04
};

// The bulletin board's three requests: Server's names (eq_packet_structs.h; its MBRetrieval* handlers check these sizes), each
// typed as our senders write it (EQ_Main::ProcessButton 0x00476f70, EQ_3DView::MouseUp). The sheet had Mac's one bboardReq for
// all three (spawn_id, id, category, Unknown06); it does not fit 0x4108, which our code sends with the category byte at +2.
struct MBRetrieveMessages_Struct {   // 0x4 bytes; out 0x4108 (Server's OP_MBRetrievalRequest)
    unsigned short entityID;                  // +0x00  our spawn id
    char category;                            // +0x02  the board (EQ_Main::BoardCategory - 9); Server reads a uint16 here, our senders write this byte only
    char Unknown03;                           // +0x03  unknown: our senders never write it (Server: the high byte of its category)
};

struct MBModifyRequest_Struct {   // 0x6 bytes; out 0x4109 (Server's OP_MBRetrievalDetailRequest)
    unsigned short EntityID;                  // +0x00  our spawn id
    unsigned short id;                        // +0x02  the post (EQ_Main::BoardEntries[BoardSelectedIndex] +8)
    char category;                            // +0x04  the board (BoardCategory - 9); Server reads a uint16 here, our sender writes this byte only
    char Unknown05;                           // +0x05  unknown: our sender never writes it (Server: the high byte of its category)
};

struct MBEraseRequest_Struct {   // 0x8 bytes; out 0x410D (Server's OP_MBRetrievalEraseRequest)
    unsigned short EntityID;                  // +0x00  our spawn id
    unsigned short id;                        // +0x02  the post
    int category;                             // +0x04  the board (BoardCategory - 9), an int in our sender; Server: uint16 category, uint16 unknown
};

// Records for messages the sheet left without one ("an int at +4", "a spawn id", "two spawn ids"): named from the hints
// (Zeal, MMOBUGS, Mac, then Server), each checked against what our handler or sender does with it.

struct ApplyPoison_Struct {   // 0x8 bytes; in 0x41BA; out 0x41BA (DoPassageOfTime: the poison's inventory slot). Server's name and fields (eq_packet_structs.h)
    unsigned int inventorySlot;               // +0x00  Server's name; DoPassageOfTime sends the poison's slot here; our handler never reads it
    unsigned int success;                     // +0x04  nonzero prints string 0x3269, else 0x326A
};

struct DuelChallenge_Struct {   // 0x4 bytes; in 0x40CF; out 0x40CF, 0x415D. Server's name and fields (eq_packet_structs.h; its RequestDuel and DuelAccept handlers)
    unsigned short duel_target_id;            // +0x00  Server's name; msg_duel never reads it
    unsigned short duel_challenger_id;        // +0x02  msg_duel looks this player up, checks the ignore list and replies to it
};

struct CancelTrade_Struct {   // 0x4 bytes; in 0x40DB; out 0x40DB. Server's name and fields (mac_structs.h; its CancelTrade handler sets fromid to the sender). Out, our senders put the partner's id in fromid and ours in action
    unsigned short fromid;                    // +0x00  who cancelled: msg_cancel_trade prints string 0x5AA when it is us, else names the player with 0x5A8
    unsigned short action;                    // +0x02  Server's name; msg_cancel_trade never reads it
};

struct Inspect_Struct {   // 0x4 bytes; in 0x40B5; out 0x40B5. Server's name and fields (eq_packet_structs.h; its InspectRequest handler forwards it to TargetID)
    unsigned short TargetID;                  // +0x00  the player inspected (Server forwards the request to it); msg_req_inspect never reads it
    unsigned short PlayerID;                  // +0x02  who asks: msg_req_inspect answers this player with an inspect record
};

struct ExpUpdate_Struct {   // 0x4 bytes; in 0x4199. Server's name and field (eq_packet_structs.h; Server sends OP_ExpUpdate with it)
    unsigned int exp;                         // +0x00  msg_expup 0x004e4458 stores it in EQ_PC::Experience
};

struct ClientDiscipline_Struct {   // 0x4 bytes; in 0x41F2; out 0x41E6 (do_discipline: the discipline to use, 0 to ask for the reuse timer; Server's Handle_OP_Discipline). Server's name (eq_packet_structs.h; Server sends OP_DisciplineChange with it)
    int disc_id;                              // +0x00  msg_discipline_change 0x004e3bc1 stores all 4 bytes in ActorInfo->ActiveDiscipline; Server types it as a byte followed by unknown3[3], which it leaves 0
};

struct ExpansionInfo_Struct {   // 0x4 bytes; in 0x41D8. Server's name and field (eq_packet_structs.h)
    unsigned int Expansions;                  // +0x00  msg_expansion_info 0x004e3be1 reads only its low byte: five bits, each into its own flag
};

struct BindWound_Struct {   // 0x4 bytes; in 0x4093; out 0x4093. Server's name and fields (eq_packet_structs.h; its Bind_Wound handler reads to). Server types type as a byte and a pad byte (void_); our handler reads 16 bits
    unsigned short to;                        // +0x00  the player bandaged: UseSkill sends its target's spawn id; our handler never reads it
    short type;                               // +0x02  Server's values, which our handler matches: 0 or 1 complete (string 0x598), 3 ACK (the bandage counters drop), 4 died (0x599), 5 left (0x59A), 6 they moved (0x59B), 7 you moved (0x59C); any but 0 and 3 also clears the tracking target and calls ChangeStance(0x64). UseSkill sends 0
};

struct GMTrainEnd_Struct {   // 0x4 bytes; out 0x409D. Server's name and fields (eq_packet_structs.h; its GMEndTraining handler)
    short npcid;                              // +0x00  the guildmaster: CTrainWnd::Deactivate and LeaveGuildMaster send g_pGMSpawn's spawn id
    short playerid;                           // +0x02  our spawn id
};

struct SpawnPair {   // 0x4 bytes; out 0x415E (Mac MSG_DUEL_END). Label: no record for it in Mac, Zeal, MMOBUGS or Server; the name and fields are our code's (ReportDeath; HandleWorldMessage uses it too)
    unsigned short dead;                      // +0x00  the duel opponent who died
    unsigned short killer;                    // +0x02  our spawn id: sent when we killed them
};

struct BugReport_Struct {   // 0xD0C bytes; out 0x40B3 (Mac MSG_SUBMIT_BUG). Server's name and fields (eq_packet_structs.h), with our code's where Server has none
    char category_name[64];                   // +0x000
    char reporter_name[64];                   // +0x040
    char unused_0128[32];                     // +0x080  Server's name; our code clears its first byte
    float pos_x;                              // +0x0A0  the wire x: our code puts PlayerY's bits here
    float pos_y;                              // +0x0A4  PlayerX
    float pos_z;                              // +0x0A8  PlayerZ
    float heading;                            // +0x0AC  our code sends 0
    int minutes_played;                       // +0x0B0  our code: EQ_PC::MinutesPlayed (Server: the start of its unknown176[16])
    char Unknown0B4[8];                       // +0x0B4  unknown: our code never writes it; Server leaves it in unknown176, and Zeal, MMOBUGS and Mac's tables have no bug report record
    int target_id;                            // +0x0BC  our code: CBugReportWnd::SpawnId when TargetButton is checked (Server: the end of unknown176)
    char target_name[64];                     // +0x0C0
    int optional_info_mask;                   // +0x100  Server's name; bits from CBugReportWnd's check boxes: 1 DupButton, 2 CrashButton, 4 TargetButton, 8 FlagsButton
    char text1[0x402];                        // +0x104  our code's name; it clears only the first byte (Server: unknown256[2052] covers text1 and text2)
    char text2[0x402];                        // +0x506
    char bug_report[0x404];                   // +0x908  Server: bug_report[1024] and unknown3336; our code copies up to 0x402 bytes and ends the text at 0x401
};

struct Feedback_Struct {   // 0x46B bytes; out 0x413C (Mac MSG_SUBMIT_FEEDBACK); the old UI's 0x40B3 (EQ_Main::SubmitBugOrFeedback) sends the same 0x46B bytes. Server's name and fields (eq_packet_structs.h: name, unknown[43], message), its unknown split where our code writes
    char name[64];                            // +0x00
    char Unknown040[32];                      // +0x40  unknown: our code only writes "" here (CFeedbackWnd::WndNotification, EQ_Main::draw); Server leaves +0x40 .. +0x6A as unknown[43]; Zeal, MMOBUGS and the sheet (Mac's tables) have no feedback record
    char Unknown060[5];                       // +0x60  unknown: our code only writes "" here
    char Unknown065[4];                       // +0x65  unknown: our code only writes "" here
    char canDuplicate;                        // +0x69  named from our code: the old UI's bug form draws it as "can" / "cannot" "duplicate" (EQ_Main::draw 0x00454aa1) and EQ_Main::ProcessButton 0x00476f70 toggles it; the new UI's CFeedbackWnd::WndNotification 0x0041adec clears it
    char isCrash;                             // +0x6A  named from our code: drawn as "crash" / "non-crash" there, toggled the same way
    char message[1024];                       // +0x6B
};

struct GMEmoteZone_Struct {   // 0x200 bytes; out 0x41E3. Server's name and field (eq_packet_structs.h; patch_Mac.conf OP_GMEmoteZone, /emotezone)
    char text[512];                           // +0x000  do_emotezone copies the emote here and ends it at +0x1FF
};

struct Shielding_Struct {   // 0x2 bytes; out 0x424B. Server's name and field (eq_packet_structs.h; patch_Mac.conf OP_Shielding, Handle_OP_Shielding)
    unsigned short target_id;                 // +0x00  do_shield sends the spawn id of the player shielded
};

struct DeleteSpawn_Struct {   // 0x2 bytes; in 0x4029; out 0x4029. Server's name and field (eq_packet_structs.h; patch_Mac.conf OP_DeleteSpawn)
    unsigned short spawn_id;                  // +0x00  in: the spawn CEverQuest::HandleWorldMessage 0x004e829f removes; out: CEverQuest::DoMainLoop 0x0053df6e and CEverQuest::MoveToZone_2 0x005460b5 send our own spawn id
};

struct NameApprovalReply_Struct {   // 0x1 byte; in 0x408B. Server's name and field (eq_packet_structs.h; patch_Mac.conf OP_ApproveName)
    unsigned char approval;                   // +0x00  passed to CCharacterCreation::HandleNameApprovalResponse
};

struct Stun_Struct {   // 0x4 bytes; in 0x415B. Server's name and field (eq_packet_structs.h; patch_Mac.conf OP_Stun)
    unsigned int duration;                    // +0x00  passed to EQ_Character::StunMe
};

struct ManaUpdate_Struct {   // 0x4 bytes; in 0x4219. Server's name and fields (eq_packet_structs.h; patch_Mac.conf OP_ManaUpdate)
    unsigned short spawn_id;                  // +0x00  Server's name; HandleWorldMessage never reads it
    unsigned short cur_mana;                  // +0x02  stored in EQ_Character::Mana
};

struct RaidAddMember_Struct {   // 0x90 bytes; in 0x4260 (action 0: a member joins). Server's name and fields (eq_packet_structs.h)
    RaidGeneral_Struct raidGen;               // +0x00  leader_name: the member; parameter: the group number (Server: group - 1, 0xFFFFFFFF none)
    unsigned char _class;                     // +0x88  CRaid::AddRaidMember: the class (KunarkClass, ClassValue)
    unsigned char level;                      // +0x89  the level (PlayerLevel text, TotalLevels)
    bool isGroupLeader;                       // +0x8A  stored in the member's IsGroupLeader
    unsigned char flags[5];                   // +0x8B  Server's name ("no idea if these are needed"); our code never reads them
};

struct RaidCreate_Struct {   // 0x48 bytes; in 0x4260 (action 8: we lead the raid). Server's name and fields (eq_packet_structs.h)
    unsigned int action;                      // +0x00  8
    char leader_name[64];                     // +0x04  Server's name; CRaid::RaidCreated 0x0049d628 does not read it (it uses our own name)
    unsigned int leader_id;                   // +0x44  Server's name; CRaid::RaidCreated 0x0049d628 stores it in CRaid::Id
};

// Records built from EQMisc.h's netphysicsinfo and tp_coords: defined where EQMisc.h was included first. They stay out of
// EQMisc.h itself because any type added there changed the code of other files that include it (CEverQuest::CEverQuest
// came out one byte shorter, measured).
#ifdef EQMISC_H
struct tpList {   // 0x4 bytes and more; in 0x40B4, the zone points message (Server's SendZonepoints; the sheet's record. Mac's tp_msg: num_coords, then tp[0x80])
    short count;                              // +0x00  msg_teleport_index refuses 0 and below, and 0x80 and up
    short pad;                                // +0x02  unread
    tp_coords points[1];                      // +0x04  count of them, copied to teleport_table
};

#pragma pack(push, 1)
struct positionUpdate {   // 0xF bytes; in 0x40F3; out 0x40F3 (Server's ClientUpdate). A spawn's position
    unsigned short spawn_id;                  // +0x00  ProcessUpdateStats, DoMainLoop
    netphysicsinfo physics;                   // +0x02  unpack_physics / pack_physics; 0x42 in accel and rate_h and 0x12345678 in velocities mark a repeat
};
#pragma pack(pop)

struct positionList {   // 0x4 bytes and more; in 0x409F (Server's MobUpdate). Positions of several spawns
    unsigned int count;                       // +0x00  raised to the room in the message
    positionUpdate updates[1];                // +0x04  0xF bytes each
};
#endif // EQMISC_H

#endif // PACKETS_H
