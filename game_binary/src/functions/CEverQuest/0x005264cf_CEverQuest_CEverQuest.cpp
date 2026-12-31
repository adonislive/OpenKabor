#include "CXRect.h"   // first on purpose (measured): with CXRect::Width 0x004187e6 declared, this constructor 0x005264cf compiles 1 byte short (0x1E42 for 0x1E43) unless CXRect.h comes first (any added CXRect member name does it)
#include "EqSoundManager.h"
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
extern "C" unsigned char g_0x0079875c[];   // container of the data around 0x0079875c
extern "C" unsigned char g_0x0079977c[];   // container of the data around 0x0079977c
extern "C" unsigned char g_0x00799750[];   // container of the data around 0x00799750
extern "C" unsigned char g_0x007ce458[];   // container of the data around 0x007ce458
extern "C" unsigned char g_0x0079974c[];   // container of the data around 0x0079974c
extern "C" unsigned char g_0x007985e8[];   // container of the data around 0x007985e8
extern "C" unsigned char g_0x00799754[];   // container of the data around 0x00799754
extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
extern "C" unsigned char g_0x007989c0[];   // container of the data around 0x007989c0
extern "C" unsigned char g_0x007ce44c[];   // container of the data around 0x007ce44c
extern "C" unsigned char g_0x00798614[];   // container of the data around 0x00798614
extern "C" unsigned char g_0x007985f0[];   // container of the data around 0x007985f0
extern "C" unsigned char g_0x007989e0[];   // container of the data around 0x007989e0
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <string.h>  // strcpy (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include <stdlib.h>  // malloc (the real C runtime header)
extern int g_0x0063be84; // best guess: bFullScreenMode_ptr
extern "C" int g_0x0063be90; // best guess: null_00000000h_0063be90; C, decided for this address
extern int g_0x0063beb0; // best guess: oldScreenMode_ptr
extern int g_0x00798554; // best guess: g_isGMInvisible
extern int g_0x007985e0; // best guess: g_displayWidth_or_g_cooldownSyncTimer
extern int g_0x007985e4; // best guess: g_displayHeight_or_g_globalCooldownEnd
extern int g_0x007985f4; // best guess: g_playerCustomStateFlags
extern int g_0x007985f8; // best guess: g_playerStatusTimer
extern int g_0x007985fc; // best guess: JumpingValue
extern int g_0x00798600; // best guess: AutoRunBoolean_Numlock
extern int g_0x00798604; // best guess: g_poisonEffectTimer
extern int g_0x00798608; // best guess: g_activePoisonEffect
extern int g_0x0079860c; // lastServerMessageID
extern int g_0x00798610; // lastClientMessageID
extern int g_0x00798618; // best guess: g_hoveredEntityID
extern int g_0x0079861c; // best guess: g_isZoneLoading
extern int g_0x00798624; // best guess: g_rightClickProcessed
extern int g_0x00798628; // best guess: g_leftClickProcessed
extern int g_0x0079862c; // best guess: EQ_MOUSE_TIMER_RIGHT_CLICK
extern int g_0x00798630; // best guess: EQ_MOUSE_TIMER_LEFT_CLICK
extern int g_0x0079867c; // best guess: g_movementStateFlags
extern char g_0x00798680;
extern int g_0x00798684; // best guess: g_lastValidPositionX
extern int g_0x00798688; // best guess: lastControlUpdateTime
extern int g_0x0079868c; // best guess: g_movementSpeedBase_or_defaultUpdateInterval
extern int g_0x00798690; // best guess: g_movementSpeedModifier
extern int g_0x007986b0; // best guess: g_maxHotbarButtons
extern int g_0x007986b4; // block 15 int target
extern int g_0x007986b8; // best guess: g_WeatherType
extern int g_0x007986bc; // best guess: g_lastInventoryUpdateTime_or_g_WeatherDensity
extern int g_0x007986d4; // best guess: g_castingSpellID
extern int g_0x007986d8; // best guess: g_castingTargetID
extern int g_0x007986dc; // best guess: g_castingTimer
extern int g_0x00798730; // best guess: g_currentZoneTime_or_globalTimerTick
extern "C" int g_0x00798738; // best guess: CampingInProgress (the C name 0x00530829 defines -- SH)
extern int g_0x0079873c; // best guess: g_campingTimeRemaining
extern int g_0x00798748; // best guess: g_transparentPolygonsEnabled
extern int g_0x0079874c; // the next free switch id (EQSwitch's ctor raises it)
extern int g_0x00798750; // best guess: g_campingTimer
extern int g_0x00798754; // best guess: g_autoAfkTimer
extern int g_0x00798758; // best guess: g_worldUpdateTimer
extern int g_0x00798764; // best guess: g_animationTimer
extern int g_0x00798768; // best guess: g_lastHidingPositionX
extern int g_0x0079876c; // best guess: g_lastHidingPositionY
extern int g_0x00798770; // best guess: g_lastHidingPositionZ
extern int g_0x00798774; // best guess: g_environmentTimer
extern int g_0x00798778; // best guess: g_weatherTimer
extern int g_0x0079877c; // best guess: g_particleEffectsTimer
extern int g_0x007989c4; // best guess: g_trackingAccuracy
extern int g_0x007989d8; // best guess: g_everquestDisplayMode
extern int g_0x007989dc; // best guess: g_trackingFlags
extern int g_0x007989e4; // best guess: g_trackingUpdateTimer
extern int g_0x007989e8; // best guess: g_trackingTimeout
extern int g_0x007989ec; // best guess: g_lastTrackingUpdateTime
extern short g_0x007989f4; // best guess: g_trackingTargetStatus
extern int g_0x007989f8; // best guess: g_additionalTrackingData
extern int g_0x00798a1c; // best guess: g_performanceLevel
extern short g_0x00798a20; // best guess: g_selectedSpellGem
extern int g_0x00798ad0; // best guess: AnonBoolean
extern int g_0x00798ad4; // best guess: g_shadowsEnabled
extern int g_0x00798ad8; // best guess: g_textureQuality
extern int g_0x00798adc; // best guess: g_useMipMapping
extern int g_0x00798ae0; // best guess: DrawTheSky_SkyLayers
extern int g_0x00798ae4; // best guess: g_particleDetailLevel
extern int g_0x00798ae8; // best guess: LevelofDetail
extern int g_0x00798aec; // best guess: g_distortionEffectsEnabled
extern int g_0x00798af0; // best guess: g_targetWindowStyle
extern int g_0x00798af8; // best guess: ShowNPCNamesGUIButtonBoolean
extern int g_0x00798b08; // best guess: g_uiAnimationSpeed
extern int g_0x00798b0c; // best guess: cam_mod_current_sensitivity
extern int g_0x00798b10; // best guess: g_useTrilinearFiltering
extern int g_0x00798b14; // best guess: g_useAnisotropicFiltering
extern int g_0x00798b18; // best guess: g_useVertexShaders
extern int g_0x00798b1c; // best guess: g_usePixelShaders
extern int g_0x00798b20; // best guess: EverQuest_ptr_plus_376
extern int g_0x00799730; // best guess: weather_received
extern int g_0x00799734; // best guess: g_gameStateTimer
extern int g_0x00799738; // best guess: KeyMods
extern int g_0x0079973c; // best guess: CTRLisPressed
extern int g_0x00799740; // best guess: ALTisPressed
extern int g_0x00799744; // best guess: LastKeyPressed
extern int g_0x00799748;
extern int g_0x00799758; // best guess: g_zoneGravityOverride
extern int g_0x0079975c; // best guess: g_zoneWeatherType
extern float g_0x00799780; // best guess: strafe_speed
extern char g_0x00799b8c; // best guess: g_characterDataComplete
extern int g_0x007b9640; // best guess: g_chatHistoryIndex
extern int g_0x007cf1e4; // best guess: g_clientVersion
extern int g_0x007cf1e8; // best guess: g_buffsNeedRefresh
extern int g_0x007cf1ec; // best guess: g_spellsNeedRefresh
extern int g_0x007cf1f0; // best guess: g_skillsNeedRefresh
extern int g_0x007cf1f4; // best guess: g_inventoryNeedRefresh
extern int g_0x007cf1f8; // best guess: g_damageDisplayTimer
extern int g_0x007cf208; // best guess: g_showInspectMessage
extern int g_0x007cf22c; // best guess: g_lockWindows
extern int g_0x007cf230; // best guess: g_hidePlayerWindow
extern int g_0x007cf234; // best guess: g_hideGroupWindow
extern int g_0x007cf238; // best guess: g_hideTargetWindow
extern int g_0x007cf23c; // best guess: g_hideSpellsWindow
extern int g_0x007cf240; // best guess: g_hideBuffWindow
extern int g_0x007cf244; // best guess: g_hideHotbuttonWindow
extern int g_0x007cf248; // best guess: g_hideChatWindow
extern int g_0x007cf24c; // best guess: g_hideMainMenuWindow
extern int g_0x007cf250; // best guess: g_waterEffectsEnabled
extern int g_0x007cf254; // best guess: g_bloodEffectsEnabled
extern int g_0x007cf258; // best guess: g_smokeEffectsEnabled
extern int g_0x007cf264; // 46
extern int g_0x007cf270; // best guess: g_grassRenderDistance
extern int g_0x007cf278; // g_memoryBufferSize
extern int g_0x007cf294; // 0x007cf294: key repeat, the game time (ms) of the next repeat (UpdateKeyRepeat 0x005404d8)
extern int g_0x007cf298; // 0x007cf298: key repeat, the delay (ms) (UpdateKeyRepeat 0x005404d8)
extern int g_0x007d01e0; // best guess: g_chatColorScheme
extern int g_0x007f95bc; // best guess: CampToDesktopBoolean
extern "C" int g_0x00809468;  // best guess: null_00000000h_00809468
// 0x005264cf CEverQuest::CEverQuest
// this=ESI, callee-saved EBX/EBP/ESI/EDI, SEH __EH_prolog (compiler-generated)
// Building incrementally: prologue + boolean config block template.

