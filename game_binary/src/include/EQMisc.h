// EQMisc.h -- module header of EQMisc.cpp (one header per module; folder functions/EQMisc/).
// eqgame.exe links the EQMisc.cpp object at 0x004ef2aa-0x0050253f (objects link in source-file-name order:
// EQItemList ends at 0x004eef09, EQMissile starts at 0x00502540); Mac / PPC name the file EQMisc.cpp.
// One declaration per free function, its definer's symbol; real names where settled (class work).
// Every line added here is tested against every file that includes this header: a declaration can change an
// includer's bytes (measured: CDisplay::MovePlayer 0x00504765 follows c2's internal numbering history,
// which every declaration in every header it includes feeds -- one 4-parameter declaration here or in StringTable.h
// gives +8 B, a 1-parameter one nothing). Struct definitions count too (measured, with the records at the end of
// this header): one to three more made MovePlayer 3463 bytes, not 3455, and four to six did not; a #define or a forward
// declaration changes nothing.
#ifndef EQMISC_H
#define EQMISC_H

int EqGetTime();   // 0x004f35e0 (Mac EqGetTime(); int from eqgame: a bare jmp, and with __int64 three callers change)
__int64 EqGetTime64();   // 0x004f35c7 (the 64-bit EqGetTime 0x004f35e0; called only by it; __int64 from eqgame)

int RandNbr();   // 0x004f3662 (Mac / PPC: RandNbr())

class EQ_PC;   // parameter type of setskill (Mac / PPC)
int setskill(EQ_PC*, unsigned char, short);   // 0x004f08ed (Mac / PPC: setskill(EQ_PC*, unsigned char, short))

class EQ_Item;
int IsStackable(EQ_Item*) throw();   // 0x004f0bd4 (our name; ours was CanDropItem; Mac / PPC: Combine(EQ_Item*), noted in the definer; throw(): its EH caller AutoGenInventory 0x004f15cb saw a C declaration)

int is_number(char*);   // 0x004f3739 (Mac / PPC: is_number(char*))

class EQ_Item;   // parameter type of CanDrop (Mac / PPC)
int CanDrop(EQ_Item*, int);   // 0x004ef773 (Mac / PPC: CanDrop(EQ_Item*, int))

class EQPlayer;       // parameter types of DoMissileHit (Mac / PPC)
class EQ_Equipment;
int DoMissileHit(EQPlayer*, EQPlayer*, EQ_Equipment*, unsigned char);   // 0x004f3228 (Mac / PPC: DoMissileHit(EQPlayer*, EQPlayer*, EQ_Equipment*, unsigned char))

int CtPixelWidth(char*);   // 0x004ef45a (Mac / PPC: CtPixelWidth(char*))

int CtPixelWidth12(const char*);   // 0x004ef488 (Mac / PPC: CtPixelWidth12(char const*))

void UpdateLight(EQ_PC*);   // 0x004f0c7b (Mac / PPC: UpdateLight(EQ_PC*))

class EQ_Character;
void token_string_to_client(EQ_Character*, int, int, short);   // 0x004ef3bd (Mac / PPC: token_string_to_client(EQ_Character*, int, int, short))

unsigned char DoesFileExist(const char*);   // 0x004f2aa1 (Mac / PPC: DoesFileExist(char const*))

void strncpy_terminated(char*, char*, int);   // 0x004ef43b (our name; Mac / PPC: steve_strncpy(char*, char*, int), a person's name, and ours until then)

int allowslashcommand();   // 0x004f3cbb (Mac / PPC: allowslashcommand())

int number_percent();   // 0x004f36a8 (Mac / PPC: number_percent())

float get_bearing(float, float, float, float);   // 0x004f3777 (Mac / PPC: get_bearing(float, float, float, float))

int CanItemEquipInSlot(EQ_PC*, long, short, EQ_Item*);   // 0x004f0db4 (Mac / PPC: CheckLoc(EQ_PC*, long, short, EQ_Item*), noted in the definer; ours kept)

// build_token_string_PARAM -- C linkage: one-time exception to the linkage rule. eqgame.exe compiled
// CRaid::CreateInviteRaid 0x0049dd01's call against a VARIADIC declaration of it (c2trace: the call node carries the
// variadic flag; its cleanup is committed before the call) and 54 other call sites against this fixed one (their
// cleanups merge with the call before). Two declarations reach one function only with C linkage, so it has C
// linkage here; CreateInviteRaid keeps its own variadic declaration and does not include this header.
extern "C" char* build_token_string_PARAM(char*, int, char*, char*, char*, char*, char*, char*, char*, char*, char*);   // 0x004ef2d8 (Mac / PPC: build_token_string_PARAM(char*, int, char*, char*, char*, char*, char*, char*, char*, char*, char*))

void do_rain(EQPlayer*, char*);   // 0x004fabac (Mac / PPC: do_rain(EQPlayer*, char*); eqgame tests the first parameter as 4 bytes and every caller passes 0)
void do_snow(EQPlayer*, char*);   // 0x004faf6c (Mac / PPC: do_snow(EQPlayer*, char*); eqgame tests the first parameter as 4 bytes and every caller passes 0)

int SwapCombine(EQ_Item**, EQ_Item**, short, short) throw();   // 0x004f0acd (Mac / PPC: SwapCombine(EQ_Item**, EQ_Item**, short, short); throw(): its EH caller AutoGenInventory 0x004f15cb saw a C declaration, which /GX treats as not throwing)

int HasLoreItem(EQ_PC*, short, EQ_Item*);   // 0x004f1469 (Mac / PPC: HasLoreItem(EQ_PC*, short, EQ_Item*))

int LevelUpAffects(EQ_PC*, int);   // 0x004eff2d (Mac / PPC: buff_me(EQ_PC*, int), noted in the definer; ours kept -- eqgame returns 1 in eax)

// The records the EQMisc functions own, and their globals.

// HitsMode: one set of /hitsmode settings. do_hitsmode 0x00500373 saves three of them under the ini section [HitsMode], with the
// key prefixes MyHits, OtherHitsMe and OtherHitsOther; each field is named by its key without the prefix (MyHits.X is MyHitsX).
// No source names a type for the set (not Mac, Zeal or MMOBUGS): HitsMode is the feature's own name ([HitsMode], /hitsmode,
// do_hitsmode). EQMisc_data.cpp defines each int under its own name (a placement file); this header declares each set's
// first int as a HitsMode, at its end.
struct HitsMode {   // 0x24 bytes
    int Mode;         // +0x00  <prefix>Mode
    int X;            // +0x04  <prefix>X
    int Y;            // +0x08  <prefix>Y
    int Count;        // +0x0C  <prefix>Count
    int FontSize;     // +0x10  <prefix>FontSize
    int ShowHeader;   // +0x14  <prefix>ShowHeader
    int ShowBG;       // +0x18  <prefix>ShowBG
    int BGWidth;      // +0x1C  <prefix>BGWidth
    int AlwaysDraw;   // +0x20  <prefix>AlwaysDraw
};

// The three sets, named by their ini key prefixes. Aliases: the link names stay g_0x...; the sets are declared once at the end of this header.
#define MyHits          g_0x007d01e8   // 0x007D01E8  ini MyHits*
#define OtherHitsMe     g_0x007d020c   // 0x007D020C  ini OtherHitsMe*
#define OtherHitsOther  g_0x007d0230   // 0x007D0230  ini OtherHitsOther*

// ahit: one remembered hit (Mac's _ahit, from _HandleHitsMode(_ahit*, int*, int, char*, char*, char*, char*, int)).
// _HandleHitsMode 0x00500e56 stores them in rings of 15; DrawHits 0x00501483 prints them.
struct ahit {   // 0x288 bytes
    int          Damage;             // +0x000  _HandleHitsMode's last argument; InitHitsModeArrays sets -42; _HandleHitsMode treats -43 apart
    unsigned int Time;               // +0x004  EqGetTime when stored
    char         Message[0x100];     // +0x008  _HandleHitsMode's first text; DrawHits writes it whole
    char         AttackType[0x80];   // +0x108  its second text; DrawHits passes it to strings 0x852, 0x83C and 0x850
    char         Source[0x80];       // +0x188  its fourth text; DrawHits passes it to strings 0x83C and 0x850
    char         Target[0x80];       // +0x208  its third text; DrawHits passes it to strings 0x852 and 0x850
};

// The hits globals, Mac's symbols. Aliases: the link names stay g_0x...; the three s_a* rings and the three
// s_iCurr* ints are declared at the end of this header.
#define s_aMyHits               g_0x007896c0   // 0x007896C0  ahit[15]: HandleMyHitsMode's ring
#define s_aOtherHitsMe          g_0x007849d0   // 0x007849D0  ahit[15]: HandleOtherHitsMeMode's ring
#define s_aOtherHitsOther       g_0x007870c0   // 0x007870C0  ahit[15]: HandleOtherHitsOtherMode's ring
#define s_iCurrMyHit            g_0x0078bcf4   // 0x0078BCF4  int: the slot _HandleHitsMode writes next in s_aMyHits
#define s_iCurrOtherHitsMe      g_0x0078bcf8   // 0x0078BCF8  int: the same for s_aOtherHitsMe
#define s_iCurrOtherHitsOther   g_0x0078bcfc   // 0x0078BCFC  int: the same for s_aOtherHitsOther

// GameCommand: one slash command (Zeal's GameCommand and its names; MMOBUGS's _CMDLIST has the same layout). The table is
// g_CommandList, 278 of them (Zeal: 0x116). CEverQuest::LoadStringTables 0x005263c5 fills localized_name from string_id;
// CEverQuest::InterpretCmd 0x0054572f calls fn with the player and the text; do_help 0x004f92f5 lists one category;
// GetCommandString 0x0050230c returns localized_name, else name.
struct GameCommand {   // 0x14 bytes
    int   string_id;                          // +0x00  LoadStringTables looks it up (skipping -1) for localized_name
    char* name;                               // +0x04  the command's own text ("/rsay" ...)
    char* localized_name;                     // +0x08  from the string table (LoadStringTables)
    void  (__cdecl* fn)(EQPlayer*, char*);    // +0x0C  the handler, do_* (InterpretCmd)
    short gm_command;                         // +0x10  InterpretCmd runs the command only at 0 or less, or for a game master
    short category;                           // +0x12  do_help lists the commands of the category asked for
};

