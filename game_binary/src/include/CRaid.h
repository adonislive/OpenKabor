// CRaid.h -- shared class header.
// No base; one static object at 0x007914d0 (g_RaidInfo, below), no new: RaidInfo_DynamicInitializer 0x005240bc runs the ctor and
// 0x005240d2 the dtor at exit (the compiler-made pair of a global CRaid; see CChatManager_data.cpp).
// Fields from our code. The rows end at +0x3DA4. The data file reserves 0x3E24 bytes, but that is only
// the distance to the next symbol. The last 0x80 (0x00795274) are not the raid's: CEverQuest keeps the player name there
// (DoLogin, MoveToZone, ProcessGameLoop) and no CRaid function touches them, so they are not declared.
// Methods: every function from 0x0049cf43 to 0x0049eaf5 (their files are in functions/CRaid), names from the labels.
#ifndef CRAID_H
#define CRAID_H

#include "CXStr.h"
#include "CXRect.h"

struct RaidGeneral_Struct;   // the raid messages 0x4260 / 0x425F (Packets.h)

struct RaidMember {   // 0xD0 bytes, one entry of CRaid::Members
    char Name[0x40];                              // +0x00
    char PlayerLevel[8];                          // +0x40  the level as text (_itoa / atoi)
    char Class[0x40];                             // +0x48  the class name text
    char Unknown0088[0x40];                       // +0x88  no function reads or writes it; only cleared with the whole record
    unsigned short ClassValue;                    // +0xC8
    unsigned char Unknown00CA;                    // +0xCA  InitializeRaid stores a yes/no byte from the packet; no function reads it
    bool IsGroupLeader;                           // +0xCB
    int GroupNumber;                              // +0xCC  -1 = not in a group
};

class CRaid {
public:
    char MemberPresent[72];                       // +0x0000  one flag per Members slot
    RaidMember Members[72];                       // +0x0048
    int Id;                                       // +0x3AC8  stored from packets, cleared; no function reads it
    int MemberCount;                              // +0x3ACC
    char LeaderName[0x40];                        // +0x3AD0
    char InviterName[0x40];                       // +0x3B10
    int State;                                    // +0x3B50  1 no raid, 2 invited, 4 in a raid
    unsigned char InviterHasNoRaid;               // +0x3B54  set by invite command 3; SendInviteResponse then answers 4
    bool IsLeader;                                // +0x3B55
    char Unknown3B56[2];                          // +0x3B56  no function reads or writes it (padding before TargetIndex)
    int TargetIndex;                              // +0x3B58  Members slot, -1 = none
    int LootType;                                 // +0x3B5C  1 leader, 2 leader + group leaders, 3 leader + LooterNames
    char LooterNames[9][0x40];                    // +0x3B60
    int TotalLevels;                              // +0x3DA0  sum of the members' levels

