// CChatManager.h -- shared class header.
// No base (the ctor 0x004100e2 calls no base ctor); `new 0x1f8`.
// Members: the folder's member-form definers (names from the labels, types from the definers; local string / rect
// stand-ins as CXStr / CXRect, other local pointers as void*). Not declared yet: ctor / dtor definers on stand-ins,
// overrides of base virtuals, members whose definers did not stay byte-identical on these types.
#ifndef CCHATMANAGER_H
#define CCHATMANAGER_H

#include "CXStr.h"
#include "CXRect.h"

class CChatWindow;
class CContextMenu;
class CChatManager {   // 0x1F8 bytes; the global 0x0063d5d0
public:
    CChatManager();                                  // ctor 0x004100e2
    ~CChatManager();                                                          // 0x004107d0 (Mac's, PPC's and MMOBUGS's list's destructor; ours: CleanupChatWindows, called from an inline destructor)
    void Activate();                                                          // 0x0041083a
    void Deactivate();                                                        // 0x00410871
    void Process();                                                           // 0x0043777e: empty in this build (eqgame's one shared empty copy); DoPassageOfTime calls it each frame (Mac CChatManager::Process())
    void LoadChatInis();                                                      // 0x00410c2b
    void CreateChatWindow();                                                  // 0x00410c5a
    void CreateChatWindow(char*, int, int, int, char*, int);                  // 0x00410e84 (Zeal's, Mac's and PPC's name: an overload of 0x00410c5a; ours: CreateChatWindow1)
    void FreeChatWindow(int);                                                 // 0x0041110c
    int* GetActiveChatWindow();                                               // 0x0041114a
    void AddText(CXStr, short);                                               // 0x0041115f (Mac's, PPC's and MMOBUGS's list's name; short: Mac and PPC; ours: ProcessChatMessage, int)
    static CXStr MakeSTMLSafe(CXStr);                                         // 0x004111c6 (Mac's and PPC's name; ours: processHtmlEntities, a free __cdecl function: no this, so static)
    void SetChannelMap(int, int);                                             // 0x004113f1
    void ClearChannelMap(int);                                                // 0x0041140c
    int GetChannelFromColor(short);                                           // 0x00411425 (Mac's, PPC's and MMOBUGS's list's name; short: Mac and PPC; ours: GetChatWindowIndexFromChannelID)
    CChatWindow* GetChannelMap(int);                                          // 0x0041161d (CChatWindow*: MMOBUGS's list and Zeal; ours was int)
    void ClearChannelMaps(int);                                               // 0x00411638 (Zeal's name at this address; Mac, PPC, MMOBUGS's list; ours: UpdateChannelReferences)
    void SetActiveChatWindow(int);                                            // 0x0041165e (Mac's, PPC's and MMOBUGS's list's name; ours: SetActiveChatChannel)
    void SetLockedActiveChatWindow(int);                                      // 0x0041168b
    unsigned int GetRGBAFromIndex(short);                                     // 0x004116b8
    int InitContextMenu(CChatWindow* wnd);                                    // 0x0041179c: the window's context menu id
    void UpdateContextMenus(void*);                                           // 0x00412f9b (Zeal's name at this address; Mac, PPC, MMOBUGS's list; ours: UpdateContextMenus_)
    void UpdateTellMenus(int);                                                // 0x00413439
    CXStr GetAllVisibleText(CXStr);                                           // 0x00413598 (Mac's, PPC's and MMOBUGS's list's name; ours: collectUIElementsText)