// The command table (MMOBUGS __CommandList). CEverQuest_data.cpp defines it in two parts, g_0x00609af8 (the first string_id)
// and g_0x00609afc (the rest, as void*: a struct-typed COMDAT is 8-aligned, eqgame's table 4-aligned); this header declares it
// at its end as  extern "C" GameCommand g_0x00609af8[278];
#define g_CommandList   g_0x00609af8   // 0x00609AF8  GameCommand[278]; the 278 entries end at 0x0060B0B0, 4 bytes past langAllow's
                                       //             start: entry 277's gm_command and category (0x0060B0AC) are langAllow[0]
                                       //             (do_help walks to &g_CommandList[278])

// EQSOCIAL: one social, a hot button's name and five lines of text (MMOBUGS's _EQSOCIAL and its names). The table is g_Socials,
// 120 of them: 10 pages of 12 (CSocialEditWnd indexes SocialPage * 12 + SocialLine). CSocialEditWnd::ClickedAccept 0x00432efc
// writes all three fields; the buttons pass Color to CSocialEditWnd::GetSocialTextColor 0x004330d3.
struct EQSOCIAL {   // 0x511 bytes
    char Name[0x10];        // +0x000  the button's text
    char Line[5][0x100];    // +0x010  the five lines
    char Color;             // +0x510  the color number (CSocialEditWnd's SelectedIndex)
};

// The socials table (MMOBUGS __Socials). The data files define it in pieces placed by their section names (g_0x007d02f0,
// g_0x007d0300, g_0x007d0304, g_0x007d0800, g_0x007d0804 ...); this header declares it at its end as  extern "C" EQSOCIAL g_0x007d02f0[120];
#define g_Socials   g_0x007d02f0   // 0x007D02F0  EQSOCIAL[120]

// The hot-button and social state from 0x007F62E8 to 0x007F69F7. Our data places it in pieces (g_0x007f62e8, g_0x007f62f8,
// g_0x007f62fc, g_0x007f67f8, g_0x007f6868, the container g_0x007f69f4), so each alias reads its datum from the piece the
// code reads it from, spelled as the code spells it.
#define g_EditSocial          (*(EQSOCIAL*)&g_0x007f62e8)   // 0x007F62E8  EQSOCIAL: the social being edited; ProcessButton copies a g_Socials
                                                            //             entry in and back, ProcessChat types into its lines, its Color is
                                                            //             the byte at 0x007F67F8 that ProcessButton cycles (0 .. 0x13)
#define g_SocialPage          (*(signed char*)((unsigned char*)&g_0x007f67f8 + 0x1))   // 0x007F67F9  signed char: the socials page; the socials
                                                            //             buttons show g_Socials[g_SocialPage * 12 + i]
#define g_EditHotButtonId     (*(short*)((unsigned char*)&g_0x007f67f8 + 0x2))   // 0x007F67FA  short: the right-clicked hot button's id; below 0x78 a
                                                            //             social index (ProcessButton edits that social), else 0x78 + an AA
                                                            //             (ShowAltAbility / ShowAbility)
#define g_SocialEditLine      (*(char*)((unsigned char*)&g_0x007f67f8 + 0x4))   // 0x007F67FC  char: the line of g_EditSocial being typed (5 the
                                                            //             name), -1 none; ProcessChat appends the typed keys to it
#define g_HotButtonDirty      ((char*)((unsigned char*)&g_0x007f67f8 + 0x5))   // 0x007F67FD  char[10][10]: per hot button, set when it changes
                                                            //             (CHotButtonWnd, loadCustom); saveCustom writes those and clears them
                                                            //             (the hot-button g_SocialDirty)
#define g_HotButtonSlots      ((char*)((unsigned char*)&g_0x007f67f8 + 0x6a))   // 0x007F6862  4-byte slots [10 pages][10]: the type byte, a pad,
                                                            //             the short id; loadCustom / saveCustom read and write them, the hot
                                                            //             button windows index them by g_HotkeyPage * 10 + button
#define g_CursorHotButtonType (*(char*)((unsigned char*)&g_0x007f6868 + 0x18a))   // 0x007F69F2  char: the type of the hot button on the cursor
                                                            //             (old UI; with g_CursorHotButtonIndex); EQ_DragItem_draw draws by it
// EQ_Main's hot-button code (the classic UI: ProcessButton, doHotButton, doHotButtonRightClick) reaches the bank through
// bases offset by its action codes, 0xC8 being button 0 of the page. Each alias is that base exactly as the code spells it:
// spelled from g_HotButtonSlots / g_HotButtonDirty instead, those functions' code changes (measured).
#define g_HotButtonSlotsByAction ((unsigned char*)&g_0x007f64f8 + 0x4a)   // 0x007F6542 = g_HotButtonSlots - 0xC8 * 4 (4-byte slots)
#define g_HotButtonDirtyByAction ((unsigned char*)&g_0x007f66f8 + 0x3d)   // 0x007F6735 = g_HotButtonDirty - 0xC8

// The zone header: GAMEZONEINFO (Packets.h), 0x23C bytes at 0x00798784. HandleWorldMessage copies message 0x405B (the server's
// MSG_ZHDR_REC) here; our code reads its fields as members of g_ZoneInfo. The data places them as globals of their own
// (0x007988FB, 0x00798908, 0x0079892C, 0x0079896C ...), which stay as the placement definitions.
#define g_ZoneInfo (*(GAMEZONEINFO*)&g_0x00798784)   // 0x00798784  GAMEZONEINFO: Zeal's ZoneInfo

// The old UI's inspect message and feedback form, from 0x007F69F8 (with g_InvitePending at 0x007F6AFA between them).
#define g_InspectLineCount (*(short*)((unsigned char*)&g_0x007f69f8 + 0x0))   // 0x007F69F8  short: named from our code: the line count
                                                                             //             displayUserText 0x00484eee stores for g_InspectMessage; ProcessChat 0x00547966 stops
                                                                             //             adding keys past 12 lines
#define g_InspectMessage   ((char*)((unsigned char*)&g_0x007f69f8 + 0x2))    // 0x007F69FA  char[256]: named from our code: your inspect message; while
                                                                             //             you inspect yourself ProcessChat types into it (up to 0xC8 characters)
                                                                             //             and displayUserText 0x00484eee draws it
#define g_Feedback         (*(Feedback_Struct*)((unsigned char*)&g_0x007f69f8 + 0x103))   // 0x007F6AFB  Feedback_Struct (Packets.h): the old UI's
                                                                             //             feedback form (EQ_Main screen 8): ProcessChat types its message,
                                                                             //             ProcessButton toggles its two flags, CFeedbackWnd / EQ_Main::draw clear it

// The next four records are Mac's: eqmac.exe's _MAC_NET_MSG_MEMBERS_<record> tables give each member's name, type, count and
// offset, and its symbols give the functions that take them: pack_physics / unpack_physics (_physicsinfo*, netphysicsinfo*,
// EQPlayer*), UnPackNetPlayer (EQPlayer*, EQNetPlayer*, int). One member is named from our code instead: EQNetPlayer +0x62.

// tp_coords: one teleport point of a zone's <zone>_tp.txt.
struct tp_coords {   // 0x18 bytes
    short index;            // +0x00
    float x;                // +0x04
    float y;                // +0x08
    float z;                // +0x0C
    float hdg;              // +0x10
    int   zoneid;           // +0x14
};

// The teleport table and its count (Mac's _teleport_table, which Mac's GetTPCoordsFromIndex reads, and _num_tp_coords). The
// table has 256 entries (ExecuteEverQuest walks to the 256th). Aliases: the link names stay g_0x...
#define teleport_table  g_0x007f7c80   // 0x007F7C80  tp_coords[256]
#define num_tp_coords   g_0x007f948c   // 0x007F948C  int: the filled entries (ProcessTPIndex and msg_teleport_index store it)

// netphysicsinfo: a position as it travels in a packet (Mac's offsets: packed, the shorts at odd offsets).
#pragma pack(push, 1)
struct netphysicsinfo {   // 0xD bytes
    char          accel;        // +0x00
    unsigned char h;            // +0x01
    char          rate_h;       // +0x02
    short         x;            // +0x03
    short         y;            // +0x05
    short         z;            // +0x07
    unsigned long velocities;   // +0x09
};
#pragma pack(pop)

// physicsinfo: a spawn's position and motion, as pack_physics / unpack_physics read and write it. Mac's names; it lies over EQPlayer
// from +0x48 (the callers pass &player->Y), so each field is an EQPlayer field too, as the comments say. Our code reads the pitch
// fields only through EQPlayer: +0x10 p is EQPlayer::ViewActorPitch, the model's pitch (CreatePlayerActor / UpdatePlayerActor place
// the actor with it; process_physics adds rate_p to it each tick), and +0x2C view_pitch is EQPlayer::Pitch, the camera's pitch (DoCamAi
// copies it into CameraPitch, GetOnActor sets it to -75). The "View" in ViewActorPitch is the model, not this view_pitch.
struct physicsinfo {   // 0x30 bytes
    float x;                // +0x00
    float y;                // +0x04
    float z;                // +0x08
    float h;                // +0x0C
    float p;                // +0x10  EQPlayer::ViewActorPitch (+0x58): the model's pitch
    float accel;            // +0x14
    float vx;               // +0x18
    float vy;               // +0x1C
    float vz;               // +0x20
    float rate_h;           // +0x24
    float rate_p;           // +0x28  EQPlayer::MovementSpeedPitch (+0x70): added to p each tick (process_physics)
    float view_pitch;       // +0x2C  EQPlayer::Pitch (+0x74): the camera's pitch (DoCamAi)
};

