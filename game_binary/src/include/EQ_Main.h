// EQ_Main.h -- shared class header.
// The old-UI main screen: `new 0x99d98` + ctor 0x0046bf09 (InitOverlays 0x00544b75), pointer in 0x007f9574.
// Base EQ_Overlay. Vtable 0x005e7938 (5 slots; names from the Mac's __ZTV7EQ_Main: ProcessButton, Activate,
// Deactivate, dtor, DefineImages). Members: every folder function (all typed calls carry this object). Names: the
// labels, except the Activate override (C++ needs the base's name). Signatures: the definers' (local struct
// pointers as void*); ProcessButton (short, short) is the base's and the Mac's (definer: int first parameter).
// Fields from our code. A screen manager more than one window: CurrentScreen is the first
// index of the three [15][600] slot tables (ScreenRects, RectUnderCursor, RectDirty), and a button's id is its slot.
// Fields marked "unknown" have no reader in our code (only the ctor's store, or clears), so our code gives them no meaning.
#ifndef EQ_MAIN_H
#define EQ_MAIN_H

class EQ_Container;
class EQ_Equipment;
class EQ_Item;
class EQPlayer;
#include "EQ_Overlay.h"
#include "TrackEntry.h"

// One window's placement: the ctor reads <Win>X / Y / W / H from eqclient.ini sections Windows640 .. Windows1600.
// 0x20 bytes. The ctor 0x0046a056 and dtor 0x0043777e are declared where EQ_Main's ctor / dtor define them.
struct InitializeOverlayProperties_t {
    int X;          // +0x00  ini <Win>X
    int Y;          // +0x04  ini <Win>Y
    int Width;      // +0x08  ini <Win>W
    int Height;     // +0x0C  ini <Win>H
    int Changed;    // +0x10  set 1 with every position / size store; no reader found
    int Visible;    // +0x14  tested before drawing; ProcessEscape closes AltAdvWin with it
    int IsMoving;   // +0x18  HandleMousePositionForUIElements: move branch
    int IsResizing; // +0x1C  HandleMousePositionForUIElements: resize branch
};

