// CEverQuest.h -- shared class header.
// Members: the functions every typed call reaches with a CEverQuest object in ecx (the instance pointer 0x00809478
// or a known member's this). Names: eqmac where the label matches, else the
// definer's own name, else the label without the class prefix. Signatures: the definer's (it is byte-identical).
// Data members: the fields our code reads. Vtable 0x005e8d74 (7 slots): declared at the class head.
#ifndef CEVERQUEST_H
#define CEVERQUEST_H
#define g_pEverQuest g_0x00809478   // 0x00809478  the one CEverQuest: ExecuteEverQuest 0x00559f7a news it

struct _EQSuccessfulHit;   // ReportSuccessfulHit's packet (defined in its definer, 0x005297d2)
struct Death_Struct;       // ReportDeath's message 0x404A (Packets.h)
struct connection_t;       // HandleWorldMessage's connection (eqmac connection_t*)
class EQPlayer;            // ClickedPlayer's result (MMOBUGS EQPlayer* CEverQuest::ClickedPlayer)
class ChannelServerApi;    // ChatServerApi (ChannelServerApi.h)
class EQSwitch;            // ClickedSwitch's result
struct HWND__;             // hWnd

struct Petition {   // 0xB8 bytes: message 0x400F's record (Mac's petitionQstatus; its only definition) and one entry of CEverQuest::Petitions (msg_pq_update fills them; CPetitionQWnd lists them)
    int  Id;                     // +0x00  -1 means empty: the ctor and msg_pq_update; msg_pq_update matches on it
    int  Priority;               // +0x04  msg_pq_update sorts highest first
    int  Status;                 // +0x08  msg_pq_update drops the record when it is -1 or 1
    int  time_in;                // +0x0C  Mac's name (petitionQstatus); msg_pq_update copies it to last_checkin_time when that is 0
    char UserName[0x20];         // +0x10  whose petition it is: msg_pq_update fills in "Unknown User" when it is empty; EQ_Guide runs Who("all <it>"), CPetitionQWnd runs Who("<string 0x3395> <it>"); CPetitionQWnd lists it and matches the selection on it
    char dest_pc[0x40];          // +0x30  Mac's name (petitionQstatus); the ctor clears it as a string; no other access found
    int  num_active;             // +0x70  Mac's name (petitionQstatus); msg_pq_update copies it to CEverQuest::num_active
    char Subject[0x40];          // +0x74  CPetitionQWnd lists it
    int  last_checkin_time;      // +0xB4  Mac's name (petitionQstatus); msg_pq_update's second sort key (lowest first), defaulting from time_in
};