// EQNetPlayer: a spawn as it travels in a packet; UnPackNetPlayer copies it into an EQPlayer.
struct EQNetPlayer {   // 0xE0 bytes
    unsigned int   random_dontuse;   // +0x00
    netphysicsinfo netphysics;       // +0x04
    unsigned short leader_id;        // +0x12
    unsigned char  anim_variation;   // +0x14
    unsigned char  HairColor;        // +0x15
    unsigned char  BeardColor;       // +0x16
    unsigned char  LeftEye;          // +0x17
    unsigned char  RightEye;         // +0x18
    unsigned char  Hair;             // +0x19
    unsigned char  Beard;            // +0x1A
    unsigned char  title_nbr;        // +0x1B  the AA title rank, 0 to 3 (AltAdvManager::GetAbilityTitle computes it, GetTitleDesc takes it);
                                     //        UnPackNetPlayer copies it into EQPlayer::AlternateAdvancementRank (Zeal's name for the same value)
    float          height;           // +0x1C
    float          walk_speed;       // +0x20
    float          run_speed;        // +0x24
    unsigned long  tint[9];          // +0x28
    unsigned short id;               // +0x4C
    short          bodytype;         // +0x4E
    char           hp_percentage;    // +0x50
    short          guild;            // +0x52
    unsigned short crace;            // +0x54
    unsigned char  NPC;              // +0x56
    unsigned char  cclass;           // +0x57
    unsigned char  csex;             // +0x58
    unsigned char  clevel;           // +0x59
    unsigned char  is_invis;         // +0x5A
    unsigned char  is_sneaking;      // +0x5B
    unsigned char  pkill;            // +0x5C
    unsigned char  position;         // +0x5D
    unsigned char  light;            // +0x5E
    char           anonymous;        // +0x5F
    char           afk;              // +0x60
    char           pc_summoned;      // +0x61
    char           linkdead;         // +0x62  named from our code (Mac's table calls it zonecontrol): UnPackNetPlayer copies it into
                                     //        EQPlayer::IsLinkDead, the flag spawn appearance 18 sets and /who and SetNameSpriteState test
    char           gm;               // +0x63
    char           nograv;           // +0x64
    char           texture_type;     // +0x65
    char           head_type;        // +0x66
    unsigned char  face;             // +0x67
    unsigned short armor_type[9];    // +0x68
    short          guild_status;     // +0x7A
    short          deity;            // +0x7C
    char           temporaryPet;     // +0x7E
    char           name[64];         // +0x7F
    char           lastName[32];     // +0xBF
};

// The module's globals with a source name: Mac and Zeal names as they are, MMOBUGS __Name as g_Name.
// Each keeps its g_0x link name; the alias is the readable name.
#define langAllow                    g_0x0060b0ac   // 0x0060B0AC  int[351]: Mac's name, beside checkLang; the language table; its first int is also
                                                    //             g_CommandList[277]'s gm_command and category (see g_CommandList)
#define g_ScreenMode                 g_0x0063b918   // 0x0063B918  int: MMOBUGS __ScreenMode
#define g_GroupLeader                g_0x0079140c   // 0x0079140C  char[64]: MMOBUGS __GroupLeader; Zeal's LeaderName
#define in_game                      g_0x00798550   // 0x00798550  int: Zeal's name (a char there; our code stores a dword)
#define g_PCNames                    g_0x00798af4   // 0x00798AF4  int: MMOBUGS __PCNames; do_shownames
#define g_LastTell                   g_0x007ce45c   // 0x007CE45C  char[50][64]: MMOBUGS __LastTell; Zeal's tell_list
#define is_logging_enabled           g_0x007cf1e0   // 0x007CF1E0  int: Zeal's name; do_log
#define attack_on_assist             g_0x007cf204   // 0x007CF204  int: Zeal's name; ini AttackOnAssist
#define g_FriendsList                g_0x007cf2dc   // 0x007CF2DC  char[30][64]: MMOBUGS __FriendsList
#define g_IgnoreList                 g_0x007cfa5c   // 0x007CFA5C  char[30][64]: MMOBUGS __IgnoreList
#define g_ShowNames                  g_0x007d01e4   // 0x007D01E4  int: MMOBUGS __ShowNames; ini ShowNamesLevel
#define g_DoAbilityList              g_0x007d0264   // 0x007D0264  short[4]: MMOBUGS __DoAbilityList; the combat abilities, -1 empty
#define g_i64CPUTicksPerMillisecond  g_0x008092d0   // 0x008092D0  __int64: Mac's and Zeal's name; EqGetTime divides by it
#define g_bNewUI                     g_0x008092d8   // 0x008092D8  unsigned char: Mac's name; Zeal's is_new_ui

// More of the module's globals: Zeal's and MMOBUGS's names; the game's ini keys as g_<key>; the filter values
// as g_filter_<member>, after the updateFilters member each one fills (Packets.h, Mac's names).
#define g_HWnd                       g_0x00798540   // 0x00798540  MMOBUGS __HWnd; also the start of the _EverQuestinfo object (g_EverQuestinfo, below)
#define g_mouse_screen_res_x         g_0x00798564   // 0x00798564  int: Zeal's name
#define g_mouse_screen_res_y         g_0x00798568   // 0x00798568  int: Zeal's name
#define g_MousePointerSpeedMod       g_0x0079858c   // 0x0079858C  int: ini MousePointerSpeedMod
#define g_ServerFilter               g_0x00798590   // 0x00798590  int: ini ServerFilter; updateFilters::server_filter
#define g_DefaultChannel             g_0x00798598   // 0x00798598  unsigned char: ini DefaultChannel; do_channel
#define g_DefaultChannelTell         g_0x0079859c   // 0x0079859C  char[64]: ini DefaultChannelTell
#define g_TrackPlayers               g_0x007989c8   // 0x007989C8  int: ini TrackPlayers; 0 FALSE, 1 TRUE, 2 GROUP
#define g_TrackSortType              g_0x007989cc   // 0x007989CC  int: ini TrackSortType, 0 to 4
#define kDisableBadWordFilter        g_0x00798b24   // 0x00798B24  int: Zeal's name; do_filter's first toggle
#define g_filter_guild_chat          g_0x00798bf4   // 0x00798BF4  int: updateFilters::guild_chat
#define g_filter_socials             g_0x00798bf8   // 0x00798BF8  int: updateFilters::socials
#define g_filter_group_chat          g_0x00798bfc   // 0x00798BFC  int: updateFilters::group_chat
#define g_filter_shouts              g_0x00798c00   // 0x00798C00  int: updateFilters::shouts
#define g_filter_auctions            g_0x00798c04   // 0x00798C04  int: updateFilters::auctions
#define g_filter_oocs                g_0x00798c08   // 0x00798C08  int: updateFilters::oocs
#define g_filter_my_misses           g_0x00798c0c   // 0x00798C0C  int: updateFilters::my_misses
#define g_filter_other_miss          g_0x00798c10   // 0x00798C10  int: updateFilters::other_miss
#define g_filter_other_hit           g_0x00798c14   // 0x00798C14  int: updateFilters::other_hit
#define g_filter_atk_miss_me         g_0x00798c18   // 0x00798C18  int: updateFilters::atk_miss_me
#define g_ChatFilters                g_0x00798bf4   // 0x00798BF4  int[10]: the ten above as one run, in updateFilters' order; msg_new_text indexes the
                                                   //             first six by channel, COptionsWnd sets them by checkbox
#define g_filter_pcspells            g_0x00799654   // 0x00799654  int: updateFilters::pcspells, 0 to 2
#define g_filter_npcspells           g_0x00799658   // 0x00799658  int: updateFilters::npcspells
#define g_filter_bardsongs           g_0x0079965c   // 0x0079965C  int: updateFilters::bardsongs, 0 to 3
#define g_filter_dmgshields          g_0x00799670   // 0x00799670  int: updateFilters::dmgshields
#define g_filter_criticalspells      g_0x0079967c   // 0x0079967C  int: updateFilters::criticalspells, 0 to 2
#define g_filter_criticalmelee       g_0x00799680   // 0x00799680  int: updateFilters::criticalmelee, 0 to 2
#define last_tell_index              g_0x007cf0dc   // 0x007CF0DC  int: Zeal's name; CycleNamesInTellList
#define g_InvWinLabels               g_0x007cf20c   // 0x007CF20C  int: ini InvWinLabels
#define g_ShowDynamicLights          g_0x007cf25c   // 0x007CF25C  int: ini ShowDynamicLights
#define g_ChatFontSize               g_0x007cf260   // 0x007CF260  int: ini ChatFontSize
#define g_ShowGrass                  g_0x007cf268   // 0x007CF268  int: ini ShowGrass
#define g_InspectOthers              g_0x007cf28c   // 0x007CF28C  int: ini InspectOthers
#define g_ShowSpellEffects           g_0x007cf290   // 0x007CF290  int: ini ShowSpellEffects
#define g_CombatMusic                g_0x007d025c   // 0x007D025C  int: ini CombatMusic
#define g_SoundMixAhead              g_0x007d0260   // 0x007D0260  int: ini SoundMixAhead
#define g_UseD3DTextureCompression   g_0x0063d6c4   // 0x0063D6C4  int: ini UseD3DTextureCompression (CDisplay::InitDDraw)
#define g_ChatLineSpacing            g_0x007986b4   // 0x007986B4  int: ini ChatLineSpacing
#define g_Gamma                      g_0x00798acc   // 0x00798ACC  float: ini Gamma (CEverQuest::loadOptions); the first field of the 0xB88-byte block saveOptions writes
#define g_MusicVolume                g_0x00798afc   // 0x00798AFC  int: ini MusicVolume (CEverQuest::loadOptions)
#define g_SoundVolume                g_0x00798b00   // 0x00798B00  int: ini SoundVolume (CEverQuest::loadOptions)
#define g_MipMapping                 g_0x00798b20   // 0x00798B20  int: ini MipMapping (CEverQuest::loadOptions)
#define g_ShowInspectMessage         g_0x007cf208   // 0x007CF208  int: ini ShowInspectMessage
#define g_LockWindows                g_0x007cf22c   // 0x007CF22C  int: ini LockWindows
#define g_HidePlayerWin              g_0x007cf230   // 0x007CF230  int: ini HidePlayerWin
#define g_HidePartyWin               g_0x007cf234   // 0x007CF234  int: ini HidePartyWin
#define g_HideTargetWin              g_0x007cf238   // 0x007CF238  int: ini HideTargetWin
#define g_HideSpellsWin              g_0x007cf23c   // 0x007CF23C  int: ini HideSpellsWin
#define g_HideBuffWin                g_0x007cf240   // 0x007CF240  int: ini HideBuffWin
#define g_HideHotboxWin              g_0x007cf244   // 0x007CF244  int: ini HideHotboxWin
#define g_HideChatWin                g_0x007cf248   // 0x007CF248  int: ini HideChatWin
#define g_HideMainMenuWin            g_0x007cf24c   // 0x007CF24C  int: ini HideMainMenuWin
#define g_SpellParticleDensity       g_0x007f6f6c   // 0x007F6F6C  float: ini SpellParticleDensity (CEverQuest::loadOptions, 0 to 1)
#define g_SpellParticleOpacity       g_0x007f6f70   // 0x007F6F70  float: ini SpellParticleOpacity (CEverQuest::loadOptions, 0 to 1)
#define g_SpellParticleNearClipPlane g_0x007f6f74   // 0x007F6F74  float: ini SpellParticleNearClipPlane (CEverQuest::loadOptions, 1 to 8)

