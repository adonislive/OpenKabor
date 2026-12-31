/* 0x1002b4c0 t3dWorldLoadOptimization: what the world files loaded from now on leave out. Tracks the models can do without
   (_t3dTrackIsSkipped 0x1002d0e0): 1: some of those whose names start with T or C, 2: those with S01 to S98; 4: every second frame of the
   longer tracks in "_chr" files. */
extern unsigned int g_unWorldLoadOptimizationFlags;   /* 0x102089c0 */
extern unsigned int g_unSkipFrames;   /* 0x102089bc */

void __cdecl t3dWorldLoadOptimization(unsigned int flags)   /* 0x1002b4c0 */
{
    if (flags & 4)
        g_unSkipFrames = 1;
    else
        g_unSkipFrames = 0;
    g_unWorldLoadOptimizationFlags = flags;
}
