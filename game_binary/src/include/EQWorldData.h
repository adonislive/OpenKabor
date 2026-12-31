// EQWorldData.h -- shared class header.
// No base (the ctor 0x005223c6 calls no base ctor); `new 0xfb8` in CEverQuest::CEverQuest 0x005264cf; the instance
// pointer is the global 0x007f9494. Vtable 0x005e8d6c has 1 slot (read from the binary: slot 0 = the scalar deleting
// dtor 0x00523aa7; 0x005e8d70 is the next class's vtable, stored by EQZoneInfo code). Member names: the folder labels
// (callgraph class-qualified names); signatures: the definitions'. Fields from our code:
// the game clock (now and the date last set) and the zone table by zone id.
#ifndef EQWORLDDATA_H
#define EQWORLDDATA_H

class EQZoneInfo;

class EQWorldData {   // vtable 0x005e8d6c (1 slot)
public:
    EQWorldData();                                                  // 0x005223c6
    virtual ~EQWorldData();                                         // slot 0: 0x00523aa7 (deleting); dtor 0x00523ac3
    bool AddZone(int p1, int zoneId, const char* p3, const char* p4, int p5, unsigned long p6, int p7, int p8);   // 0x00523aeb (types from the ctor 0x005223c6's 186 calls: p3 / p4 are zone-name literals)
    void AdvanceTime(unsigned int nowMs);                             // 0x00523b6c
    void CurrentGameTime(char* outputBuffer);                       // 0x00523c89
    void GetFullZoneName(int zoneId, char* buf);                    // 0x00523e49
    int  ExpansionZone(int z) const;                                      // 0x00523ec1
    bool IsFlagSet(int z, unsigned long flag) const;                            // 0x00523ee6
    bool IsNewbieZone(int z) const;                                       // 0x00523f15
    bool IsNoBindZone(int z) const;                                       // 0x00523f23
    bool IsNoAirZone(int z) const;                                        // 0x00523f31
    int  GetMinLevel(int z) const;                                        // 0x00523f42
    bool GetZoneNameFromIndex(int z, char* buf) const;                    // 0x00523f73
    int  GetIndexFromZoneName(const char* zoneName) const;                // 0x00523fa4

    unsigned char Hour;                           // +0x004  1 to 24
    unsigned char Minute;                         // +0x005
    unsigned char Day;                            // +0x006  1 to 28
    unsigned char Month;                          // +0x007  1 to 12
    short Year;                                   // +0x008
    unsigned char BaseHour;                       // +0x00A  the date last set (AdvanceTime counts from it)
    unsigned char BaseMinute;                     // +0x00B
    unsigned char BaseDay;                        // +0x00C
    unsigned char BaseMonth;                      // +0x00D
    short BaseYear;                               // +0x00E
    int LastUpdateTime;                           // +0x010  milliseconds of the last AdvanceTime
    int BaseTime;                                 // +0x014  real seconds (time(0)) when the base was set
    EQZoneInfo* Zones[1000];                      // +0x018  by zone id; the dtor deletes each
};                                                                  // 0xFB8 bytes

#define g_pEQWorldData         g_0x007f9494   // 0x007f9494  the one EQWorldData; CEverQuest::CEverQuest news it

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQWorldData* g_0x007f9494;   // g_pEQWorldData

#endif // EQWORLDDATA_H