// The module's globals no source names (Mac, Zeal and MMOBUGS were searched for each address): named from our code,
// after the command or function that owns each.
#define g_tpDelimiter                g_0x0060b628   // 0x0060B628  int: 94, '^', the field separator getnextfield 0x004f1d6b uses in <zone>_tp.txt
#define g_Locales                    g_0x00622f48   // 0x00622F48  char*[7]: en, ko, cn, ja, de, fr, zh; LoadStringTables formats eqstr_%s.txt with one
#define g_LocaleIndex                g_0x00799770   // 0x00799770  int: the index into g_Locales
#define g_RandIndex1                 g_0x00786fc8   // 0x00786FC8  int: RandNbr's first index into g_RandTable
#define g_RandIndex2                 g_0x00786fcc   // 0x00786FCC  int: RandNbr's second index; 0x1F at seeding
#define g_RandTable                  g_0x00786fd0   // 0x00786FD0  int[55]: RandNbr's table (a lagged additive generator)
#define g_SessionKey                 g_0x0078bcb8   // 0x0078BCB8  unsigned __int64: HandleEncryptClient 0x004eefd6 sets it; UnscrambleBuffer 0x004f25a7's running key
#define g_InUnPackNetPlayer          g_0x0078bcc0   // 0x0078BCC0  int: set while UnPackNetPlayer calls unpack_physics
#define g_DelimiterPos               g_0x0078bcd0   // 0x0078BCD0  int: getnextfield 0x004f1d6b's position in the line
#define g_ExpansionFailed            g_0x0078bcf0   // 0x0078BCF0  int: orderedStringExpansion's failure flag
#define g_GameLoopExit               g_0x0079855c   // 0x0079855C  int: do_quit stores 0xCA; ProcessGameLoop leaves at 0xCA, and at 0xCB deletes g_pCharInfo and sends 0x40D9
#define g_DuelTarget                 g_0x00798674   // 0x00798674  short: the duel target's spawn id; do_duel
#define g_DuelChallenger             g_0x00798676   // 0x00798676  unsigned short: the challenger's spawn id; do_duel, do_decline
#define g_InDuel                     g_0x00798678   // 0x00798678  char: set while in a duel
#define g_TrackFilter                g_0x007989d0   // 0x007989D0  int: do_trackfilter's bits 1 .. 0x20
#define g_Voice                      g_0x00799664   // 0x00799664  int: do_voice; 0 on, 1 off
#define g_VRDelay                    g_0x00799668   // 0x00799668  int: do_vrdelay, 0 to 100
#define g_FastDrop                   g_0x0079966c   // 0x0079966C  int: do_fastdrop; 1, 0 or -1
#define g_LootNoDrop                 g_0x00799674   // 0x00799674  int: do_lootnodrop, 0 to 2
#define g_ReverseSound               g_0x00799678   // 0x00799678  int: do_reversesound
#define g_test_server                g_0x00799760   // 0x00799760  int: rpServer::test_server (Mac's field) fills it; lets the raid commands run without the expansion bit
#define g_TypedLines                 g_0x007b964c   // 0x007B964C  char[40][0x800]: the old UI's typed lines; InterpretCmd
#define g_ZoneRequestStatus          g_0x007ce450   // 0x007CE450  int: do_switchzone 0x004f43e2's reply status; -5 while waiting
#define g_ZoneRequestId              g_0x007ce454   // 0x007CE454  int: do_switchzone 0x004f43e2's requested zone
#define g_AFKMessage                 g_0x007cf0e0   // 0x007CF0E0  char[0x100]: do_afk's message
#define g_LFG                        g_0x007cf1fc   // 0x007CF1FC  int: do_lfg's state
#define g_Approval                   g_0x007cf200   // 0x007CF200  int: do_approval's state
#define g_GrassLoaded                g_0x007cf26c   // 0x007CF26C  int: set once the grass objects are loaded; do_showgrass
#define g_SafelockPassword           g_0x007cf29c   // 0x007CF29C  char[0x20]: do_safelock's password; allowslashcommand refuses while it is set
#define g_WaitingForServerAck        g_0x007d0254   // 0x007D0254  int: requests waiting for a reply (Zeal's comment: "Waiting for server ack to unfreeze UI")
#define g_WaitingForNPC              g_0x007d0258   // 0x007D0258  int: the same for a merchant, trainer or bank
#define g_AbilityList                g_0x007d026c   // 0x007D026C  short[6]: the other abilities, -1 empty; do_doability's numbers 1 to 6
#define g_SocialDirty                g_0x007d0278   // 0x007D0278  char[10][12]: a social's dirty flag; saveCustom saves only at 1
#define g_AudioDebug                 g_0x00809484   // 0x00809484  unsigned char: do_audiodebug

// The client's mode gates (every access in eqgame was decoded by its opcode). Our code only ever stores 0 in them (the CEverQuest ctor,
// and DoLogin for passed_solo), so what they gate does not run unless something writes them through a pointer.
#define passed_solo                  g_0x00798560   // 0x00798560  char: Mac's name (eqmac.exe's _passed_solo, beside _passed_tutorial and _numargs);
                                                    //             while set the client skips the network: ProcessMBox reads nothing, the send_*
                                                    //             chat functions return, DoMainLoop and GetZoneInfoFromNetwork skip the connection
#define passed_tutorial              g_0x00798620   // 0x00798620  int: Mac's name (_passed_tutorial); while set DoMainLoop prints the tutorial
                                                    //             welcome (eqstr 12360, 12361), and hunger, thirst and the weather stay local
#define g_IsTrader                   g_0x00798594   // 0x00798594  int: named from our code: do_lfg's one test refuses with eqstr 13133,
                                                    //             "You can't go LFG while a TRADER!" (Mac, Zeal and MMOBUGS have no name for it)

// Globals that sit inside a 4-byte container in our data. The data keeps anything at an address that is not a multiple of 4 in a
// container (the rule is written where the containers are defined: EQ_3DView_data.cpp, CEverQuest_data.cpp), so these parts have no
// datum of their own. Left on purpose: each alias reads its part at its offset in the container; this is the one place it is written.
#define g_viewport_left    g_0x00798548                                               // 0x00798548  short: Zeal's get_viewport_left; MMOBUGS __ScreenX
#define g_viewport_top     (*(short*)((unsigned char*)&g_0x00798548 + 0x2))           // 0x0079854A  short: Zeal's get_viewport_top; MMOBUGS __ScreenY
#define g_viewport_right   g_0x0079854c                                               // 0x0079854C  short: Zeal's get_viewport_right
#define g_viewport_bottom  (*(short*)((unsigned char*)&g_0x0079854c + 0x2))           // 0x0079854E  short: Zeal's get_viewport_bottom
#define g_DefaultLanguage  (*(short*)((unsigned char*)&g_0x00798598 + 0x2))           // 0x0079859A  short: ini DefaultLanguage; do_language
#define g_bReloadNewUI     (*(unsigned char*)((unsigned char*)&g_0x008092d8 + 0x1))   // 0x008092D9  unsigned char: Mac's name; do_loadskin sets it
#define g_bReloadWithINI   (*(unsigned char*)((unsigned char*)&g_0x008092d8 + 0x2))   // 0x008092DA  unsigned char: Mac's name; do_loadskin's second argument
#define g_bOleInitFailed   (*(unsigned char*)((unsigned char*)&g_0x008092d8 + 0x3))   // 0x008092DB  unsigned char: named from our code: WinMain sets it when CoInitialize fails
                                                                                      //             ("OLE initialization failed."), and CFileSelectionWnd::Activate 0x0041b276 then prints string 0xC52
                                                                                      //             (Mac lists g_bAcceptIME beside g_bReloadWithINI; our code shows no IME use of this byte)
#define g_InvitePending    (*(char*)((unsigned char*)&g_0x007f69f8 + 0x102))   // 0x007F6AFA  char: _EverQuestinfo +0x5E5BA, named from our code: doInvite
                                                                                      //             sets it on a group invite (eqstr 12281, "To join the group, click on
                                                                                      //             the 'FOLLOW' option ..."); accepting, declining or disbanding clears it;
                                                                                      //             do_invite and the follow keys accept while it is set. A global, not a
                                                                                      //             field: as a field it needs a second Unknown row in _EverQuestinfo, and
                                                                                      //             that header changes CEverQuest::CEverQuest's code (measured)
#define g_OptionsIgnoreList  ((char (*)[0x40])((unsigned char*)&g_0x00798c4c + 0x8))   // 0x00798C54  char[20][64]: named from our code: the ignore list
                                                                                      //             eqOptions1.opt holds (loadOptions reads its 0xB88 bytes from
                                                                                      //             0x00798ACC; with no file it clears both lists); ProcessLocalPCIni
                                                                                      //             copies it into g_IgnoreList's first 20 rows when the character
                                                                                      //             has no ini file yet. No datum starts here: g_0x00798c4c is the
                                                                                      //             one placed before it (an int with C++ linkage)
#define g_OptionsFriendsList ((char (*)[0x40])((unsigned char*)&g_0x00798c4c + 0x508))   // 0x00799154  char[20][64]: the same for the friends list (g_FriendsList)
#define g_RunMode          (*(char*)((unsigned char*)&g_0x0079856c + 0x1))   // 0x0079856D  char: Zeal's run_mode (its /run sets it); 1 runs, 0 walks: the run
                                                                             //             key and hot buttons toggle it, ProcessControls scales the move speed by it,
                                                                             //             DoPassageOfTime sends it when it differs from g_RunWalkState