// Packed to 4 (measured): NotifyTime is an __int64 at +0x290 with the vptr at +0x0 and ChatServerName at +0x4. Under the default
// 8-byte packing the compiler pads after the vptr and again before NotifyTime, so every field moves 4 or 8 bytes (CharArmorMaterials to
// +0x39140 instead of +0x39138).
#pragma pack(push, 4)
class CEverQuest {   // vtable 0x005e8d74 (7 slots, declared at the class head)
public:
    // vtable 0x005e8d74, 7 slots (0x005264cf, 0x00528318).
    // Names: Mac's and PPC's (ChannelServerHandler's callbacks), else the source's address placeholder.
    virtual void CshOnLoginConfirm(int);                                                // slot 0: 0x00528312 (empty, ret 4)
    virtual void CshOnMessage(char*, char*, int, char*, bool);                    // slot 1: 0x00524b2c (Mac CEverQuest::CshOnMessage)
    virtual void CshOnPacket(int, int, int, int, int, int);                       // slot 2: 0x00528315 (empty, ret 0x18)
    virtual void CshOnPlayerEntering(char*, int, char*);                          // slot 3: 0x00524b00
    virtual void CshOnPlayerLeaving(char*, int, char*);                           // slot 4: 0x00524b16
    virtual void CshOnChannelListChange();                                             // slot 5: 0x0043777e (eqgame's shared empty function, folded)
    virtual void CshOnBuddyStatusChange(int, int);                                           // slot 6: 0x004d0c0e (eqgame's shared ret 8, folded)
    void ChatServerGiveTime();                                                     // 0x00524885
    void ChatServerNotificationFlush();                                            // 0x00524a34
    void ChatServerConnect(char*, int, char*, char*);                              // 0x00524cae
    void ChatServerMessage(char*);                                                 // 0x00524de9
    void ChatServerDisconnect();                                                   // 0x00524e0e
    int IsValidKeyMap(int);                                                        // 0x00524e4c
    void ResetVisionRGBs();                                                        // 0x00526333
    float GetMaxLightRadius();                                                     // 0x005263a1
    void LoadStringTables();                                                       // 0x005263c5
    CEverQuest(HWND__*);                                                               // 0x005264cf
    ~CEverQuest();                                                                 // 0x00528318
    int ProcessMBox();                                                             // 0x0052864f
    void SetAutoFlags();                                                           // 0x00528b1e
    void SetOverlaysRedraw(int);                                                   // 0x00528b83
    void LeaveGuildMaster();                                                       // 0x00528b99
    void LeaveBankMode(bool);                                                       // 0x00528c88
    void ReportDeath(Death_Struct*);                                             // 0x00528e16
    void ReportSuccessfulHit(_EQSuccessfulHit*, unsigned char, short);             // 0x005297d2
    int GetCombatSound(EQPlayer* attacker, EQPlayer* defender);                               // 0x0052af58: the sound ReportSuccessfulHit 0x005297d2 plays for a defended hit (0x84; 0x78 when both hold item type 2; at random 0x7d when the defender's secondary is type 3); PPC's name (Mac has no such member)
    void refreshVial();                                                            // 0x0052afb0
    void LocalDeath(Death_Struct*, unsigned char);                                                    // 0x0052afd1
    void PrepareLocalPCForRepop();                                                 // 0x0052b067
    void SavePCForce(int);                                                         // 0x0052b089
    void StartCasting(void*);                                                      // 0x0052cbe7
    char* GetClassDesc(short);                                                       // 0x0052d5f1
    char* GetItemClassDesc(short);                                                   // 0x0052d7f2
    char* GetBodyTypeDesc(short);                                                    // 0x0052d856
    char* GetLangDesc(short);                                                        // 0x0052d997
    char* GetRaceDesc(short);                                                       // 0x0052db3a
    char* GetDeityDesc(short);                                                        // 0x0052ea51
    char* GetTitleDesc(short, int, unsigned char);                                   // 0x0052eb69
    void GuildInvite(char*, char*);                                                // 0x0052edc0
    void GuildRemove(char*);                                                       // 0x0052f075
    void GuildStatus(char*);                                                       // 0x0052f36b
    void GuildLeader(char*);                                                       // 0x0052f49e
    void GuildSay(char*);                                                          // 0x0052f572
    void Who(char*);                                                               // 0x0052f614
    char* GetInnateDesc(short);                                                      // 0x00530118
    void Invite();                                                                 // 0x005302c1
    void AcceptGroupInvite();                                                      // 0x0053069c
    void Disband();                                                                // 0x00530829
    void GuildWar(char*, int);                                                     // 0x00530a45
    void GuildPeace(char*);                                                        // 0x00530b05
    void Sit();                                                                    // 0x00530bd1
    void Camp();                                                                   // 0x00530c7b
    void DropHeldItemOnGround(int);                                                // 0x00530d7e
    int MoveMoney(int, int, int, int, int, bool);                                  // 0x00530fd3
    void DropHeldMoneyOnGround(int);                                               // 0x005313b3
    void LMouseUp(short, short);                                                   // 0x00531614
    void LeftClickedOnPlayer(EQPlayer*);                                                 // 0x0053271e
    void DropItemOrMoneyOnPlayer(EQPlayer*);                                             // 0x005327d8
    void RightClickedOnPlayer(EQPlayer*);                                                // 0x00532949
    void send_social(short, char*, char*);                                         // 0x00532ddd
    short IHaveTicket(char*);                                                      // 0x00535ec3
    void SavePC(int, int, unsigned char);                                          // 0x00535eca
    void send_tell(char*, char*);                                                  // 0x005367fb
    void saveOptions();                                                            // 0x0053698a
    void saveOptions2();                                                           // 0x00536b25
    void UpdateChatIndex(int);                                                     // 0x00536bae
    void send_update_filters();                                                    // 0x00536c36
    void DoSplit(char*);                                                           // 0x00537476
    int BeingIgnored(char*);                                                       // 0x0053767e
    void ToggleAutoSplit();                                                        // 0x005376af
    void procMouse(int);                                                           // 0x00537707
    char* StripShipName(char*, char*);                                               // 0x00537acf
    char* trimName(char*);                                                         // 0x00537d39
    void CancelSneakHide();                                                        // 0x00537dc9
    char* stripName(char*);                                                // 0x00537e4b
    void dsp_chat_input();                                                         // 0x00537f34
    void clr_chat_input();                                                         // 0x00537f6c
    void dsp_chat(const char*, short, bool);                                              // 0x00537f99
    void dsp_chat(const char*);                                                          // 0x005380fd
    void DoPercentConvert(char*, char);                                            // 0x00538110
    void Emote();                                                                  // 0x00538428
    void send_chat();                                                              // 0x0053859a
    void reqChannel();                                                             // 0x0053874a
    int GetCurrentLanguage();                                                      // 0x005389d3
    void SendNewText(short, char*, char*);                                         // 0x00538a4f
    void DisplayScreen(char*);                                                     // 0x00538ce6
    int IsValidName(char*);                                                        // 0x00538f1c
    void DoCharacterCreation();                                                    // 0x0053901e
    void DoNewCharacterCreation();                                                 // 0x0053ae99
    void RemoveCharacterOptionFile(char*);                                         // 0x0053b149
    void DoCharacterDeletion();                                                    // 0x0053b21b
    void SetDefaultGameValues();                                                   // 0x0053b28f
    void SetPlayerAppearanceFromPInfo(EQPlayer*, int, bool);                             // 0x0053b7dc
    int DoLogin(int, int);                                                         // 0x0053c664
    void SetupCharSelectCamera();                                                  // 0x0053c7cd
    void CreateIniFilenames();                                                     // 0x0053c821
    void StartNetworkGame(int, int, char*);                                        // 0x0053cad1
    void GetZoneInfoFromNetwork(char*);                                            // 0x0053d026
    void EnterZone(HWND__*);                                                       // 0x0053d2c4
    void Surname(char*);                                                           // 0x0053d8de
    void Kill(char*, char*);                                                       // 0x0053d9bb
    void UpdateMyAppearance();                                                     // 0x0053dabf
    void RequestUnknownGuilds();                                                   // 0x0053dc11
    unsigned char IFoundMyVehicle();                                               // 0x0053dcc5
    void ProcessLocalPCIni(int);                                                   // 0x0053dd81
    void DoMainLoop(HWND__*);                                                      // 0x0053df6e
    void ProcessControls();                                                        // 0x0053f337
    int TypingMode();                                                              // 0x0054042d
    void doInspect(EQPlayer*);                                                           // 0x0054390e
    void SendLightInfo(EQPlayer*, unsigned char);                                        // 0x005439c2
    void SetTimedFog(int);                                                         // 0x00543a14
    void ProcessGameLoop(int, int);                                                // 0x00543cb9
    void DoLoadScreen(short);                                                      // 0x0054498e
    void InitOverlays();                                                           // 0x00544b75
    void DelOverlays();                                                            // 0x00545243
    void DrawOverlays();                                                           // 0x0054556f
    void CreateInitialActors();                                                    // 0x0054558e
    void InterpretCmd(EQPlayer*, char*);                                                 // 0x0054572f
    char* GrabFirstWord(char*, char*);                                             // 0x00545aae
    char* GrabFirstWord2(char*, char*, int);                                       // 0x00545b0f
    int CopyFirstWord(char*, char*);                                               // 0x00545b7d
    void ApplyPoison(unsigned long);                                               // 0x00545c08
    void DeacSpellScreen();                                                        // 0x00545caf
    void reportBug(int);                                                           // 0x00545dec
    int IsZoneAvailable(char*, int, int);                                          // 0x00545e59
    void MoveToZone(int, char*, int, int);                                         // 0x00546081
    void MoveToZone_2(char*, char*, int, int);                                     // 0x005460b5 (Mac, PPC: the second MoveToZone; kept, measured: as an overload CDisplay::MovePlayer 0x00504765 compiles 8 bytes longer, and MainThread 0x005589d1's and EventThread 0x00558d39's scope tables renumber)
    void MouseMove(short, short);                                                  // 0x005464b6
    void LMouseDown(short, short);                                                 // 0x005465aa
    void RMouseDown(short, short);                                                 // 0x0054699d
    void RMouseUp(short, short);                                                   // 0x00546b71
    void HandleMouseWheelZoom(int);                                                // 0x00546f3f
    EQSwitch* ClickedSwitch(short, short);                                         // 0x00547034 the switch clicked, or 0
    int ClickedObject(short, short);                                               // 0x0054714e
    EQPlayer* ClickedPlayer(short, short);                                            // 0x00547182
    void FreeSwitches();                                                           // 0x00547286
    void LoadSwitchesNonAvatar(int);                                               // 0x005472a3
    void IssuePetCommand(int, short);                                              // 0x00547749
    int LootCorpse(EQPlayer*, int);                                                   // 0x00547808
    void loadSoundsGame();                                                         // 0x00548110
    int GetSingleMessage(unsigned int, int);                                       // 0x00548141
    void saveCustom();                                                             // 0x00548348
    void loadCustomFromINI(char*);                                                 // 0x0054870d
    void loadCustom();                                                             // 0x00548a59
    void initCustom();                                                             // 0x00548faf
    // wave 2: eqmac-attested members that read this / are member-form definers; callers' ecx untyped
    int msgStartIcon(void*);                                                       // 0x004e0a6d
    int msgStartInotes(void*);                                                     // 0x004e0d29
    int msgStartIeq(void*);                                                        // 0x004e10bf (Mac CEverQuest::msgStartIeq)
    int HandleCompressedItems(short*, int);                                        // 0x004e14cc
    bool HandleWorldMessage(connection_t*, unsigned int, char*, unsigned int);     // 0x004e829f
    void ChatServerNotificationAdd(char, char*, char*, int);                       // 0x0052498e
    void Consider(EQPlayer*, void*);                                                      // 0x0052d594
    void GuildDelete();                                                            // 0x0052f29f
    void InviteOk(char*);                                                          // 0x005301ea
    void doUnInvite(char*);                                                        // 0x0053020f
    void doInvite(unsigned int, char*);                                            // 0x005304e5
    void send_petition();                                                          // 0x0053685c
    void send_private();                                                           // 0x005368d9
    void loadOptions();                                                            // 0x00536ce0
    void send_broadcast();                                                         // 0x005384f1
    void send_gsay();                                                              // 0x00538684
    void send_shout();                                                             // 0x00538763
    void send_auction();                                                           // 0x0053881e
    void send_ooc();                                                               // 0x005388e5
    void DoCharacterSelection();                                                   // 0x0053b9cf
    void DoLoadScreenProgressBar(int, const char*, ...);                           // 0x0054494f
    void GetSndDriver();                                                           // 0x0054570c
    void WhatTimeIsIt();                                                           // 0x005471ae

