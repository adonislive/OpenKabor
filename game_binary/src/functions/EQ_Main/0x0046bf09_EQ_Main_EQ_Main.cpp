extern "C" unsigned char g_0x007f69f8[];   // container of the data around 0x007f69f8
// 0x0046bf09 EQ_Main_EQ_Main
// CONSTRUCTION IDIOM CRACKED (0x5c6868=initializeArrayElements game helper, NOT __ehvec_ctor)
//  1. Base + 20 scalars = REAL member construction. Types named g_0xADDR so compiler-emitted
//     ctor refs (??0g_0xADDR@@..) resolve via verify.py:122 regex g_0x[8hex]. Base=g_0x0046a075.
//  2. Scalars = struct WindowPlacement (ctor 0x46a056 nothrow throw() + dtor) -> 20x LEA ECX+CALL,
//     NO state store BUT reserves EH states 0-0x13 so arrays number from 0x14 (MATCHES).
//  3. Arrays = 20 SomeArray members; INLINE ctor calls g_0x005c6868(this,0x20,6,&fn1,&fn2).
//     Inlining gives 20 direct 0x5c6868 calls; fn1=0x46a056,fn2=0x43777e distinct consts reused
//     20x -> TWO-REGISTER HOIST (MOV EDI=fn1, MOV E??=fn2). SomeArray dtor + helper being C++
//     LINKAGE (not extern "C" -> throwing) -> per-array EH states 0x14..0x27 (MATCHES).
// REMAINING: (a) EBX<->EBP swap: zero->EBX/fn2->EBP mine vs zero->EBP/fn2->EBX orig -- pure c2
//   coloring floor, needs full-body pressure (fn is 1687/19505 B). (b) frame 0x28 vs 0x3c -- needs
//   the ~18000B body. (c) LEA/PUSH6 ordering. Body blocks 10+ (0x39f on) still unwritten.
#include <stdlib.h>  // atoi (the real C runtime header)
#include <string.h>  // memset, strcpy (the real C runtime header)
extern "C" void g_0x0062ffe0(void);   // EmptyStringValue
extern "C" void string_Windows1024(void);   // 0x0060140c
extern "C" void string_TrackWinW(void);   // 0x006012ec
extern "C" void string_TrackWinH(void);   // 0x006012f8
extern "C" void string_TrackWinY(void);   // 0x00601310
extern "C" void string_AltAdvWinX(void);   // 0x0060131c
extern "C" void string_AltAdvWinY(void);   // 0x00601328
extern "C" void string_InventoryWinW(void);   // 0x00601334
extern "C" void string_InventoryWinH(void);   // 0x00601344
extern "C" void string_InventoryWinX(void);   // 0x00601354
extern "C" void string_InventoryWinY(void);   // 0x00601364
extern "C" void string_ItemDataWinW(void);   // 0x00601374
extern "C" void string_ItemDataWinH(void);   // 0x00601384
extern "C" void string_ItemDataWinX(void);   // 0x00601394
extern "C" void string_ItemDataWinY(void);   // 0x006013a4
extern "C" void string_MainMenuWinW(void);   // 0x006013b4
extern "C" void string_MainMenuWinH(void);   // 0x006013c4
extern "C" void string_MainMenuWinX(void);   // 0x006013d4
extern "C" void string_MainMenuWinY(void);   // 0x006013e4
extern "C" void string_AffectWinW(void);   // 0x00601424
extern "C" void string_AffectWinH(void);   // 0x00601430
extern "C" void string_AffectWinX(void);   // 0x0060143c
extern "C" void string_AffectWinY(void);   // 0x00601448
extern "C" void string_ChatWinW(void);   // 0x00601454
extern "C" void string_ChatWinH(void);   // 0x00601460
extern "C" void string_ChatWinX(void);   // 0x0060146c
extern "C" void string_ChatWinY(void);   // 0x00601478
extern "C" void string_SpellsWinW(void);   // 0x00601484
extern "C" void string_SpellsWinH(void);   // 0x00601490
extern "C" void string_SpellsWinX(void);   // 0x0060149c
extern "C" void string_SpellsWinY(void);   // 0x006014a8
extern "C" void string_HotButtonWinW(void);   // 0x006014b4
extern "C" void string_HotButtonWinH(void);   // 0x006014c4
extern "C" void string_HotButtonWinX(void);   // 0x006014d4
extern "C" void string_HotButtonWinY(void);   // 0x006014e4
extern "C" void string_TargetWinW(void);   // 0x006014f4
extern "C" void string_TargetWinH(void);   // 0x00601500
extern "C" void string_TargetWinX(void);   // 0x0060150c
extern "C" void string_TargetWinY(void);   // 0x00601518
extern "C" void string_PartyWinW(void);   // 0x00601524
extern "C" void string_PartyWinH(void);   // 0x00601530
extern "C" void string_PartyWinX(void);   // 0x0060153c
extern "C" void string_PartyWinY(void);   // 0x00601548
extern "C" void string_PlayerWinW(void);   // 0x00601554
extern "C" void string_PlayerWinH(void);   // 0x00601560
extern "C" void string_PlayerWinX(void);   // 0x0060156c
extern "C" void string_PlayerWinY(void);   // 0x00601584
extern "C" int g_0x007d0254;
extern "C" int g_0x007d0258;
#include "EQMisc.h"   // EqGetTime 0x004f35e0
extern "C" unsigned char g_0x007f69f8[];   // the container of g_InvitePending (EQMisc.h)
extern "C" short g_0x007d0264[4];   // g_DoAbilityList (EQMisc.h)
extern "C" short g_0x007d026c[6];   // g_AbilityList (EQMisc.h)
// g_0x005e7378: read by its address (data placement: the literal at 0x005e7378)
extern int g_0x007989dc;
extern "C" int  g_0x007989d4;
extern "C" __declspec(dllimport) unsigned long __stdcall GetPrivateProfileStringA(const char*, const char*, const char*, char*, unsigned long, const char*);
extern "C" __declspec(dllimport) int __stdcall WritePrivateProfileStringA(const char*, const char*, const char*, const char*);
extern "C" __declspec(dllimport) int __stdcall SetRect(void* lprc, int xLeft, int yTop, int xRight, int yBottom);   // __imp at 0x5e32b0

// base, whose inline ctor called the EQ_Overlay ctor explicitly; now the real base EQ_Overlay (0x80 bytes) + _gap0 below
// (the base and the 5 virtuals make the compiler store ??_7EQ_Main@@6B@, the vtable
// 0x005e7938 -- was the hand store of the C name g_0x005e7938); EQ_Overlay.h is included just before struct EQ_Main
#include "TrackEntry.h"   // TrackList's element (EQ_Main.h)
class EQPlayer; class EQ_Item; class EQ_Container;
// The 20 windows' type: EQ_Main.h's InitializeOverlayProperties_t fields, with the nothrow ctor 0x0046a056 and the dtor 0x0043777e
// (reserves EH states 0-0x13 with no state store; the dtor is the lone ret, defined at the end of this file).
struct WindowPlacement { int X, Y, Width, Height, Changed, Visible, IsMoving, IsResizing; WindowPlacement() throw(); ~WindowPlacement(); };   // 0x0046a056
// The 20 layout arrays' element: EQ_Main.h's InitializeOverlayProperties_t with the definer 0x0046a056's ctor and the dtor 0x0043777e.
struct InitializeOverlayProperties_t { int X, Y, Width, Height, Changed, Visible, IsMoving, IsResizing; InitializeOverlayProperties_t(); ~InitializeOverlayProperties_t(); void SetVisible(int c) { Changed = 1; Visible = c; } };   // SetVisible: kept as an inline call for the [1..3] blocks (written as the two stores there, they measured other bytes: their order moves)