#define g_CollisionsOn     (*(char*)((unsigned char*)&g_0x0079856c + 0x2))   // 0x0079856E  char: named from our code: while it is 0, CollisionCallbackForMove 0x0050418b
                                                                             //             reports no collision; the CEverQuest constructor and SetDefaultGameValues set it
#define g_ControlledPositionChanged g_0x00799774                             // 0x00799774  char: named from our code: set when the player you control (not
                                                                             //             yourself) moves; DoMainLoop then sends its position (message 0x40F3)
                                                                             //             at most every 300 ms and clears it
#define g_SelfPositionChanged (*(char*)((unsigned char*)&g_0x00799774 + 0x1))   // 0x00799775  char: the same for yourself: ProcessControls, a jump, DoPassageOfTime
                                                                             //             and HitBySpell set it; DoMainLoop sends your position and clears it
#define g_ZoneServer       (*(char*)((unsigned char*)&g_0x00799774 + 0x2))   // 0x00799776  char: the value WorldAuthenticate sends as the login's zone_server
                                                                             //             (Packets.h; Mac's field name); while it is set ProcessGameLoop
                                                                             //             authenticates with the world again and clears it (CEverQuest::MoveToZone_2 0x005460b5 and
                                                                             //             IFoundMyVehicle set it); DoMainLoop does nothing else meanwhile
#define g_LeaveWorld       (*(char*)((unsigned char*)&g_0x00799774 + 0x3))   // 0x00799777  char: named from our code: do_quit 0x004fa8c5, ExecuteCmd 0x0054050c, CEverQuest::MoveToZone_2 0x005460b5, EQ_Character::DoPassageOfTime 0x004c131d and a lost
                                                                             //             connection set it; at 1 DoMainLoop saves your position, sends message
                                                                             //             0x4029 and ends the game loop; CanTransact and saveOptions refuse while set
#define g_mouse_y_invert   g_0x007985e8                                     // 0x007985E8  char: Zeal's g_mouse_y_invert; loadOptions and the old UI's invert
                                                                             //             button copy g_InvertYAxis into it; procMouse reads it
#define is_right_mouse_look_down (*(char*)((unsigned char*)&g_0x007985e8 + 0x2))   // 0x007985EA  char: Zeal's name (MMOBUGS __MouseLook; g_MouseLook is the
                                                                             //             options checkbox); RMouseDown sets it, RMouseUp clears it, the cursor
                                                                             //             is drawn only while it is 0, and the mouse handlers and ProcessControls test it
#define strafe_direction   (*(char*)((unsigned char*)&g_0x007985e8 + 0x3))   // 0x007985EB  char: Zeal's name; ProcessControls sets 0 / 1 / 2 with strafe_speed,
                                                                             //             process_physics reads it
#define g_KeyInputForward  g_0x007ce058                                     // 0x007CE058  int: Zeal's KeyInput.forward (Zeal's KeyInput is these four ints);
                                                                             //             ExecuteCmd sets it from the forward key, ProcessControls moves on it
#define g_KeyInputBack     g_0x007ce05c                                     // 0x007CE05C  int: Zeal's KeyInput.back; ExecuteCmd sets it, ProcessControls reads it
#define g_KeyInputRight    g_0x007ce060                                     // 0x007CE060  int: Zeal's KeyInput.right; ProcessControls turns right (strafes, in mouse look)
#define g_KeyInputLeft     g_0x007ce064                                     // 0x007CE064  int: Zeal's KeyInput.left; ProcessControls turns left (strafes, in mouse look)
                                                                             //             (each is a global of its own in the data and read by its own symbol,
                                                                             //             so they are named one by one; a struct type here would renumber
                                                                             //             MainThread's pinned $T, measured)
#define mouse_client_x     g_0x00798580                                     // 0x00798580  short: Zeal's name, the mouse x in the client area; ProcessMouseEvent
                                                                             //             stores it, centerMouseInViewport centres it, the AutoHelp popups read it
#define mouse_client_y     (*(short*)((unsigned char*)&g_0x00798580 + 0x2))   // 0x00798582  short: Zeal's name, the same for y (32767 when invalid)
#define is_left_mouse_down (*(char*)((unsigned char*)&g_0x00798614 + 0x0))   // 0x00798614  char: Zeal's name (MMOBUGS __Clicks); ProcessMouseEvent copies the
                                                                             //             DirectInput left button into it
#define is_right_mouse_down (*(char*)((unsigned char*)&g_0x00798614 + 0x1))   // 0x00798615  char: Zeal's name; the same for the right button
#define is_right_mouse_down_from_dinput (*(char*)((unsigned char*)&g_0x00798614 + 0x2))   // 0x00798616  char: Zeal's name; GetMouseInputData stores the
                                                                             //             DirectInput right button here (rgbButtons[1])
#define is_left_mouse_down_from_dinput (*(char*)((unsigned char*)&g_0x00798614 + 0x3))   // 0x00798617  char: Zeal's name; the same for the left button
                                                                             //             (rgbButtons[0])
#define g_PrimaryAttackReady g_0x007cd844                                   // 0x007CD844  char: named from our code: DoPassageOfTime sets it once
                                                                             //             ActorInfo->PrimaryAttackTimer has run out; auto-attack's primary swing
                                                                             //             (ProcessControls, DoAttack 0xD) and the attack hot buttons spend it
                                                                             //             (MMOBUGS __RangeAttackReady; Zeal reads it as ready_to_attack)
#define g_SecondaryAttackReady (*(char*)((unsigned char*)&g_0x007cd844 + 0x1))   // 0x007CD845  char: the same for SecondaryAttackTimer and the
                                                                             //             secondary swing (DoAttack 0xE)
#define g_AltTimerReady    (*(char*)((unsigned char*)&g_0x007cd844 + 0x2))   // 0x007CD846  char: MMOBUGS __AltTimerReady; DoPassageOfTime sets it once
                                                                             //             AbilityDelay has passed since LastAbilityTime, UseSkill clears it,
                                                                             //             the ability buttons show it
#define g_AutoSaveTicks    (*(unsigned char*)((unsigned char*)&g_0x007cd844 + 0x3))   // 0x007CD847  unsigned char: named from our code: DoPassageOfTime counts its 6-second
                                                                             //             ticks here and saves the character past 180; SavePC resets it (to
                                                                             //             181 when it has to wait for the server, so the next tick tries again)
#define g_CursorHotButtonIndex (*(short*)((unsigned char*)&g_0x007f69f4 + 0x0))   // 0x007F69F4  short: named from our code: the hot button on the
                                                                             //             cursor (old UI): an inventory slot, a social, an ability ..., as the type
                                                                             //             byte at 0x007F69F2 says; AutoCreateSocialAndHotbutton 0x004ff251 and ProcessButton set it,
                                                                             //             EQ_DragItem_draw draws by it
#define g_HotkeyPage       (*(char*)((unsigned char*)&g_0x007f69f4 + 0x2))   // 0x007F69F6  char: MMOBUGS __HotkeyPage (Zeal's GetPage); the hot-button page:
                                                                             //             ExecuteCmd's page commands set it, the hot-button windows index by it
#define g_NetStatusToggle  g_0x007985ec                                     // 0x007985EC  char: MMOBUGS __NetStatusToggle (Zeal's netstat flag); ExecuteCmd's key
                                                                             //             toggles it, CDisplay::RealRender_World shows the network status while set
#define g_LastDamageSource (*(short*)((unsigned char*)&g_0x007985ec + 0x2))   // 0x007985EE  short: named from our code: ApplyDamage stores the damage message's
                                                                             //             source; UseSkill sends it with feign death
#define g_MouseWheelDelta  (*(short*)((unsigned char*)&g_0x00798584 + 0x0))   // 0x00798584  short: named from our code: ProcessMouseEvent stores the DirectInput
                                                                             //             wheel delta here and passes it to HandleMouseWheelZoom
#define g_MouseDeltaX      (*(short*)((unsigned char*)&g_0x00798584 + 0x2))   // 0x00798586  short: Zeal's MouseDelta.x; ProcessMouseEvent stores the DirectInput
                                                                             //             x delta, procMouse turns by it
#define g_MouseDeltaY      (*(short*)((unsigned char*)&g_0x00798588 + 0x0))   // 0x00798588  short: Zeal's MouseDelta.y; the same for y (procMouse pitches by it)
#define g_mouse_sensitivity (*(short*)((unsigned char*)&g_0x00798588 + 0x2))   // 0x0079858A  short: Zeal's g_mouse_sensitivity; loadOptions copies the options'
                                                                             //             g_MouseSensitivity into it, procMouse scales the deltas by it
#define g_Harmless         (*(char*)((unsigned char*)&g_0x007985f0 + 0x0))   // 0x007985F0  char: named from our code: HandleWorldMessage sets it on message
                                                                             //             0x4078 and clears it on 0x40C9 when the message names you (the server's
                                                                             //             MSG_HARMLESS_SET / MSG_HARMLESS_CLEAR); EQPlayer::DoAttack refuses while set
#define g_ChatDisabled     (*(char*)((unsigned char*)&g_0x007985f0 + 0x1))   // 0x007985F1  char: named from our code: every chat sender (say, tell, group, guild,
                                                                             //             shout, auction, OOC, emote, social, raid) returns while it is set; our code
                                                                             //             only clears it (the CEverQuest constructor, SetDefaultGameValues)
#define g_SkyValuesSet     (*(char*)((unsigned char*)&g_0x007989c0 + 0x0))   // 0x007989C0  char: named from our code: set after SetSkyBackground has the zone's
                                                                             //             values (message 0x405B, the server's MSG_ZHDR_REC, and character selection's
                                                                             //             own scene); while 0 the CEverQuest constructor sets the default fog and clip
#define g_SkillInUse       (*(short*)((unsigned char*)&g_0x007989e0 + 0x2))   // 0x007989E2  short: named from our code: the skill being used over time, -1 none:
                                                                             //             UseSkill sets 0x1D (hide) and 0x37 (fishing), the tracking window 0x35 (tracking);
                                                                             //             an attack, the fishing event or Escape ends it