// ---- memory buffer globals ----
extern "C" int  g_0x007cf274;   // g_memoryBuffer (void*)
extern "C" int  g_0x007cf280;   // g_memoryBufferStart
extern "C" int  g_0x007cf288;   // g_memoryBufferPtr
extern "C" int  g_0x007cf284;   // g_memoryBufferCurrent
extern "C" int  g_0x007cf27c;   // g_memoryBufferEnd

// ---- misc globals 0ed in prologue ----
extern "C" float g_0x007f6f6c;
extern "C" float g_0x007f6f70;
extern "C" float g_0x007f6f74;
class StringTable; extern "C" StringTable* g_0x007f9490;   // g_pStringTable, kept by address on purpose: its header StringTable.h is not included here (including it changes this function's code, 7,747 -> 7,746 bytes, measured)

// ---- config target globals (boolean section) ----
// ---- int-clamp section targets (blocks 18-27) ----
#include "EQMisc.h"   // HitsMode; _EverQuestinfo, g_EverQuestinfo
#include "CDisplay.h"   // after EQMisc.h on purpose: a struct added to CDisplay.h ahead of EQMisc.h swaps the operands of the add stored
                       // into g_0x007cf27c below (add eax, ecx: 1 byte shorter; measured with a 0x1C-byte camera struct)
extern "C" char g_0x007ce45c[50][64];   // g_LastTell (EQMisc.h)
extern "C" unsigned char g_0x008092d8;  // special override condition
extern "C" int g_0x007d0260;   // 50

// ---- tail global-init targets (post-config, 0x527919+) ----
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
extern "C" char g_0x00798570;
extern "C" char g_0x00798780;
extern "C" int  g_0x007989d4;
extern "C" char g_0x0079856c;
extern "C" short g_0x00799788;
extern "C" char g_0x00799774;
extern "C" char g_0x00798ac4;
void __cdecl ResetKeys();   // definer's C++ declaration; 0x0055889b
extern "C" void* memset(void*, int, unsigned int);   // intrinsic for inline rep stosd fills
#pragma intrinsic(memset)
typedef void* (__cdecl* memset_call_t)(void*, int, unsigned int);   // the library memset (0x005c6810) called through a cast, so the intrinsic above does not inline it
// ---- middle section globals (0x527c16+) ----
extern "C" short g_0x007cd64c;
// ---- remaining middle (0x527cea - 0x528153) ----
extern "C" float g_0x00798acc;
extern "C" int   g_0x00798afc;
extern "C" int   g_0x00798b00;
extern "C" int   g_0x00798b28;
extern "C" char  g_0x0079859c[64];   // g_DefaultChannelTell (EQMisc.h)
extern "C" char  g_0x007985ec;
extern "C" char  g_0x00798734;
extern "C" unsigned char g_0x00798598;
extern "C" int g_0x00798540;   // g_HWnd / g_EverQuestinfo (EQMisc.h): the int at 0x00798540, which also starts the _EverQuestinfo object

// ---- profile API IAT slots (call via cached pointer: mov reg,[iat]; call reg) ----
// dllimport: c2 knows the __imp__ slot is invariant, so it may hoist it into a callee-saved
// register at high call counts AND re-reference [mem] where no register is free -- exactly the
// original's mixed `call edi` / `call [0x5e3218]` shape. A plain mutable global cannot be hoisted
// across calls, and a local snapshot gets a stack home. Proven byte-exact in the solved twin
// functions/0x004074c2_CBazaarWnd_AddItemToBazaarList.cpp (same two APIs).
extern "C" {
__declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, unsigned long, const char*);
__declspec(dllimport) int           __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);
}
#define GPPSA GetPrivateProfileStringA
#define WPPSA WritePrivateProfileStringA

