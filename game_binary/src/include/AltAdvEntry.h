// AltAdvEntry.h -- shared class header.
// One alternate advancement ability; AltAdvManager's ctor news one per ability id (0x38 bytes). Fields from our code
//; natural alignment, no gaps declared.
#ifndef ALTADVENTRY_H
#define ALTADVENTRY_H

#include "CXStr.h"
#include "CXRect.h"

class AltAdvEntry {
public:
    AltAdvEntry(short);                                                       // 0x004b4c36 the ctor (callers new it; its file and label were initializeAltAdvancement)

    int ShortLabel1Id;                            // +0x00  hot button line 1 (string id, -1 none)
    int ShortLabel2Id;                            // +0x04  hot button line 2 (string id, -1 none)
    int LabelId;                                  // +0x08  the ability name (string id)
    int DescriptionId;                            // +0x0C  the description (string id)
    short MinLevel;                               // +0x10  base required level
    short Cost;                                   // +0x12  flat point cost
    short RequiredAbility;                        // +0x14  0 none, -1 6 points in Type 1, -2 12 points in Type 2, else an ability id
    short RequiredRank;                           // +0x16  rank needed in RequiredAbility
    unsigned char MaxRank;                        // +0x18
    short CostPerRank;                            // +0x1A  cost times the next rank (Type below 4)
    char Enabled;                                 // +0x1C  0 keeps it out of training and the lists
    short Unknown1e;                              // +0x1E  only the ctor touches it (-1, or below 0xD10 on 34 abilities); no function reads it
    unsigned char Trainable;                      // +0x20  msg_update_alt_abils 0x004e33eb sets it when CanTrainAbility passes
    unsigned char Type;                           // +0x21  0 placeholder, 1 general, 2 archetype, 3 class, 4 / 5 (CAAWnd::Init's lists)
    int LastUsedTime;                             // +0x24  time(0) of the last use
    short CostType;                               // +0x28  the cost formula for Type 4 / 5
    short CostStep;                               // +0x2A  cost change per rank
    short RanksPerLevel;                          // +0x2C  ranks allowed per level above the base
    char Unknown2e;                               // +0x2E  only the ctor touches it (1 on ids 0xE, 0x16, 0x33, 0x3B); no function reads it
    unsigned int ReuseTimer;                      // +0x30  seconds
    int LevelPerRank;                             // +0x34  levels added per rank
};

#endif // ALTADVENTRY_H