#define g_TypedLineIndex   g_0x007cd64c                                     // 0x007CD64C  short: named from our code: the g_TypedLines entry the up / down keys
                                                                             //             have reached (ExecuteCmd); InterpretCmd and the constructor reset it to -1
#define g_ChatBufferLineCount (*(short*)((unsigned char*)&g_0x007cd64c + 0x2))   // 0x007CD64E  short: named from our code: the chat buffer's line count;
                                                                             //             new_line 0x0049bba5 counts up to 498, the scroll functions read it
#define g_ChatBuffer ((char (*)[0x100])((unsigned char*)&g_0x00799b90 + 0x1fd))   // 0x00799D8D  char[499][256]: named from our code: the old UI's
//             chat buffer (EQ_TextIO's new_line 0x0049bba5 / ResetChatBufferToTop 0x0049b88e; Zeal's /clearchat clears 0x799D8D .. 0x7B908D a line at a time)
#define g_MouseForward     g_0x00798570                                     // 0x00798570  char: named from our code: LMouseDown sets it when the left button
                                                                             //             goes down during right-button mouse look; ProcessControls moves forward
                                                                             //             while it is set; the button-up handlers clear it
#define g_MouseLookEnabled (*(char*)((unsigned char*)&g_0x00798570 + 0x1))   // 0x00798571  char: named from our code: the mouse-look setting in play; loadOptions
                                                                             //             copies the options' g_MouseLook into it, ExecuteCmd's key toggles it and
                                                                             //             writes it back, RMouseDown starts right-button mouse look from it
#define g_DuckedUnderCeiling (*(char*)((unsigned char*)&g_0x00798570 + 0x2))   // 0x00798572  char: named from our code: CDisplay::CanIFitHere sets it when the
                                                                             //             ceiling is too low to stand, and clears it when it stands the player up again
#define g_DuckedUnderCeilingTime (*(int*)((unsigned char*)&g_0x00798570 + 0x4))   // 0x00798574  int: the time CanIFitHere tries standing up again (2 s on)
#define g_VehicleFound     (*(char*)((unsigned char*)&g_0x007ce44c + 0x0))   // 0x007CE44C  char: named from our code: message 0x40A2 (shipZone) sets it when the
                                                                             //             ship is the character's vehicle and you hold a ticket; IFoundMyVehicle asks
                                                                             //             for the vehicle (message 0x200E; the server's MSG_LOCATE_VEHICLE /
                                                                             //             MSG_VEHICLE_FOUND) and waits up to 60 s for it
#define g_OnVehicle        (*(char*)((unsigned char*)&g_0x007ce44c + 0x1))   // 0x007CE44D  char: named from our code: IFoundMyVehicle sets it while it looks for
                                                                             //             the vehicle (cleared when it gives up); SavePC keeps the zone-entry position
                                                                             //             while it is set
#define g_PitchUpSpeed     (*(short*)((unsigned char*)&g_0x0079974c + 0x0))   // 0x0079974C  short: named from our code: ProcessControls counts it up (to 12) while
                                                                             //             Page Up is held and pitches by it; ExecuteCmd resets it
#define g_PitchDownSpeed   (*(short*)((unsigned char*)&g_0x0079974c + 0x2))   // 0x0079974E  short: the same for Page Down
#define g_TurnLeftSpeed    (*(short*)((unsigned char*)&g_0x00799754 + 0x0))   // 0x00799754  short: named from our code: ProcessControls counts it up while turning
                                                                             //             left (to a limit by race) and sets the heading speed from it; ExecuteCmd resets it
#define g_TurnRightSpeed   (*(short*)((unsigned char*)&g_0x00799754 + 0x2))   // 0x00799756  short: the same for turning right
#define g_PrimaryToggleSent (*(unsigned char*)((unsigned char*)&g_0x0063db28 + 0x0))   // 0x0063DB28  unsigned char: named from our code: the auto-attack value
                                                                             //             DoPassageOfTime last sent with message 0x4161 (the server's MSG_PRIMARY_TOGGLE);
                                                                             //             it sends again when AutoAttack differs
#define g_SecondaryToggleSent (*(unsigned char*)((unsigned char*)&g_0x0063db28 + 0x1))   // 0x0063DB29  unsigned char: the same for message 0x4151 (MSG_SECONDARY_TOGGLE)
#define g_PrintfCounter    (*(unsigned short*)((unsigned char*)&g_0x007f95c0 + 0x2))   // 0x007F95C2  unsigned short: named from our code: printf numbers each
                                                                             //             message with it ("%05u_%s") and counts it up
#define g_LeftMouseHoldHandled (*(char*)((unsigned char*)&g_0x007f95c4 + 0x0))   // 0x007F95C4  char: named from our code: ProcessMouseEvent sets it once a left button
                                                                             //             held 750 ms has gone to HandleLButtonHeld 0x0059fd80, skips the click on release while
                                                                             //             set, and clears it
#define g_RightMouseHoldHandled (*(char*)((unsigned char*)&g_0x007f95c4 + 0x1))   // 0x007F95C5  char: the same for the right button
#define g_LastHPSent       (*(short*)((unsigned char*)&g_0x00606578 + 0x62))   // 0x006065DA  short: named from our code: the HP DoPassageOfTime last sent
                                                                             //             (message 0x40F5, type 0x11); it sends again when Cur_HP differs. It follows
                                                                             //             the race base attribute table at 0x00606578 (BaseAttr 0x004bcdf1 reads it; Mac's battr)
#define g_MOTD             ((char*)((unsigned char*)&g_0x00799788 + 0x2))   // 0x0079978A  char[1024]: named from our code: the message of the day; DoMainLoop
                                                                             //             shows it once (eqstr 12359, "MESSAGE OF THE DAY: %1") unless it is "~", then
                                                                             //             empties it
#define g_GuildMOTDPending (*(short*)((unsigned char*)&g_0x00799788 + 0x402))   // 0x00799B8A  short: named from our code: the constructor and SetDefaultGameValues
                                                                             //             set it; DoMainLoop then asks for your guild's message of the day once and clears it


// _EverQuestinfo: the object at 0x00798540, 0x5EAC0 bytes (WinMain clears it whole). MMOBUGS and Mac name the class and its member
// SetAutoAttack(bool). Our data keeps the object's other data as data of its own, each placed at its address, and our code reaches it
// that way: the module's globals in this header (g_HWnd at +0, the viewport, the options and filters, the lists, g_InvitePending ...),
// other headers' globals, and the data inside 4-byte containers through the container aliases above (g_RunMode at 0x0079856D,
// is_right_mouse_look_down at 0x007985EA, g_LeaveWorld at 0x00799777 ...); the few a file reads by address on purpose are labelled
// there (Global blocks that are really structs). The class lists what
// this row reaches through the object, its last bytes: the pending group invite, the first-zone-in flag and the auto-attack flag.
// g_EverQuestinfo reads the object at g_HWnd's link name (the one place that cast is written).
class _EverQuestinfo {
public:
    void SetAutoAttack(bool on);   // 0x005493b5: stores AutoAttack and switches the combat music (EqSoundManager::SetMusicSelection 2)
    unsigned char  Unknown00000[0x5EA3C];   // +0x00000  (ours: data our code reads as globals of their own, never through the object: see above)
    char           InviteNewGroup;          // +0x5EA3C  doInvite sets it when the invite came as message 0x203E (Invite sends 0x203E when the
                                            //           inviter has no group yet, else 0x4040); AcceptGroupInvite answers 0x203D for it, else 0x4042
    char           InviterName[64];         // +0x5EA3D  the pending invite's invite::name (doInvite); AcceptGroupInvite finds the inviter by it
    char           InviteParty[64];         // +0x5EA7D  the pending invite's invite::party (doInvite); AcceptGroupInvite names it (eqstr 12284)
                                            //           when it is not empty
    char           FirstZoneIn;             // +0x5EABD  DoCharacterSelection sets it; the next DoMainLoop runs its first-entry block once
                                            //           (eqstr 12355, "Welcome to EverQuest!", the voice note, the buffs' redraw) and clears it
    unsigned char  AutoAttack;              // +0x5EABE  SetAutoAttack stores it; /attack (do_attack) and ExecuteCmd's attack key toggle it
    unsigned char  Unknown5EABF;            // +0x5EABF  (ours: not accessed by any function here)
};
#define g_EverQuestinfo  (*(_EverQuestinfo*)&g_0x00798540)   // 0x00798540  _EverQuestinfo (MMOBUGS / Mac class name)
// The group block at 0x007912B0, laid out as Zeal's GroupInfo: IsValidList, Names, padding, then EntityList (g_GroupMembers, EQPlayer.h)
// and LeaderName (g_GroupLeader). MMOBUGS names its start __GroupCount. msg_wldgroup clears the whole block (0x19C bytes) at once.
// Left on purpose: Names starts at 0x007912B5, inside the container (see the block above), so its alias reads it at +5.
#define g_GroupIsValidList  g_0x007912b0                                              // 0x007912B0  unsigned char[5]: Zeal's IsValidList; 1 a member, 0 empty
#define g_GroupNames        ((char (*)[0x40])((unsigned char*)&g_0x007912b0 + 0x5))  // 0x007912B5  char[5][64]: Zeal's Names