// ---- functions ----
extern "C" void CEverQuest_CleanupBadFiles();                  // 0x00544a67
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

// ---- end-of-ctor subobject types (real operator-new construction, EH states 0-4) ----
// The 0x200 Petitions are cleared by index below (measured: a Petition* walker changes this function's code).

// Ghidra-attested array symbols cleared at 0x527e0c/0x527e1f (char[30][64] each, adjacent)

#include "SkillManager.h"   // SkillManager (0xD8 bytes; ctor 0x004d0e88) -- was a size-only local stand-in
#include "AltAdvManager.h"   // the real class (ctor 0x004b74f9)
// ctor 0x49ec7e, LoadBMPFile 0x4a8256
#include "EQWorldData.h"   // the real class (ctor 0x005223c6)
int __cdecl LoadAllEffects();   // definer's C++ declaration; 0x004d725d
int __cdecl Util_GetConfigIntWithDefault(const char* sectionName, const char* keyName, int defaultValue, const char* iniFilePath);   // definer's C++ declaration; 0x005561e9

#define INI    ((const char*)0x5fb6d8)   // Left on purpose (measured): this and the macro addresses below (SECT, STRUE, SFALSE, S0, S1, SECT2) stay numbers -- written as their texts / names, CEverQuest::CEverQuest is 1 byte shorter
#define SECT   ((const char*)0x5fb6b4)
#define DNULL  ((const char*)"*NULL*")   // 0x005fbec0
#define STRUE  ((const char*)0x603d60)
#define SFALSE ((const char*)0x603da4)
#define S0     ((const char*)0x5fba28)
#define S1     ((const char*)0x5fd284)

// int config block (no clamp): read key, '*'->store dval+write default, else atoi->store
#define INTCFG0(key, dval, dstr, glob) \
    { const char* iniSection = SECT; \
    GPPSA(iniSection, (const char*)(key), DNULL, buf, 0x20, ini); \
    if (buf[0] == '*') { glob = (dval); WPPSA(iniSection, (const char*)(key), (dstr), ini); } \
    else glob = atoi(buf); }  // 0x005c67f6

#define SECT2 ((const char*)0x60e354)   // left on purpose (measured): see INI above

// int config block WITH clamp [lo,hi]: '*' or out-of-range -> dval + write default; else atoi value.
// the two WritePrivateProfileStringA calls share identical args -> compiler suffix-merges the tail.
#define CLAMPCFG(sect, key, lo, hi, dval, dstr, glob) { \
    const char* section = (const char*)(sect); \
    GPPSA(section, (const char*)(key), DNULL, buf, 0x20, ini); \
    if (buf[0] == '*') { glob = (dval); WPPSA(section, (const char*)(key), (const char*)(dstr), ini); } \
    else { int v = atoi(buf); glob = v; /* 0x005c67f6 */ \
           if (v < (lo) || v > (hi)) { glob = (dval); WPPSA(section, (const char*)(key), (const char*)(dstr), ini); } } }

// boolean config block: read key, '*'->write default, T/t/1->1, else 0, store to glob
#define BOOLCFG(key, dflt, dstr, glob) \
    { const char* iniSection = SECT; \
    GPPSA(iniSection, (const char*)(key), DNULL, buf, 0x20, ini); \
    if (buf[0] == '*') { result = (dflt); WPPSA(iniSection, (const char*)(key), (dstr), ini); } \
    else if (buf[0]=='T' || buf[0]=='t' || buf[0]=='1') result = 1; \
    else result = 0; \
    glob = result; }


