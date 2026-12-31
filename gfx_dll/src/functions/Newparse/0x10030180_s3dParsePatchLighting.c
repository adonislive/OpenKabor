/* 0x10030180 s3dParsePatchLighting: turns the patching of lights on or off: with it on, the loader puts the colors of some color tracks into the
   mesh or track they are for (_t3dParseBinaryDMRGBTrackDef 0x1002f9b0). Closes the output file and opens the one named, if any; nothing in this
   DLL writes to it. Gives 0, or -49858 when the file can't be opened. */
#include <stdio.h>

extern int s3dgn_PatchLighting;     /* 0x102089cc */
extern FILE* s3dg_LitPatchFile;   /* 0x102089d0 */

int __cdecl s3dParsePatchLighting(int on, const char* name)   /* 0x10030180 */
{
    s3dgn_PatchLighting = on;
    if (s3dg_LitPatchFile) {
        fclose(s3dg_LitPatchFile);
        s3dg_LitPatchFile = NULL;
    }
    if (name) {
        s3dg_LitPatchFile = fopen(name, "w");
        if (!s3dg_LitPatchFile)
            return -49858;
    }
    return 0;
}