// Named by the Remaining objects item: Zeal and MMOBUGS names at the same address, each matching what our
// code does with the global (MMOBUGS __X / pinstX give g_X / g_pX; Zeal's names are kept as Zeal spells them).
#define g_CampingInProgress          g_0x00798738   // 0x00798738  int: MMOBUGS CampingInProgress; CEverQuest::Camp sets it to the time + 30 s
#define g_DoAbilityAvailable         g_0x007cd7e0   // 0x007CD7E0  unsigned char[]: MMOBUGS __DoAbilityAvailable; UseSkill clears a skill's byte, SetDefaultGameValues sets them
#define g_CurrentSocial              g_0x00605438   // 0x00605438  int: MMOBUGS __CurrentSocial; the socials page and DoHotButton store the social's index * 8
#define g_DrawHandler                g_0x00630398   // 0x00630398  MMOBUGS __DrawHandler; DrawHandler_DynamicInitializer 0x004195a0 and the texture drawing use it, CDisplay::InitNewUI 0x004a5866 clears it
#define g_RunWalkState               g_0x0063d8e0   // 0x0063D8E0  int: MMOBUGS __RunWalkState; EQ_Character::DoPassageOfTime writes it
#define g_ServerHost                 g_0x00798424   // 0x00798424  char[]: MMOBUGS __ServerHost; ExecuteEverQuest copies the host name into it, WorldAuthenticate reads it
#define g_DI8Main                    g_0x008092dc   // 0x008092DC  the DirectInput object: MMOBUGS DI8__Main; initializeDirectInputKeyboard / Mouse use it
#define g_DI8Mouse                   g_0x008092e4   // 0x008092E4  the DirectInput mouse device: MMOBUGS DI8__Mouse; GetMouseInputData reads it, KillMouse clears it
#define g_DI8Keyboard                g_0x008092e0   // 0x008092E0  the DirectInput keyboard device: MMOBUGS DI8__Keyboard; initializeDirectInputKeyboard creates it, ProcessKeyboardInput reads it
#define g_PrimaryKeyMap              g_0x007cd84c   // 0x007CD84C  int[]: Zeal's PrimaryKeyMap (MMOBUGS instKeypressHandler starts here); default_key_bindings fills it
#define g_AlternateKeyMap            g_0x007cdc4c   // 0x007CDC4C  int[]: Zeal's AlternateKeyMap; default_key_bindings fills it
#define gKunarkEnabled               g_0x007cf1e8   // 0x007CF1E8  int: Zeal's name; msg_expansion_info 0x004e3be1 stores bit 0 of the expansion mask
#define gVeliousEnabled              g_0x007cf1ec   // 0x007CF1EC  int: Zeal's name; msg_expansion_info 0x004e3be1 stores bit 1
#define gLuclinEnabled               g_0x007cf1f0   // 0x007CF1F0  int: Zeal's name; msg_expansion_info 0x004e3be1 stores bit 2; IsLackingExpansion, ShouldLoadNewPcModel read it
#define gPlanesOfPowerEnabled        g_0x007cf1f4   // 0x007CF1F4  int: Zeal's name; msg_expansion_info 0x004e3be1 stores bit 3
#define mouse_client_x_dinput_accum  g_0x008092e8   // 0x008092E8  int: Zeal's name (MMOBUGS __Mouse starts here); GetMouseInputData adds the x movement
#define mouse_client_y_dinput_accum  g_0x008092ec   // 0x008092EC  int: Zeal's name; GetMouseInputData adds the y movement
#define g_DI8MouseState              g_0x008090a8   // 0x008090A8  DIMOUSESTATE (dinput.h): GetMouseInputData's GetDeviceState fills it; its lX / lY are Zeal's two names below
#define mouse_client_x_dinput_state  g_0x008090a8.lX   // 0x008090A8  Zeal's name: g_DI8MouseState.lX; centerMouseInViewport stores the centre x
#define mouse_client_y_dinput_state  g_0x008090a8.lY   // 0x008090AC  Zeal's name: g_DI8MouseState.lY; centerMouseInViewport stores the centre y
#define mouse_hover_window           g_0x00809dd8   // 0x00809DD8  Zeal's name; CXWndManager::FindWnd 0x005a0530 stores the window it finds, CheckInvalidateLastFoundWnd 0x0059e6d0 clears it
#define global_target_buffer         g_0x00630884   // 0x00630884  char[]: Zeal's name; GetLabelFromEQ 0x00436680 formats into it
#define StartWorldDisplayZoneIndex   g_0x007b9648   // 0x007B9648  int: Zeal's name; CDisplay::StartWorldDisplay stores the zone id
#define camera_view                  g_0x0063be68   // 0x0063BE68  int: Zeal's name; CDisplay::ToggleView steps it, SwitchToDefaultCameraMode resets it
#define strafe_speed                 g_0x00799780   // 0x00799780  float: Zeal's name; ProcessControls and process_physics use it
#define ViewActor                    g_0x0063d6c0   // 0x0063D6C0  int: Zeal's name; CDisplay::SetViewActor stores the actor

// Named from our code by the Remaining objects item: what writes the global and from what (a packet
// field's name, the font InitDDraw makes).
#define g_FontArial10                g_0x0063d3a8   // 0x0063D3A8  int: CDisplay::InitDDraw makes it (Arial, size 10); CleanUpDDraw frees it
#define g_FontArial12                g_0x0063d3ac   // 0x0063D3AC  int: CDisplay::InitDDraw makes it (Arial, size 12); CleanUpDDraw frees it
#define g_FontArial14                g_0x0063d3b0   // 0x0063D3B0  int: CDisplay::InitDDraw makes it (Arial, size 14); CleanUpDDraw frees it
#define g_FontArial15                g_0x0063d3b4   // 0x0063D3B4  int: CDisplay::InitDDraw makes it (Arial, size 15); CleanUpDDraw frees it
#define g_FontArial16                g_0x0063d3b8   // 0x0063D3B8  int: CDisplay::InitDDraw makes it (Arial, size 16); CleanUpDDraw frees it
#define g_FontArial20                g_0x0063d3bc   // 0x0063D3BC  int: CDisplay::InitDDraw makes it (Arial, size 20); CleanUpDDraw frees it
#define g_WeatherType                g_0x007986b8   // 0x007986B8  int: weatherMsg::type (message 0x4136) fills it; CDisplay::RealRender_World reads it, -1 when none
#define g_WeatherIntensity           g_0x007986bc   // 0x007986BC  int: weatherMsg::intensity (message 0x4136) fills it; CDisplay::RealRender_World prints it
#define g_AutoIdentify               g_0x00799764   // 0x00799764  int: rpServer::AutoIdentify fills it (beside g_test_server); CItemDisplayWnd::SetItem tests it
#define g_NameGen                    g_0x00799768   // 0x00799768  int: rpServer::NameGen fills it; NameFailsOnBasicChecks tests it
#define g_Gibberish                  g_0x0079976c   // 0x0079976C  int: rpServer::Gibberish fills it; HearBabel tests it

// Named from what writes them: each one's writers in our code fix what
// it holds; no hint source names these addresses.
#define g_hInstance                  g_0x00807dd4   // 0x00807DD4  PreInitEverQuest stores WinMain's hInstance; ProcessGameLoop and DirectInput8Create get it
#define g_UseIniFile                 g_0x0062a78c   // 0x0062A78C  char: CDisplay::ReloadUI stores its useIniFile argument; CSidlScreenWnd::LoadIniInfo tests it
#define g_ErrorDialogInfo1           g_0x0063b3a8   // 0x0063B3A8  char*: showErrorDialog stores info1; DialogFunc sets dialog item 0x3EC's text from it
#define g_ErrorDialogInfo2           g_0x0063b3a4   // 0x0063B3A4  char*: showErrorDialog stores info2; DialogFunc sets dialog item 0x3EB's text from it
#define g_GrassObjects               g_0x0063d5c0   // 0x0063D5C0  CDisplay::loadGrassObjects: the 0x34-byte grass objects built from g_GrassFileData; StopWorldDisplay frees it
#define g_GrassFileData              g_0x0063d5c4   // 0x0063D5C4  CDisplay::loadGrassObjects: the grass file's 32-byte records, freed once g_GrassObjects is built
#define g_GrassCount                 g_0x0063d5c8   // 0x0063D5C8  int: CDisplay::loadGrassObjects: the number of records (the file size / 32)
#define g_CharacterNameSpritesOn     g_0x0063d6c8   // 0x0063D6C8  int: CDisplay::TurnCharacterNameSpritesOn sets it, ...Off clears it; UpdateNameSprite tests it
#define g_NPCNameSpritesOff          g_0x0063d6cc   // 0x0063D6CC  int: CDisplay::TurnNPCNameSpritesOff sets it, ...On clears it; UpdateNameSprite tests it
#define g_LastDoorUpdateTime         g_0x0063d6d4   // 0x0063D6D4  int: CDisplay::ProcessSwitches 0x004a3237 stores EqGetTime() (0x004f35e0) each pass and measures from it
#define g_CampStartTime              g_0x0079873c   // 0x0079873C  int: CEverQuest::Camp stores the current time
#define g_LimboPlat                  g_0x00798ab4   // 0x00798AB4  int: HandleWorldMessage adds msgLimboMoney::plat; ProcessLimboBuffer pays it out
#define g_LimboGold                  g_0x00798ab8   // 0x00798AB8  int: HandleWorldMessage adds msgLimboMoney::gold; ProcessLimboBuffer pays it out
#define g_LimboSilver                g_0x00798abc   // 0x00798ABC  int: HandleWorldMessage adds msgLimboMoney::silver; ProcessLimboBuffer pays it out
#define g_LimboCopper                g_0x00798ac0   // 0x00798AC0  int: HandleWorldMessage adds msgLimboMoney::copper; ProcessLimboBuffer pays it out
#define g_AlarmHours                 g_0x00807df4   // 0x00807DF4  int: CAlarmWnd::WndNotification stores the hours set; OnProcessFrame prints them
#define g_AlarmMinutes               g_0x00807e00   // 0x00807E00  int: CAlarmWnd::WndNotification stores the minutes set
#define g_AlarmTime                  g_0x008090a4   // 0x008090A4  int: CAlarmWnd::WndNotification sets it to time(0) + the hours and minutes; OnProcessFrame fires when time(0) passes it