    CRaid();                                                                  // 0x0049cf43
    ~CRaid();                                                                 // 0x0043777e: empty, the shared lone ret; on purpose no body here:
                                                                              // a copy of it in any object moves another fold group's keeper
                                                                              // (measured), so dedefine.txt renames its one call
    void HandleS2CRaidMessage(RaidGeneral_Struct*);                           // 0x0049cfcf  message 0x4260 in
    void HandleC2SRaidMessage(RaidGeneral_Struct*);                           // 0x0049d1fa  message 0x425F in
    bool IsInRaid();                                                          // 0x0049d260
    bool IsInvited();                                                         // 0x0049d26c (Mac, PPC and MMOBUGS name; ours: IsRaidLeader)
    void ResetFromDeath();                                                    // 0x0049d277
    bool IsRaidLeader();                                                      // 0x0049d29b (Mac, PPC and MMOBUGS name; ours: IsRaidLeader1)
    bool IsRaidGroupLeader();                                                 // 0x0049d2a2
    void SetTargetRaidPlayer(char*);                                          // 0x0049d2c2
    void InitializeRaid(char*);                                               // 0x0049d377
    void RaidCreated(int*);                                                   // 0x0049d628 (MMOBUGS name; ours: SetRaidLeader)
    void AddRaidMember(int);                                                  // 0x0049d680
    void DeleteRaidMember(int);                                               // 0x0049d814 (Mac, PPC and MMOBUGS name; ours: DeleteRaidMembe)
    void ChangeLeadership(char*);                                             // 0x0049d93c
    void RenameMember(char*);                                                 // 0x0049d9da
    void HandlePositionChange(int);                                           // 0x0049da8d (MMOBUGS name; ours: HandleS2CRaidMessage2__)
    void RaidGroupLeaderChange(int);                                          // 0x0049dae6
    void SetLootTypeResponse(char*);                                          // 0x0049dbc1
    void HandleSetLootType(int);                                              // 0x0049dc48 (MMOBUGS name; ours: UpdateOptionsWindow, as 0x0049ea1c)
    void HandleAddLooter(char*);                                              // 0x0049dc80 (MMOBUGS name; ours: AddLooterToList)
    void HandleRemoveLooter(char*);                                           // 0x0049dcc4 (MMOBUGS name; ours: AddLooterToList1)
    void CreateInviteRaid();                                                  // 0x0049dd01
    void SendInviteResponse(bool);                                            // 0x0049debd
    void SendLeadershipChange(char*);                                         // 0x0049dffc
    void RemoveRaidMember();                                                  // 0x0049e0a6
    void SetLootType(char*);                                                  // 0x0049e131
    int GetLootType();                                                        // 0x0049e1cf (Mac, PPC and MMOBUGS name; ours: GetRaidLootType)
    void AddRaidLooter();                                                     // 0x0049e1d6
    void RemoveRaidLooter();                                                  // 0x0049e26f
    void SendRaidChat(char*);                                                 // 0x0049e2e8
    void UpdateRaidPlayerList();                                              // 0x0049e395
    void UpdateClassColor(int, unsigned long);                                // 0x0049e46a
    void HandleCreateInviteRaid(RaidGeneral_Struct*);                         // 0x0049e54c
    int GetNumRaidMembers();                                                  // 0x0049e619 (Mac, PPC and MMOBUGS name; ours: GetRaidMemberCount)
    RaidMember* GetRaidMemberAt(int);                                         // 0x0049e620 (Mac, PPC and MMOBUGS name; ours: GetRaidMemberInfo)
    void SetRaidLeader(char*);                                                // 0x0049e644 (Mac and MMOBUGS name; ours: RaidGroupLeaderChange)
    int FindPlayerIndex(char*);                                               // 0x0049e6e2 (MMOBUGS name; ours: FindRaidMemberIndex)
    bool IsRaidMember(char*);                                                 // 0x0049e71f
    int FindOpenIndex();                                                      // 0x0049e731
    int FindRaidGroupLeader(int);                                             // 0x0049e743 (MMOBUGS name; ours: FindRaidMemberByGroupIndex)
    void ResetRaid();                                                         // 0x0049e76b
    void DetermineRaidChanges(char*);                                         // 0x0049e7ec (Mac, PPC and MMOBUGS name; ours: ProcessRaidMembershipChanges)
    void SendRaidMsg(int commandType, char* senderName, char* targetName, int optionFlag);   // 0x0049e9b3 (MMOBUGS name; ours: RaidInvite)
    void UpdateOptionsWindow();                                               // 0x0049ea1c
    bool IsRaidLooter(char*);                                                 // 0x0049eac2 (MMOBUGS name; ours: IsPlayerInRaidLooterList)
    void UpdateLevelAverage();                                                // 0x0049eaf5
};

#define g_RaidInfo             g_0x007914d0   // 0x007914d0  the one CRaid object; RaidInfo_DynamicInitializer 0x005240bc builds it

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CRaid g_0x007914d0;   // g_RaidInfo

#endif // CRAID_H
