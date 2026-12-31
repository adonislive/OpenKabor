
// 0x0055041f Mp3Manager::ExportPlaylistToM3U (ours; MMOBUGS SaveList, a note: writes the list as an .m3u file in its added order: per entry an #EXTINF: line
// with the seconds and the name, then the path; a shuffled list is sorted back for the write and shuffled again after)
// COMPILE_FLAGS: /O1

#include <stdio.h>  // fprintf, fopen, fclose (the real C runtime header)
#include <stdlib.h>  // qsort (the real C runtime header)

#include "Mp3Manager.h"
#include "AudioPlayer.h"
extern char strings_MilesFast2DPositionalAudio[];   // 0x00622ec0 (the block; uses below at offsets into it)
// On purpose: fopen's mode and the three fprintf formats are still hard-coded addresses (0x5fe6d4, 0x622ef0, 0x622ee0,
// 0x608c64).
void Mp3Manager::ExportPlaylistToM3U(char* filename)   // 0x0055041f
{
    if (EntryCount <= 0) return;
    if (SortOrder == 1) {
        qsort(Entries, EntryCount, sizeof(AudioPlayer*), (int (__cdecl*)(const void*, const void*))&ComparePlaylistItemsByTrackNumber);  // 0x005c6a4b, 0x005500cb; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    }
    FILE* file = fopen(filename, "wt");  // 0x005c7486; 0x005fe6d4
    if (file != 0) {
        fprintf(file, strings_MilesFast2DPositionalAudio + 48);  // 0x005c7a06; 0x00622ef0
        for (int i = 0; i < EntryCount; i++) {
            fprintf(file, strings_MilesFast2DPositionalAudio + 32, Entries[i]->Duration, Entries[i]->Name);  // 0x005c7a06; 0x00622ee0
            fprintf(file, "%s\n", Entries[i]->FullPath);  // 0x005c7a06; 0x00608c64
        }
        fclose(file);  // 0x005c72c1
    }
    if (SortOrder == 1) {
        qsort(Entries, EntryCount, sizeof(AudioPlayer*), (int (__cdecl*)(const void*, const void*))&ComparePlaylistItemsByRandomValue);  // 0x005c6a4b, 0x005500de; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
    }
}