    CChatWindow* ChatWindows[32];            // +0x000 Zeal; the ctor makes the first, CreateChatWindow the rest
    int ChatWindowCount;                     // +0x080 CreateChatWindow reuses an empty slot, else adds one (up to 0x20); FreeChatWindow leaves it
    int ActiveChatWnd;                       // +0x084 Zeal; SetActiveChatWindow 0x0041165e stores it, GetActiveChatWindow 0x0041114a reads it
    int AlwaysChatHereIndex;                 // +0x088 Zeal; SetLockedActiveChatWindow (-1: none); GetActiveChatWindow prefers it
    unsigned char Activated;                 // +0x08C Activate / Deactivate
    char Unknown08D[3];                      // +0x08D still unknown: no access found
    CChatWindow* ChannelMapWnd[0x29];        // +0x090 Zeal; the window each chat channel goes to (the ctor points all at the first window)
    CContextMenu* LanguageMenu;              // +0x134 InitContextMenu: "Language"
    int LanguageMenuId;                      // +0x138 its AddMenu index
    CContextMenu* FilterMenu;                // +0x13C "Filters": Say, Tell, Group, Raid and more
    int FilterMenuId;                        // +0x140
    int FilterChannelItem;                   // +0x144 the item "Chat Channel" in FilterMenu
    int FilterMeleeItem;                     // +0x148 the item "Melee"
    int FilterSpellsItem;                    // +0x14C the item "Spells"
    CContextMenu* MeleeFilterMenu;           // +0x150 submenu of "Melee"
    int MeleeFilterMenuId;                   // +0x154
    CContextMenu* SpellsFilterMenu;          // +0x158 submenu of "Spells"
    int SpellsFilterMenuId;                  // +0x15C
    CContextMenu* FilterChannelMenu;         // +0x160 submenu of "Chat Channel" in FilterMenu: one item per chat channel
    int FilterChannelMenuId;                 // +0x164
    CContextMenu* ChannelMenu;               // +0x168 "Channel": Say, Tell, Group, Raid and more
    int ChannelMenuId;                       // +0x16C
    int ChannelChannelItem;                  // +0x170 the item "Chat Channel" in ChannelMenu
    CContextMenu* ChannelChannelMenu;        // +0x174 its submenu: one item per chat channel
    int ChannelChannelMenuId;                // +0x178
    CContextMenu* MyHitsMenu;                // +0x17C submenu of "Your Hits" in HitModesMenu
    int MyHitsMenuId;                        // +0x180
    CContextMenu* MyMissesMenu;              // +0x184 "Your Misses"
    int MyMissesMenuId;                      // +0x188
    CContextMenu* OtherHitsMeMenu;           // +0x18C "You Being Hit"
    int OtherHitsMeMenuId;                   // +0x190
    CContextMenu* OtherMissesMeMenu;         // +0x194 "You Being Missed"
    int OtherMissesMeMenuId;                 // +0x198
    CContextMenu* OthersHitsMenu;            // +0x19C "Others Hits"
    int OthersHitsMenuId;                    // +0x1A0
    CContextMenu* OthersMissesMenu;          // +0x1A4 "Others Misses"
    int OthersMissesMenuId;                  // +0x1A8
    CContextMenu* HitModesMenu;              // +0x1AC "Hit Modes"
    int HitModesMenuId;                      // +0x1B0
    CContextMenu* ReplyToMenu;               // +0x1B4 "Reply to..."; UpdateTellMenus
    int ReplyToMenuId;                       // +0x1B8
    CContextMenu* TellFriendMenu;            // +0x1BC "Tell a friend..."; UpdateTellMenus
    int TellFriendMenuId;                    // +0x1C0
    CContextMenu* TellRaidMenu;              // +0x1C4 "Tell a raidmember..."; UpdateTellMenus
    int TellRaidMenuId;                      // +0x1C8
    int ReplyToItem;                         // +0x1CC the "Reply to..." item
    int TellFriendItem;                      // +0x1D0 the "Tell a friend..." item
    int TellRaidItem;                        // +0x1D4 the "Tell a raidmember..." item
    union {                                  // +0x1D8 the hit modes: the ctor and Deactivate walk all 8; the Handle*Mode functions name one each
        int HitModes[8];
        struct {
            int MyHitsMode;                  // +0x1D8 Zeal; HandleMyHitsMode
            int MyMissesMode;                // +0x1DC HandleMyMissesMode
            int OtherHitsMeMode;             // +0x1E0 HandleOtherHitsMeMode
            int OtherMissesMeMode;           // +0x1E4 HandleOtherMissesMeMode
            int OthersHitsMode;              // +0x1E8 Zeal; HandleOtherHitsOtherMode
            int OthersMissesMode;            // +0x1EC HandleOtherMissesOtherMode
            int Unknown1F0[2];               // +0x1F0 still unknown: only the walks of all 8 touch them
        };
    };
};                                                                // 0x1F8 bytes

// The chat manager: CDisplay::InitGameUI 0x004a60b5 news it here (MMOBUGS pinstCChatManager at the
// same address). An alias, so the link name stays g_0x0063d5d0.
#define g_pChatManager g_0x0063d5d0   // 0x0063d5d0

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CChatManager* g_0x0063d5d0;   // g_pChatManager

#endif // CCHATMANAGER_H