class EQ_Main : public EQ_Overlay {   // vtable 0x005e7938
public:
    EQ_Main();                                                        // 0x0046bf09
    virtual void ProcessButton(short, short);                         // 0x00476f70 slot 0 (label ProcessButton)
    virtual void Activate();                                          // 0x0048a91a slot 1 (label EQ_Main_draw; the base's Activate)
    virtual void Deactivate();                                        // 0x00492f0b slot 2
    virtual ~EQ_Main();                                               // 0x00470b56 slot 3: scalar deleting dtor 0x00470b3a
    virtual void DefineImages();                                      // 0x00485ba1 slot 4, new in EQ_Main (Mac's and PPC's name; ours: InitializeOverlayElements)
    void drawTracking();                                              // 0x004530c9 the tracking list (Mac EQ_Main::drawTracking)
    void drawFacePicker();                                            // 0x0045342f
    void DrawArrowPair(int, int);                                     // 0x00453856
    void cacheAltAdvance();                                           // 0x00453976
    char WordWrap(char*, char*, int, int, int*);                      // 0x00453dd4 (Mac's and PPC's name; ours: CopyTextSegment)
    void drawAltAdvance();                                            // 0x00453e94
    void draw();                                                      // 0x00454aa1 (Mac's and PPC's name; ours: draw_UI_Systems)
    char* truncateTextToWidth(const char*, short, short);              // 0x00470e08 cuts the text to a pixel width, into TruncatedText
    void cancelTrade();                                               // 0x00470ee3
    void doTrade();                                                   // 0x004710bb
    int CalcOffense();                                                // 0x00471236
    int CalcDefense();                                                // 0x004712bc
    void drawMemVial();                                               // 0x004712ef (Mac's and PPC's name; ours: UpdateSpellMemorizationProgress)
    void drawLearnVial();                                             // 0x00471517
    void Btn_Merc_Buy_Sell();                                         // 0x00471660
    void ProcessButton(int, int);                                     // 0x00471a6a
    void SubmitBugOrFeedback();                                       // 0x0047db3f
    int MoveItem(int, int, int, int);                                 // 0x0047db86
    void BuyItem(int);                                                // 0x0047df45 (int: Mac, PPC)
    int SellItem(int*, short);                                        // 0x0047e0af (short: Mac, PPC)
    void UpdateScrollbarPosition(short);                              // 0x0047e235 (short: Mac's and PPC's MoveSlider)
    void UpdateScrollbarPosition(short, short);                       // 0x0047e338 (short, short: Mac's and PPC's MoveSliderGm)
    void HandleMousePositionForUIElements(short, short);              // 0x0047e450
    void MouseMove(short, short);                                       // 0x0047e745
    void bbMouseMove(short, short);                                     // 0x0047e909
    void doLearn();                                                   // 0x0047ea1f
    void MouseMoveGm(short, short);                                     // 0x0047ee7c
    void MouseMoveMe(short, short);                                     // 0x0047ef09 (Mac's and PPC's name; ours: MouseMoveMe_ModelScrollPosition)
    void DoMerchant(unsigned char);                                   // 0x0047ef9f (unsigned char: Mac, PPC)
    void ClearItems();                                                // 0x0047f0bb
    void ReleaseMerchant();                                           // 0x0047f11d
    void ClearLoot();                                                 // 0x0047f279
    void ReleaseLoot();                                               // 0x0047f2bd
    void DoLoot(unsigned char, int, int, int, int);                   // 0x0047f42b (unsigned char: Mac, PPC)
    void doCharIconAnim();                                            // 0x0047f6ee (Mac's and PPC's name; ours: RenderClassAnimationVial)
    void ExecuteCmd_sit();                                            // 0x0048002c sits and opens screen 5 (ExecuteCmd 0x0054050c, do_book 0x004fcfa6, doHotButton 0x00495861, doCharIconAnim 0x0047f6ee)
    void drawSkills();                                                // 0x004800f5 (Mac's and PPC's name; ours: RenderSpellbookPage)
    void drawSkillsGm();                                              // 0x00480e35
    void drawSkillsMe();                                              // 0x00481dbd (Mac's and PPC's name; ours: RenderSpellGemIcons)
    void drawPolys();                                                 // 0x004829db
    void drawVials();                                                 // 0x0048366d
    void doAltLevelGuage(unsigned int);                               // 0x00484a3c (Mac's and PPC's name; ours: DrawExperienceBar1)
    void doLevelGuage(unsigned int);                                  // 0x00484c35 (Mac's and PPC's name; ours: DrawExperienceBar)
    void displayUserText();                                           // 0x00484eee (Mac's and PPC's name; ours: DrawPlayerInfoText)
    void DoTrackSort();                                               // 0x004851bb
    void DoTrackFilter();                                             // 0x00485464
    void DoDrinkEatPoison(EQ_Equipment*, EQ_Item*, short);                    // 0x00485653 (Mac's and PPC's name; ours: DoDrinkEatPoison_or_Consume)
    void drawRectangle(int*);                                         // 0x00485a97
    void load(int, int);                                              // 0x00485b81 (PPC's name; ours: InitializeEQOverlay)
    void DisplayAutoHelpText(short, short, char*, int);               // 0x004891d5
    void ShowPopupItemName(EQ_Item*, int, int);                       // 0x00489397 shows the item's Name (PPC's name; ours: DisplayPopupItemName)
    void ShowAltPopupNames();                                         // 0x004893f9
    void AutoHelp();                                                  // 0x0048977a
    void SetSpellPageButtons(int);                                    // 0x0048a21d (Mac's and PPC's name; ours: DoHotButton_configureSpellbookHotButtonRects)
    int CanTransact();                                                // 0x004930b5
    void loadManual();                                                // 0x0049313f
    void drawHotButton(int);                                          // 0x004932bf (Mac's and PPC's name; ours: drawHotButton_AA)
    void drawBBtext();                                                // 0x00494c23 (Mac's and PPC's name; ours: RenderTextWithWordWrap)
    void ClearHouseBank();                                            // 0x00494e20
    void ProcessEscape();                                             // 0x00494ed4
    void doHotButtonRightClick(short);                                // 0x00495404
    void doHotButton(short, int);                                     // 0x00495861
    void DoAltAdvTrain();                                             // 0x0049619c
    void DoAltAdvHotkey();                                            // 0x00496247
    void DoAltAdvExpPercent(int);                                     // 0x004962c9
    void ShowAltAbility(int);                                         // 0x004963cb