#include "CEverQuest.h"
inline void CEverQuest::CshOnLoginConfirm(int) {}   // 0x00528312: vtable slot 0 inline (pick any) again, as in the original; defined here, not in CEverQuest.h: there it changes CDisplay::MovePlayer 0x00504765 (+8 B)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo); after the other includes on purpose (measured): with argumentText added to Packets.h, this constructor compiles 1 byte short (0x1E42 for 0x1E43) wherever the record sits in Packets.h, unless Packets.h comes last
// Left on purpose (measured): 84 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
extern "C" char g_0x00799b90[];   // 0x00799b90 (the block; uses below at offsets into it)
extern "C" char g_0x007982fc[];   // 0x007982fc (the block; uses below at offsets into it)
extern "C" char strings_ShowInspectMessage[];   // 0x006121c4
extern "C" char strings_GROUP[];   // 0x0060ca3c (the block; uses below at offsets into it)
extern "C" char strings_24[];   // 0x0060c0f8 (the block; uses below at offsets into it)
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
extern "C" char strings_SpeakerType[];   // 0x00612048
extern "C" int g_0x00798708[];   // 0x00798708
CEverQuest::CEverQuest(HWND__* hwnd)   // 0x005264cf
{
    char buf[0x20];
    int result;

    // (the compiler's vptr store, ??_7CEverQuest 0x005e8d74, was the raw number *(int*)self = 0x5e8d74)
    CEverQuest_CleanupBadFiles();                        // 0x00544a67
    g_0x007cf278 = 0x7ef4;
    g_0x007cf274 = (int)malloc(0x7ef4);  // 0x005c8414
    if (g_0x007cf274 == 0) {
        fdebug((char*)0x6121e8);   // 0x00564b10
        g_0x007cf280 = 0;
        g_0x007cf288 = 0;
        g_0x007cf284 = 0;
        g_0x007cf27c = 0;
    } else {
        int bufEnd = g_0x007cf274 + 4;
        g_0x007cf280 = bufEnd;
        g_0x007cf288 = g_0x007cf274;
        g_0x007cf284 = bufEnd;
        ((memset_call_t)memset)((void*)g_0x007cf274, 0, g_0x007cf278);  // 0x005c6810
        g_0x007cf27c = g_0x007cf274 + g_0x007cf278;
    }

    JoinedChannel = 0;
    g_pSelf = 0;
    g_pCharInfo = 0;
    num_active = 0;
    PetitionCount = 0;

    char* cursor;
    int petitionIndex = 0;
    do {
        Petitions[petitionIndex].Id = -1;
        Petitions[petitionIndex].Priority = 0;
        Petitions[petitionIndex].Status = 0;
        Petitions[petitionIndex].time_in = 0;
        Petitions[petitionIndex].UserName[0] = 0;
        Petitions[petitionIndex].dest_pc[0] = 0;
        Petitions[petitionIndex].Subject[0] = 0;
        petitionIndex++;
    } while (petitionIndex < 0x200);

    g_EverQuestinfo.InviteParty[0] = (char)0;   // 0x007f6fbd
    g_EverQuestinfo.InviterName[0] = (char)0;   // 0x007f6f7d
    g_0x0079860c = -1;
    g_0x00798610 = -1;
    is_left_mouse_down = (char)0;   // 0x00798614
    is_right_mouse_down = (char)0;   // 0x00798615
    is_left_mouse_down_from_dinput = (char)0;   // 0x00798617
    is_right_mouse_down_from_dinput = (char)0;   // 0x00798616
    g_SafelockPassword[0] = 0;

    gKunarkEnabled = 0;   // 0x007cf1e8
    gVeliousEnabled = 0;   // 0x007cf1ec
    gLuclinEnabled = 0;   // 0x007cf1f0
    gPlanesOfPowerEnabled = 0;   // 0x007cf1f4
    g_0x007cf1f8 = 0;
    g_LFG = 0;
    g_Approval = 0;
    g_0x007cf294 = 0;
    g_0x007cf298 = 0;

    IniFilenamesReady = 0;
    UIIniFilename[0] = 0;
    CustomIniFilename[0] = 0;
    strcpy(LogFilename, (char*)0x6121e0);  // 0x005c63c0
    NewUIReady = 0;
    strcpy((char*)((char*)&g_0x00799788 + 2), (char*)0x6121dc);  // 0x005c63c0; 0x0079978a

    g_0x00799b8c = (char)0;
    g_InvitePending = (char)0;   // 0x007f6afa
    g_SpellParticleDensity = 1.0f;   // 0x007f6f6c
    g_SpellParticleOpacity = 1.0f;   // 0x007f6f70
    g_GuildMOTDPending = 1;   // 0x00799b8a
    g_0x007d01e0 = 0;
    g_SpellParticleNearClipPlane = 2.0f;   // 0x007f6f74

    ChatServerName[0] = 0;
    ChatMailKey[0] = 0;
    ChatUserName[0] = 0;
    NotifyType = 0;
    NotifyName[0] = 0;
    ChatServerPort = 0;
    ChatServerApi = 0;
    ((memset_call_t)memset)(NotifyMessages, 0, 0x1e0);  // 0x005c6810
    ((memset_call_t)memset)(NotifyChannels, 0, 0x28);  // 0x005c6810
    // Left on purpose (measured): NotifyTime is cleared as two int halves with NotifyCount stored between them, as eqgame
    // does; `NotifyTime = 0;` stores both halves together and changes this function's code.
    cursor = (char*)&NotifyTime;
    *(int*)cursor = 0;
    NotifyCount = 0;
    *((int*)&NotifyTime + 1) = 0;
    g_0x007f9490 = 0;
    LoadStringTables();

    const char* ini = INI;                            // filename cached across config section
    // ===== boolean config section (blocks 1-14) =====
    { const char* section = SECT;                     // block 1 manually expanded: load wp AFTER first GetProfile
      GPPSA(section, "InspectOthers", DNULL, buf, 0x20, ini);   // 0x0060cba8
      if (buf[0] == '*') { result = 1; WPPSA(section, "InspectOthers", STRUE, ini); }   // 0x0060cba8
      else if (buf[0]=='T' || buf[0]=='t' || buf[0]=='1') result = 1;
      else result = 0;
      g_InspectOthers = result; }
    BOOLCFG((int)(strings_ShowInspectMessage + 20), 0, SFALSE, is_logging_enabled)   // 2; 0x006121d8
    BOOLCFG((int)"AttackOnAssist", 1, STRUE,  attack_on_assist)   // 3 AttackOnAssist; 0x0060cd68
    BOOLCFG(0x6121c4, 1, STRUE,  g_ShowInspectMessage)   // 0x007cf208; 4 ShowInspectMessage
    BOOLCFG(0x6121b8, 0, SFALSE, g_LockWindows)   // 0x007cf22c; 5 LockWindows
    BOOLCFG(0x60cdbc, 1, STRUE,  g_InvWinLabels)   // 6 InvWinLabels
    BOOLCFG(0x6121a8, 0, SFALSE, g_HidePlayerWin)   // 0x007cf230; 7 HidePlayerWin
    BOOLCFG(0x612198, 0, SFALSE, g_HidePartyWin)   // 0x007cf234; 8 HidePartyWin
    BOOLCFG(0x612188, 0, SFALSE, g_HideTargetWin)   // 0x007cf238; 9 HideTargetWin
    BOOLCFG(0x612178, 0, SFALSE, g_HideSpellsWin)   // 0x007cf23c; 10 HideSpellsWin
    BOOLCFG(0x61216c, 0, SFALSE, g_HideBuffWin)   // 0x007cf240; 11
    BOOLCFG(0x61215c, 0, SFALSE, g_HideHotboxWin)   // 0x007cf244; 12
    BOOLCFG(0x612150, 0, SFALSE, g_HideChatWin)   // 0x007cf248; 13
    BOOLCFG(0x612140, 0, SFALSE, g_HideMainMenuWin)   // 0x007cf24c; 14

    g_0x007cf250 = 1;
    g_0x007cf254 = 1;
    g_0x007cf258 = 1;

    // ===== mixed config section (blocks 15-17) =====
    INTCFG0(0x612130, 0, S0,    g_ChatLineSpacing)     // 0x007986b4; 15 int, default 0
    BOOLCFG(0x60cd78, 1, STRUE, g_ShowDynamicLights)     // 16 bool, default TRUE
    INTCFG0(0x60cd8c, 1, S1,    g_ChatFontSize)     // 17 int, default 1

    // ===== int-clamp config section (blocks 18-27) =====
    CLAMPCFG(SECT,  0x60dae4, 0, 4,     4,    0x60c110, g_ShowNames)   // 18
    CLAMPCFG(SECT2, 0x60e324, 0, 5,     1,    S1,       MyHits.Mode)   // 19
    CLAMPCFG(SECT2, 0x60e15c, 0, 1,     0,    S0,       MyHits.AlwaysDraw)   // 20
    CLAMPCFG(SECT2, 0x60e1c8, 0, 0x640, 4,    0x60c110, MyHits.X)   // 21
    CLAMPCFG(SECT2, 0x60e1c0, 0, 0x4b0, 0x3c, 0x61212c, MyHits.Y)   // 22
    CLAMPCFG(SECT2, 0x60e1b4, 1, 0xa,   3,    0x60c114, MyHits.Count)   // 23 LO=1
    CLAMPCFG(SECT2, 0x60e1a4, 0, 2,     1,    S1,       MyHits.FontSize)   // 24
    CLAMPCFG(SECT2, 0x60e190, 0, 1,     1,    S1,       MyHits.ShowHeader)   // 25
    CLAMPCFG(SECT2, 0x60e180, 0, 1,     0,    S0,       MyHits.ShowBG)   // 26
    CLAMPCFG(SECT2, 0x60e170, 1, 0x640, 0x14a,0x612128, MyHits.BGWidth)   // 27 LO=1
    CLAMPCFG(SECT2, 0x60e330, 0, 4,     1,    S1,       OtherHitsMe.Mode)   // 28
    CLAMPCFG(SECT2, 0x60e1d0, 0, 1,     0,    S0,       OtherHitsMe.AlwaysDraw)   // 29
    CLAMPCFG(SECT2, 0x60e260, 0, 0x640, 4,    0x60c110, OtherHitsMe.X)   // 30
    CLAMPCFG(SECT2, 0x60e250, 0, 0x4b0, 0x70, 0x612124, OtherHitsMe.Y)   // 31
    CLAMPCFG(SECT2, 0x60e23c, 1, 0xa,   3,    0x60c114, OtherHitsMe.Count)   // 32 LO=1
    CLAMPCFG(SECT2, 0x60e228, 0, 2,     1,    S1,       OtherHitsMe.FontSize)   // 33
    CLAMPCFG(SECT2, 0x60e210, 0, 1,     1,    S1,       OtherHitsMe.ShowHeader)   // 34
    CLAMPCFG(SECT2, 0x60e1fc, 0, 1,     0,    S0,       OtherHitsMe.ShowBG)   // 35
    CLAMPCFG(SECT2, 0x60e1e8, 1, 0x640, 0x14a,0x612128, OtherHitsMe.BGWidth)   // 36 LO=1
    CLAMPCFG(SECT2, 0x60e340, 0, 4,     1,    S1,       OtherHitsOther.Mode)   // 37
    CLAMPCFG(SECT2, 0x60e270, 0, 1,     0,    S0,       OtherHitsOther.AlwaysDraw)   // 38
    CLAMPCFG(SECT2, 0x60e314, 0, 0x640, 4,    0x60c110, OtherHitsOther.X)   // 39
    CLAMPCFG(SECT2, 0x60e304, 0, 0x4b0, 0xa4, 0x612120, OtherHitsOther.Y)   // 40
    CLAMPCFG(SECT2, 0x60e2f0, 1, 0xa,   3,    0x60c114, OtherHitsOther.Count)   // 41 LO=1
    CLAMPCFG(SECT2, 0x60e2d8, 0, 2,     1,    S1,       OtherHitsOther.FontSize)   // 42
    CLAMPCFG(SECT2, 0x60e2bc, 0, 1,     1,    S1,       OtherHitsOther.ShowHeader)   // 43
    CLAMPCFG(SECT2, 0x60e2a4, 0, 1,     0,    S0,       OtherHitsOther.ShowBG)   // 44
    CLAMPCFG(SECT2, 0x60e28c, 1, 0x640, 0x14a,0x612128, OtherHitsOther.BGWidth)   // 45 LO=1

    if (g_bNewUI) { MyHits.Mode = 1; OtherHitsMe.Mode = 1; OtherHitsOther.Mode = 1; }

    // section switches back to "Defaults" (EDI reloaded with GetProfile ptr)
    CLAMPCFG(SECT,  0x5fea54, 0, 4,   0,    S0,       g_VideoMode)   // 0x007cf264; 46
    CLAMPCFG(SECT,  0x60ca90, 0, 0xa, 0,    S0,       g_MousePointerSpeedMod)   // 47
    CLAMPCFG(SECT,  0x60caa8, 0, 1,   1,    S1,       g_ShowSpellEffects)   // 48
    BOOLCFG(0x60cabc, 1, STRUE, g_CombatMusic)                          // 49
    // 50: orig writes its OWN local ([esp+0x18], distinct from result's [esp+0x10]) in BOTH
    // arms, joins, then stores the global once (0x1278 / 0x128f -> 0x1293 / 0x1298).
    { const char* section = SECT; int speakerType;
      GPPSA(section, strings_SpeakerType + 204, DNULL, buf, 0x20, ini);   // 0x00612114
      if (buf[0] == '*') { speakerType = 8; WPPSA(section, strings_SpeakerType + 204, strings_24 + 8, ini); }   // 0x00612114; 0x0060c100
      else speakerType = atoi(buf);  // 0x005c67f6
      g_SoundMixAhead = speakerType; }
    CLAMPCFG(SECT,  0x60da18, 0, 1,   0,    S0,       g_ServerFilter)   // 51

    // 52: custom 3-way (0x60ca44 -> 0x7989c8)
    GPPSA(SECT, strings_GROUP + 8, DNULL, buf, 0x20, ini);   // 0x0060ca44
    if (buf[0] == '*') { result = 1; WPPSA(SECT, strings_GROUP + 8, STRUE, ini); }   // 0x0060ca44
    else if (buf[0]=='T' || buf[0]=='t' || buf[0]=='1') result = 1;
    else if (buf[0]=='G' || buf[0]=='g' || buf[0]=='2') result = 2;
    else result = 0;
    g_TrackPlayers = result;

    // 53: custom difficulty parser (0x60ca54 -> 0x7989cc)
    GPPSA(SECT, "TrackSortType", DNULL, buf, 0x20, ini);   // 0x0060ca54
    if (buf[0] == '*') { result = 0; WPPSA(SECT, "TrackSortType", "NORMAL", ini); }   // 0x0060ca54; 0x0060ca64
    else if (buf[0]=='N' || buf[0]=='n' || buf[0]=='0') result = 0;
    else if (buf[0]=='D' || buf[0]=='d' || buf[0]=='1') result = 1;
    else if (buf[0]=='C' || buf[0]=='c' || buf[0]=='2') result = 2;
    else if (buf[0]=='R' || buf[0]=='r') {
        // NO inner else: orig's `jne` @+0x13d7 targets the JOIN, skipping the
        // `and [esp+0x10],0`, so an unrecognised second char keeps block 52's value.
        if (buf[1]=='D' || buf[1]=='d') result = 3;
        else if (buf[1]=='C' || buf[1]=='c') result = 4;
    }
    else if (buf[0]=='3') result = 3;
    else if (buf[0]=='4') result = 4;
    else result = 0;
    g_TrackSortType = result;

    INTCFG0(0x612104, 0, S0, g_TrackFilter)                             // 54

    // ===== block 55: short config -> g_0x0079859a (key 0x5fc4cc) =====
    g_DefaultLanguage = 0;   // 0x0079859a
    GPPSA(SECT, "DefaultLanguage", DNULL, buf, 0x20, ini);   // 0x005fc4cc
    if (buf[0] == '*') { g_DefaultLanguage = 0; WPPSA(SECT, "DefaultLanguage", S0, ini); }   // 0x0079859a; 0x005fc4cc
    else g_DefaultLanguage = (short)atoi(buf);  // 0x005c67f6

    // ===== block 56: EDI-bool config (key 0x60cb20) =====
    int edibool;
    GPPSA(SECT, "ShowGrass", DNULL, buf, 0x20, ini);   // 0x0060cb20
    if (buf[0] == '*') { edibool = 1; WPPSA(SECT, "ShowGrass", STRUE, ini); }   // 0x0060cb20
    else if (buf[0]=='T' || buf[0]=='t' || buf[0]=='1') edibool = 1;
    else edibool = 0;

    // ===== global-store block A (0x5279a9 - 0x527c11) =====
    g_GrassLoaded = 0;
    g_0x00798618 = -1;
    g_0x00798554 = 0;
    g_0x00799758 = 0;
    g_test_server = 0;
    g_0x0079975c = 0;
    g_ShowGrass = edibool;
    g_0x007cf270 = 0x43480000;
    { char* p = g_LastTell[0]; do { *p = 0; p += 0x40; } while ((int)p < (int)g_LastTell[50]); }
    passed_solo = 0;
    (*(char*)((unsigned char*)&g_0x007989e0 + 0x0)) = 0;   // 0x007989e0, left by address on purpose: only cleared here; nothing in our code reads it, so it has no name
    g_SkillInUse = -1;   // 0x007989e2
    last_tell_index = 0;
    g_GameLoopExit = 0;
    g_0x0079861c = 0;
    passed_tutorial = 0;
    g_0x00799734 = 0;
    g_0x007989e4 = 0;
    g_0x007989e8 = 0;
    g_0x007989ec = 0;
    g_pTrackingHiddenTarget = 0;
    g_0x007989f4 = 0;
    g_0x007989f8 = 0;
    strcpy((char*)((char*)&g_0x007989f8 + 4), g_0x0062ffe0);  // 0x005c63c0; 0x0062ffe0; 0x007989fc; block + offset on purpose (measured): as its own symbol (g_0x007989fc) this function's code changes

    g_0x00798a20 = -1;
    g_MouseForward = 0;   // 0x00798570
    g_0x00798680 = 0;
    is_right_mouse_look_down = 0;   // 0x007985ea
    g_Harmless = 0;   // 0x007985f0
    g_0x00798a1c = 0;
    g_MouseLookEnabled = 1;   // 0x00798571
    g_0x007989dc = 0;
    strcpy((char*)0x798634, g_0x0062ffe0);  // 0x005c63c0; 0x0062ffe0

    g_ChatDisabled = 0;   // 0x007985f1
    g_0x00798780 = 0;
    g_LeaveWorld = 0;   // 0x00799777
    g_ZoneServer = 0;   // 0x00799776
    g_0x007989d4 = 0;
    (*(short*)((unsigned char*)&g_0x0079875c + 0x2)) = 0;   // 0x0079875e, left by address on purpose: only written, never read in our code, so it has no name
    g_0x0079856c = 1;
    g_0x00798764 = 0;
    g_0x00798768 = 0;
    g_0x0079876c = 0;
    g_0x00798770 = 0;
    g_0x00798774 = 0;
    g_0x00798778 = 0;
    g_0x0079877c = 0;
    g_0x00798748 = 0;
    g_0x00799788 = 0;
    g_CampStartTime = 0;   // 0x0079873c
    g_CampingInProgress = 0;   // 0x00798738
    g_0x007f95bc = 0;
    g_0x00798750 = 0;
    g_0x00798754 = 0;
    g_0x00798758 = 0;
    g_0x007989c4 = 0;
    (*(short*)((unsigned char*)&g_0x007989c0 + 0x2)) = 0;   // 0x007989c2, left by address on purpose: only cleared here; nothing in our code reads it, so it has no name
    g_0x00799738 = 0;
    g_0x0079973c = 0;
    g_0x00799744 = 0;
    g_0x00799748 = 0;
    g_EverQuestinfo.SetAutoAttack(0);   // SetAutoAttack

    g_ControlledPositionChanged = 0;   // 0x00799774
    g_SelfPositionChanged = 0;   // 0x00799775
    g_0x00798ac4 = 0;
    g_RunMode = 1;   // 0x0079856d
    g_PitchUpSpeed = 0;   // 0x0079974c
    g_PitchDownSpeed = 0;   // 0x0079974e
    (*(short*)((unsigned char*)&g_0x00799750 + 0x0)) = 0;   // 0x00799750, left by address on purpose: only cleared, never read in our code, so it has no name
    (*(short*)((unsigned char*)&g_0x00799750 + 0x2)) = 0;   // 0x00799752, left by address on purpose: only cleared, never read in our code, so it has no name
    g_TurnLeftSpeed = 0;   // 0x00799754
    g_TurnRightSpeed = 0;   // 0x00799756
    (*(short*)((unsigned char*)&g_0x0079977c + 0x0)) = 0;   // 0x0079977c, left by address on purpose: only cleared, never read in our code, so it has no name
    (*(short*)((unsigned char*)&g_0x0079977c + 0x2)) = 0;   // 0x0079977e, left by address on purpose: only cleared, never read in our code, so it has no name
    g_0x00798684 = 0;
    g_0x00798688 = 0;
    g_0x0079868c = 0x96;
    g_0x00798690 = 0;
    g_0x00798600 = 0;
    ResetKeys();   // 0x0055889b; ResetKeys

    g_0x00799740 = 0;
    g_0x0079973c = 0;
    g_WeatherType = -1;   // 0x007986b8
    g_0x00799738 = 0;
    g_0x00798608 = 0;
    g_0x00798604 = 0;
    g_0x007cf1e4 = 0;
    g_0x007989d8 = 0;
    g_WeatherIntensity = 0;   // 0x007986bc
    ResetVisionRGBs();   // 0x00526333

    // ===== section B: inline fills + strcpy (0x527c16) =====
    memset((void*)0x798a24, 0, 0x90);
    memset((void*)0x798ab4, 0, 0x10);
    strcpy(InputBuffer, g_0x0062ffe0);  // 0x005c63c0; 0x0062ffe0

    // ===== section C: stores + float 0 (0x527c40) =====
    g_0x007986b0 = 0xb;
    g_0x007985f4 = 0;
    g_0x007985f8 = 0;
    g_0x007985fc = 0;
    g_0x00798624 = 0;
    g_0x0079862c = 0;
    g_0x00798628 = 0;
    g_0x00798630 = 0;
    NameBufferIndex = 0;
    g_InDuel = 0;
    g_VehicleFound = 0;   // 0x007ce44c
    g_OnVehicle = 0;   // 0x007ce44d
    (*(char*)((unsigned char*)&g_0x007ce44c + 0x2)) = 0;   // 0x007ce44e, left by address on purpose: only cleared, never read in our code, so it has no name
    g_DuckedUnderCeiling = 0;   // 0x00798572
    strafe_speed = 0.0f;   // 0x00799780
    g_TypedLineIndex = -1;   // 0x007cd64c
    g_DuelTarget = 0;
    g_DuelChallenger = 0;
    g_0x0079867c = 0;
    g_DuckedUnderCeilingTime = 0;   // 0x00798574
    g_ZoneRequestId = 0;
    g_0x00799730 = 0;
    g_ZoneRequestStatus = 1;

    // ===== section D: byte-fill loop step 0x800 (0x527ccf) =====
    { char* p = g_TypedLines[0]; do { *p = 0; p += 0x800; } while ((int)p < (int)g_TypedLines[40]); }
    // ===== section E (0x527ce3) =====
    g_0x007b9640 = 0;

    // ===== section F: sprintf walk (0x527cea) =====
    {
        char* slotPtr = (char*)0x7b9258;
        char* linePtr = (g_0x00799b90 + 509);   // 0x00799d8d
        do {
            sprintf(linePtr, "@");  // 0x005c5f6c; 0x005fc4e8
            *(short*)slotPtr = 0;
            linePtr += 0x100;
            slotPtr += 2;
        } while ((int)linePtr < (int)(g_0x00799b90 + 128509));   // 0x007b918d; block + offset on purpose (measured): from its containing piece g_0x00799d90 this function's code changes
    }
    // ===== ptr-table loop (0x527d39) =====
    {
        int* tbl = (int*)0x7b91f4;
        int slotAddr = 0x7b9258;
        int lineAddr = (int)(g_0x00799b90 + 509);   // 0x00799d8d
        do {
            tbl[-0x19] = lineAddr;
            *tbl = slotAddr;
            lineAddr += 0x100;
            slotAddr += 2;
            tbl++;
        } while (lineAddr < (int)(g_0x00799b90 + 6909));   // 0x0079b68d; block + offset on purpose (measured): from its containing piece g_0x00799d90 this function's code changes
    }
    // ===== stosd fill + byte-table loop (0x527d4d) =====
    g_ChatBufferLineCount = 0;   // 0x007cd64e
    memset((void*)0x7ce04c, 0, 0x400);
    // COUNTED loop with an INDEXED dword store: a pointer-walk form lets c2 distribute
    // the pair and vectorize both halves into `rep stosd`; the counted/indexed form keeps
    // one fused loop, strength-reduces i into the dword pointer, and caches the stride 4
    // in a register.
    {
        int i = 0;
        do {
            *(char*)(i + 0x7cd7e0) = 1;
            *(int*)(0x7cd650 + i * 4) = 0;
            i++;
        } while (i < 100);
    }
    // ===== float-init block (0x527d7e) =====
    g_MouseSensitivity = 4;   // 0x00798b0c
    g_MusicVolume = 0xa;   // 0x00798afc
    g_SoundVolume = 0xa;   // 0x00798b00
    g_Gamma = 1.0f;   // 0x00798acc
    g_AnonymousState = 0;   // 0x00798ad0
    g_0x00798ad4 = 0;
    g_PlayerTrade = 2;   // 0x00798ad8
    g_Sky = 1;   // 0x00798ae0
    g_ParticleDensity = 3;   // 0x00798ae4
    g_InvertYAxis = 0;   // 0x00798b10
    g_LookSpring = 0;   // 0x00798b14
    g_MouseLook = 1;   // 0x00798b18
    g_FastItemDestroy = 0;   // 0x00798b1c
    g_MipMapping = 0;   // 0x00798b20
    kDisableBadWordFilter = 0;
    g_ClipPlane = 0;   // 0x00798b28
    { int* p = (int*)0x798bf4; int i = 6; do { *p = 1; p++; i--; } while (i != 0); }   // g_ChatFilters[0] .. [5] (the channel filters) by address, left on purpose (measured): from g_ChatFilters (int[10]) c2 schedules this loop's rep stosd after the stores below
    // ===== strided clears + stores (0x527df6) =====
    g_filter_my_misses = 1;
    g_filter_other_miss = 0;
    g_filter_other_hit = 1;
    g_filter_atk_miss_me = 1;
    // Ghidra: `v2 = IgnoreList; do{...}while(v2<0x7d01dc); v2 = FriendsList; do{...}while(v2<0x7cfa5c);`
    // -> ONE reassigned walker, and the shared 0x7cfa5c is the ARRAY SYMBOL IgnoreList.
    { char* p = g_IgnoreList[0];
      do { *p = 0; p += 0x40; } while ((int)p < (int)g_IgnoreList[30]);
      p = g_FriendsList[0];
      do { *p = 0; p += 0x40; } while ((int)p < (int)g_IgnoreList[0]); }   // g_FriendsList[30], the same address (the friends list ends where the ignore list starts); left on purpose (measured): ended as g_FriendsList[30] the clears are scheduled differently (+2 bytes)
    g_GuildInvites = 1;   // 0x00798adc
    g_LevelOfDetail = 1;   // 0x00798ae8
    g_PCNames = 0;
    g_0x00798af8 = 0;
    g_0x00798aec = 0;
    g_0x00798af0 = 0;
    g_0x00798b08 = 0;
    GameState = 6;
    // ===== conditional block (0x527e6c) =====
    if (g_SkyValuesSet == 0) {   // 0x007989c0
        g_ZoneInfo.FogColorRed[0] = 0xc0;   // 0x007988FB
        g_ZoneInfo.FogColorGreen[0] = 0xc0;   // 0x007988ff
        g_ZoneInfo.FogColorBlue[0] = 0xc0;   // 0x00798903
        g_ZoneInfo.fogBaseStart[0] = 150.0f;   // 0x00798908, 0x43160000
        g_ZoneInfo.fogBaseEnd[0] = 390.0f;   // 0x00798918, 0x43C30000
        g_ZoneInfo.MinClip = 100.0f;   // 0x00798980, 0x42C80000
        g_ZoneInfo.MaxClip = 1560.0f;   // 0x00798984, 0x44C30000
        g_ZoneInfo.Gravity = 0.4f;   // 0x00798928, 0x3ECCCCCD
        g_ZoneInfo.TimeType = 1;   // 0x0079892C
        g_ZoneInfo.Type = 1;   // 0x007988FA
        g_ZoneInfo.SkyType = 1;   // 0x0079895E
        strcpy((g_0x00798784 + 96), (char*)0x62ffe0);  // 0x005c63c0; 0x007987e4
        strcpy((g_0x00798784 + 64), (char*)0x62ffe0);  // 0x005c63c0; 0x007987c4
        { char* w = (g_0x00798784 + 224); do { strcpy(w, (char*)0x62ffe0); w += 0x1e; } while ((int)w < 0x7988fa); }  // 0x005c63c0; 0x00798864
        g_ZoneInfo.ExperienceMultiplier = 1.0f;   // 0x00798968
        g_ZoneInfo.SafeCoordsZ = 9.0f;   // 0x00798974, 0x41100000
        g_ZoneInfo.Ceiling = 40000.0f;   // 0x00798978, 0x471C4000
        g_ZoneInfo.Floor = -40000.0f;   // 0x0079897C, 0xC71C4000
        g_ZoneInfo.SafeCoordsY = 0.0f;   // 0x0079896C
        g_ZoneInfo.SafeCoordsX = 0.0f;   // 0x00798970
    }
    // ===== byte config g_0x00798598 (0x527f45) =====
    g_ZoneInfo.normal_music_night = 0;   // 0x00798964
    (*(char*)((unsigned char*)&g_0x007985ec + 0x1)) = 0;   // 0x007985ed, left by address on purpose: only cleared here; nothing in our code reads it, so it has no name
    (*(char*)((unsigned char*)&g_0x00798734 + 0x2)) = 0;   // 0x00798736, left by address on purpose: only written, never read in our code, so it has no name
    (*(char*)((unsigned char*)&g_0x00798734 + 0x1)) = 0;   // 0x00798735, left by address on purpose: only written, never read in our code, so it has no name
    g_DefaultChannelTell[0] = 0;
    g_ZoneInfo.water_music = 4;   // 0x00798960
    g_ZoneInfo.normal_music_day = 1;   // 0x00798962
    g_NetStatusToggle = 1;   // 0x007985ec
    g_0x00798734 = 1;
    g_DefaultChannel = 8;
    GPPSA(SECT, "DefaultChannel", DNULL, buf, 0x20, ini);   // 0x0060229c
    if (buf[0] == '*') { WPPSA(SECT, "DefaultChannel", strings_24 + 8, ini); }   // 0x0060229c; 0x0060c100
    else g_DefaultChannel = (char)atoi(buf);  // 0x005c67f6
    if (g_DefaultChannel == 7) {
        GPPSA(SECT, "DefaultChannelTell", DNULL, g_DefaultChannelTell, 0x20, ini);   // 0x0060c950
        if (g_DefaultChannelTell[0] == 0x2a) { g_DefaultChannelTell[0] = 0; g_DefaultChannel = 8; }
    }
    // ===== 0-loop (0x52800b) =====
    { int* p = g_0x00798708; do { p[-0xa] = 0; *p = 0; p++; } while ((int)p < 0x798730); }   // 0x00798708
    // ===== store block + SetAutoAttack + fills + strcpy (0x52801c) =====
    g_0x00798730 = 0;
    g_0x007986d4 = 0;
    g_0x007986dc = 0;
    g_0x007986d8 = 0;
    g_0x007985e0 = 0;
    g_0x007985e4 = 0;
    g_0x0079874c = 0;
    AbortRequested = 0;
    Unknown38E44 = 0;
    Unknown38E48 = 0;
    hWnd = hwnd;
    g_HWnd = (int)hwnd;
    g_EverQuestinfo.SetAutoAttack(0);
    g_0x0079856c = 0;
    (*(char*)((unsigned char*)&g_0x007ce458 + 0x0)) = 1;   // 0x007ce458, left by address on purpose: only set here; nothing in our code reads it, so it has no name
    g_CollisionsOn = 1;   // 0x0079856e
    g_ScreenMode = 1;
    g_0x0063beb0 = 1;
    TextIORedrawPending = 0;
    g_viewport_top = 0;   // 0x0079854a
    g_0x0063be84 = 1;
    g_0x0063be90 = 0;
    memset((void*)0x79541c, 0, 0xbba * 4);
    g_viewport_left = 0x77;
    g_viewport_right = 0x207;
    g_viewport_bottom = 0x140;   // 0x0079854e
    strcpy(InputBuffer, g_0x0062ffe0);  // 0x005c63c0; 0x0062ffe0
    memset((void*)0x791468, 0, 0x14);
    { for (int i = 0; i < 0x14; i += 4) { if (i != 0x10) *(int*)(i + (int)(g_0x007982fc + 8)) = 0; } }   // 0x00798304; block + offset on purpose (measured): as its own symbol (g_0x00798304) this function's code changes
    // ===== strcpy loop x10 (0x528111) =====
    {
        int i = 0;
        do {
            strcpy(CharNames[i], "<none>");  // 0x005c63c0; 0x005fc560
            CharPrimaryModels[i] = 0;
            CharSecondaryModels[i] = 0;
            i++;
        } while (i < 10);
    }

    // ===== operator-new subobject construction (0x52814e - 0x52830f) =====
    // state 0: skill manager array
    int skillIdx = 0;
    for (SkillManager** dst = SkillDict; (int)dst < (int)(SkillDict + 100); dst++) {   // the 100 skill records (was (void**)0x7f7aec .. 0x7f7c7c)
        SkillManager* skillManager = new SkillManager((short)skillIdx);   // 0x004d0e88 (the definer's short parameter)
        skillIdx++;
        *dst = skillManager;
    }
    // state 1
    g_pAltAdvManager = new AltAdvManager();
    LoadAllEffects();                                          // 0x004d725d
    g_pCharInfo = 0;
    // state 2
    g_pDisplay = new CDisplay(hwnd);
    fdebug((char*)0x6120f0);          // 0x00564b10; fdebug
    { CDisplay* p2 = g_pDisplay;
      // the 0x0043777e call duplicated into BOTH arms: c2 cross-jumps the two calls back into one
      // emitted call (zero bytes) while the pre-merge seq sees two nodes.
      if (p2 == 0 || p2->LastResult == 1) { fdebug((char*)0x61209c); AbortRequested = 1;   // 0x00564b10
                                   ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   /* 0x0043777e -- left on purpose: one folded empty function, defined once as UdpManager::ProcessIcmpErrors; eqgame calls it here on this CEverQuest (as DoMainLoop does on the CDisplay global) */ }
      else                       { ((UdpLibrary::UdpManager*)this)->ProcessIcmpErrors();   /* 0x0043777e -- left on purpose: one folded empty function, defined once as UdpManager::ProcessIcmpErrors; eqgame calls it here on this CEverQuest (as DoMainLoop does on the CDisplay global) */ } }
    // state 3
    g_pEQWorldData = new EQWorldData();
    if (!g_pDisplay->LoadBMPFile()) { fdebug((char*)0x612060); AbortRequested = 1; }   // 0x00564b10
    // state 4
    char b1 = (Util_GetConfigIntWithDefault(SECT, strings_SpeakerType + 12, 0, ini) != 0);   // 0x005561e9; 0x00612054
    int soundCfg = Util_GetConfigIntWithDefault(SECT, strings_SpeakerType, 0, ini);   // 0x005561e9; 0x00612048
    g_pEqSoundManager = new EqSoundManager((g_0x00809468 != 0), b1, soundCfg);   // 0x004d482a
    this->loadOptions();                         // CEverQuest_loadOptions ; 0x00536ce0
}