#include "EQ_Overlay.h"
#include "EQ_PC.h"
// Left on purpose (measured): 309 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
// Kept on purpose (EQ_Main check 2, measured): this ctor keeps its own EQ_Main, with EQ_Main.h's fields and names.
// EQ_Main.h's InitializeOverlayProperties_t has no ctor or dtor; compiled against EQ_Main.h this ctor is 18629 bytes instead
// of 19505 (no construct calls for the 20 windows and the 20 layout arrays, no EH states). The two member types above carry
// those calls; their dtors fold to 0x0043777e (dedefine.txt, compiler_generated.txt). The dtor 0x00470b56 keeps the same
// two types for its destroy calls (its own label).
struct EQ_Main : EQ_Overlay {   // this file's own EQ_Main: EQ_Main.h's fields and names, the windows and layouts with the two types above; its virtuals = EQ_Main.h's (vtable 0x005e7938)
    int   Unknown080;                              // +0x00080
    EQPlayer* InspectTarget;                       // +0x00084
    int   Unknown088;                              // +0x00088
    int   MerchantCloseSent;                       // +0x0008C
    int   LootCloseSent;                           // +0x00090
    int   Unknown094;                              // +0x00094
    int   Unknown098;                              // +0x00098
    int   MerchantReady;                           // +0x0009C
    int   LootReady;                               // +0x000A0
    int   IsFeedbackReport;                        // +0x000A4
    int   Unknown0A8;                              // +0x000A8
    int   Unknown0AC;                              // +0x000AC
    short BoardTopIndex;                           // +0x000B0
    short BoardEntryCount;                         // +0x000B2
    char  BoardIsReply;                            // +0x000B4
    char  Unknown0B5;                              // +0x000B5
    short DefaultLanguage;                         // +0x000B6
    short LanguageCount;                           // +0x000B8
    short BoardSelectedIndex;                      // +0x000BA
    char  BoardEditingSubject;                     // +0x000BC
    char  BoardBodyLines;                          // +0x000BD
    char  BoardRequestPending;                     // +0x000BE
    char  HouseBankOpen;                           // +0x000BF
    short UpdatedItemId;                           // +0x000C0
    short UpdatedItemValue;                        // +0x000C2
    EQ_Item* HouseBankItems[8];                    // +0x000C4
    int   HouseBankMoney[4];                       // +0x000E4
    int   BoardEntries[20];                        // +0x000F4
    char  BoardSubject[30];                        // +0x00144
    char  BoardBody[0x400];                        // +0x00162
    char  TruncatedText[0x100];                    // +0x00562
    char  Unknown662[0x700];                       // +0x00662
    short Unknown0D62;                             // +0x00D62
    short Unknown0D64;                             // +0x00D64
    short BoardCategory;                           // +0x00D66
    short BoardSortColumn;                         // +0x00D68
    char  BoardPostIsMine;                         // +0x00D6A
    char  Unknown0D6B;                             // +0x00D6B
    int   Unknown0D6C;                             // +0x00D6C
    int   Unknown0D70;                             // +0x00D70
    int   Unknown0D74[40];                         // +0x00D74
    int   Unknown0E14;                             // +0x00E14
    int   SpellGemState[8];                        // +0x00E18
    int   SpellGemRecastReady[8];                  // +0x00E38
    short CastingGem;                              // +0x00E58
    char  Unknown0E5A[2];                          // +0x00E5A
    int   Unknown0E5C;                             // +0x00E5C
    char  Unknown0E60[4];                          // +0x00E60
    int   NeedsRedraw;                             // +0x00E64
    short HoveredElementId;                        // +0x00E68
    short Unknown0E6A;                             // +0x00E6A
    short Unknown0E6C;                             // +0x00E6C
    short HelpHoverFrames;                         // +0x00E6E
    char  Unknown0E70[0xC];                        // +0x00E70
    char  PlayerWinBlink;                          // +0x00E7C
    char  Unknown0E7D[3];                          // +0x00E7D
    int   SelectedSpellbookSlot;                   // +0x00E80
    int   Unknown0E84;                             // +0x00E84
    char  CurrentScreen;                           // +0x00E88
    char  PreviousScreen;                          // +0x00E89
    char  ReturnScreen;                            // +0x00E8A
    char  Unknown0E8B;                             // +0x00E8B
    int   Meditating;                              // +0x00E8C
    short CursorObject;                            // +0x00E90
    short SpellbookSlotIndex;                      // +0x00E92
    short LearnCountdown;                          // +0x00E94
    short MemorizeCountdown;                       // +0x00E96
    short MemorizingSpellId;                       // +0x00E98
    short LearningSpellId;                         // +0x00E9A
    short SelectedSkillIndex;                      // +0x00E9C
    short SelectedSkillBlink;                      // +0x00E9E
    char  InspectActive;                           // +0x00EA0
    unsigned char MenuSubPage;                     // +0x00EA1
    char  Unknown0EA2[2];                          // +0x00EA2
    EQ_Container* WorldContainer;                  // +0x00EA4
    int   WorldContainerId;                        // +0x00EA8
    float PriceRate;                               // +0x00EAC
    // --- the inspect packet: 0x6D0 bytes from +0xEB0, memcpy-ed whole by CInspectWnd::Activate ---
    short Unknown0EB0;                             // +0x00EB0
    short InspectSpawnId;                          // +0x00EB2
    char  InspectItemNames[22][0x40];              // +0x00EB4
    short InspectItemIcons[22];                    // +0x01434
    char  InspectText[0x100];                      // +0x01460
    char  InspectTitle[0x20];                      // +0x01560
    // --- the manual ---
    int   ManualLineCount;                         // +0x01580
    int   ManualTopLine;                           // +0x01584
    char  ManualLines[1500][0x80];                 // +0x01588
    char  ManualFileText[0x2EE00];                 // +0x30388
    // --- guildmaster, party, lists, tracking, trade ---
    unsigned char GuildmasterSkills[100];          // +0x5F188
    unsigned char GuildmasterLanguages[32];        // +0x5F1EC
    int   DrawnTarget;                             // +0x5F20C
    char  PartyNames[5][30];                       // +0x5F210
    char  Unknown5F2A6[2];                         // +0x5F2A6
    int   PartyIds[5];                             // +0x5F2A8
    int   MenuPanelRedraw;                         // +0x5F2BC
    int   Unknown5F2C0;                            // +0x5F2C0
    int   List0ScrollDragging;                     // +0x5F2C4
    int   GmTeachableScrollDragging;               // +0x5F2C8
    int   GmKnownScrollDragging;                   // +0x5F2CC
    int   TrackScrollDragging;                     // +0x5F2D0
    short LastButtonId;                            // +0x5F2D4
    short LastActionCode;                          // +0x5F2D6
    short PressedAction;                           // +0x5F2D8
    short ReleasedAction;                          // +0x5F2DA
    int   SocialEditOpen;                          // +0x5F2DC
    int   Unknown5F2E0;                            // +0x5F2E0
    int   Unknown5F2E4;                            // +0x5F2E4
    int   CombatSkillCount;                        // +0x5F2E8
    int   SkillListCount;                          // +0x5F2EC
    int   GmTeachableCount;                        // +0x5F2F0
    int   GmKnownCount;                            // +0x5F2F4
    short SkillListTop;                            // +0x5F2F8
    short SkillListDrawnTop;                       // +0x5F2FA
    short GmTeachableTop;                          // +0x5F2FC
    short GmTeachableDrawnTop;                     // +0x5F2FE
    short GmKnownTop;                              // +0x5F300
    short GmKnownDrawnTop;                         // +0x5F302
    int   PickingCombatSkill;                      // +0x5F304
    int   PickingAbilitySkill;                     // +0x5F308
    int   LootOpen;                                // +0x5F30C
    int   MerchantOpen;                            // +0x5F310
    int   TradeOpen;                               // +0x5F314
    int   BankOpen;                                // +0x5F318
    int   TradeAcceptedSelf;                       // +0x5F31C
    int   TradeAcceptedOther;                      // +0x5F320
    int   TrackSelectionOpen;                      // +0x5F324
    TrackEntry TrackList[1000];                    // +0x5F328
    TrackEntry TrackSwap;                          // +0x631A8
    int   TrackRows[20];                           // +0x631B8
    int   TrackSelectedIndex;                      // +0x63208
    int   TrackCount;                              // +0x6320C
    int   TrackTopIndex;                           // +0x63210
    char  Unknown63214[4];                         // +0x63214
    int   Unknown63218;                            // +0x63218
    EQ_Item* TradeTargetItems[8];                  // +0x6321C
    EQ_Item* TradeMyItems[8];                      // +0x6323C
    int   TradeMyMoney[4];                         // +0x6325C
    int   TradeTargetMoney[4];                     // +0x6326C
    short Unknown6327C;                            // +0x6327C
    short Unknown6327E;                            // +0x6327E
    short LearnSlot;                               // +0x63280
    short MemorizeSlot;                            // +0x63282
    int   SpellbookOpenTime;                       // +0x63284
    short Unknown63288;                            // +0x63288
    short Unknown6328A;                            // +0x6328A
    int   SpellbookTurnForward;                    // +0x6328C
    short SpellbookPage;                           // +0x63290
    char  Unknown63292[2];                         // +0x63292
    int   SpellbookTurnTime;                       // +0x63294
    short PickSlot;                                // +0x63298
    short DrawnHpBar;                              // +0x6329A
    short DrawnManaBar;                            // +0x6329C
    short DrawnStaminaBar;                         // +0x6329E
    short DrawnTargetHpBar;                        // +0x632A0
    short DrawnPartyBars[5];                       // +0x632A2
    short DrawnPartyHp[5];                         // +0x632AC
    char  Unknown632B6[2];                         // +0x632B6
    int   ClassAnimStartTime;                      // +0x632B8
    int   Unknown632BC;                            // +0x632BC
    short Unknown632C0;                            // +0x632C0
    char  ItemListPage;                            // +0x632C2
    char  Unknown632C3;                            // +0x632C3
    short DrawnMemorizedSpells[8];                 // +0x632C4
    char  Unknown632D4;                            // +0x632D4
    char  Unknown632D5[3];                         // +0x632D5
    int*  SpellSlotRects[10];                      // +0x632D8
    int*  ScrollThumbRects[4];                     // +0x63300
    EQ_Item* ItemList[30];                         // +0x63310
    EQ_Item** SelectedItem;                        // +0x63388
    short AltAdvList[3][17][2];                    // +0x6338C
    char  AltAdvText[8][0x100];                    // +0x63458
    char  AltAdvTitle[0x50];                       // +0x63C58
    short AltAdvSelected;                          // +0x63CA8
    short AltAdvTab;                               // +0x63CAA
    short AltAdvExpPercent;                        // +0x63CAC
    char  Unknown63CAE[2];                         // +0x63CAE
    int   AltAdvPointsSpent;                       // +0x63CB0
    char  AltAdvTrainDisabled;                     // +0x63CB4
    char  AltAdvHotkeyEnabled;                     // +0x63CB5
    char  Unknown63CB6[0x32];                      // +0x63CB6
    int   FacePickerOptions;                       // +0x63CE8
    short SelectedItemIndex;                       // +0x63CEC
    short SkillList[100];                          // +0x63CEE
    short GmKnownSkills[100];                      // +0x63DB6
    short GmTeachableSkills[100];                  // +0x63E7E
    short LootSlots[30];                           // +0x63F46
    char  Unknown63F82[2];                         // +0x63F82
    int   Unknown63F84;                            // +0x63F84
    int   MouseIsDown;                             // +0x63F88
    int   Unknown63F8C;                            // +0x63F8C
    int   Unknown63F90;                            // +0x63F90
    char  ItemBlink;                               // +0x63F94
    char  Unknown63F95[3];                         // +0x63F95
    int   TradeInputEnabled;                       // +0x63F98
    // --- the slot tables: [screen][slot] ---
    int   ScreenRects[15][600][4];                 // +0x63F9C
    int   RectUnderCursor[15][600];                // +0x8721C
    int   RectDirty[15][600];                      // +0x8FEBC
    // --- menu, keymap and drawn-value state ---
    int   Unknown98B5C;                            // +0x98B5C
    int   SkillsSubScreen;                         // +0x98B60
    int   Unknown98B64[4];                         // +0x98B64
    int   DetailedInventoryOpen;                   // +0x98B74
    int   ShowCharacterDoll;                       // +0x98B78
    unsigned char MenuPage;                        // +0x98B7C
    unsigned char KeymapEditIndex;                 // +0x98B7D
    char  Unknown98B7E[2];                         // +0x98B7E
    int   KeymapEditAlternate;                     // +0x98B80
    short Unknown98B84;                            // +0x98B84
    short Unknown98B86;                            // +0x98B86
    char  Unknown98B88;                            // +0x98B88
    char  Unknown98B89;                            // +0x98B89
    short Unknown98B8A[6][2];                      // +0x98B8A
    unsigned char DrawnLevel;                      // +0x98BA2
    char  Unknown98BA3;                            // +0x98BA3
    short DrawnCurrentHp;                          // +0x98BA4
    short DrawnMaxHp;                              // +0x98BA6
    short DrawnDefense;                            // +0x98BA8
    short Unknown98BAA;                            // +0x98BAA
    short DrawnOffense;                            // +0x98BAC
    short Unknown98BAE;                            // +0x98BAE
    short DrawnStr;                                // +0x98BB0
    short DrawnSta;                                // +0x98BB2
    short DrawnAgi;                                // +0x98BB4
    short DrawnDex;                                // +0x98BB6
    short DrawnInt;                                // +0x98BB8
    short DrawnCha;                                // +0x98BBA
    short DrawnWis;                                // +0x98BBC
    char  DrawnSavePoison;                         // +0x98BBE
    char  DrawnSaveMagic;                          // +0x98BBF
    char  DrawnSaveDisease;                        // +0x98BC0
    char  DrawnSaveFire;                           // +0x98BC1
    char  DrawnSaveCold;                           // +0x98BC2
    char  Unknown98BC3;                            // +0x98BC3
    short DrawnEncumbrance;                        // +0x98BC4
    short DrawnStrThunk;                           // +0x98BC6
    // --- the 20 windows: ini <Win>X / Y / W / H; [0] of each layout has no ini key, [1..5] = Windows640 .. Windows1600 ---
    WindowPlacement PlayerWin;                       // 0x0046a056; +0x98BC8
    WindowPlacement PartyWin;                        // 0x0046a056; +0x98BE8
    WindowPlacement TargetWin;                       // 0x0046a056; +0x98C08
    WindowPlacement SpellsWin;                       // 0x0046a056; +0x98C28
    WindowPlacement HotButtonWin;                    // 0x0046a056; +0x98C48
    WindowPlacement ChatWin;                         // 0x0046a056; +0x98C68
    WindowPlacement UnknownWin6;                     // 0x0046a056; +0x98C88
    WindowPlacement UnknownWin7;                     // 0x0046a056; +0x98CA8
    WindowPlacement UnknownWin8;                     // 0x0046a056; +0x98CC8
    WindowPlacement AffectWin;                       // 0x0046a056; +0x98CE8
    WindowPlacement InventoryWin;                    // 0x0046a056; +0x98D08
    WindowPlacement UnknownWin11;                    // 0x0046a056; +0x98D28
    WindowPlacement UnknownWin12;                    // 0x0046a056; +0x98D48
    WindowPlacement UnknownWin13;                    // 0x0046a056; +0x98D68
    WindowPlacement UnknownWin14;                    // 0x0046a056; +0x98D88
    WindowPlacement ItemDataWin;                     // 0x0046a056; +0x98DA8
    WindowPlacement MainMenuWin;                     // 0x0046a056; +0x98DC8
    WindowPlacement TrackWin;                        // 0x0046a056; +0x98DE8
    WindowPlacement AltAdvWin;                       // 0x0046a056; +0x98E08
    WindowPlacement FacePickerWin;                   // 0x0046a056; +0x98E28
    InitializeOverlayProperties_t PlayerWinLayout[6]; // +0x98E48
    InitializeOverlayProperties_t PartyWinLayout[6]; // +0x98F08
    InitializeOverlayProperties_t TargetWinLayout[6]; // +0x98FC8
    InitializeOverlayProperties_t SpellsWinLayout[6]; // +0x99088
    InitializeOverlayProperties_t HotButtonWinLayout[6]; // +0x99148
    InitializeOverlayProperties_t ChatWinLayout[6]; // +0x99208
    InitializeOverlayProperties_t UnknownWin6Layout[6]; // +0x992C8
    InitializeOverlayProperties_t UnknownWin7Layout[6]; // +0x99388
    InitializeOverlayProperties_t UnknownWin8Layout[6]; // +0x99448
    InitializeOverlayProperties_t AffectWinLayout[6]; // +0x99508
    InitializeOverlayProperties_t InventoryWinLayout[6]; // +0x995C8
    InitializeOverlayProperties_t UnknownWin11Layout[6]; // +0x99688
    InitializeOverlayProperties_t UnknownWin12Layout[6]; // +0x99748
    InitializeOverlayProperties_t UnknownWin13Layout[6]; // +0x99808
    InitializeOverlayProperties_t UnknownWin14Layout[6]; // +0x998C8
    InitializeOverlayProperties_t ItemDataWinLayout[6]; // +0x99988
    InitializeOverlayProperties_t MainMenuWinLayout[6]; // +0x99A48
    InitializeOverlayProperties_t TrackWinLayout[6]; // +0x99B08
    InitializeOverlayProperties_t AltAdvWinLayout[6]; // +0x99BC8
    InitializeOverlayProperties_t FacePickerWinLayout[6]; // +0x99C88
    // --- the window colors: ini [WindowColors] <Win>Red / Green / Blue / Trans, packed alpha, red, green, blue (not in window order) ---
    unsigned int PlayerWinColor;                   // +0x99D48
    unsigned int PartyWinColor;                    // +0x99D4C
    unsigned int TargetWinColor;                   // +0x99D50
    unsigned int SpellsWinColor;                   // +0x99D54
    unsigned int HotButtonWinColor;                // +0x99D58
    unsigned int ChatWinColor;                     // +0x99D5C
    unsigned int Unknown99D60;                     // +0x99D60
    unsigned int Unknown99D64;                     // +0x99D64
    unsigned int Unknown99D68;                     // +0x99D68
    unsigned int AffectWinColor;                   // +0x99D6C
    unsigned int InventoryWinColor;                // +0x99D70
    unsigned int TrackWinColor;                    // +0x99D74
    unsigned int Unknown99D78;                     // +0x99D78
    unsigned int Unknown99D7C;                     // +0x99D7C
    unsigned int Unknown99D80;                     // +0x99D80
    unsigned int ItemDataWinColor;                 // +0x99D84
    unsigned int MainMenuWinColor;                 // +0x99D88
    unsigned int Unknown99D8C;                     // +0x99D8C
    unsigned int AltAdvWinColor;                   // +0x99D90
    unsigned int FacePickerWinColor;               // +0x99D94
    EQ_Main();
    virtual void ProcessButton(short, short);     // 0x00476f70 slot 0 (as EQ_Main.h)
    virtual void Activate();                      // 0x0048a91a slot 1
    virtual void Deactivate();                    // 0x00492f0b slot 2
    virtual ~EQ_Main();                           // 0x00470b56 slot 3: scalar deleting dtor 0x00470b3a
    virtual void DefineImages();                  // 0x00485ba1 slot 4
    void load(int, int);   // 0x00485b81 (definer's member, EQ_Main.h; this file's own EQ_Main)
};

#define p ((char*)this)
#define ip ((int)this)

