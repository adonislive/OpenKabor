// TrackEntry.h -- one row of a tracking list, shared by CTrackingWnd::Entries and EQ_Main::TrackList (the same 0x10-byte
// layout in both; moved here from CTrackingWnd.h in the EQ_Main pass).
#ifndef TRACKENTRY_H
#define TRACKENTRY_H

class EQPlayer;
struct TrackEntry {        // 0x10 bytes; DoTrackFilter, GenerateTrackingList, UpdateTrackingList; EQ_Main::DoTrackSort
    EQPlayer*    Entity;      // +0x00  the tracked spawn: GenerateTrackingList stores the group members and the spawns in range
    float        Distance;    // +0x04  GenerateTrackingList sorts on it
    int          Index;       // +0x08  the list position GenerateTrackingList keeps
    unsigned int Flags;       // +0x0C  0x10..0x200: the con colour bits; CTrackingWnd::GetTrackColor 0x0043868b reads them
};

#endif // TRACKENTRY_H