    // --- scalar UI state, house bank, bulletin board ---
    int   Unknown080;                       // +0x00080  unknown: ctor 0; no other access
    EQPlayer* InspectTarget;                // +0x00084  renderDoll draws it while InspectActive; RealRender_World closes inspect when it dies or is > 20 away
    int   Unknown088;                       // +0x00088  unknown: Deactivate clears it; no reader
    int   MerchantCloseSent;                // +0x0008C  ClearItems sends 0x4037 once; ReleaseMerchant 1, DoMerchant 0
    int   LootCloseSent;                    // +0x00090  ClearLoot sends 0x404f once; ReleaseLoot 1, DoLoot 0
    int   Unknown094;                       // +0x00094  unknown: ctor 0; no other access
    int   Unknown098;                       // +0x00098  unknown: ctor 0; no other access
    int   MerchantReady;                    // +0x0009C  DoMerchant 1; BuyItem / SellItem test and clear it until the reply
    int   LootReady;                        // +0x000A0  DoLoot 1; ClearLoot / ReleaseLoot 0
    int   IsFeedbackReport;                 // +0x000A4  CEverQuest::reportBug 0x00545dec stores it; EQ_Main::SubmitBugOrFeedback 0x0047db3f sends 0x40B3 if 0, 0x413C otherwise
    int   Unknown0A8;                       // +0x000A8  unknown: Activate writes it; no reader
    int   Unknown0AC;                       // +0x000AC  unknown: Activate writes it; no reader
    short BoardTopIndex;                    // +0x000B0  bbMouseMove: scrollbar position into the post list, clamped to BoardEntryCount - 1
    short BoardEntryCount;                  // +0x000B2  bbMouseMove: the number of posts
    char  BoardIsReply;                     // +0x000B4  set when Reply opens the compose screen; blocks the subject field
    char  Unknown0B5;                       // +0x000B5  unknown: no access found
    short DefaultLanguage;                  // +0x000B6  ctor: ini [Defaults] DefaultLanguage; the compose button cycles it up to LanguageCount
    short LanguageCount;                    // +0x000B8  Activate screen 0xb stores the number of known languages
    short BoardSelectedIndex;               // +0x000BA  HandleWorldMessage reads BoardEntries[this]; bbMouseMove resets it
    char  BoardEditingSubject;              // +0x000BC  compose buttons 4 / 5 set 1 / 0; ProcessChat types into BoardSubject while set
    char  BoardBodyLines;                   // +0x000BD  drawBBtext 0x00494c23 stores BoardBody's line count; ProcessChat 0x00547966 refuses more text at 0xa
    char  BoardRequestPending;              // +0x000BE  set before sending 0x4108 / 0x4109; HandleWorldMessage clears it; blocks input and Escape
    char  HouseBankOpen;                    // +0x000BF  bank slots read HouseBankItems instead of EQ_PC while set; ProcessEscape then calls ClearHouseBank
    short UpdatedItemId;                    // +0x000C0  packet 0x4115: the item id searched for in the inventory
    short UpdatedItemValue;                 // +0x000C2  packet 0x4115: stored into the item at +0x11C
    EQ_Item* HouseBankItems[8];             // +0x000C4  ClearHouseBank deletes and zeroes 8; ProcessButton reads [action - 0xAA]
    int   HouseBankMoney[4];                // +0x000E4  ClearHouseBank memset 16; ProcessButton adds coin amounts
    int   BoardEntries[20];                 // +0x000F4  bbMouseMove fills 20 from the post list
    char  BoardSubject[30];                 // +0x00144  ProcessChat appends; Reply copies the post's subject
    char  BoardBody[0x400];                 // +0x00162  ProcessChat stops at strlen >= 0x3ff; Reply stores "type message here"
    char  TruncatedText[0x100];             // +0x00562  truncateTextToWidth's result: the text cut to the width, which it returns
    char  Unknown662[0x700];                // +0x00662  unknown: no access found (it may belong to BoardBody: the gap ends here)
    short Unknown0D62;                      // +0x00D62  unknown: ctor 0; no other access
    short Unknown0D64;                      // +0x00D64  unknown: ctor -1; no other access
    short BoardCategory;                    // +0x00D66  ctor 0xb; packet 0x4108 sends it - 9; 9 is GM only
    short BoardSortColumn;                  // +0x00D68  ProcessButton stores the column button and calls doSort 0x0054e5de
    char  BoardPostIsMine;                  // +0x00D6A  1 when the post's author is the player; gates delete
    char  Unknown0D6B;                      // +0x00D6B  unknown: no access found
    int   Unknown0D6C;                      // +0x00D6C  unknown: ctor -1; no other access
    int   Unknown0D70;                      // +0x00D70  unknown: ctor 0; no other access
    int   Unknown0D74[40];                  // +0x00D74  unknown: the ctor zeroes 0x28 ints; no other access
    int   Unknown0E14;                      // +0x00E14  unknown: ctor 0; no other access
    int   SpellGemState[8];                 // +0x00E18  msg_launchspell_info stores 4 at [spellSlot]; ProcessButton reads [actionCode - 0xD4]
    int   SpellGemRecastReady[8];           // +0x00E38  DoPassageOfTime: 1 once the gem's recast and fizzle timers have run out, 0 while they run; its gem loop casts only when set; ProcessButton / doHotButton / do_cast clear it with SpellGemState
    short CastingGem;                       // +0x00E58  msg_launchspell_info stores spellSlot, -1 when done; DoPassageOfTime
    char  Unknown0E5A[2];                   // +0x00E5A  unknown: no access found
    int   Unknown0E5C;                      // +0x00E5C  unknown: DoPassageOfTime redraws once, then sets 1; ctor 1; nothing clears it, so its meaning is not shown
    char  Unknown0E60[4];                   // +0x00E60  unknown: no access found
    int   NeedsRedraw;                      // +0x00E64  198 stores of 1 after a visible change; no reader found
    short HoveredElementId;                 // +0x00E68  AutoHelp stores the hovered element
    short Unknown0E6A;                      // +0x00E6A  unknown: ctor -1; no other access
    short Unknown0E6C;                      // +0x00E6C  unknown: ctor -1; no other access
    short HelpHoverFrames;                  // +0x00E6E  the world loop adds 1; AutoHelp waits for >= 3; ProcessButton resets it
    char  Unknown0E70[0xC];                 // +0x00E70  unknown: no access found
    char  PlayerWinBlink;                   // +0x00E7C  drawVials toggles it each draw while the player flashes; picks the PlayerWin frame
    char  Unknown0E7D[3];                   // +0x00E7D  unknown: no access found
    int   SelectedSpellbookSlot;            // +0x00E80  ProcessButton stores action + page * 10 - 0x2b; -1 none
    int   Unknown0E84;                      // +0x00E84  unknown: ctor 0; no other access
    char  CurrentScreen;                    // +0x00E88  the screen shown (0..12); first index of the [15][600] tables; signed (movsx)
    char  PreviousScreen;                   // +0x00E89  saved before a change and restored: DoMerchant, ReleaseMerchant, cancelTrade
    char  ReturnScreen;                     // +0x00E8A  saved before the character and report screens; restored on leaving them
    char  Unknown0E8B;                      // +0x00E8B  unknown: no access found
    int   Meditating;                       // +0x00E8C  button 0x37 Meditation Toggle; spell memorizing speeds up while set
    short CursorObject;                     // +0x00E90  0 none, 1 an item, spell id + 0x3E8 for a held spell; blocks casting
    short SpellbookSlotIndex;               // +0x00E92  page * 10 + action - 0x2b; indexes EQ_PC SpellBook
    short LearnCountdown;                   // +0x00E94  drawLearnVial counts it down from 0x5c; 0 sends 0x4182
    short MemorizeCountdown;                // +0x00E96  drawMemVial 0x004712ef counts it down from 0x5c
    short MemorizingSpellId;                // +0x00E98  the spell being memorized; -1 none
    short LearningSpellId;                  // +0x00E9A  drawLearnVial: the spell being scribed (from the scroll's SpellIdEx); -1 none
    short SelectedSkillIndex;               // +0x00E9C  doLearn's slot; indexes GmTeachableSkills
    short SelectedSkillBlink;               // +0x00E9E  drawSkillsGm: a counter that picks the flash image
    char  InspectActive;                    // +0x00EA0  inspecting InspectTarget: renderDoll and RealRender_World test it; inventory slots read-only
    unsigned char MenuSubPage;              // +0x00EA1  the keyboard list's page; keymap rows are this * 9 + row; ProcessEscape steps back with it
    char  Unknown0EA2[2];                   // +0x00EA2  unknown: no access found
    EQ_Container* WorldContainer;           // +0x00EA4  msg_chest_lock news it; EQ_Bag::Deactivate deletes it
    int   WorldContainerId;                 // +0x00EA8  msg_chest_lock stores the id; RealRender_World looks it up; sent back in 0x40d7
    float PriceRate;                        // +0x00EAC  ValueBuy / ValueSBuy / CostToTrain argument; from the merchant and guildmaster packets
    // --- the inspect packet: 0x6D0 bytes from +0xEB0, memcpy-ed whole by CInspectWnd::Activate ---
    short Unknown0EB0;                      // +0x00EB0  unknown: only the start of the inspect packet copy
    short InspectSpawnId;                   // +0x00EB2  compared with the player's SpawnId in ProcessChat
    char  InspectItemNames[22][0x40];       // +0x00EB4  ctor loop of 0x16, stride 0x40
    short InspectItemIcons[22];             // +0x01434  the ctor sets -1 in the same loop
    char  InspectText[0x100];               // +0x01460  ctor strcpy
    char  InspectTitle[0x20];               // +0x01560  displayUserText 0x00484eee draws it above the guild line (the word title is Mac's)
    // --- the manual ---
    int   ManualLineCount;                  // +0x01580  loadManual
    int   ManualTopLine;                    // +0x01584  loadManual 0; ExecuteCmd adds to it
    char  ManualLines[1500][0x80];          // +0x01588  loadManual writes line * 0x80 (1500: the room to ManualFileText)
    char  ManualFileText[0x2EE00];          // +0x30388  loadManual: fread 0x2edff and a terminator
    // --- guildmaster, party, lists, tracking, trade ---
    unsigned char GuildmasterSkills[100];   // +0x5F188  msg_req_guildmaster loop; doLearn reads [slot]
    unsigned char GuildmasterLanguages[32]; // +0x5F1EC  doLearn reads [slot - 100] past slot 99
    int   DrawnTarget;                      // +0x5F20C  drawVials compares it with the target and marks the target bar dirty
    char  PartyNames[5][30];                // +0x5F210  ctor loop 5, stride 0x1e; drawVials
    char  Unknown5F2A6[2];                  // +0x5F2A6  unknown: no access found
    int   PartyIds[5];                      // +0x5F2A8  the same ctor loop, stride 4
    int   MenuPanelRedraw;                  // +0x5F2BC  draw 0x00454aa1 sets it on a full redraw, a dirty menu rect or the track list
    int   Unknown5F2C0;                     // +0x5F2C0  unknown: ctor 0; no other access
    int   List0ScrollDragging;              // +0x5F2C4  bbMouseMove and the skills list act only while set
    int   GmTeachableScrollDragging;        // +0x5F2C8  MouseMoveGm
    int   GmKnownScrollDragging;            // +0x5F2CC  MouseMoveMe 0x0047ef09
    int   TrackScrollDragging;              // +0x5F2D0  action 0x6c; MouseMove acts on the track list while set
    short LastButtonId;                     // +0x5F2D4  ProcessButton stores bid
    short LastActionCode;                   // +0x5F2D6  ProcessButton stores actionCode
    short PressedAction;                    // +0x5F2D8  ProcessButton stores actionCode; reads pick the pressed image
    short ReleasedAction;                   // +0x5F2DA  LMouseUp and ProcessMouseEvent copy PressedAction here on release
    int   SocialEditOpen;                   // +0x5F2DC  right click on a macro button opens it for editing; ProcessChat types into it
    int   Unknown5F2E0;                     // +0x5F2E0  unknown: cleared with SocialEditOpen; no non-zero store found
    int   Unknown5F2E4;                     // +0x5F2E4  unknown: Activate writes it; no reader
    int   CombatSkillCount;                 // +0x5F2E8  Activate screen 2 stores the list count
    int   SkillListCount;                   // +0x5F2EC  Activate screen 1 stores the list count; UpdateScrollbarPosition
    int   GmTeachableCount;                 // +0x5F2F0  drawSkillsGm; "Skill which can be taught"
    int   GmKnownCount;                     // +0x5F2F4  Activate screen 6; "Skill possessed and proficiency"
    short SkillListTop;                     // +0x5F2F8  first visible row
    short SkillListDrawnTop;                // +0x5F2FA  redraw when it differs from SkillListTop
    short GmTeachableTop;                   // +0x5F2FC  first visible row
    short GmTeachableDrawnTop;              // +0x5F2FE
    short GmKnownTop;                       // +0x5F300  first visible row
    short GmKnownDrawnTop;                  // +0x5F302
    int   PickingCombatSkill;               // +0x5F304  ProcessButton: the next list click stores into g_0x007d0264[PickSlot]
    int   PickingAbilitySkill;              // +0x5F308  ProcessButton: the next list click stores into g_0x007d026c[PickSlot]
    int   LootOpen;                         // +0x5F30C  ReleaseLoot tests and clears it; the DoLoot path
    int   MerchantOpen;                     // +0x5F310  DoMerchant 1, ReleaseMerchant 0
    int   TradeOpen;                        // +0x5F314  cancelTrade / doTrade clear it
    int   BankOpen;                         // +0x5F318  ClearHouseBank clears it
    int   TradeAcceptedSelf;                // +0x5F31C  LMouseUp returns while set; cleared when coin is dropped
    int   TradeAcceptedOther;               // +0x5F320  cleared with TradeAcceptedSelf
    int   TrackSelectionOpen;               // +0x5F324  AutoHelp "Available tracking target"; ProcessEscape clears the list and leaves
    TrackEntry TrackList[1000];             // +0x5F328  UseSkill fills it; DoTrackSort
    TrackEntry TrackSwap;                   // +0x631A8  DoTrackSort's swap buffer
    int   TrackRows[20];                    // +0x631B8  ProcessButton reads [action - 0x52] (buttons 0x52..0x65); DoTrackFilter
    int   TrackSelectedIndex;               // +0x63208  ProcessButton: TrackRows[action - 0x52]; indexes TrackList
    int   TrackCount;                       // +0x6320C  UseSkill stores it; MouseMove
    int   TrackTopIndex;                    // +0x63210  MouseMove
    char  Unknown63214[4];                  // +0x63214  unknown: no access found
    int   Unknown63218;                     // +0x63218  unknown: cancelTrade / doTrade clear it; no reader
    EQ_Item* TradeTargetItems[8];           // +0x6321C  actions 0x12c..0x133 "Trade target item slot"; msg_trade_ieq
    EQ_Item* TradeMyItems[8];               // +0x6323C  actions 0x136..0x13d "My trade item slot"; MoveItem slots 3000..3007
    int   TradeMyMoney[4];                  // +0x6325C  LMouseUp adds the cursor coin; actions 0x13e..0x141
    int   TradeTargetMoney[4];              // +0x6326C  draw 0x00454aa1 pushes it; zeroed with TradeMyMoney
    short Unknown6327C;                     // +0x6327C  unknown: drawLearnVial 0, Deactivate; no reader that shows a meaning
    short Unknown6327E;                     // +0x6327E  unknown: Deactivate 0x00492f0b, drawMemVial 0x004712ef; no reader that shows a meaning
    short LearnSlot;                        // +0x63280  drawLearnVial sends it as the packet slot; -1 none
    short MemorizeSlot;                     // +0x63282  drawMemVial 0x004712ef; -1 none
    int   SpellbookOpenTime;                // +0x63284  the timer when the book opens, 0 on close; the book animation
    short Unknown63288;                     // +0x63288  unknown: doCharIconAnim 0x0047f6ee only; no meaning shown
    short Unknown6328A;                     // +0x6328A  unknown: doCharIconAnim 0x0047f6ee only; no meaning shown
    int   SpellbookTurnForward;             // +0x6328C  1 on page forward, 0 on page back
    short SpellbookPage;                    // +0x63290  page forward / back, limit 0x18
    char  Unknown63292[2];                  // +0x63292  unknown: no access found
    int   SpellbookTurnTime;                // +0x63294  the timer at a page turn; turning is blocked while set
    short PickSlot;                         // +0x63298  actionCode - 0xf0 or - 0xf8; indexes g_0x007d026c / g_0x007d0264
    short DrawnHpBar;                       // +0x6329A  drawVials bar value; marks its rect dirty on change
    short DrawnManaBar;                     // +0x6329C  drawVials bar value
    short DrawnStaminaBar;                  // +0x6329E  drawVials bar value
    short DrawnTargetHpBar;                 // +0x632A0  drawVials; reset when the target changes
    short DrawnPartyBars[5];                // +0x632A2  drawVials, one per group member
    short DrawnPartyHp[5];                  // +0x632AC  drawVials: raw HP, detects death / revive
    char  Unknown632B6[2];                  // +0x632B6  unknown: no access found
    int   ClassAnimStartTime;               // +0x632B8  doCharIconAnim 0x0047f6ee: the timer it measures elapsed time from
    int   Unknown632BC;                     // +0x632BC  unknown: doCharIconAnim 0x0047f6ee only; no meaning shown
    short Unknown632C0;                     // +0x632C0  unknown: ctor -1; no other access
    char  ItemListPage;                     // +0x632C2  action + this * 2 - 0x113; DoMerchant / DoLoot 0; ProcessButton +/- 1
    char  Unknown632C3;                     // +0x632C3  unknown: no access found
    short DrawnMemorizedSpells[8];          // +0x632C4  draw 0x00454aa1 compares it with EQ_PC MemorizedSpell[i] to redraw a gem
    char  Unknown632D4;                     // +0x632D4  unknown: ctor 0; no other access
    char  Unknown632D5[3];                  // +0x632D5  unknown: no access found
    int*  SpellSlotRects[10];               // +0x632D8  Activate screen 5: the rects of buttons 0x2b..0x34, a page's 10 spell slots
    int*  ScrollThumbRects[4];              // +0x63300  [0] list / board, [1] button 0x15, [2] button 0x16, [3] track
    EQ_Item* ItemList[30];                  // +0x63310  DoMerchant / DoLoot: a loop of 0x1e deletes and zeroes it
    EQ_Item** SelectedItem;                 // +0x63388  ProcessButton: &ItemList[i]; BuyItem dereferences it
    short AltAdvList[3][17][2];             // +0x6338C  cacheAltAdvance: {id, cost}, rows biased by 0x191; ctor memset 0xcc
    char  AltAdvText[8][0x100];             // +0x63458  cacheAltAdvance 0x00453976 fills it through WordWrap 0x00453dd4; the ctor 0x0046bf09 clears its 0x800 bytes
    char  AltAdvTitle[0x50];                // +0x63C58  cacheAltAdvance strcpy
    short AltAdvSelected;                   // +0x63CA8  ctor -1; ShowAltAbility
    short AltAdvTab;                        // +0x63CAA  ctor 0x191; the row of AltAdvList
    short AltAdvExpPercent;                 // +0x63CAC  stores AlternateAdvancementShareOfExpPercent
    char  Unknown63CAE[2];                  // +0x63CAE  unknown: no access found
    int   AltAdvPointsSpent;                // +0x63CB0  cacheAltAdvance sums it; drawAltAdvance prints it
    char  AltAdvTrainDisabled;              // +0x63CB4  cacheAltAdvance; drawAltAdvance greys button 0x194
    char  AltAdvHotkeyEnabled;              // +0x63CB5  cacheAltAdvance; drawAltAdvance button 0x195
    char  Unknown63CB6[0x32];               // +0x63CB6  unknown: no access found
    int   FacePickerOptions;                // +0x63CE8  drawFacePicker's bit tests choose the rows shown; ExecuteCmd sets it
    short SelectedItemIndex;                // +0x63CEC  BuyItem's packet merchant slot; -1 none
    short SkillList[100];                   // +0x63CEE  Activate fills it on screens 1, 2 and 0xb; ProcessButton reads [action - 0x145]
    short GmKnownSkills[100];               // +0x63DB6  Activate screen 6 fills it from HasSkill and the languages
    short GmTeachableSkills[100];           // +0x63E7E  doLearn reads [SelectedSkillIndex]
    short LootSlots[30];                    // +0x63F46  DoLoot memset(-1, 60) and a loop of 0x1e
    char  Unknown63F82[2];                  // +0x63F82  unknown: no access found
    int   Unknown63F84;                     // +0x63F84  unknown: ctor 1, Activate stores it; no reader
    int   MouseIsDown;                      // +0x63F88  LMouseDown 1, LMouseUp / ProcessMouseEvent 0; ProcessButton press handling
    int   Unknown63F8C;                     // +0x63F8C  unknown: ctor 1; no other access
    int   Unknown63F90;                     // +0x63F90  unknown: ReportSuccessfulHit sets 1 when meditation is interrupted; no reader
    char  ItemBlink;                        // +0x63F94  draw 0x00454aa1 toggles it to flash the selected item slot
    char  Unknown63F95[3];                  // +0x63F95  unknown: no access found
    int   TradeInputEnabled;                // +0x63F98  msg_begin_trade 1; cleared when a trade change is sent; ProcessButton waits on it
    // --- the slot tables: [screen][slot] ---
    int   ScreenRects[15][600][4];          // +0x63F9C  each slot's rect (left, top, right, bottom); ctor loop 15 x 0x258 x 0x10
    int   RectUnderCursor[15][600];         // +0x8721C  EQ_DragItem::CalcRedraw sets it for slots the cursor overlaps
    int   RectDirty[15][600];               // +0x8FEBC  set when a slot's value changes, cleared after the draw
    // --- menu, keymap and drawn-value state ---
    int   Unknown98B5C;                     // +0x98B5C  unknown: ctor 0; no other access
    int   SkillsSubScreen;                  // +0x98B60  buttons 0x1e Toggle skills / 0x1f Toggle stats
    int   Unknown98B64[4];                  // +0x98B64  unknown: set and cleared with DetailedInventoryOpen; no reader
    int   DetailedInventoryOpen;            // +0x98B74  right click on 0x20 / 0x38 toggles it; Activate adds slots 1..0x15 while set
    int   ShowCharacterDoll;                // +0x98B78  RealRender_World calls renderDoll while set; Activate sets it on screen 4
    unsigned char MenuPage;                 // +0x98B7C  the options overlay: 0 closed, 1 Options, 2 Game, 3 Display, 4 Mouse, 5 Keyboard
    unsigned char KeymapEditIndex;          // +0x98B7D  ProcessButton page * 9 + row; SetKeymapKeystroke
    char  Unknown98B7E[2];                  // +0x98B7E  unknown: no access found
    int   KeymapEditAlternate;              // +0x98B80  0 the primary key table, 1 the alternate; SetKeymapKeystroke
    short Unknown98B84;                     // +0x98B84  unknown: ProcessChat 0x00547966 / ProcessKeyDown 0x00525b04 treat it as text input in use; CEverQuest::TypingMode 0x0054042d takes its address; no one meaning shown
    short Unknown98B86;                     // +0x98B86  unknown: the ctor and EQ_3DView::MouseUp store -1; no reader
    char  Unknown98B88;                     // +0x98B88  unknown: Activate ors 0xff into it; no reader
    char  Unknown98B89;                     // +0x98B89  unknown: no access found
    short Unknown98B8A[6][2];               // +0x98B8A  unknown: ctor loop of 6 (word 0 = -1, word 1 = 0); no reader
    unsigned char DrawnLevel;               // +0x98BA2  draw 0x00454aa1 change-detection cache of the level (EQ_Character::Level is unsigned char)
    char  Unknown98BA3;                     // +0x98BA3  unknown: no access found
    short DrawnCurrentHp;                   // +0x98BA4  the drawn Cur_HP
    short DrawnMaxHp;                       // +0x98BA6  the drawn Max_HP
    short DrawnDefense;                     // +0x98BA8  the drawn CalcDefense
    short Unknown98BAA;                     // +0x98BAA  unknown: a change-detection cache slot with no access found
    short DrawnOffense;                     // +0x98BAC  the drawn CalcOffense
    short Unknown98BAE;                     // +0x98BAE  unknown: a change-detection cache slot with no access found
    short DrawnStr;                         // +0x98BB0
    short DrawnSta;                         // +0x98BB2
    short DrawnAgi;                         // +0x98BB4
    short DrawnDex;                         // +0x98BB6
    short DrawnInt;                         // +0x98BB8
    short DrawnCha;                         // +0x98BBA
    short DrawnWis;                         // +0x98BBC
    char  DrawnSavePoison;                  // +0x98BBE
    char  DrawnSaveMagic;                   // +0x98BBF
    char  DrawnSaveDisease;                 // +0x98BC0
    char  DrawnSaveFire;                    // +0x98BC1
    char  DrawnSaveCold;                    // +0x98BC2
    char  Unknown98BC3;                     // +0x98BC3  unknown: no access found
    short DrawnEncumbrance;                 // +0x98BC4  the drawn cur_encumbrance
    short DrawnStrThunk;                    // +0x98BC6  the drawn value of the function at 0x004bb8e3 (a Str thunk per the definer)
    // --- the 20 windows: ini <Win>X / Y / W / H; [0] of each layout has no ini key, [1..5] = Windows640 .. Windows1600 ---
    InitializeOverlayProperties_t PlayerWin;              // +0x98BC8
    InitializeOverlayProperties_t PartyWin;               // +0x98BE8
    InitializeOverlayProperties_t TargetWin;              // +0x98C08
    InitializeOverlayProperties_t SpellsWin;              // +0x98C28
    InitializeOverlayProperties_t HotButtonWin;           // +0x98C48
    InitializeOverlayProperties_t ChatWin;                // +0x98C68  EQ_TextIO draws in it
    InitializeOverlayProperties_t UnknownWin6;            // +0x98C88  unknown: the ctor's only; no ini key, no reader
    InitializeOverlayProperties_t UnknownWin7;            // +0x98CA8  unknown: the ctor's only
    InitializeOverlayProperties_t UnknownWin8;            // +0x98CC8  unknown: the ctor's only
    InitializeOverlayProperties_t AffectWin;              // +0x98CE8  EQ_3DView::DisplaySpells
    InitializeOverlayProperties_t InventoryWin;           // +0x98D08
    InitializeOverlayProperties_t UnknownWin11;           // +0x98D28  unknown: the ctor's only
    InitializeOverlayProperties_t UnknownWin12;           // +0x98D48  unknown: the ctor's only
    InitializeOverlayProperties_t UnknownWin13;           // +0x98D68  unknown: the ctor's only
    InitializeOverlayProperties_t UnknownWin14;           // +0x98D88  unknown: the ctor's only
    InitializeOverlayProperties_t ItemDataWin;            // +0x98DA8  EQ_ItemData::draw
    InitializeOverlayProperties_t MainMenuWin;            // +0x98DC8
    InitializeOverlayProperties_t TrackWin;               // +0x98DE8  MouseMove
    InitializeOverlayProperties_t AltAdvWin;              // +0x98E08  drawAltAdvance
    InitializeOverlayProperties_t FacePickerWin;          // +0x98E28  drawFacePicker; no ini key
    InitializeOverlayProperties_t PlayerWinLayout[6];     // +0x98E48  chosen by screen width in HandleMousePositionForUIElements
    InitializeOverlayProperties_t PartyWinLayout[6];      // +0x98F08
    InitializeOverlayProperties_t TargetWinLayout[6];     // +0x98FC8
    InitializeOverlayProperties_t SpellsWinLayout[6];     // +0x99088
    InitializeOverlayProperties_t HotButtonWinLayout[6];  // +0x99148
    InitializeOverlayProperties_t ChatWinLayout[6];       // +0x99208
    InitializeOverlayProperties_t UnknownWin6Layout[6];   // +0x992C8  unknown: the ctor's only
    InitializeOverlayProperties_t UnknownWin7Layout[6];   // +0x99388  unknown: the ctor's only
    InitializeOverlayProperties_t UnknownWin8Layout[6];   // +0x99448  unknown: the ctor's only
    InitializeOverlayProperties_t AffectWinLayout[6];     // +0x99508
    InitializeOverlayProperties_t InventoryWinLayout[6];  // +0x995C8
    InitializeOverlayProperties_t UnknownWin11Layout[6];  // +0x99688  unknown: the ctor's only
    InitializeOverlayProperties_t UnknownWin12Layout[6];  // +0x99748  unknown: the ctor's only
    InitializeOverlayProperties_t UnknownWin13Layout[6];  // +0x99808  unknown: the ctor's only
    InitializeOverlayProperties_t UnknownWin14Layout[6];  // +0x998C8  unknown: the ctor's only
    InitializeOverlayProperties_t ItemDataWinLayout[6];   // +0x99988
    InitializeOverlayProperties_t MainMenuWinLayout[6];   // +0x99A48
    InitializeOverlayProperties_t TrackWinLayout[6];      // +0x99B08
    InitializeOverlayProperties_t AltAdvWinLayout[6];     // +0x99BC8
    InitializeOverlayProperties_t FacePickerWinLayout[6]; // +0x99C88
    // --- the window colors: ini [WindowColors] <Win>Red / Green / Blue / Trans, packed alpha, red, green, blue (not in window order) ---
    unsigned int PlayerWinColor;            // +0x99D48
    unsigned int PartyWinColor;             // +0x99D4C
    unsigned int TargetWinColor;            // +0x99D50
    unsigned int SpellsWinColor;            // +0x99D54
    unsigned int HotButtonWinColor;         // +0x99D58
    unsigned int ChatWinColor;              // +0x99D5C
    unsigned int Unknown99D60;              // +0x99D60  unknown: no access found
    unsigned int Unknown99D64;              // +0x99D64  unknown: no access found
    unsigned int Unknown99D68;              // +0x99D68  unknown: no access found
    unsigned int AffectWinColor;            // +0x99D6C
    unsigned int InventoryWinColor;         // +0x99D70
    unsigned int TrackWinColor;             // +0x99D74
    unsigned int Unknown99D78;              // +0x99D78  unknown: no access found
    unsigned int Unknown99D7C;              // +0x99D7C  unknown: no access found
    unsigned int Unknown99D80;              // +0x99D80  unknown: no access found
    unsigned int ItemDataWinColor;          // +0x99D84
    unsigned int MainMenuWinColor;          // +0x99D88
    unsigned int Unknown99D8C;              // +0x99D8C  unknown: no access found
    unsigned int AltAdvWinColor;            // +0x99D90
    unsigned int FacePickerWinColor;        // +0x99D94  drawPolys; the ctor copies InventoryWinColor (no ini key)
};                                                                          // 0x99D98 bytes

// The one EQ_Main: InitOverlays 0x00544b75 news it here. An alias, so the link name stays _g_0x007f9574 (a C name);
// the global is declared once at the end of this header: extern "C" EQ_Main* g_0x007f9574.
#define g_pEQMain g_0x007f9574   // 0x007f9574

// Byte offsets for a walker that steps through EQ_Main by a shared offset (DoPassageOfTime's recast loop); checked in EQ_Main_data.cpp.
#define EQ_OFFSET_EQ_Main_SpellGemState       0x0E18   // EQ_Main::SpellGemState
#define EQ_OFFSET_EQ_Main_SpellGemRecastReady 0x0E38   // EQ_Main::SpellGemRecastReady

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_Main* g_0x007f9574;   // g_pEQMain

#endif // EQ_MAIN_H
