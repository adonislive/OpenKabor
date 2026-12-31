namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member; throw() as the stand-in it replaces)
}

// 0x00470b56 EQ_Main::~EQ_Main (full dtor)

// (placement): the members are the EQ_Main ctor file's own classes (0x0046bf09), their empty
// dtors declared only -- the calls and the unwind name ??1WindowPlacement / ??1InitializeOverlayProperties_t, both placed at
// 0x0043777e
struct WindowPlacement { int X, Y, Width, Height, Changed, Visible, IsMoving, IsResizing; ~WindowPlacement() throw(); };   // 0x0046a056; 0x0043777e (the 20 windows)
struct InitializeOverlayProperties_t { int X, Y, Width, Height, Changed, Visible, IsMoving, IsResizing; ~InitializeOverlayProperties_t() throw(); };   // 0x0043777e (the 20 layout arrays)

#include "EQ_Overlay.h"
#include "TrackEntry.h"   // TrackList's element (EQ_Main.h)
class EQPlayer; class EQ_Item; class EQ_Container;

// Kept on purpose (EQ_Main pass, measured): this dtor keeps its own EQ_Main, with EQ_Main.h's fields and names.
// EQ_Main.h types the 20 windows and their 20 layout arrays as one InitializeOverlayProperties_t with no dtor; compiled
// against EQ_Main.h this dtor is 56 bytes instead of 690 (no member destroy calls, no EH states). The two member types
// above (WindowPlacement for the windows, InitializeOverlayProperties_t for the arrays) carry those calls; their dtors fold to
// 0x0043777e (dedefine.txt, compiler_generated.txt). The ctor 0x0046bf09 has its own label.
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
    virtual void ProcessButton(short, short);     // 0x00476f70 slot 0 (as EQ_Main.h)
    virtual void Activate();                      // 0x0048a91a slot 1
    virtual void Deactivate();                    // 0x00492f0b slot 2
    virtual ~EQ_Main();                           // 0x00470b56 slot 3: scalar deleting dtor 0x00470b3a (compiler_generated.txt)
    virtual void DefineImages();                  // 0x00485ba1 slot 4
};

// 0x00470b3a = ??_GEQ_Main@@UAEPAXI@Z, this file's compiler-generated scalar deleting dtor (compiler_generated.txt)
// 0x00470b56 EQ_Main::~EQ_Main (full dtor)
EQ_Main::~EQ_Main()
{
    ((EQ_Overlay*)this)->DelButtons(); // 0x0046a4a6
}