// Named from the options window control that sets each one (COptionsWnd's General, Display and Mouse pages; Remaining
// objects item, check 1). All sit in the 0xB88-byte block from g_Gamma that CEverQuest::saveOptions writes.
#define g_AnonymousState             g_0x00798ad0   // 0x00798AD0  int: AnonymousCheckbox adds / takes 1, RoleplayingCheckbox 2; stored to the player's AnonymousState
#define g_PlayerTrade                g_0x00798ad8   // 0x00798AD8  int: PlayerTradeCombobox (entries 0, 1, 2 store 2, 1, 0)
#define g_GuildInvites               g_0x00798adc   // 0x00798ADC  int: GuildInvitesCheckbox
#define g_Sky                        g_0x00798ae0   // 0x00798AE0  int: SkyCombobox, 0 to 2; sets CDisplay's SkyMode
#define g_ParticleDensity            g_0x00798ae4   // 0x00798AE4  int: ParticleDensityCombobox, 0 to 3; CDisplay::SetPCloudDensity
#define g_LevelOfDetail              g_0x00798ae8   // 0x00798AE8  int: LevelOfDetailCheckbox
#define g_SoundRealism               g_0x00798b04   // 0x00798B04  int: the sound realism slider (SoundRealismValueLabel)
#define g_MouseSensitivity           g_0x00798b0c   // 0x00798B0C  int: the mouse sensitivity slider + 1 (MouseSensitivityValueLabel)
#define g_InvertYAxis                g_0x00798b10   // 0x00798B10  int: InvertYAxisCheckbox
#define g_LookSpring                 g_0x00798b14   // 0x00798B14  int: LookSpringCheckbox
#define g_MouseLook                  g_0x00798b18   // 0x00798B18  int: MouseLookCheckbox
#define g_FastItemDestroy            g_0x00798b1c   // 0x00798B1C  int: FastItemDestroyCheckbox
#define g_ClipPlane                  g_0x00798b28   // 0x00798B28  int: the clip plane slider (ClipPlaneValueLabel)
#define g_VideoMode                  g_0x007cf264   // 0x007CF264  int: the video mode, 0 to 4; CEverQuest::loadOptions reads it, the old UI's ProcessButton steps it through SupportsVidMode / ChangeVideoMode

// The eqmain.dll pair (Engine function pointers item): LoadEQMainDLL loads "eqmain.dll" into g_hEQMainDLL and
// fills new_dll_main, or if that export is missing dll_main, with GetProcAddress by those export names;
// ExecuteFrontend 0x00558fb7 calls whichever is set, and UnloadEQMainDLL 0x0055904f frees the DLL and zeroes all three. Defines only:
// not declared here (like the groups the note at the end lists); their files keep their own int declarations.
#define g_hEQMainDLL                 g_0x00809480   // 0x00809480  int: LoadLibraryA("eqmain.dll") result (string g_0x00625c10)
#define new_dll_main                 g_0x00807410   // 0x00807410  int: GetProcAddress(g_hEQMainDLL, "new_dll_main")
#define dll_main                     g_0x00807dfc   // 0x00807DFC  int: GetProcAddress(g_hEQMainDLL, "dll_main")

// The verify-failure hook (Engine function pointers item): __verify (0x00564c00) calls it, when it is set,
// before it reports a failed check; our code never sets it. Defines only, not declared here.
#define g_VerifyFailHook             g_0x00809928   // 0x00809928  void (*)(): its definition is in PackFS_data.cpp

// The globals the aliases above name, declared once here for every includer (Replace local extern lists), except the
// ones the note at the end lists.
extern "C" GameCommand g_0x00609af8[278];   // g_CommandList
extern "C" ahit g_0x007849d0[15];   // s_aOtherHitsMe
extern "C" int g_0x00786fd0[55];   // g_RandTable
extern "C" ahit g_0x007870c0[15];   // s_aOtherHitsOther
extern "C" ahit g_0x007896c0[15];   // s_aMyHits
extern "C" unsigned __int64 g_0x0078bcb8;   // g_SessionKey
extern "C" short g_0x00798548;   // g_viewport_left
extern "C" short g_0x0079854c;   // g_viewport_right
extern "C" char g_0x00798678;   // g_InDuel
extern "C" int g_0x007989d0;   // g_TrackFilter
extern "C" char g_0x007cf2dc[30][64];   // g_FriendsList
extern "C" char g_0x007cfa5c[30][64];   // g_IgnoreList
extern "C" HitsMode g_0x007d01e8;   // MyHits
extern "C" HitsMode g_0x007d020c;   // OtherHitsMe
extern "C" HitsMode g_0x007d0230;   // OtherHitsOther
extern "C" tp_coords g_0x007f7c80[256];   // teleport_table
extern "C" char g_0x007b964c[40][0x800];   // g_TypedLines
extern "C" char g_0x007cf0e0[0x100];   // g_AFKMessage
extern "C" char g_0x007d0278[10][12];   // g_SocialDirty
extern "C" unsigned char g_0x007912b0[5];   // g_GroupIsValidList
extern "C" EQSOCIAL g_0x007d02f0[120];   // g_Socials
extern "C" char g_0x007cf29c[0x20];   // g_SafelockPassword
extern "C" short g_0x00798674;   // g_DuelTarget
extern "C" char* g_0x00622f48[7];   // g_Locales
extern "C" unsigned short g_0x00798676;   // g_DuelChallenger
extern "C" int g_0x0060b0ac[];   // langAllow
extern "C" int g_0x0060b628;   // g_tpDelimiter
extern "C" int g_0x0063b918;   // g_ScreenMode
extern "C" int g_0x00786fc8;   // g_RandIndex1
extern "C" int g_0x00786fcc;   // g_RandIndex2
extern "C" int g_0x0078bcc0;   // g_InUnPackNetPlayer
extern "C" int g_0x0078bcd0;   // g_DelimiterPos
extern "C" int g_0x0078bcf0;   // g_ExpansionFailed
extern "C" int g_0x0078bcf4;   // s_iCurrMyHit
extern "C" int g_0x0078bcf8;   // s_iCurrOtherHitsMe
extern "C" int g_0x0078bcfc;   // s_iCurrOtherHitsOther
extern "C" int g_0x00798550;   // in_game
extern "C" int g_0x0079855c;   // g_GameLoopExit
extern "C" int g_0x00798564;   // g_mouse_screen_res_x
extern "C" int g_0x00798568;   // g_mouse_screen_res_y
extern "C" int g_0x0079858c;   // g_MousePointerSpeedMod
extern "C" int g_0x00798590;   // g_ServerFilter
extern "C" int g_0x00798594;   // g_IsTrader
extern "C" int g_0x00798620;   // passed_tutorial
extern "C" int g_0x007989c8;   // g_TrackPlayers
extern "C" int g_0x007989cc;   // g_TrackSortType
extern "C" int g_0x00798af4;   // g_PCNames
extern "C" int g_0x00798b24;   // kDisableBadWordFilter
extern "C" int g_0x00798bf8;   // g_filter_socials
extern "C" int g_0x00798bfc;   // g_filter_group_chat
extern "C" int g_0x00798c00;   // g_filter_shouts
extern "C" int g_0x00798c04;   // g_filter_auctions
extern "C" int g_0x00798c08;   // g_filter_oocs
extern "C" int g_0x00798c0c;   // g_filter_my_misses
extern "C" int g_0x00798c10;   // g_filter_other_miss
extern "C" int g_0x00798c14;   // g_filter_other_hit
extern "C" int g_0x00798c18;   // g_filter_atk_miss_me
extern "C" int g_0x00799654;   // g_filter_pcspells
extern "C" int g_0x00799658;   // g_filter_npcspells
extern "C" int g_0x0079965c;   // g_filter_bardsongs
extern "C" int g_0x00799664;   // g_Voice
extern "C" int g_0x00799668;   // g_VRDelay
extern "C" int g_0x0079966c;   // g_FastDrop
extern "C" int g_0x00799670;   // g_filter_dmgshields
extern "C" int g_0x00799674;   // g_LootNoDrop
extern "C" int g_0x00799678;   // g_ReverseSound
extern "C" int g_0x0079967c;   // g_filter_criticalspells
extern "C" int g_0x00799680;   // g_filter_criticalmelee
extern "C" int g_0x00799760;   // g_test_server
extern "C" int g_0x007ce450;   // g_ZoneRequestStatus
extern "C" int g_0x007ce454;   // g_ZoneRequestId
extern "C" int g_0x007cf0dc;   // last_tell_index
extern "C" int g_0x007cf1e0;   // is_logging_enabled
extern "C" int g_0x007cf1fc;   // g_LFG
extern "C" int g_0x007cf200;   // g_Approval
extern "C" int g_0x007cf204;   // attack_on_assist
extern "C" int g_0x007cf20c;   // g_InvWinLabels
extern "C" int g_0x007cf25c;   // g_ShowDynamicLights
extern "C" int g_0x007cf260;   // g_ChatFontSize
extern "C" int g_0x007cf268;   // g_ShowGrass
extern "C" int g_0x007cf26c;   // g_GrassLoaded
extern "C" int g_0x007cf28c;   // g_InspectOthers
extern "C" int g_0x007cf290;   // g_ShowSpellEffects
extern "C" int g_0x007d01e4;   // g_ShowNames
extern "C" int g_0x007d025c;   // g_CombatMusic
extern "C" int g_0x007f948c;   // num_tp_coords
extern "C" unsigned char g_0x00809484;   // g_AudioDebug
extern "C" __int64 g_0x008092d0;   // g_i64CPUTicksPerMillisecond
extern "C" int g_0x0063be68;   // camera_view

// Not declared here: g_LastTell, g_LocaleIndex, g_WaitingForServerAck, g_WaitingForNPC, g_SoundMixAhead, passed_solo,
// g_DefaultChannelTell, g_DoAbilityList, g_AbilityList, g_bNewUI, g_DefaultChannel and g_HWnd: their files keep their own
// declarations, and some differ (a scalar against an array; EQ_DragItem::draw 0x0044c2fe and EQ_Main::drawHotButton 0x004932bf declare g_DoAbilityList's slots as
// short on purpose and keep views on 0x007D024C .. 0x007D0260, labelled there). An array-typed declaration added to this header
// renumbers MainThread's pinned $T (a scalar extern or a #define does not; measured); g_GroupLeader, which
// HandleWorldMessage reads as its first char
// (declared char[64] there its code changes, measured); and g_filter_guild_chat, the first int of the
// g_ChatFilters run (declared int[10] where g_ChatFilters is read). Their files keep their own extern "C" lines.
//
// Also not declared here: the aliases the Remaining objects item added, except camera_view and
// g_ServerHost -- the ini group's g_UseD3DTextureCompression to g_SpellParticleNearClipPlane, and the item's four groups
// above: "Named by the Remaining objects item", "Named from our code by the Remaining objects item", "Named from what
// writes them" and "Named from the options window control". g_ServerHost is declared below, since its definition became
// char[0x80]. Their files keep their own declarations. Measured: declared here, g_CampingInProgress changes the code of
// CEverQuest::Disband, which holds its placement definition.

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" char g_0x00798424[0x80];   // g_ServerHost

#endif // EQMISC_H
