#include "EQ_PC.h"

#include "EQ_Main.h"
#include "EQPlayer.h"
#include "EQMisc.h"   // g_TrackSortType
void EQ_Main::DoTrackSort()   // 0x004851bb
{
    int nextIndex;
    int k;
    int j;
    int sortType;
    int entityIndex;
    TrackEntry* current;
    TrackEntry* entry;

    sortType = 0;
    if (g_pCharInfo != 0 && (char)g_pCharInfo->Class == CLASS_RANGER) {
        sortType = g_TrackSortType;
    }

    current = TrackList;
    entityIndex = 1;

    do {
        if (sortType == 0) {
            int idx = current->Index;
            while (idx != entityIndex - 1 && idx != -1) {
                TrackSwap = TrackList[idx];
                TrackList[current->Index] = *current;
                *current = TrackSwap;
                idx = current->Index;
            }
        } else if (sortType == 1) {
            if (entityIndex < 1000) {
                entry = current + 1;
                for (j = entityIndex; j < 1000; j++) {
                    if (-0.0001f <= entry->Distance && entry->Distance < current->Distance) {
                        TrackSwap = *current;
                        *current = *entry;
                        *entry = TrackSwap;
                    }
                    entry = entry + 1;
                }
            }
        } else if (sortType == 3) {
            if (entityIndex < 1000) {
                entry = current + 1;
                for (j = entityIndex; j < 1000; j++) {
                    if (-0.0001f <= entry->Distance && entry->Distance > current->Distance) {
                        TrackSwap = *current;
                        *current = *entry;
                        *entry = TrackSwap;
                    }
                    entry = entry + 1;
                }
            }
        } else {
            if (sortType == 2) {
                if (current->Entity != 0 && (char)current->Entity->Type == 1 && (nextIndex = entityIndex, entityIndex < 1000)) {
                    entry = current + 1;
                    for (; nextIndex < 1000; nextIndex++) {
                        EQPlayer* other = entry->Entity;
                        if (other != 0) {
                            if ((char)other->Type != 1) goto lab_541e;
                            if (other->Level > current->Entity->Level) {
                                TrackSwap = *current;
                                *current = *entry;
                                *entry = TrackSwap;
                            }
                        }
                        entry = entry + 1;
                    }
                }
            } else if (sortType == 4) {
                if (current->Entity != 0 && (char)current->Entity->Type == 1 && (k = entityIndex, entityIndex < 1000)) {
                    entry = current + 1;
                    for (; k < 1000; k++) {
                        EQPlayer* other = entry->Entity;
                        if (other != 0) {
                            if ((char)other->Type != 1) goto lab_541e4;
                            if (other->Level < current->Entity->Level) {
                                TrackSwap = *current;
                                *current = *entry;
                                *entry = TrackSwap;
                            }
                        }
                        entry = entry + 1;
                    }
                }
                goto lab_448;
            lab_541e4:
                TrackSwap = *current;
                {
                    TrackEntry* pe = &TrackList[k];
                    *current = *pe;
                    *pe = TrackSwap;
                }
                goto lab_448;
            }
            goto lab_448;
        lab_541e:
            TrackSwap = *current;
            {
                TrackEntry* pe = &TrackList[nextIndex];
                *current = *pe;
                *pe = TrackSwap;
            }
        }
    lab_448:
        current = current + 1;
        entityIndex++;
    } while (entityIndex - 1 < 1000);
}