    // data: size 0x399B8 from ExecuteEverQuest 0x00559f7a's `new CEverQuest(hwnd)`; the vptr at +0x0 is the compiler's. Zeal GameClass, MMOBUGS _EVERQUEST.
    char  ChatServerName[0x80];             // +0x00004  ChatServerConnect compares and copies its server argument; MMOBUGS ChatServerName
    int   ChatServerPort;                   // +0x00084  ChatServerConnect compares and stores its port argument
    char  ChatUserName[0x100];              // +0x00088  ChatServerConnect copies its user argument (MMOBUGS has ChannelPlayerName[0x90] here)
    char  ChatMailKey[0x100];               // +0x00188  ChatServerConnect copies its fourth argument, world message 0x8009's mail key, which ChannelServerApi sends at login
    ChannelServerApi* ChatServerApi;        // +0x00288  ChatServerConnect makes it; ChatServerGiveTime calls GiveTime and GetStatus; Zeal ChannelServerApi
    unsigned char JoinedChannel;            // +0x0028C  ChatServerConnect clears it; ChatServerGiveTime sends the join once, then sets it; MMOBUGS bJoinedChannel
    char  Unknown0028D[0x3];                // +0x0028D  no access found
    __int64 NotifyTime;                     // +0x00290  ChatServerNotificationAdd stores the clock; ChatServerGiveTime flushes once it is old enough
    char  NotifyType;                       // +0x00298  ChatServerNotificationAdd; ChatServerNotificationFlush picks its text on it
    char  NotifyName[0x100];                // +0x00299  ChatServerNotificationAdd copies the sender
    char  NotifyMessages[10][48];           // +0x00399  ChatServerNotificationAdd; the ctor clears 0x1E0
    char  Unknown00579[0x3];                // +0x00579  no access found
    int   NotifyChannels[10];               // +0x0057C  ChatServerNotificationAdd; the ctor clears 0x28
    int   NotifyCount;                      // +0x005A4  ChatServerNotificationFlush loops to it and clears it; Add flushes only above 10, so at 10 it writes one past (eqgame's own behaviour)
    int   AbortRequested;                   // +0x005A8  stored 1 with an error at startup and on every disconnect path; ProcessGameLoop leaves its loops while it is 1; WorldAuthenticate 0x0054c9ac stores 2 on world message 0x41ED after closing the connection, and DoLogin turns that 2 into 1 and returns -2 instead of -1
    int   GameState;                        // +0x005AC  the ctor stores 6; ProcessGameLoop runs until 0xFF; 1 character select, 2 character creation, 3 enter world, 5 in game, 0xFD logging in; also stored: 0 (ProcessGameLoop), 4 (GetZoneInfoFromNetwork), 7 (DoMainLoop); Zeal game_state
    char  Unknown005B0[0x44];               // +0x005B0  no access found
    Petition Petitions[0x200];              // +0x005F4  the ctor loops 0x200 times; msg_pq_update fills and sorts them
    int   num_active;                       // +0x175F4  Mac's petitionQstatus.num_active: msg_pq_update copies the packet's +0x70 here; CPetitionQWnd and EQ_Guide print it as a number
    int   PetitionCount;                    // +0x175F8  msg_pq_update recounts it
    char  InputBuffer[0x840];               // +0x175FC  the chat input line: Emote and the send_ functions read it; ExecuteCmd; clr_chat_input 0x00537f6c clears it
    int   NameBufferIndex;                  // +0x17E3C  trimName and stripName step it modulo 64
    unsigned char TextIORedrawPending;      // +0x17E40  ExecuteCmd and UpdateChatIndex 0x00536bae set it; RealRender_World clears it and sets EQ_TextIO::NeedsRedraw
    char  NameBuffers[64][0x840];           // +0x17E41  the ring of results trimName and stripName return
    char  Unknown38E41[0x3];                // +0x38E41  no access found
    int   Unknown38E44;                     // +0x38E44  DoCharacterCreation and DoMainLoop store 1, DoCharacterSelection stores 0; no reader found
    int   Unknown38E48;                     // +0x38E48  stored 1 on the same paths as AbortRequested, and by DoCharacterSelection once the character exists; no reader found
    short FogRed;                           // +0x38E4C  SetTimedFog; SetAmbientLight
    short FogGreen;                         // +0x38E4E  SetAmbientLight
    short FogBlue;                          // +0x38E50  SetAmbientLight
    char  Unknown38E52[0x2];                // +0x38E52  no access found
    char  CharNames[10][0x40];              // +0x38E54  the character select list: the ctor clears 10; the CCharacterSelect functions index it by slot (the UI uses 8)
    unsigned char CharLevels[10];           // +0x390D4  SelectCharacter stores it in EQPlayer::Level
    unsigned char CharClasses[10];          // +0x390DE  SelectCharacter stores it in EQPlayer::Class; SwitchModel's class argument
    unsigned short CharRaces[10];           // +0x390E8  SwitchModel's race argument
    int   CharZoneIds[10];                  // +0x390FC  SelectCharacter stores it in EQPlayer::ZoneId; EQ_CharSelS::draw
    unsigned char CharGenders[10];          // +0x39124  SwitchModel's gender argument
    unsigned char CharFaces[10];            // +0x3912E  SetPlayerAppearanceFromPInfo passes it to SwapFace
    int   CharArmorMaterials[10][9];        // +0x39138  SetPlayerAppearanceFromPInfo walks 9 per character and passes each to HandleMaterialEx
    unsigned long CharArmorColors[10][9];   // +0x392A0  the same loop reads it as the colour
    short CharDeities[10];                  // +0x39408  SelectCharacter stores it in EQPlayer::Deity
    int   CharPrimaryModels[10];            // +0x3941C  SetPlayerAppearanceFromPInfo formats it and calls UpdateItemSlot with slot 7
    int   CharSecondaryModels[10];          // +0x39444  the same, slot 8
    unsigned char CharHairColors[10];       // +0x3946C  SetPlayerAppearanceFromPInfo stores it in EQPlayer::HairColor
    unsigned char CharBeardColors[10];      // +0x39476  in EQPlayer::BeardColor
    unsigned char CharEyeColors1[10];       // +0x39480  in EQPlayer::EyeColor1
    unsigned char CharEyeColors2[10];       // +0x3948A  in EQPlayer::EyeColor2
    unsigned char CharHairStyles[10];       // +0x39494  in EQPlayer::HairStyle
    unsigned char CharBeardStyles[10];      // +0x3949E  in EQPlayer::BeardStyle
    unsigned char IniFilenamesReady;        // +0x394A8  CreateIniFilenames sets it; GetUIIniFilename and GetCustomIniFilename return 0 until then
    unsigned char LogFilenameReady;         // +0x394A9  CreateIniFilenames sets 1; eqlog returns while it is 0
    char  UIIniFilename[0x200];             // +0x394AA  CreateIniFilenames; GetUIIniFilename returns it
    char  CustomIniFilename[0x200];         // +0x396AA  CreateIniFilenames; GetCustomIniFilename returns it
    char  LogFilename[0x100];               // +0x398AA  the ctor copies a default; CreateIniFilenames; eqlog opens it
    unsigned char NewUIReady;               // +0x399AA  CDisplay::InitNewUI 0x004a5866 sets 1; InitGameUI 0x004a60b5 tests it
    char  Unknown399AB[0x1];                // +0x399AB  no access found
    HWND__* hWnd;                           // +0x399AC  the ctor stores its hwnd argument; HandleWorldMessage passes it to MessageBoxA and DestroyWindow
    char  Unknown399B0[0x8];                // +0x399B0  no access found
};   // 0x399B8 bytes
#pragma pack(pop)

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CEverQuest* g_0x00809478;   // g_pEverQuest

#endif // CEVERQUEST_H