// 0x0046bf09
EQ_Main::EQ_Main()
{

    // ---- block 2: vtable + zeroing (EBP zero-cache) ----
    SelectedSpellbookSlot = -1;
    CurrentScreen = 0;
    Unknown080 = 0;
    int off, t1;   // t1 is also the zeroing-loop counter: one local fewer keeps the +0x3754 store order once the ctor stores the vptr
    // Kept raw on purpose (EQ_Main check 2, measured): the fill loops of blocks 2 to 20 step a byte offset from this
    // (off, foff, zoff, the base0..base3 / b / c bases; ip in the loop tests), as the original's [reg + this] stores do. Their named
    // forms compiled to other bytes, each loop measured: Field[i] in the same loop shape scales the index ([this + i*4 + N]
    // instead of the byte offset), a plain for loop over Field[i] = 0 becomes rep stosd, and TrackList[i] / a TrackEntry*
    // walker add a shl or copy the float as an int (the original keeps fld / fstp). Each loop names its field(s) at the end.
    // GuildmasterSkills (block 12) is the exception: its own-type pointer compiles the same, so it is written that way.
    { off = 0xc4; t1 = 8;    do { *(int*)(p + off) = 0; off += 4; if (off != 0) { if (--t1) continue; } else { if (--t1) continue; } break; } while (1); }   // HouseBankItems[0..7] = 0
    { off = 0xe4; t1 = 4;    do { *(int*)(p + off) = 0; off += 4; if (off != 0) { if (--t1) continue; } else { if (--t1) continue; } break; } while (1); }   // HouseBankMoney[0..3] = 0
    ManualLineCount = 0;
    ManualTopLine = 0;
    { off = 0xd74; t1 = 0x28; do { *(int*)(p + off) = 0; off += 4; if (off != 0) { if (--t1) continue; } else { if (--t1) continue; } break; } while (1); }   // Unknown0D74[0..39] = 0
    Unknown0D6C = -1;
    Unknown0D70 = 0;
    Unknown0E14 = 0;
    InspectTarget = 0;
    MerchantCloseSent = 0;
    LootCloseSent = 0;
    g_WaitingForServerAck = 0;
    TradeInputEnabled = 0;
    g_WaitingForNPC = 0;
    Unknown094 = 0;
    Unknown098 = 0;
    MerchantReady = 0;
    LootReady = 0;
    Unknown0E84 = 0;
    Unknown0A8 = 0;
    Unknown0AC = 0;
    UpdatedItemId = 0;
    UpdatedItemValue = 0;
    BoardRequestPending = 0;
    BoardSelectedIndex = 0;
    HouseBankOpen = 0;
    IsFeedbackReport = 0;
    Unknown088 = 0;
    g_InspectMessage[0] = 0;   // 0x007f69fa
    { off = 0xf4; t1 = 0x14; do { *(int*)(p + off) = 0; off += 4; if (off != 0) { if (--t1) continue; } else { if (--t1) continue; } break; } while (1); }   // BoardEntries[0..19] = 0
    BoardEditingSubject = 0;

    BoardSelectedIndex = 0;
    strcpy(BoardSubject, (const char*)g_0x0062ffe0);  // 0x005c63c0
    strcpy(BoardBody, (const char*)g_0x0062ffe0);  // 0x005c63c0

    struct { char s[0x20]; } configBuffer;
    int t2, t3, t4, t5, t6, t7, t8, t9, t10, t11, t12, t13, t14, t15, t16, t17, t18, t19, t20, t21, t22, t23, t24, t25, t26, t27, t28, t29, t30, t31, t32, t33, t34, t35, t36, t37, t38, t39, t40, t41, t42, t43, t44, t45, t46, t47, t48, t49, t50, t51, t52, t53, t54, t55, t56, t57, t58, t59, t60, t61, t62, t63, t64, t65, t66, t67, t68, t69, t70, t71, t72, t73, t74, t75, t76, t77, t78, t79, t80, t81, t82, t83, t84, t85, t86, t87, t88, t89, t90, t91, t92, t93, t94, t95, t96, t97, t98, t99, t100;
    
    
    DefaultLanguage = 0;
    GetPrivateProfileStringA((char*)0x005fb6b4, (char*)0x005fc4cc, (char*)0x005fbec0, configBuffer.s, 0x20, (char*)0x005fb6d8);
    if (configBuffer.s[0] == '*') {
        DefaultLanguage = 0;
        WritePrivateProfileStringA((char*)0x005fb6b4, (char*)0x005fc4cc, (char*)0x005fba28, (char*)0x005fb6d8);
    } else {
        DefaultLanguage = (short)atoi(configBuffer.s);  // 0x005c67f6
    }

    // ---- block 3: word inits, -1 fills, float-init loop, EqGetTime ----
    LanguageCount = 0;
    BoardTopIndex = 0;
    BoardEntryCount = 0;
    BoardCategory = 0xb;
    BoardSortColumn = 3;
    BoardPostIsMine = 0;
    BoardIsReply = 0;
    { off = 0x63f46; t1 = 0x1e; do { *(short*)(p + off) = -1; off += 2; if (off != 0) { if (--t1) continue; } else { if (--t1) continue; } break; } while (1); }   // LootSlots[0..29] = -1
    { char* base0 = p + 0x5f328; char* base1 = p + 0x5f32c; char* base2 = p + 0x5f330; char* base3 = p + 0x5f334; int off = 0; int n = 0x3e8; do { *(int*)(base0 + off) = 0; *(float*)(base1 + off) = *(const float*)0x005e7378; *(int*)(base2 + off) = -1; *(int*)(base3 + off) = 0; off += 0x10; if (off != 0) { if (--n) continue; } else { if (--n) continue; } break; } while (1); }   // TrackList[0..999]: Entity 0, Distance (the float at 0x005e7378), Index -1, Flags 0
    g_0x007989dc = 0;
    g_0x007989d4 = EqGetTime();
    WorldContainer = 0;
    WorldContainerId = 0;
    Unknown0D62 = 0;
    Unknown0D64 = -1;
    { off = 0x632c4; t1 = 8; do { *(short*)(p + off) = -1; off += 2; if (off != 0) { if (--t1) continue; } else { if (--t1) continue; } break; } while (1); }   // DrawnMemorizedSpells[0..7] = -1
    Unknown0EB0 = 0;
    InspectSpawnId = 0;

    // ---- block 4: strcpy loop (frame-defining) + global strcpys ----
    {
        char* inspectNames = p + 0xeb4; int doff = 0;   // InspectItemNames[i] (inspectNames + doff) and InspectItemIcons[i] (ip + foff), i = 0..21
        int foff = 0x1434;
        doff += (int)((char*)&doff - (char*)&doff);
        int n = 0x16;
        do {
            strcpy(inspectNames + doff, (const char*)g_0x0062ffe0);  // 0x005c63c0
            *(short*)(ip + foff) = -1;
            doff += 0x40;
            foff += 2;
            if (foff != 0) { if (--n) continue; } else { if (--n) continue; }
            break;
        } while (1);
    }
    strcpy(InspectText, (const char*)g_0x0062ffe0);  // 0x005c63c0
    strcpy(InspectTitle, (const char*)g_0x0062ffe0);  // 0x005c63c0
    strcpy((char*)((char*)g_0x007f69f8 + 259), (const char*)g_0x0062ffe0);  // 0x005c63c0; 0x007f6afb
    strcpy((char*)((char*)g_0x007f69f8 + 323), (const char*)g_0x0062ffe0);  // 0x005c63c0; 0x007f6b3b
    strcpy((char*)((char*)g_0x007f69f8 + 355), (const char*)g_0x0062ffe0);  // 0x005c63c0; 0x007f6b5b
    strcpy((char*)0x7f6b60, (const char*)g_0x0062ffe0);  // 0x005c63c0
    *(unsigned char*)0x7f6b64 = 0;
    *(unsigned char*)0x7f6b65 = 0;
    strcpy((char*)0x7f6b66, (const char*)g_0x0062ffe0);  // 0x005c63c0
    InspectActive = 0;

    // ---- block 5/6: float zero, node loop, 1/-1 stores ----
    TrackSelectedIndex = 0;
    TrackTopIndex = 0;
    TrackCount = 0;
    PriceRate = 0.0f;
    PreviousScreen = 0;
    ReturnScreen = 0;
    CastingGem = -1;
    { off = 0xe18; t1 = 8; do { *(int*)(p + off + 0x20) = 0; *(int*)(p + off) = 4; off += 4; if (ip != off) { if (--t1) continue; } else { if (--t1) continue; } break; } while (1); }   // SpellGemRecastReady[i] = 0 (off + 0x20), SpellGemState[i] = 4, i = 0..7
    PlayerWinBlink = 0;
    *(unsigned char*)0x7cd844 = 1;
    *(unsigned char*)0x7cd845 = 1;
    Unknown0E5C = 1;
    *(unsigned char*)0x7cd846 = 1;
    NeedsRedraw = 0;
    Unknown0E6A = -1;
    Unknown0E6C = -1;
    HelpHoverFrames = 0;
    HoveredElementId = -1;
    TradeOpen = 0;
    { off = 0x632ac; t1 = 5; do { *(short*)(p + off) = -1; off += 2; if (off != 0) { if (--t1) continue; } else { if (--t1) continue; } break; } while (1); }   // DrawnPartyHp[0..4] = -1
    Active = 0;
    Buttons = 0;
    LastButtonId = -1;
    NeedsRedraw = 1;
    CurrentScreen = 0;
    Unknown63F8C = 1;
    ShowCharacterDoll = 0;
    MenuSubPage = 0;
    *(unsigned char*)0x7f69f6 = 0;
    g_InvitePending = 0;
    *(char*)0x7f6f7d = 0;   // g_EverQuestinfo.InviterName[0] by address, left on purpose (measured): by name (also with g_bNewUI and g_SocialDirty below by name) c2 orders a member store (+0x98FB8) and a call's argument pushes differently elsewhere in this function
    SpellbookOpenTime = 0;
    SkillListDrawnTop = -1;
    SpellbookTurnForward = 0;
    SpellbookPage = 0;
    SpellbookTurnTime = 0;
    SkillsSubScreen = 0;
    PickingCombatSkill = 0;
    PickingAbilitySkill = 0;
    PickSlot = 0;
    DetailedInventoryOpen = 0;
    LootOpen = 0;
    MerchantOpen = 0;
    BankOpen = 0;
    TrackSelectionOpen = 0;
    List0ScrollDragging = 0;
    TrackScrollDragging = 0;
    SkillListTop = 0;
    GmTeachableTop = 0;
    GmTeachableDrawnTop = -1;
    GmKnownTop = 0;
    GmKnownDrawnTop = -1;
    DrawnTarget = 0;

    // ---- block 9: 5-iter strcpy loop (multi-temp, frame-defining) ----
    {
        char* partyNames = p + 0x5f210; int soff = 0;   // PartyNames[i] (partyNames + soff) and PartyIds[i] (p + zoff), i = 0..4
        int zoff = 0x5f2a8;
        soff += (int)((char*)&soff - (char*)&soff);
        zoff += (int)((char*)&zoff - (char*)&zoff);
        int n = 5;
        do {
            *(int*)(p + zoff) = 0;
            strcpy(partyNames + soff, (const char*)g_0x0062ffe0);  // 0x005c63c0
            zoff += 4;
            if (zoff != 0) { soff += 0x1e; } else { soff += 0x1e; }
        } while (--n);
    }

    // ---- block 10: -1/zero stores + 5-short -1 fill ----
    Unknown5F2C0 = 0;
    GmTeachableScrollDragging = 0;
    GmKnownScrollDragging = 0;
    SelectedSkillIndex = -1;
    KeymapEditIndex = 0;
    SelectedSkillBlink = 0;
    Unknown63F90 = 0;
    Unknown98B84 = 0;
    KeymapEditAlternate = 0;
    Unknown98B86 = -1;
    DrawnManaBar = -1;
    DrawnHpBar = -1;
    DrawnTargetHpBar = -1;
    DrawnStaminaBar = -1;
    { off = 0x632a2; t1 = 5; do { *(short*)(p + off) = -1; off += 2; if (ip != off) { if (--t1) continue; } else { if (--t1) continue; } break; } while (1); }   // DrawnPartyBars[0..4] = -1
    SocialEditOpen = 0;
    Unknown5F2E0 = 0;
    *(unsigned char*)0x7f67fc |= 0xff;
    *(unsigned char*)0x7f67f9 = 0;
    *(short*)0x7f67fa = -1;
    DrawnLevel = 0;

    // ---- block 11: nested strcpy loop over global arrays (0x7d0278 / 0x7d0800) ----
    // Left on purpose (measured): this loop clears the socials (EQMisc.h's g_Socials) through the literal addresses 0x7d0800
    // (g_Socials[0].Color) and 0x7d02f0 (g_Socials, where the flags at 0x7d0278 end), with its pointer on each social's Color, so Name
    // and Line[0] are at - 0x510 and - 0x500. Named, as &g_Socials[0].Color and g_Socials, the instructions are reordered (the start
    // alone named built 0 of 4, its first difference at 0x46f65d).
    {
        char* ib = (char*)0x7d0800;
        int op = 0x7d0278;   // g_SocialDirty[0], by address on purpose (measured): named (also with its end as g_SocialDirty[10], also with g_bNewUI below named), c2 orders a member store (+0x98FB8) and a call's argument pushes differently elsewhere in this function
        do {
            int outerPtr = op;
            char* innerBase = ib;
            int innerCount = 0xc;
            do {
                strcpy(innerBase - 0x510, (const char*)g_0x0062ffe0);  // 0x005c63c0
                *innerBase = 0;
                char* p2 = innerBase - 0x500;
                int c = 5;
                do { strcpy(p2, (const char*)g_0x0062ffe0); p2 += 0x100; } while (--c);  // 0x005c63c0
                innerBase += 0x511;
                *(char*)outerPtr = 0;
                outerPtr++;
            } while (--innerCount);
            op = outerPtr;
            ib = innerBase;
        } while (op < 0x7d02f0);   // Left on purpose: the literal end (the end of g_SocialDirty, where g_Socials starts), measured: see the note above this loop
    }

    // ---- block 12: 100-byte zero fill + strcpys + 5-iter strcpy loop ----
    { unsigned char* b = GuildmasterSkills; int off = 0; int n = 0x64; do { b[off] = 0; off++; if (off != 0) { if (--n) continue; } else { if (--n) continue; } break; } while (1); }
    strcpy((char*)0x7f62e8, (const char*)g_0x0062ffe0);  // 0x005c63c0
    *(unsigned char*)0x7f67f8 = 0;
    { char* ptr = (char*)0x7f62f8; int n = 5; do { strcpy(ptr, (const char*)g_0x0062ffe0); ptr += 0x100; } while (--n); }  // 0x005c63c0

    // ---- block 13: 10x10 short/byte fill ----
    {
        char* ea = (char*)0x7f6864;
        char* ec = (char*)0x7f67fd;
        int outerN = 0xa;
        do {
            int innerN = 0xa;
            do {
                *(unsigned char*)(ea - 2) = 0;
                *(short*)ea = -1;
                *(unsigned char*)ec = 0;
                ea += 4;
                ec += 1;
            } while (--innerN);
        } while (--outerN);
    }

    // ---- block 14: two paired zero-fill loops ----
    { off = 0x6323c; t1 = 8; do { *(int*)(p + off - 0x20) = 0; *(int*)(p + off) = 0; off += 4; if (ip != off) { if (--t1) continue; } else { if (--t1) continue; } break; } while (1); }   // TradeTargetItems[i] (off - 0x20) and TradeMyItems[i] = 0, i = 0..7
    { char* base0 = p + 0x10; int off = 0x6325c; int n = 4; do { *(int*)(base0 + off) = 0; *(int*)(p + off) = 0; off += 4; if (off != 0) { if (--n) continue; } else { if (--n) continue; } break; } while (1); }   // TradeTargetMoney[i] (base0 + off) and TradeMyMoney[i] = 0, i = 0..3

    // ---- block 15: scattered zero/-1 + two memsets ----
    Unknown63218 = 0;
    TradeAcceptedSelf = 0;
    TradeAcceptedOther = 0;
    MenuPanelRedraw = 0;
    LearningSpellId = -1;
    MemorizingSpellId = -1;
    LearnCountdown = 0;
    MemorizeCountdown = 0;
    ClassAnimStartTime = 0;
    ReturnScreen = 0;
    Unknown632C0 = -1;
    CursorObject = 0;
    Meditating = 0;
    Unknown63F84 = 1;   // orig: MOV [..],EBX; EBX==1 (push 1; pop ebx @+0x618, never redefined)
    Unknown98B5C = 0;
    memset(AltAdvList, 0, 0xcc);  // 0x005c6810
    memset(AltAdvText, 0, 0x800);  // 0x005c6810
    AltAdvTitle[0] = 0;
    AltAdvSelected = -1;
    AltAdvTab = 0x191;
    AltAdvExpPercent = 0;
    AltAdvTrainDisabled = 0;
    AltAdvHotkeyEnabled = 0;
    AltAdvPointsSpent = 0;
    FacePickerOptions = 0;
    SelectedItem = 0;
    ItemBlink = 0;
    SelectedItemIndex = -1;
    ItemListPage = 0;

    // ---- block 16: 0x1e-dword zero fill from 0x63310 ----
    { off = 0x63310; t1 = 0x1e; do { *(int*)(p + off) = 0; off += 4; if (off != 0) { if (--t1) continue; } else { if (--t1) continue; } break; } while (1); }   // ItemList[0..29] = 0

    // ---- block 17: 0x64-iter triple -1 short fill from 0x63e7e ----
    { off = 0x63e7e; t1 = 0x64; do { *(short*)(p + off - 0x190) = -1; *(short*)(p + off) = -1; *(short*)(p + off - 0xc8) = -1; off += 2; if (ip != off) { if (--t1) continue; } else { if (--t1) continue; } break; } while (1); }   // SkillList[i] (off - 0x190), GmTeachableSkills[i], GmKnownSkills[i] (off - 0xc8) = -1, i = 0..99

    // ---- block 18: -1 dword fills to globals + paired zero loop + global load ----
    { int i; for (i = 0; i < 4; i++) g_DoAbilityList[i] = -1; }
    { int i; for (i = 0; i < 6; i++) g_AbilityList[i] = -1; }
    { off = 0x6323c; t1 = 8; do { *(int*)(p + off - 0x20) = 0; *(int*)(p + off) = 0; off += 4; if (ip != off) { if (--t1) continue; } else { if (--t1) continue; } break; } while (1); }   // TradeTargetItems[i] (off - 0x20) and TradeMyItems[i] = 0, i = 0..7
    CombatSkillCount = 0;
    SkillListCount = 0;
    Unknown632D4 = 0;

    // ---- block 19: SetRect UI init + strcpys + conditional load (SetRect 0x005e32b0, strcpy 0x005c63c0, load 0x00485b81) ----
    MenuPage = 0;
    Unknown98B64[0] = 0;
    Unknown98B64[1] = 0;
    Unknown98B64[2] = 0;
    Unknown98B64[3] = 0;
    SetRect(DestRect, 0, 0, 0x640, 0x4b0);
    SetRect(SourceRect, 0, 0, 0x280, 0x1e0);
    strcpy(ResourceFile, (char*)0x5fea70);  // 0x005c63c0
    strcpy(BitmapFile, (char*)0x601590);  // 0x005c63c0
    if (*(unsigned char*)0x8092d8 == 0) {   // g_bNewUI by address, left on purpose (measured): read by name, c2 orders a member store (+0x98FB8) and a call's argument pushes differently elsewhere in this function
        this->load(0, 0);   // 0x00485b81
    }
    IgnoreBounds = 0;

    // ---- block 20: 6-iter -1/0 short fill ----
    { char* b = p + 0x98b8a; char* c = p + 0x98b8c; int off = 0; int n = 6; do { *(short*)(b + off) = -1; *(short*)(c + off) = 0; off += 4; if (off != 0) { if (--n) continue; } else { if (--n) continue; } break; } while (1); }   // Unknown98B8A[i][0] = -1 (b) and [i][1] = 0 (c), i = 0..5

    // ---- block 21: 15x600 nested SetRect(-1,-1,-1,-1) over rects from 0x63f9c ----
    // single reassigned walker `ui` (ghidra ptVar7 reassigned 0x63f9c -> 0x64d6c; one live range -> EBP)
    int (*ui)[4] = ScreenRects[0];   // walks all 15 x 600 slots
    {
        int outer = 0xf;
        do {
            int inner = 0x258;
            do { SetRect(ui, -1, -1, -1, -1); ui++; } while (--inner);
        } while (--outer);
    }

    // Kept raw on purpose (EQ_Main check 2, measured): the five walkers of blocks 22, 25, 29, 31 and 40 (ui, w, ptr)
    // start 8 bytes into a ScreenRects slot. An int (*)[4] walker on the slot boundary moves the base register (each measured);
    // the index form ScreenRects[s][k + n] compiles these loops the same but moves a later pick (block 65: 0xc8 / 0xf5 into
    // ecx / edx; each alone and all five together measured). The walkers of blocks 21, 39 and 47 start on a slot and are typed.
    // ---- block 22: 4-panel UI layout loop (base 0x64d6c, stride 0x2580, 4 panels) ----
    {
        char* ui = p + 0x64d64;   // ScreenRects[s][220] + 8 bytes for s = 0..3: ui - 0x8 is slot 220, ui + 0x8 slot 221, ...; ui += 0x2580 is one screen
        int panel = 4;
        do {
            SetRect(ui - 0x8, 0xc, 0x10, 0x50, 0x21);
            SetRect(ui + 0x8, 0xc, 0x25, 0x50, 0x36);
            SetRect(ui + 0xf8, 0x37, 0x135, 0x44, 0x140);
            EQ_PC* pw = g_pCharInfo;   // 0x007f94e8
            unsigned char cls;
            if (pw != 0 && (cls = pw->Class) != CLASS_WARRIOR && cls != CLASS_MONK && cls != CLASS_ROGUE) {
                SetRect(ui + 0x18, 0xc, 0x41, 0x50, 0xcd);
                SetRect(ui + 0x28, 0xc, 0xce, 0x50, 0x112);
            } else {
                SetRect(ui + 0x18, 0xc, 0x41, 0x50, 0x100);
            }
            SetRect(ui + 0x38, 0xc, 0x11e, 0x50, 0x12f);
            SetRect(ui - 0x148, 0x10, 0x146, 0x3e, 0x174);
            SetRect(ui - 0x138, 0x41, 0x146, 0x6f, 0x174);
            SetRect(ui - 0x128, 0x10, 0x177, 0x3e, 0x1a5);
            SetRect(ui - 0x118, 0x41, 0x177, 0x6f, 0x1a5);
            SetRect(ui - 0x108, 0x10, 0x1a8, 0x3e, 0x1d6);
            SetRect(ui - 0xf8, 0x41, 0x1a8, 0x6f, 0x1d6);
            SetRect(ui - 0xa8, 0x24, 0x136, 0x36, 0x140);
            SetRect(ui - 0x98, 0x46, 0x136, 0x58, 0x140);
            {
                char* q = ui - 0x88;
                int i = 0x10;
                int cnt = 8;
                do {
                    SetRect(q, 0x58, i, 0x76, i + 0x16);
                    q += 0x10;
                    i += 0x26;
                } while (--cnt);
            }
            SetRect(ui + 0x1f8, 0x215, 0xb,   0x272, 0x4f);
            SetRect(ui + 0x208, 0x215, 0x68,  0x273, 0xdf);
            SetRect(ui + 0x48,  0x212, 0x53,  0x276, 0x64);
            SetRect(ui + 0x58,  0x212, 0xec,  0x277, 0xf9);
            SetRect(ui + 0x68,  0x212, 0xfd,  0x276, 0x10e);
            SetRect(ui + 0x78,  0x212, 0x112, 0x276, 0x123);
            SetRect(ui + 0x88,  0x212, 0x127, 0x276, 0x138);
            SetRect(ui + 0x108, 0x20e, 0x141, 0x280, 0x1e0);
            SetRect(ui + 0x118, 0x70,  0x147, 0x208, 0x1e0);
            SetRect(ui + 0x218, 0x215, 0x68,  0x272, 0x82);
            SetRect(ui + 0x228, 0x215, 0x83,  0x272, 0x98);
            SetRect(ui + 0x238, 0x215, 0x99,  0x272, 0xae);
            SetRect(ui + 0x248, 0x215, 0xaf,  0x272, 0xc4);
            SetRect(ui + 0x258, 0x215, 0xc5,  0x272, 0xdf);
            SetRect(ui - 0x758, 8,     0x30,  0x6d,  0x41);
            SetRect(ui - 0x748, 8,     0x56,  0x6d,  0x67);
            SetRect(ui - 0x738, 8,     0x7c,  0x6d,  0x8d);
            SetRect(ui - 0x728, 8,     0xa2,  0x6d,  0xb3);
            SetRect(ui - 0x718, 8,     0xc8,  0x6d,  0xd9);
            SetRect(ui - 0x6e8, 0x24,  0x1be, 0x52,  0x1cf);
            SetRect(ui - 0x6d8, 8,     0x1be, 0x36,  0x1cf);
            SetRect(ui - 0x6c8, 0x3e,  0x1be, 0x6c,  0x1cf);
            SetRect(ui - 0x6f8, 0,     0,     0x77,  0x1e0);
            ui += 0x2580;
        } while (--panel);
    }

    // ---- block 23: straight SetRect run (0x64dfc.. and 0x6741c.. groups) ----
    SetRect(ScreenRects[0][230], 0x212, 0x14b, 0x276, 0x15c);
    SetRect(ScreenRects[0][231], 0x212, 0x162, 0x276, 0x173);
    SetRect(ScreenRects[0][232], 0x212, 0x179, 0x276, 0x18a);
    SetRect(ScreenRects[0][233], 0x212, 0x190, 0x276, 0x1a1);
    SetRect(ScreenRects[0][234], 0x212, 0x1a7, 0x276, 0x1b8);
    SetRect(ScreenRects[0][235], 0x212, 0x1be, 0x276, 0x1cf);
    SetRect(ScreenRects[1][240], 0x216, 0x149, 0x23e, 0x171);
    SetRect(ScreenRects[1][241], 0x247, 0x149, 0x26f, 0x171);
    SetRect(ScreenRects[1][242], 0x216, 0x17a, 0x23e, 0x1a2);

    // ---- block 24: straight SetRect run (0x6744c.. and 0x699fc.. groups) ----
    SetRect(ScreenRects[1][243], 0x247, 0x17a, 0x26f, 0x1a2);
    SetRect(ScreenRects[1][244], 0x216, 0x1ab, 0x23e, 0x1d2);
    SetRect(ScreenRects[1][245], 0x247, 0x1ab, 0x26f, 0x1d2);
    SetRect(ScreenRects[2][246], 0x216, 0x149, 0x23e, 0x171);
    SetRect(ScreenRects[2][247], 0x247, 0x149, 0x26f, 0x171);
    SetRect(ScreenRects[2][248], 0x216, 0x17a, 0x23e, 0x1a2);
    SetRect(ScreenRects[2][249], 0x247, 0x17a, 0x26f, 0x1a2);
    SetRect(ScreenRects[2][250], 0x216, 0x1ab, 0x23e, 0x1d2);
    SetRect(ScreenRects[2][251], 0x247, 0x1ab, 0x26f, 0x1d2);

    // ---- block 25: 6-iter dual-SetRect loop (base 0x6b40c) ----
    {
        char* w = p + 0x6b404;   // ScreenRects[3][62] + 8 bytes: w - 0x58 is ScreenRects[3][57 + n], w + 0x8 ScreenRects[3][63 + n]
        int i = 0x14b;
        int cnt = 6;
        do {
            SetRect(w - 0x58, 0x212, i, 0x240, i + 0x11);
            SetRect(w + 0x8, 0x246, i, 0x274, i + 0x11);
            i += 0x17;
            w += 0x10;
} while (--cnt);
    SetRect(ScreenRects[3][69], 0xd1, 0x21, 0x10f, 0x159);
    SetRect(ScreenRects[3][70], 0x19b, 0x149, 0x1ad, 0x15b);


    SetRect(ScreenRects[3][71], 0x75, 0x15e, 0x207, 0x170);
    SetRect(ScreenRects[3][72], 0x75, 0x172, 0x207, 0x184);
    SetRect(ScreenRects[3][73], 0x75, 0x186, 0x207, 0x198);
    SetRect(ScreenRects[3][74], 0x75, 0x19a, 0x207, 0x1ac);
    SetRect(ScreenRects[3][75], 0x75, 0x1ae, 0x207, 0x1c0);
    SetRect(ScreenRects[3][76], 0x75, 0x1c4, 0xa3, 0x1d5);
    }

    // ---- block 26: straight SetRect run (0x6b46c.. group) ----








    // ---- block 27: straight SetRect run (0x6b4dc, 0x6d5xx, 0x6d6xx groups; EBP caches 0x207/0x1d9) ----

    SetRect(ScreenRects[3][77], 0x1d9, 0x1c4, 0x207, 0x1d5);
    SetRect(ScreenRects[4][1], 0x11e, 0xc, 0x146, 0x34);
    SetRect(ScreenRects[4][2], 0x1b1, 0xc, 0x1d9, 0x34);
    SetRect(ScreenRects[4][3], 0x180, 0xc, 0x1a8, 0x34);
    SetRect(ScreenRects[4][4], 0x1e2, 0xc, 0x20a, 0x34);
    SetRect(ScreenRects[4][5], 0x14f, 0xc, 0x177, 0x34);
    SetRect(ScreenRects[4][15], 0xed, 0x4d, 0x115, 0x75);
    SetRect(ScreenRects[4][9], 0x11e, 0x4d, 0x146, 0x75);
    SetRect(ScreenRects[4][7], 0x14f, 0x4d, 0x177, 0x75);
    SetRect(ScreenRects[4][12], 0x180, 0x4d, 0x1a8, 0x75);
    SetRect(ScreenRects[4][10], 0x1b1, 0x4d, 0x1d9, 0x75);
    SetRect(ScreenRects[4][16], 0x1e2, 0x4d, 0x20a, 0x75);

    // ---- block 28: SetRect run (0x6d5fc/0x6d6xx; EBP caches yBottom 0xb6) ----
    SetRect(ScreenRects[4][6], 0xed, 0x8e, 0x115, 0xb6);
    SetRect(ScreenRects[4][17], 0x11e, 0x8e, 0x146, 0xb6);
    SetRect(ScreenRects[4][8], 0x14f, 0x8e, 0x177, 0xb6);
    SetRect(ScreenRects[4][20], 0x180, 0x8e, 0x1a8, 0xb6);
    SetRect(ScreenRects[4][18], 0x1b1, 0x8e, 0x1d9, 0xb6);
    SetRect(ScreenRects[4][19], 0x1e2, 0x8e, 0x20a, 0xb6);
    SetRect(ScreenRects[4][13], 0x14f, 0xcf, 0x177, 0xf7);
    SetRect(ScreenRects[4][14], 0x180, 0xcf, 0x1a8, 0xf7);
    SetRect(ScreenRects[4][11], 0x1b1, 0xcf, 0x1d9, 0xf7);
    SetRect(ScreenRects[4][21], 0x1e2, 0xcf, 0x20a, 0xf7);

    // ---- block 29: 4-iter dual-SetRect loop (base 0x6d73c, counter 0x101 step 0x31, ptr step 0x10) --
    {
        int counter = 0x101;
        char* ptr = p + 0x6d734;   // ScreenRects[4][25] + 8 bytes: ptr - 0x38 is ScreenRects[4][22 + n], ptr + 0x8 ScreenRects[4][26 + n]
        int cnt = 4;
        do {
            SetRect(ptr - 0x38, 0x218, counter, 0x240, counter + 0x28);
            SetRect(ptr + 0x8, 0x249, counter, 0x271, counter + 0x28);
            counter += 0x31;
            ptr += 0x10;
} while (--cnt);
    SetRect(ScreenRects[4][30], 0xa, 0xc, 0x37, 0x1d);
    SetRect(ScreenRects[4][31], 0x3e, 0xc, 0x6b, 0x1d);
    SetRect(ScreenRects[4][32], 0x211, 0x1c, 0x277, 0xe3);
    SetRect(ScreenRects[4][33], 0x21e, 0xe8, 0x26b, 0xf9);


    }

    // ---- block 29c: straight SetRect run (0x6d77c..0x6d7bc) ----




    SetRect(ScreenRects[4][34], 0x22d, 0x1c3, 0x25b, 0x1d4);

    // ---- block 30: straight SetRect run (0x6d80c, 0x6e47c, 0x6d81x/2x/3x, 0x6e7cc/dc) ----
    SetRect(ScreenRects[4][39], 0x212, 0x8, 0x276, 0x19);
    SetRect(ScreenRects[4][238], 0x70, 0x147, 0x208, 0x1e0);
    SetRect(ScreenRects[4][40], 0x61, 0x23, 0x6c, 0x35);
    SetRect(ScreenRects[4][41], 0x61, 0x1c1, 0x6c, 0x1d3);
    SetRect(ScreenRects[4][42], 0x61, 0x35, 0x6b, 0x40);
    SetRect(ScreenRects[4][291], 0x10, 0x1b2, 0x36, 0x1d2);
    SetRect(ScreenRects[4][292], 0x41, 0x1b2, 0x67, 0x1d2);

    // ---- block 31: 8-iter dual-SetRect loop (base 0x6e6dc, counter 0x25 step 0x31, ptr step 0x20) --
    {
        int counter = 0x25;
        char* ptr = p + 0x6e6d4;   // ScreenRects[4][275] + 8 bytes: ptr - 0x8 is ScreenRects[4][275 + 2n], ptr + 0x8 ScreenRects[4][276 + 2n]
        int cnt = 8;
        do {
            SetRect(ptr - 0x8, 0xb, counter, 0x39, counter + 0x2e);
            SetRect(ptr + 0x8, 0x3c, counter, 0x6a, counter + 0x2e);
            counter += 0x31;
            ptr += 0x20;
        } while (--cnt);
        SetRect(ScreenRects[4][293], 0x1c, 0x1b, 0x5a, 0x31); SetRect(ScreenRects[4][294], 0x1c, 0x19b, 0x5a, 0x1b1); SetRect(ScreenRects[4][300], 0xc, 0x23, 0x3a, 0x51); SetRect(ScreenRects[4][301], 0x3d, 0x23, 0x6b, 0x51); SetRect(ScreenRects[4][302], 0xc, 0x54, 0x3a, 0x82); SetRect(ScreenRects[4][303], 0x3d, 0x54, 0x6b, 0x82); SetRect(ScreenRects[4][304], 0xc, 0x85, 0x3a, 0xb3); SetRect(ScreenRects[4][305], 0x3d, 0x85, 0x6b, 0xb3); SetRect(ScreenRects[4][306], 0xc, 0xb6, 0x3a, 0xe4); SetRect(ScreenRects[4][307], 0x3d, 0xb6, 0x6b, 0xe4); SetRect(ScreenRects[4][382], 0xa, 0xeb, 0x6e, 0x13e); SetRect(ScreenRects[4][323], 0x2d, 0x164, 0x54, 0x18b); SetRect(ScreenRects[4][324], 0x24, 0x1ae, 0x5f, 0x1c9); SetRect(ScreenRects[4][310], 0x76, 0x23, 0xa4, 0x51); SetRect(ScreenRects[4][311], 0xa7, 0x23, 0xd5, 0x51); SetRect(ScreenRects[4][312], 0x76, 0x54, 0xa4, 0x82); SetRect(ScreenRects[4][313], 0xa7, 0x54, 0xd5, 0x82); SetRect(ScreenRects[4][314], 0x76, 0x85, 0xa4, 0xb3);
    }

    // ---- block 31c: straight SetRect run (0x6e7ec..0x6e8ac) ----









    // ---- block 32: SetRect run (0x6e8bc/cc yTop=EBP 0xb6, then 0x6ed7c, 0x6e9cc/dc, 0x6e8fc..92c) ----











    // ---- block 33: SetRect run (0x6e93c..0x6e9bc; EBP 0xb6->0xc0), then 0x6e03c ----

    SetRect(ScreenRects[4][315], 0xa7, 0x85, 0xd5, 0xb3);
    SetRect(ScreenRects[4][316], 0x76, 0xb6, 0xa4, 0xe4);
    SetRect(ScreenRects[4][317], 0xa7, 0xb6, 0xd5, 0xe4);
    SetRect(ScreenRects[4][318], 0xc0, 0xf4, 0xcf, 0x103);
    SetRect(ScreenRects[4][319], 0xc0, 0x105, 0xcf, 0x114);
    SetRect(ScreenRects[4][320], 0xc0, 0x115, 0xcf, 0x125);
    SetRect(ScreenRects[4][321], 0xc0, 0x126, 0xcf, 0x135);
    SetRect(ScreenRects[4][322], 0x73, 0xeb, 0xd7, 0x13e);
    SetRect(ScreenRects[4][170], 0xc, 0x5a, 0x3a, 0x88);

    // ---- block 34: SetRect run (0x6e04c..0x6e0ec; EBP 0xc0->0x11b->0x7) ----
    SetRect(ScreenRects[4][171], 0xc, 0x8b, 0x3a, 0xb9);
    SetRect(ScreenRects[4][172], 0xc, 0xbc, 0x3a, 0xea);
    SetRect(ScreenRects[4][173], 0xc, 0xed, 0x3a, 0x11b);
    SetRect(ScreenRects[4][174], 0x3d, 0x5a, 0x6b, 0x88);
    SetRect(ScreenRects[4][175], 0x3d, 0x8b, 0x6b, 0xb9);
    SetRect(ScreenRects[4][176], 0x3d, 0xbc, 0x6b, 0xea);
    SetRect(ScreenRects[4][177], 0x3d, 0xed, 0x6b, 0x11b);
    SetRect(ScreenRects[4][180], 0x7, 0x142, 0x67, 0x154);
    SetRect(ScreenRects[4][181], 0x7, 0x165, 0x67, 0x177);

    // ---- block 35: SetRect run (0x6e0fc/10c EBP=0x7, 0x6e11c, 0x6dbfc EBP=0x20d, 0x6d7cc..fc, 0x6ee4c/5c) ----
    SetRect(ScreenRects[4][182], 0x7, 0x189, 0x67, 0x19b);
    SetRect(ScreenRects[4][183], 0x7, 0x1ad, 0x67, 0x1bf);
    SetRect(ScreenRects[4][184], 0x0, 0x0, 0x77, 0x1e0);
    SetRect(ScreenRects[4][102], 0xe0, 0x104, 0x20d, 0x13f);
    SetRect(ScreenRects[4][35], 0xed, 0x10b, 0x12f, 0x139);
    SetRect(ScreenRects[4][36], 0x135, 0x10b, 0x177, 0x139);
    SetRect(ScreenRects[4][37], 0x17d, 0x10b, 0x1bf, 0x139);
    SetRect(ScreenRects[4][38], 0x1c5, 0x10b, 0x207, 0x139);
    SetRect(ScreenRects[4][395], 0x10, 0x2e, 0x58, 0x67);
    SetRect(ScreenRects[4][396], 0x10, 0x75, 0x58, 0xae);

    // ---- block 36: SetRect run (0x6ee6c..9c, 0x6ed1c/2c, 0x6ed3c/4c/5c EBP=0x20d) ----
    SetRect(ScreenRects[4][397], 0x10, 0xbe, 0x58, 0xf7);
    SetRect(ScreenRects[4][398], 0x10, 0x107, 0x58, 0x140);
    SetRect(ScreenRects[4][399], 0x10, 0x14e, 0x58, 0x187);
    SetRect(ScreenRects[4][400], 0x10, 0x192, 0x58, 0x1cb);
    SetRect(ScreenRects[4][376], 0x8, 0x21, 0x70, 0x1d5);
    SetRect(ScreenRects[4][377], 0x0, 0x0, 0x77, 0x1e0);
    SetRect(ScreenRects[4][378], 0x111, 0x0, 0x20d, 0x40);
    SetRect(ScreenRects[4][379], 0xe0, 0x41, 0x20d, 0x80);
    SetRect(ScreenRects[4][380], 0xe0, 0x82, 0x20d, 0xc1);

    // ---- block 37: SetRect run (0x6ed6c EBP=0x20d, 0x6ed0c EBP->0x280, 0x6ecec/fc, 0x708dc/ec, 0x709dc) ----
    SetRect(ScreenRects[4][381], 0x142, 0xc3, 0x20d, 0x102);
    SetRect(ScreenRects[4][375], 0x207, 0x0, 0x280, 0x1e0);
    SetRect(ScreenRects[4][373], 0x0, 0x0, 0x77, 0x1e0);
    SetRect(ScreenRects[4][374], 0x0, 0x0, 0xf0, 0x1e0);
    SetRect(ScreenRects[5][220], 0xc, 0x10, 0x50, 0x21);
    SetRect(ScreenRects[5][221], 0xc, 0x25, 0x50, 0x36);
    SetRect(ScreenRects[5][236], 0x37, 0x135, 0x44, 0x140);

    // ---- block 38: class-check conditional (0x708fc/0x7090c merge-tail) + SetRect run (0x7091c, 0x7079c..ec) ----
    {
        EQ_PC* pw = g_pCharInfo;   // 0x007f94e8
        unsigned char cls;
        if (pw != 0 && (cls = pw->Class) != CLASS_WARRIOR && cls != CLASS_MONK && cls != CLASS_ROGUE) {
            SetRect(ScreenRects[5][222], 0xc, 0x41, 0x50, 0xcd);
            SetRect(ScreenRects[5][223], 0xc, 0xce, 0x50, 0x112);
        } else {
            SetRect(ScreenRects[5][222], 0xc, 0x41, 0x50, 0x100);
        }
    }
    SetRect(ScreenRects[5][224], 0xc, 0x11e, 0x50, 0x12f);
    SetRect(ScreenRects[5][200], 0x10, 0x146, 0x3e, 0x174);
    SetRect(ScreenRects[5][201], 0x41, 0x146, 0x6f, 0x174);
    SetRect(ScreenRects[5][202], 0x10, 0x177, 0x3e, 0x1a5);
    SetRect(ScreenRects[5][203], 0x41, 0x177, 0x6f, 0x1a5);
    SetRect(ScreenRects[5][204], 0x10, 0x1a8, 0x3e, 0x1d6);
    SetRect(ScreenRects[5][205], 0x41, 0x1a8, 0x6f, 0x1d6);

    // ---- block 39: 2 SetRect + 8-iter loop (base 0x7085c, a=0x10 step 0x26) + 5 SetRect (0x70adc/ec, 0x7092c/3c, 0x709ec EBP=0x280) --
    SetRect(ScreenRects[5][210], 0x24, 0x136, 0x36, 0x140);
    SetRect(ScreenRects[5][211], 0x46, 0x136, 0x58, 0x140);
    {
        int a = 0x10;
        int (*ptr)[4] = &ScreenRects[5][212];
        int cnt = 8;
        do {
            SetRect(ptr, 0x58, a, 0x76, a + 0x16);
            a += 0x26;
            if (a != 0) { ptr++; } else { ptr++; }
        } while (--cnt);
    }
    SetRect(ScreenRects[5][252], 0x215, 0xb, 0x272, 0x4f);
    SetRect(ScreenRects[5][253], 0x215, 0x68, 0x273, 0xdf);
    SetRect(ScreenRects[5][225], 0x212, 0x53, 0x276, 0x64);
    SetRect(ScreenRects[5][226], 0x212, 0xec, 0x277, 0xf9);
    SetRect(ScreenRects[5][237], 0x20e, 0x141, 0x280, 0x1e0);

    // ---- block 40: SetRect run (0x6fe9c, 0x709fc/a0c EBP=0x208, 0x6fe6c/7c/8c EBP=0x133) + 4-iter loop (base 0x6fcbc) ----
    SetRect(ScreenRects[5][56], 0x22d, 0x1c3, 0x25b, 0x1d4);
    SetRect(ScreenRects[5][238], 0x70, 0x147, 0x208, 0x1e0);
    SetRect(ScreenRects[5][239], 0x70, 0x147, 0x208, 0x1e0);
    SetRect(ScreenRects[5][53], 0x80, 0x115, 0x9f, 0x133);
    SetRect(ScreenRects[5][54], 0x1de, 0x115, 0x1fd, 0x133);
    SetRect(ScreenRects[5][55], 0x121, 0x117, 0x15c, 0x12f);
    {
        int counter = 0x101;
        char* ptr = p + 0x6fcb4;   // ScreenRects[5][25] + 8 bytes: ptr - 0x38 is ScreenRects[5][22 + n], ptr + 0x8 ScreenRects[5][26 + n]
        int cnt = 4;
        do {
            SetRect(ptr - 0x38, 0x218, counter, 0x240, counter + 0x28);
            SetRect(ptr + 0x8, 0x249, counter, 0x271, counter + 0x28);
            counter += 0x31;
            ptr += 0x10;
        } while (--cnt);
        SetRect(ScreenRects[5][43], 0xba, 0x2e, 0xe3, 0x56); SetRect(ScreenRects[5][44], 0x103, 0x28, 0x12c, 0x50); SetRect(ScreenRects[5][45], 0x103, 0x6c, 0x12c, 0x94); SetRect(ScreenRects[5][46], 0xba, 0xa6, 0xe3, 0xce); SetRect(ScreenRects[5][47], 0x103, 0xb0, 0x12c, 0xd8); SetRect(ScreenRects[5][48], 0x157, 0x28, 0x180, 0x50); SetRect(ScreenRects[5][49], 0x1a3, 0x46, 0x1cc, 0x6e); SetRect(ScreenRects[5][50], 0x157, 0x6c, 0x180, 0x94); SetRect(ScreenRects[5][51], 0x1a3, 0x90, 0x1cd, 0xb8); SetRect(ScreenRects[5][52], 0x157, 0xb0, 0x180, 0xd8); SetRect(ScreenRects[5][254], 0x21c, 0x6c, 0x26c, 0x82); SetRect(ScreenRects[5][255], 0x21c, 0x83, 0x26c, 0x98); SetRect(ScreenRects[5][256], 0x21c, 0x99, 0x26c, 0xad); SetRect(ScreenRects[5][257], 0x21c, 0xae, 0x26c, 0xc4);
    }

    // ---- block 41: SetRect run (0x6fdcc..0x6fe5c; EBP caches xLeft 0xba then 0x157) ----











    // ---- block 42: SetRect run (0x70afc..0x70b3c EBP=0x21c xLeft, 0x7130c..0x7133c EBP->0x1e0 yBottom) ----




    SetRect(ScreenRects[5][258], 0x21c, 0xc5, 0x26c, 0xda);
    SetRect(ScreenRects[5][383], 0x77, 0x0, 0x280, 0x1e0);
    SetRect(ScreenRects[5][384], 0xb4, 0x11d, 0xc8, 0x131);
    SetRect(ScreenRects[5][385], 0x170, 0x11d, 0x190, 0x131);
    SetRect(ScreenRects[5][386], 0x20e, 0xfc, 0x280, 0x1e0);

    // ---- block 43: SetRect run (0x7135c..0x7138c y=0/1e, 0x7139c..0x713bc, 0x7209c/ac EBP=0x1e0) ----
    SetRect(ScreenRects[5][388], 0x77, 0x0, 0x82, 0x1e);
    SetRect(ScreenRects[5][389], 0xc8, 0x0, 0xa0, 0x1e);
    SetRect(ScreenRects[5][390], 0x140, 0x0, 0x15e, 0x1e);
    SetRect(ScreenRects[5][391], 0x152, 0x0, 0x190, 0x1e);
    SetRect(ScreenRects[5][392], 0xab, 0x26, 0xb4, 0x28);
    SetRect(ScreenRects[5][393], 0xa6, 0x28, 0xc8, 0x50);
    SetRect(ScreenRects[5][394], 0xa6, 0x27, 0xc8, 0x50);
    SetRect(ScreenRects[6][0], 0x0, 0x0, 0x77, 0x1e0);
    SetRect(ScreenRects[6][1], 0x207, 0x0, 0x280, 0x1e0);

    // ---- block 44: SetRect run (0x720bc EBP<-0xe, 0x720cc..0x7210c EBP=0xe xLeft, 0x7211c..0x7214c) ----
    SetRect(ScreenRects[6][2], 0x8, 0xe, 0x6d, 0x1b);
    SetRect(ScreenRects[6][3], 0xe, 0x25, 0x57, 0x5e);
    SetRect(ScreenRects[6][4], 0xe, 0x65, 0x57, 0x9e);
    SetRect(ScreenRects[6][5], 0xe, 0xa5, 0x57, 0xde);
    SetRect(ScreenRects[6][6], 0xe, 0xe5, 0x57, 0x11e);
    SetRect(ScreenRects[6][7], 0xe, 0x125, 0x57, 0x15e);
    SetRect(ScreenRects[6][8], 0x8, 0x19d, 0x6c, 0x1ae);
    SetRect(ScreenRects[6][9], 0x26, 0x1bb, 0x54, 0x1cc);
    SetRect(ScreenRects[6][10], 0x5f, 0x21, 0x69, 0x32);
    SetRect(ScreenRects[6][11], 0x5f, 0x154, 0x69, 0x165);

    // ---- block 45: SetRect run (0x7215c..0x7220c; EBP caches yTop 0xe, xRight 0x25e/0x271/0x1bd) + 0x76b9c/0x7911c groups ----
    SetRect(ScreenRects[6][12], 0x210, 0xe, 0x275, 0x1b);
    SetRect(ScreenRects[6][13], 0x222, 0x60, 0x264, 0x65);
    SetRect(ScreenRects[6][14], 0x215, 0x8e, 0x25e, 0xc7);
    SetRect(ScreenRects[6][15], 0x215, 0xce, 0x25e, 0x107);
    SetRect(ScreenRects[6][16], 0x215, 0x10e, 0x25e, 0x147);
    SetRect(ScreenRects[6][17], 0x215, 0x14e, 0x25e, 0x187);
    SetRect(ScreenRects[6][18], 0x215, 0x18e, 0x25e, 0x1c7);
    SetRect(ScreenRects[6][19], 0x267, 0x8a, 0x271, 0x9b);
    SetRect(ScreenRects[6][20], 0x267, 0x1bd, 0x271, 0x1ce);
    SetRect(ScreenRects[6][21], 0x5f, 0x32, 0x69, 0x3d);
    SetRect(ScreenRects[6][22], 0x267, 0x9b, 0x271, 0xa6);
    SetRect(ScreenRects[6][23], 0x6e, 0x140, 0x20a, 0x1e0);
    SetRect(ScreenRects[8][0], 0x16, 0x1b8, 0x44, 0x1c9);
    SetRect(ScreenRects[8][1], 0x4a, 0x1b8, 0x78, 0x1c9);
    SetRect(ScreenRects[8][2], 0x1fd, 0x1b8, 0x22b, 0x1c9);
    SetRect(ScreenRects[8][3], 0x23b, 0x1b8, 0x269, 0x1c9);
    SetRect(ScreenRects[9][0], 0x66, 0x26, 0xca, 0x37);

SetRect(ScreenRects[9][1], 0xd1, 0x26, 0x135, 0x37);
    SetRect(ScreenRects[9][2], 0x13c, 0x26, 0x1a0, 0x37);
    SetRect(ScreenRects[9][3], 0x1a6, 0x26, 0x20a, 0x37);

    // ---- block 46: SetRect run (0x7915c..0x7920c; EBP caches yBottom 0x1bd) ----
    SetRect(ScreenRects[9][4], 0x250, 0x3f, 0x25a, 0x50);
    SetRect(ScreenRects[9][5], 0x250, 0x179, 0x25a, 0x18a);
    SetRect(ScreenRects[9][6], 0x250, 0x51, 0x25a, 0x5c);
    SetRect(ScreenRects[9][7], 0x24, 0x1a2, 0x5f, 0x1bd);
    SetRect(ScreenRects[9][8], 0x66, 0x1a2, 0xa1, 0x1bd);
    SetRect(ScreenRects[9][9], 0xc1, 0x19c, 0x125, 0x1ad);
    SetRect(ScreenRects[9][10], 0xc1, 0x1b4, 0x125, 0x1c5);
    SetRect(ScreenRects[9][11], 0x12c, 0x19c, 0x190, 0x1ad);
    SetRect(ScreenRects[9][12], 0x12c, 0x1b4, 0x190, 0x1c5);
    SetRect(ScreenRects[9][13], 0x197, 0x19c, 0x1fb, 0x1ad);
    SetRect(ScreenRects[9][14], 0x197, 0x1b4, 0x1fb, 0x1c5);
    SetRect(ScreenRects[9][15], 0x21f, 0x1a2, 0x25a, 0x1bd);

    // ---- block 47: 18-iter single-SetRect loop (base 0x7921c, y=0x55 step 0xf, ptr step 0x10) + SetRect run (0x7b69c/0x7dc1c, EBP=0x1bd) --
    {
        int y = 0x55;
        int (*ptr)[4] = &ScreenRects[9][16];
        int cnt = 0x12;
        do {
            SetRect(ptr, 0x46, y, 0x226, y + 0xf);
            ptr++;
            y += 0xf;
        } while (--cnt);


    }
    SetRect(ScreenRects[10][0], 0x24, 0x1a2, 0x5f, 0x1bd);
    SetRect(ScreenRects[10][1], 0x66, 0x1a2, 0xa1, 0x1bd);


    SetRect(ScreenRects[10][2], 0x21f, 0x1a2, 0x25a, 0x1bd);
    SetRect(ScreenRects[11][0], 0x24, 0x1a2, 0x5f, 0x1bd);
    SetRect(ScreenRects[11][1], 0x66, 0x1a2, 0xa1, 0x1bd);
    SetRect(ScreenRects[11][2], 0x125, 0x197, 0x189, 0x1a8);
    SetRect(ScreenRects[11][3], 0x21f, 0x1a2, 0x25a, 0x1bd);

    // ---- block 48: SetRect run (0x7dc5c POP-EBP recache 0x78, 0x7dc6c, 0x8019c) ----
    SetRect(ScreenRects[11][4], 0x46, 0x78, 0x226, 0x91);
    SetRect(ScreenRects[11][5], 0x46, 0x96, 0x226, 0x145);
    SetRect(ScreenRects[12][0], 0x23b, 0x1b8, 0x269, 0x1c9);

    // Kept raw on purpose (EQ_Main check 2, measured): block 49 reaches each <Win>Layout[0] as fb + 2, fb = this + its
    // offset - 8. Written as &<Win>Layout[0] (typed pointers, the same stores), the compiler shares that address with the arrays'
    // construction at the top of the ctor and the ctor comes out 78 bytes shorter. The element is named on each line.
{ InitializeOverlayProperties_t* fd; InitializeOverlayProperties_t* gd; InitializeOverlayProperties_t* hd; InitializeOverlayProperties_t** qq=&fd; InitializeOverlayProperties_t** rr=&gd; InitializeOverlayProperties_t** ss=&hd;     // ---- block 49: struct-fill idiom, 13 structs {f0,f4,f8,fc,f10=0,f14=0} (clean form; original interleaves 3x f10=0 -- non-barrier TBD, post-size refinement) ----
    { int* fb=(int*)(p+0x98e40); fd=(InitializeOverlayProperties_t*)(fb+2);   // fd = PlayerWinLayout[0]
      gd=(InitializeOverlayProperties_t*)(fb+2);
      hd=(InitializeOverlayProperties_t*)(fb+2);
      (*qq)->Changed=1; (*qq)->X=0x214; (*qq)->Y=8; (*rr)->Changed=1; (*qq)->Width=0x5f; (*qq)->Height=0x46; (*ss)->Changed=1; (*qq)->Visible=1; }
    { int* fb=(int*)(p+0x98f00); InitializeOverlayProperties_t* fd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t* gd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t* hd=(InitializeOverlayProperties_t*)(fb+2); fd->Changed=1; fd->X=0x20a; fd->Y=0x6c; gd->Changed=1; gd->Width=0x73; gd->Height=0x6e; hd->Changed=1; hd->Visible=1; }   // fd = PartyWinLayout[0]



    { int* fb=(int*)(p+0x98fc0); fd=(InitializeOverlayProperties_t*)(fb+2);   // fd = TargetWinLayout[0]
      gd=(InitializeOverlayProperties_t*)(fb+2);
      hd=(InitializeOverlayProperties_t*)(fb+2);
      (*qq)->X=0x20a; (*qq)->Changed=1; (*qq)->Y=0xda; (*rr)->Changed=1; (*qq)->Width=0x73; (*qq)->Height=0x22; (*ss)->Changed=1; (*qq)->Visible=1; }
    { int* fb=(int*)(p+0x99140); fd=(InitializeOverlayProperties_t*)(fb+2);   // fd = HotButtonWinLayout[0]
      gd=(InitializeOverlayProperties_t*)(fb+2);
      hd=(InitializeOverlayProperties_t*)(fb+2);
      (*qq)->Changed=1; (*qq)->X=7; (*qq)->Y=0x135; (*rr)->Changed=1; (*qq)->Width=0x6b; (*qq)->Height=0xa4; (*ss)->Changed=1; (*qq)->Visible=1; }
    { int* fb=(int*)(p+0x99080); fd=(InitializeOverlayProperties_t*)(fb+2);   // fd = SpellsWinLayout[0]
      gd=(InitializeOverlayProperties_t*)(fb+2);
      hd=(InitializeOverlayProperties_t*)(fb+2);
      (*qq)->Changed=1; (*qq)->X=0x46; (*qq)->Y=10; (*rr)->Changed=1; (*qq)->Width=0x32; (*qq)->Height=0xf5; (*ss)->Changed=1; (*qq)->Visible=1; }
    { int* fb=(int*)(p+0x99200); fd=(InitializeOverlayProperties_t*)(fb+2);   // fd = ChatWinLayout[0]
      gd=(InitializeOverlayProperties_t*)(fb+2);
      hd=(InitializeOverlayProperties_t*)(fb+2);
      (*qq)->Changed=1; (*qq)->X=0x78; (*qq)->Y=0x14a; (*rr)->Changed=1; (*qq)->Width=0x192; (*qq)->Height=0x8f; (*ss)->Changed=1; (*qq)->Visible=1; }
    { int* fb=(int*)(p+0x99500); fd=(InitializeOverlayProperties_t*)(fb+2);   // fd = AffectWinLayout[0]
      InitializeOverlayProperties_t* gd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** rr=&gd;
      InitializeOverlayProperties_t* hd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** ss=&hd;
      (*qq)->Changed=1; (*qq)->X=0x1e0; (*qq)->Y=2; (*rr)->Changed=1; (*qq)->Width=100; (*qq)->Height=0x154; (*ss)->Changed=1; (*qq)->Visible=1; } }
    { int* fb=(int*)(p+0x99980); InitializeOverlayProperties_t* fd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t* gd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t* hd=(InitializeOverlayProperties_t*)(fb+2); fd->Changed=1; fd->X=0x78; fd->Y=0x14a; gd->Changed=1; gd->Width=0x192; gd->Height=0x8f; hd->Changed=1; hd->Visible=0; }   // fd = ItemDataWinLayout[0]



    { int* fb=(int*)(p+0x99a40); InitializeOverlayProperties_t* fd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** qq=&fd;   // fd = MainMenuWinLayout[0]
      InitializeOverlayProperties_t* gd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** rr=&gd;
      InitializeOverlayProperties_t* hd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** ss=&hd;
      (*qq)->Changed=1; (*qq)->X=0x20a; (*qq)->Y=0xe6; (*rr)->Changed=1; (*qq)->Width=0x78; (*qq)->Height=200; (*ss)->Changed=1; (*qq)->Visible=0; }
    { int* fb=(int*)(p+0x995c0); InitializeOverlayProperties_t* fd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** qq=&fd;   // fd = InventoryWinLayout[0]
      InitializeOverlayProperties_t* gd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** rr=&gd;
      InitializeOverlayProperties_t* hd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** ss=&hd;
      (*qq)->Changed=1; (*qq)->X=0; (*qq)->Y=0; (*rr)->Changed=1; (*qq)->Width=0x280; (*qq)->Height=0x1e0; (*ss)->Changed=1; (*qq)->Visible=0; }
    { int* fb=(int*)(p+0x99b00); InitializeOverlayProperties_t* fd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** qq=&fd;   // fd = TrackWinLayout[0]
      InitializeOverlayProperties_t* gd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** rr=&gd;
      InitializeOverlayProperties_t* hd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** ss=&hd;
      (*qq)->Changed=1; (*qq)->X=0; (*qq)->Y=0; (*rr)->Changed=1; (*qq)->Width=0x78; (*qq)->Height=0x1e0; (*ss)->Changed=1; (*qq)->Visible=0; }
    { int* fb=(int*)(p+0x99bc0); InitializeOverlayProperties_t* fd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** qq=&fd;   // fd = AltAdvWinLayout[0]
      InitializeOverlayProperties_t* gd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** rr=&gd;
      InitializeOverlayProperties_t* hd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** ss=&hd;
      (*qq)->Changed=1; (*qq)->X=100; (*qq)->Y=2; (*rr)->Changed=1; (*qq)->Width=0x168; (*qq)->Height=0x1b8; (*ss)->Changed=1; (*qq)->Visible=0; }
    { int* fb=(int*)(p+0x99c80); InitializeOverlayProperties_t* fd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** qq=&fd;   // fd = FacePickerWinLayout[0]
      InitializeOverlayProperties_t* gd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** rr=&gd;
      InitializeOverlayProperties_t* hd=(InitializeOverlayProperties_t*)(fb+2); InitializeOverlayProperties_t** ss=&hd;
      (*qq)->Changed=1; (*qq)->X=100; (*qq)->Y=200; (*rr)->Changed=1; (*qq)->Width=0x96; (*qq)->Height=0xf5; (*qq)->Visible=0; (*ss)->Changed=1; }
    InitializeOverlayProperties_t* q; char* sec; InitializeOverlayProperties_t* r; char* s9;






    // Kept raw on purpose (EQ_Main check 2, measured): r is the same layout element as q / q1 / h on its line, reached
    // through s5 / s6 / s9 (this + 0x98000 / 0x98f00 / 0x99000). r = &<Win>Layout[n] measured other bytes (the register picks
    // in the SetRect run before this block change).
    char* s5 = p + 0x98000;
    // ---- block 51: config-value struct fill pass-0 structs 2-6 (bases 0x98f28..0x99228; c1->B+4,c2->B,c3->B+c,c4->B+8, f10=0 twice) ----
    {
        sec = (char*)0x601578;
        

        t1=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PlayerWinY,0x2); q=&PlayerWinLayout[1]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PlayerWinX,0x208); q->Changed=1; q->Y=t1; t2=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PlayerWinH,0x46); r=(InitializeOverlayProperties_t*)(s5+0xe68); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PlayerWinW,0x5f); r->Changed=1; r->Height=t2; // 0x0046a53e; 0x00601554; 0x00601560; 0x0060156c; 0x00601584
        t3=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PartyWinY,0x14f); q=&PartyWinLayout[1]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PartyWinX,0x20a); q->Changed=1; q->Y=t3; t4=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PartyWinH,0x6e); r=(InitializeOverlayProperties_t*)(s5+0xf28); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PartyWinW,0x73); r->Changed=1; r->Height=t4; // 0x0046a53e; 0x00601524; 0x00601530; 0x0060153c; 0x00601548
        t5=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_TargetWinY,0x4c); q=&TargetWinLayout[1]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_TargetWinX,0x1fe); q->Changed=1; q->Y=t5; t6=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_TargetWinH,0x22); r=(InitializeOverlayProperties_t*)(s5+0xfe8); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_TargetWinW,0x73); r->Changed=1; r->Height=t6; // 0x0046a53e; 0x006014f4; 0x00601500; 0x0060150c; 0x00601518
        t7=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_HotButtonWinY,0x139); q=&HotButtonWinLayout[1]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_HotButtonWinX,0x2); q->Changed=1; q->Y=t7; t8=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_HotButtonWinH,0xec); r=(InitializeOverlayProperties_t*)(s5+0x1168); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_HotButtonWinW,0x5c); r->Changed=1; r->Height=t8; // 0x0046a53e; 0x006014b4; 0x006014c4; 0x006014d4; 0x006014e4
        t9=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_SpellsWinY,0x1b); q=&SpellsWinLayout[1]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_SpellsWinX,0x2); q->Changed=1; q->Y=t9; t10=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_SpellsWinH,0xd8); r=(InitializeOverlayProperties_t*)(s5+0x10a8); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_SpellsWinW,0x28); r->Changed=1; r->Height=t10; // 0x0046a53e; 0x00601484; 0x00601490; 0x0060149c; 0x006014a8
        t11=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_ChatWinY,0x146); q=&ChatWinLayout[1]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_ChatWinX,0x72); q->Changed=1; q->Y=t11; t12=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_ChatWinH,0x95); r=(InitializeOverlayProperties_t*)(s5+0x1228); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_ChatWinW,0x192); r->Changed=1; r->Height=t12; // 0x0046a53e; 0x00601454; 0x00601460; 0x0060146c; 0x00601478





        q=&AffectWinLayout[1];
        t13=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_AffectWinY,0x74); q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_AffectWinX,0x1fc); q->Changed=1; q->Y=t13; t14=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_AffectWinH,0xda); q->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_AffectWinW,0x80); q->Changed=1; q->Height=t14; // 0x0046a53e; 0x00601424; 0x00601430; 0x0060143c; 0x00601448
    }

    // ---- block 53: pass-0 flag-batch (f10=1, f14=1 for each of 7 structs, base order; ghidra 1014-1027) ----
    PlayerWinLayout[1].SetVisible(1);
    PartyWinLayout[1].SetVisible(1);
    TargetWinLayout[1].SetVisible(1);
    HotButtonWinLayout[1].SetVisible(1);
    SpellsWinLayout[1].SetVisible(1);
    ChatWinLayout[1].SetVisible(1);
    AffectWinLayout[1].SetVisible(1);

    // ---- block 54: config pass-1 (sec=0x601418; bases = pass-0 + 0x20; NONE defaults = 0xda cached in EDI) ----
    {
        sec = (char*)0x601418;
        

        t15=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PlayerWinY,0x8); q=&PlayerWinLayout[2]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PlayerWinX,0x2b3); q->Changed=1; q->Y=t15; t16=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PlayerWinH,0x46); r=(InitializeOverlayProperties_t*)(s5+0xe88); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PlayerWinW,0x5f); r->Changed=1; r->Height=t16; // 0x0046a53e; 0x00601554; 0x00601560; 0x0060156c; 0x00601584
        t17=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PartyWinY,0x6c); q=&PartyWinLayout[2]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PartyWinX,0x2a9); q->Changed=1; q->Y=t17; t18=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PartyWinH,0x6e); r=(InitializeOverlayProperties_t*)(s5+0xf48); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_PartyWinW,0x73); r->Changed=1; r->Height=t18; // 0x0046a53e; 0x00601524; 0x00601530; 0x0060153c; 0x00601548
        t19=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_TargetWinY,0xda); q=&TargetWinLayout[2]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_TargetWinX,0x2a9); q->Changed=1; q->Y=t19; t20=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_TargetWinH,0x22); r=(InitializeOverlayProperties_t*)(s5+0x1008); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_TargetWinW,0x73); r->Changed=1; r->Height=t20; // 0x0046a53e; 0x006014f4; 0x00601500; 0x0060150c; 0x00601518
        t21=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_HotButtonWinY,0x1ab); q=&HotButtonWinLayout[2]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_HotButtonWinX,0x6); q->Changed=1; q->Y=t21; t22=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_HotButtonWinH,0xec); r=(InitializeOverlayProperties_t*)(s5+0x1188); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_HotButtonWinW,0x5c); r->Changed=1; r->Height=t22; // 0x0046a53e; 0x006014b4; 0x006014c4; 0x006014d4; 0x006014e4
        t23=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_SpellsWinY,0x1b); q=&SpellsWinLayout[2]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_SpellsWinX,0x2); q->Changed=1; q->Y=t23; t24=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_SpellsWinH,0xd8); r=(InitializeOverlayProperties_t*)(s5+0x10c8); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_SpellsWinW,0x28); r->Changed=1; r->Height=t24; // 0x0046a53e; 0x00601484; 0x00601490; 0x0060149c; 0x006014a8
        t25=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_ChatWinY,0x19c); q=&ChatWinLayout[2]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_ChatWinX,0x96); q->Changed=1; q->Y=t25; t26=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_ChatWinH,0x95); r=(InitializeOverlayProperties_t*)(s5+0x1248); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_ChatWinW,0x1f6); r->Changed=1; r->Height=t26; // 0x0046a53e; 0x00601454; 0x00601460; 0x0060146c; 0x00601478
        t27=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_AffectWinY,0x17a); q=&AffectWinLayout[2]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_AffectWinX,0x29e); q->Changed=1; q->Y=t27; t28=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_AffectWinH,0xda); r=(InitializeOverlayProperties_t*)(s5+0x1548); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)string_AffectWinW,0x80); r->Changed=1; r->Height=t28; // 0x0046a53e; 0x00601424; 0x00601430; 0x0060143c; 0x00601448
    }

    // ---- block 55: pass-1 zero-burst (f10=0, f14=0 for each of 7 pass-1 structs, base order) ----
    PlayerWinLayout[2].SetVisible(1);
    PartyWinLayout[2].SetVisible(1);
    TargetWinLayout[2].SetVisible(1);
    HotButtonWinLayout[2].SetVisible(1);
    SpellsWinLayout[2].SetVisible(1);
    ChatWinLayout[2].SetVisible(1);
    AffectWinLayout[2].SetVisible(1);

    // ---- block 56: config pass-2 (sec=0x60140c; bases = pass-0 + 0x40; NONE=0xda) ----
    {
        sec = (char*)string_Windows1024;   // 0x0060140c
        

        t29=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601584,0x8); q=&PlayerWinLayout[3]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60156c,0x393); q->Changed=1; q->Y=t29; t30=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601560,0x46); r=(InitializeOverlayProperties_t*)(s5+0xea8); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601554,0x5f); r->Changed=1; r->Height=t30; // 0x0046a53e
        t31=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601548,0x6c); q=&PartyWinLayout[3]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60153c,0x389); q->Changed=1; q->Y=t31; t32=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601530,0x6e); r=(InitializeOverlayProperties_t*)(s5+0xf68); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601524,0x73); r->Changed=1; r->Height=t32; // 0x0046a53e
        t33=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601518,0xda); q=&TargetWinLayout[3]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60150c,0x389); q->Changed=1; q->Y=t33; t34=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601500,0x22); r=(InitializeOverlayProperties_t*)(s5+0x1028); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014f4,0x73); r->Changed=1; r->Height=t34; // 0x0046a53e
        t35=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014e4,0x253); q=&HotButtonWinLayout[3]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014d4,0x6); q->Changed=1; q->Y=t35; t36=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014c4,0xec); r=(InitializeOverlayProperties_t*)(s5+0x11a8); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014b4,0x5c); r->Changed=1; r->Height=t36; // 0x0046a53e
        t37=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014a8,0x1b); q=&SpellsWinLayout[3]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60149c,0x2); q->Changed=1; q->Y=t37; t38=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601490,0xd8); r=(InitializeOverlayProperties_t*)(s5+0x10e8); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601484,0x28); r->Changed=1; r->Height=t38; // 0x0046a53e
        t39=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601478,0x24a); q=&ChatWinLayout[3]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60146c,0xbe); q->Changed=1; q->Y=t39; t40=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601460,0x95); r=(InitializeOverlayProperties_t*)(s5+0x1268); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601454,0x27c); r->Changed=1; r->Height=t40; // 0x0046a53e
        t41=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601448,0x223); q=&AffectWinLayout[3]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60143c,0x37c); q->Changed=1; q->Y=t41; t42=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601430,0xda); r=(InitializeOverlayProperties_t*)(s5+0x1568); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601424,0x80); r->Changed=1; r->Height=t42; // 0x0046a53e
    }

    // ---- block 57: pass-2 zero-burst ----
    PlayerWinLayout[3].Changed=1; PlayerWinLayout[3].Visible=1;
    PartyWinLayout[3].Changed=1; PartyWinLayout[3].Visible=1;
    TargetWinLayout[3].Changed=1; TargetWinLayout[3].Visible=1;
    HotButtonWinLayout[3].Changed=1; HotButtonWinLayout[3].Visible=1;
    SpellsWinLayout[3].SetVisible(1);
    ChatWinLayout[3].SetVisible(1);
    AffectWinLayout[3].SetVisible(1);

    InitializeOverlayProperties_t* s59_0=&PlayerWinLayout[4]; InitializeOverlayProperties_t* s59_1=&PartyWinLayout[4]; InitializeOverlayProperties_t* s59_2=&TargetWinLayout[4]; InitializeOverlayProperties_t* s59_3=&HotButtonWinLayout[4]; InitializeOverlayProperties_t* s59_4=&SpellsWinLayout[4]; InitializeOverlayProperties_t* s59_5=&ChatWinLayout[4]; InitializeOverlayProperties_t* s59_6=&AffectWinLayout[4];
    // ---- block 58: config pass-3 (sec=0x601400; bases = pass-0 + 0x60; defaults == pass-2; NONE=0xda) ----
    {
        sec = (char*)0x601400;
        

        t43=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601584,0x8); q=&PlayerWinLayout[4]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60156c,0x393); q->Changed=1; q->Y=t43; t44=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601560,0x46); r=(InitializeOverlayProperties_t*)(s5+0xec8); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601554,0x5f); r->Changed=1; r->Height=t44; // 0x0046a53e
        t45=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601548,0x6c); q=&PartyWinLayout[4]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60153c,0x389); q->Changed=1; q->Y=t45; t46=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601530,0x6e); r=(InitializeOverlayProperties_t*)(s5+0xf88); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601524,0x73); r->Changed=1; r->Height=t46; // 0x0046a53e
        t47=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601518,0xda); q=&TargetWinLayout[4]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60150c,0x389); q->Changed=1; q->Y=t47; t48=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601500,0x22); r=(InitializeOverlayProperties_t*)(s5+0x1048); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014f4,0x73); r->Changed=1; r->Height=t48; // 0x0046a53e
        t49=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014e4,0x253); q=&HotButtonWinLayout[4]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014d4,0x6); q->Changed=1; q->Y=t49; t50=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014c4,0xec); r=(InitializeOverlayProperties_t*)(s5+0x11c8); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014b4,0x5c); r->Changed=1; r->Height=t50; // 0x0046a53e
        t51=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014a8,0x1b); q=&SpellsWinLayout[4]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60149c,0x2); q->Changed=1; q->Y=t51; t52=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601490,0xd8); r=(InitializeOverlayProperties_t*)(s5+0x1108); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601484,0x28); r->Changed=1; r->Height=t52; // 0x0046a53e
        t53=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601478,0x24a); q=&ChatWinLayout[4]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60146c,0xbe); q->Changed=1; q->Y=t53; t54=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601460,0x95); r=(InitializeOverlayProperties_t*)(s5+0x1288); r->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601454,0x27c); r->Changed=1; r->Height=t54; // 0x0046a53e
        t55=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601448,0x223); q=&AffectWinLayout[4]; q->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60143c,0x37c); q->Changed=1; q->Y=t55; t56=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601430,0xda); { int r=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601424,0x80); q->Changed=1; q->Width=r; } q->Height=t56; // 0x0046a53e
    }

    // ---- block 59: pass-3 zero-burst ----
    s59_0->Changed=1; s59_0->Visible=1;
    s59_1->Changed=1; s59_1->Visible=1;
    s59_2->Changed=1; s59_2->Visible=1;
    s59_3->Changed=1; s59_3->Visible=1;
    s59_4->Changed=1; s59_4->Visible=1;
    s59_5->Changed=1; s59_5->Visible=1;
    s59_6->Changed=1; s59_6->Visible=1;

    {
        sec = (char*)0x6013f4;
        char* s6 = p + 0x98f00; InitializeOverlayProperties_t* q1;
        InitializeOverlayProperties_t* wJ1=&PlayerWinLayout[5]; t57=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601584,0x8); wJ1->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60156c,0x393); wJ1->Changed=1; wJ1->Y=t57; t58=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601560,0x46); wJ1->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601554,0x5f); wJ1->Changed=1; wJ1->Height=t58; // 0x0046a53e
        InitializeOverlayProperties_t* wJ2=&PartyWinLayout[5]; t59=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601548,0x6c); wJ2->X=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60153c,0x389); wJ2->Changed=1; wJ2->Y=t59; t60=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601530,0x6e); wJ2->Width=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601524,0x73); wJ2->Changed=1; wJ2->Height=t60; // 0x0046a53e
        //
        {
        { int a=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601518,0xda); int b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60150c,0x389); { q1=&TargetWinLayout[5]; q1->X=b; q1->X=b; q1->Changed=1; q1->Y=a; } // 0x0046a53e
          int c=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601500,0x22); int d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014f4,0x73); // 0x0046a53e
          //
          { r=(InitializeOverlayProperties_t*)(s6+0x168); r->Changed=1; r->Width=d; r->Height=c; } }
        { int a=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014e4,0x253); int b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014d4,0x6); { q1=&HotButtonWinLayout[5]; q1->Changed=1; q1->X=b; q1->Y=a; } // 0x0046a53e
          int c=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014c4,0xec); int d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014b4,0x5c); // 0x0046a53e
          //
          { r=(InitializeOverlayProperties_t*)(s6+0x2e8); r->Changed=1; r->Width=d; r->Height=c; } }
        { int a=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x6014a8,0x1b); int b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60149c,0x2); { q1=&SpellsWinLayout[5]; q1->Changed=1; q1->X=b; q1->Y=a; } // 0x0046a53e
          int c=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601490,0xd8); int d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601484,0x28); // 0x0046a53e
          //
          { r=(InitializeOverlayProperties_t*)(s6+0x228); r->Changed=1; r->Width=d; r->Height=c; } }
        { int a=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601478,0x24a); int b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60146c,0xbe); { q1=&ChatWinLayout[5]; q1->Changed=1; q1->X=b; q1->Y=a; } // 0x0046a53e
          int c=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601460,0x95); int d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601454,0x27c); // 0x0046a53e
          //
          { r=(InitializeOverlayProperties_t*)(s6+0x3a8); r->Changed=1; r->Width=d; r->Height=c; } }
        { int a=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601448,0x223); int b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x60143c,0x37c); { q1=&AffectWinLayout[5]; q1->Changed=1; q1->X=b; q1->Y=a; } // 0x0046a53e
          int c=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601430,0xda); int d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sec,(char*)0x601424,0x80); // 0x0046a53e
          //
          { r=(InitializeOverlayProperties_t*)(s6+0x6a8); r->Changed=1; r->Width=d; r->Height=c; } }

        // ---- block 61: pass-4 zero-burst (single-rooted through the group pointers) ----
        PlayerWinLayout[5].Changed=1; PlayerWinLayout[5].Visible=1;
        PartyWinLayout[5].Changed=1; PartyWinLayout[5].Visible=1;
        TargetWinLayout[5].Changed=1; TargetWinLayout[5].Visible=1;
        HotButtonWinLayout[5].Changed=1; HotButtonWinLayout[5].Visible=1;
        SpellsWinLayout[5].Changed=1; SpellsWinLayout[5].Visible=1;
        ChatWinLayout[5].Changed=1; ChatWinLayout[5].Visible=1;
        AffectWinLayout[5].Changed=1; AffectWinLayout[5].Visible=1;
        }
    }

    // ---- block 62: config back-half arrays X/Y/Z (per-struct section varies; keys per array; bases +0x20) ----
    {
        int b; int d; InitializeOverlayProperties_t* h;
        s9 = p + 0x99000;
        t61=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_MainMenuWinY,0x109); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_MainMenuWinX,0x204); h=&MainMenuWinLayout[1]; h->Changed=1; h->X=b; h->Y=t61; } t62=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_MainMenuWinH,0xc8); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_MainMenuWinW,0x78); r=(InitializeOverlayProperties_t*)(s9+0xa68); r->Changed=1; r->Width=d; r->Height=t62; } // 0x0046a53e; 0x006013b4; 0x006013c4; 0x006013d4; 0x006013e4
        t63=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_MainMenuWinY,0x181); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_MainMenuWinX,0x2a3); h=&MainMenuWinLayout[2]; h->Changed=1; h->X=b; h->Y=t63; } t64=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_MainMenuWinH,0xc8); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_MainMenuWinW,0x78); r=(InitializeOverlayProperties_t*)(s9+0xa88); r->Changed=1; r->Width=d; r->Height=t64; } // 0x0046a53e; 0x006013b4; 0x006013c4; 0x006013d4; 0x006013e4
        t65=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x6013e4,0x226); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x6013d4,0x384); h=&MainMenuWinLayout[3]; h->Changed=1; h->X=b; h->Y=t65; } t66=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x6013c4,0xc8); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x6013b4,0x78); r=(InitializeOverlayProperties_t*)(s9+0xaa8); r->Changed=1; r->Width=d; r->Height=t66; } // 0x0046a53e
        t67=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x6013e4,0x32a); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x6013d4,0x483); h=&MainMenuWinLayout[4]; h->Changed=1; h->X=b; h->Y=t67; } t68=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x6013c4,0xc8); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x6013b4,0x78); r=(InitializeOverlayProperties_t*)(s9+0xac8); r->Changed=1; r->Width=d; r->Height=t68; } // 0x0046a53e
        t69=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x6013e4,0x3d9); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x6013d4,0x5c3); h=&MainMenuWinLayout[5]; h->Changed=1; h->X=b; h->Y=t69; } t70=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x6013c4,0xc8); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x6013b4,0x78); r=(InitializeOverlayProperties_t*)(s9+0xae8); r->Changed=1; r->Width=d; r->Height=t70; } // 0x0046a53e
        MainMenuWinLayout[1].Changed=1; MainMenuWinLayout[1].Visible=1;
        MainMenuWinLayout[2].Changed=1; MainMenuWinLayout[2].Visible=1;
        MainMenuWinLayout[3].Changed=1; MainMenuWinLayout[3].Visible=1;
        MainMenuWinLayout[4].Changed=1; MainMenuWinLayout[4].Visible=1;
        MainMenuWinLayout[5].Changed=1; MainMenuWinLayout[5].Visible=1;
        t71=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_ItemDataWinY,0xa5); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_ItemDataWinX,0x78); h=&ItemDataWinLayout[1]; h->Changed=1; h->X=b; h->Y=t71; } t72=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_ItemDataWinH,0x96); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_ItemDataWinW,0x190); r=(InitializeOverlayProperties_t*)(s9+0x9a8); r->Changed=1; r->Width=d; r->Height=t72; } // 0x0046a53e; 0x00601374; 0x00601384; 0x00601394; 0x006013a4
        t73=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_ItemDataWinY,0xe1); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_ItemDataWinX,0xc8); h=&ItemDataWinLayout[2]; h->Changed=1; h->X=b; h->Y=t73; } t74=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_ItemDataWinH,0x96); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_ItemDataWinW,0x190); r=(InitializeOverlayProperties_t*)(s9+0x9c8); r->Changed=1; r->Width=d; r->Height=t74; } // 0x0046a53e; 0x00601374; 0x00601384; 0x00601394; 0x006013a4
        t75=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x6013a4,0x135); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x601394,0x138); h=&ItemDataWinLayout[3]; h->Changed=1; h->X=b; h->Y=t75; } t76=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x601384,0x96); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x601374,0x190); r=(InitializeOverlayProperties_t*)(s9+0x9e8); r->Changed=1; r->Width=d; r->Height=t76; } // 0x0046a53e
        t77=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x6013a4,0x1b5); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x601394,0x1b8); h=&ItemDataWinLayout[4]; h->Changed=1; h->X=b; h->Y=t77; } t78=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x601384,0x96); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x601374,0x190); r=(InitializeOverlayProperties_t*)(s9+0xa08); r->Changed=1; r->Width=d; r->Height=t78; } // 0x0046a53e
        t79=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x6013a4,0x20d); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x601394,0x258); h=&ItemDataWinLayout[5]; h->Changed=1; h->X=b; h->Y=t79; } t80=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x601384,0x96); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x601374,0x190); r=(InitializeOverlayProperties_t*)(s9+0xa28); r->Changed=1; r->Width=d; r->Height=t80; } // 0x0046a53e
        ItemDataWinLayout[1].Changed=1; ItemDataWinLayout[1].Visible=0;
        ItemDataWinLayout[2].Changed=1; ItemDataWinLayout[2].Visible=0;
        ItemDataWinLayout[3].Changed=1; ItemDataWinLayout[3].Visible=0;
        ItemDataWinLayout[4].Changed=1; ItemDataWinLayout[4].Visible=0;
        ItemDataWinLayout[5].Changed=1; ItemDataWinLayout[5].Visible=0;
        t81=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_InventoryWinY,0xa); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_InventoryWinX,0x46); h=&InventoryWinLayout[1]; h->Changed=1; h->X=b; h->Y=t81; } t82=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_InventoryWinH,0x190); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_InventoryWinW,0x154); r=(InitializeOverlayProperties_t*)(s9+0x5e8); r->Changed=1; r->Width=d; r->Height=t82; } // 0x0046a53e; 0x00601334; 0x00601344; 0x00601354; 0x00601364
        t83=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_InventoryWinY,0x14); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_InventoryWinX,0x96); h=&InventoryWinLayout[2]; h->Changed=1; h->X=b; h->Y=t83; } t84=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_InventoryWinH,0x190); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_InventoryWinW,0x154); r=(InitializeOverlayProperties_t*)(s9+0x608); r->Changed=1; r->Width=d; r->Height=t84; } // 0x0046a53e; 0x00601334; 0x00601344; 0x00601354; 0x00601364
        t85=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x601364,0x1e); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x601354,0x106); h=&InventoryWinLayout[3]; h->Changed=1; h->X=b; h->Y=t85; } t86=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x601344,0x190); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x601334,0x154); r=(InitializeOverlayProperties_t*)(s9+0x628); r->Changed=1; r->Width=d; r->Height=t86; } // 0x0046a53e
        t87=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x601364,0x28); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x601354,0x186); h=&InventoryWinLayout[4]; h->Changed=1; h->X=b; h->Y=t87; } t88=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x601344,0x190); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x601334,0x154); r=(InitializeOverlayProperties_t*)(s9+0x648); r->Changed=1; r->Width=d; r->Height=t88; } // 0x0046a53e
        t89=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x601364,0x32); { b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x601354,0x226); h=&InventoryWinLayout[5]; h->Changed=1; h->X=b; h->Y=t89; } t90=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x601344,0x190); { d=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x601334,0x154); r=(InitializeOverlayProperties_t*)(s9+0x668); r->Changed=1; r->Width=d; r->Height=t90; } // 0x0046a53e
        InventoryWinLayout[1].Changed=1; InventoryWinLayout[1].Visible=0;
        InventoryWinLayout[2].Changed=1; InventoryWinLayout[2].Visible=0;
        InventoryWinLayout[3].Changed=1; InventoryWinLayout[3].Visible=0;
        InventoryWinLayout[4].Changed=1; InventoryWinLayout[4].Visible=0;
        InventoryWinLayout[5].Changed=1; InventoryWinLayout[5].Visible=0;
    }

    // ---- block 63: config back-half array W (base 0x99be8 +0x20; q0/q1 config keys 0x60131c/0x601328; q2=0x168 q3=0x1b8 immediate) ----
    {
        
        { int a=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_AltAdvWinY,0x2); int b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_AltAdvWinX,0x64); q=&AltAdvWinLayout[1]; q->Changed=1; q->X=b; q->Y=a; r=(InitializeOverlayProperties_t*)(s9+0xbe8); r->Changed=1; r->Width=0x168; r->Height=0x1b8; } // 0x0046a53e; 0x0060131c; 0x00601328
        { int a=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_AltAdvWinY,0x14); int b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_AltAdvWinX,0x96); q=&AltAdvWinLayout[2]; q->Changed=1; q->X=b; q->Y=a; r=(InitializeOverlayProperties_t*)(s9+0xc08); r->Changed=1; r->Width=0x168; r->Height=0x1b8; } // 0x0046a53e; 0x0060131c; 0x00601328
        { int a=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x601328,0x14); int b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x60131c,0xbe); q=&AltAdvWinLayout[3]; q->Changed=1; q->X=b; q->Y=a; r=(InitializeOverlayProperties_t*)(s9+0xc28); r->Changed=1; r->Width=0x168; r->Height=0x1b8; } // 0x0046a53e
        { int a=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x601328,0x32); int b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x60131c,0xf0); q=&AltAdvWinLayout[4]; q->Changed=1; q->X=b; q->Y=a; r=(InitializeOverlayProperties_t*)(s9+0xc48); r->Changed=1; r->Width=0x168; r->Height=0x1b8; } // 0x0046a53e
        { int a=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x601328,0xc8); int b=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x60131c,0x190); q=&AltAdvWinLayout[5]; q->Changed=1; q->X=b; q->Y=a; r=(InitializeOverlayProperties_t*)(s9+0xc68); r->Changed=1; r->Width=0x168; r->Height=0x1b8; } // 0x0046a53e
    }

    // ---- block 64: array W zero-burst (f10/f14 of 0x99be8..0x99c68) ----
    AltAdvWinLayout[1].Changed=1; AltAdvWinLayout[1].Visible=0;
    AltAdvWinLayout[2].Changed=1; AltAdvWinLayout[2].Visible=0;
    AltAdvWinLayout[3].Changed=1; AltAdvWinLayout[3].Visible=0;
    AltAdvWinLayout[4].Changed=1; AltAdvWinLayout[4].Visible=0;
    AltAdvWinLayout[5].Changed=1; AltAdvWinLayout[5].Visible=0;

    // ---- block 65: array U all-immediate structs (base 0x99ca8 +0x20; q0=0x64 q1=0xc8 q2=0x96 q3=0xf5 q4=0) ----
    {
        
        q=&FacePickerWinLayout[1]; q->Changed=1; q->X=0x64; q->Y=0xc8; r=(InitializeOverlayProperties_t*)(s9+0xca8); r->Changed=1; r->Width=0x96; r->Height=0xf5;
        q=&FacePickerWinLayout[2]; q->Changed=1; q->X=0x64; q->Y=0xc8; r=(InitializeOverlayProperties_t*)(s9+0xcc8); r->Changed=1; r->Width=0x96; r->Height=0xf5;
        q=&FacePickerWinLayout[3]; q->Changed=1; q->X=0x64; q->Y=0xc8; r=(InitializeOverlayProperties_t*)(s9+0xce8); r->Changed=1; r->Width=0x96; r->Height=0xf5;
        q=&FacePickerWinLayout[4]; q->Changed=1; q->X=0x64; q->Y=0xc8; r=(InitializeOverlayProperties_t*)(s9+0xd08); r->Changed=1; r->Width=0x96; r->Height=0xf5;
        q=&FacePickerWinLayout[5]; q->Changed=1; q->X=0x64; q->Y=0xc8; r=(InitializeOverlayProperties_t*)(s9+0xd28); r->Changed=1; r->Width=0x96; r->Height=0xf5;
    }

    // ---- block 66: array U zero-burst (f10/f14 of 0x99ca8..0x99d28) ----
    FacePickerWinLayout[1].Changed=1; FacePickerWinLayout[1].Visible=0;
    FacePickerWinLayout[2].Changed=1; FacePickerWinLayout[2].Visible=0;
    FacePickerWinLayout[3].Changed=1; FacePickerWinLayout[3].Visible=0;
    FacePickerWinLayout[4].Changed=1; FacePickerWinLayout[4].Visible=0;
    FacePickerWinLayout[5].Changed=1; FacePickerWinLayout[5].Visible=0;

    // ---- block 67: array V (base 0x99b28 +0x20; keys q1=0x601310 q0=0x601304 q3=0x6012f8 q2=0x6012ec; q1 def=0 for sec578 else 0xa) ----
    {
        
        t91=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_TrackWinY,0x0); t92=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)"TrackWinX",0x8c); q=&TrackWinLayout[1]; q->Changed=1; q->X=t92; q->Y=t91; t92=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_TrackWinH,0x144); t91=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601578,(char*)string_TrackWinW,0x78); r=(InitializeOverlayProperties_t*)(s9+0xb28); r->Changed=1; r->Width=t91; r->Height=t92;  // 0x0046a53e; 0x00601304; 0x006012ec; 0x006012f8; 0x00601310
        t93=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_TrackWinY,0xa); t94=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)"TrackWinX",0x8c); q=&TrackWinLayout[2]; q->Changed=1; q->X=t94; q->Y=t93; t94=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_TrackWinH,0x144); t93=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601418,(char*)string_TrackWinW,0x78); r=(InitializeOverlayProperties_t*)(s9+0xb48); r->Changed=1; r->Width=t93; r->Height=t94;  // 0x0046a53e; 0x00601304; 0x006012ec; 0x006012f8; 0x00601310
        t95=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x601310,0xa); t96=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,"TrackWinX",0x8c); q=&TrackWinLayout[3]; q->Changed=1; q->X=t96; q->Y=t95; t96=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x6012f8,0x144); t95=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x60140c,(char*)0x6012ec,0x78); r=(InitializeOverlayProperties_t*)(s9+0xb68); r->Changed=1; r->Width=t95; r->Height=t96; // 0x0046a53e; 0x00601304
        t97=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x601310,0xa); t98=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,"TrackWinX",0x8c); q=&TrackWinLayout[4]; q->Changed=1; q->X=t98; q->Y=t97; t98=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x6012f8,0x144); t97=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x601400,(char*)0x6012ec,0x78); r=(InitializeOverlayProperties_t*)(s9+0xb88); r->Changed=1; r->Width=t97; r->Height=t98; // 0x0046a53e; 0x00601304
        t99=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x601310,0xa); t100=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,"TrackWinX",0x8c); q=&TrackWinLayout[5]; q->Changed=1; q->X=t100; q->Y=t99; t100=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x6012f8,0x144); t99=((EQ_Overlay*)this)->GetPrivateProfileWindowValue((char*)0x6013f4,(char*)0x6012ec,0x78); r=(InitializeOverlayProperties_t*)(s9+0xba8); r->Changed=1; r->Width=t99; r->Height=t100; // 0x0046a53e; 0x00601304
    }

    // ---- block 68: array V zero-burst (f10/f14 of 0x99b28..0x99ba8) ----
    TrackWinLayout[1].Changed=1; TrackWinLayout[1].Visible=0;
    TrackWinLayout[2].Changed=1; TrackWinLayout[2].Visible=0;
    TrackWinLayout[3].Changed=1; TrackWinLayout[3].Visible=0;
    TrackWinLayout[4].Changed=1; TrackWinLayout[4].Visible=0;
    TrackWinLayout[5].Changed=1; TrackWinLayout[5].Visible=0;

    // ---- block 69: byte-packing ARGB color idiom (sec=EDI=0x6012dc; keys desc; store 0x99d48+) ----
    // color = (alpha<<24)|(red<<16)|(green<<8)|blue; red/green/blue -> buffer bytes, alpha in reg
    {
        char* sc = (char*)0x6012dc;
        
        unsigned char c1, c2, c3;
        unsigned char alpha;
        c1=(unsigned char)(((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6012cc,1)); c2=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6012bc,1); c3=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6012ac,1); alpha=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x60129c,2); PlayerWinColor=(((((alpha<<8)|c1)<<8)|c2)<<8)|c3; // 0x0046a53e
        c1=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601290,1); c2=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601280,1); c3=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601270,1); alpha=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601260,2); PartyWinColor=(((((alpha<<8)|c1)<<8)|c2)<<8)|c3; // 0x0046a53e
        c1=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601250,1); c2=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601240,1); c3=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601230,1); alpha=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601220,2); TargetWinColor=(((((alpha<<8)|c1)<<8)|c2)<<8)|c3; // 0x0046a53e
        c1=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601210,1); c2=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6011fc,1); c3=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6011e8,1); alpha=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6011d4,2); HotButtonWinColor=(((((alpha<<8)|c1)<<8)|c2)<<8)|c3; // 0x0046a53e
        c1=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6011c4,1); c2=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6011b4,1); c3=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6011a4,1); alpha=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601194,2); SpellsWinColor=(((((alpha<<8)|c1)<<8)|c2)<<8)|c3; // 0x0046a53e
        c1=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601188,1); c2=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601178,1); c3=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x60116c,1); alpha=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x60115c,2); ChatWinColor=(((((alpha<<8)|c1)<<8)|c2)<<8)|c3; // 0x0046a53e
        c1=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x60114c,1); c2=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x60113c,1); c3=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x60112c,1); alpha=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x60111c,2); AffectWinColor=(((((alpha<<8)|c1)<<8)|c2)<<8)|c3; // 0x0046a53e
        c1=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x60110c,1); c2=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6010f8,1); c3=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6010e8,1); alpha=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6010d4,3); ItemDataWinColor=(((((alpha<<8)|c1)<<8)|c2)<<8)|c3; // 0x0046a53e
        c1=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6010c4,1); c2=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6010b0,1); c3=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x6010a0,1); alpha=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x60108c,3); MainMenuWinColor=(((((alpha<<8)|c1)<<8)|c2)<<8)|c3; // 0x0046a53e
        c1=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x60107c,1); c2=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601068,1); c3=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601054,1); alpha=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601040,2); InventoryWinColor=(((((alpha<<8)|c1)<<8)|c2)<<8)|c3; // 0x0046a53e
        c1=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601034,1); c2=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601024,1); c3=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601014,1); alpha=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x601004,2); TrackWinColor=(((((alpha<<8)|c1)<<8)|c2)<<8)|c3; // 0x0046a53e
        c1=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x600ff4,1); c2=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x600fe4,1); unsigned char c4=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x600fd4,1); alpha=(unsigned char)((EQ_Overlay*)this)->GetPrivateProfileWindowValue(sc,(char*)0x600fc4,2); AltAdvWinColor=(((((alpha<<8)|c1)<<8)|c2)<<8)|c4; // 0x0046a53e
    }

    // ---- block 70: tail -- 0x99d94 = copy of 0x99d70 ----
    FacePickerWinColor = InventoryWinColor;
}

// the second names the binary folded onto identical code (compiler_generated.txt places them)
// 0x0046a056 -- the scalars' nothrow ctor: the same stores as the definer's InitializeOverlayProperties_t()
WindowPlacement::WindowPlacement() throw()   // 0x0046a056
{
    int zero = 0; int one = 1;
    X = zero; Y = zero; Width = one; Height = one;
    Visible = zero; Changed = one; IsMoving = zero; IsResizing = zero;
}
// 0x0043777e -- the arrays' empty dtor (the lone ret)
InitializeOverlayProperties_t::~InitializeOverlayProperties_t()
{
}
// 0x0043777e -- the scalars' empty dtor (the lone ret), ordinary as in the original: eqgame's ~EQ_Main 0x00470b56 calls it
// 20 times (was an inline body, a pick-any copy /OPT:ICF could not fold onto 0x0043777e)
WindowPlacement::~WindowPlacement()   // 0x0046a056
{
}
