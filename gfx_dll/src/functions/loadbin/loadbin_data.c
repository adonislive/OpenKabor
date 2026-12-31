/* COMPILE_FLAGS: /O2 */
/* The data of the loader of binary world files. The section name gives each zero-filled one its address; data_names.csv has the first of
   the others. */
/* 0x100db470: the key of the strings (_t3dParseBinaryCopyAndDecode 0x1002b440), 8 bytes; a text, so a 0 follows */
unsigned char szStringMask[] = "\x95\x3A\xC5\x2A\x95\x7A\x95\x6A";
#pragma bss_seg(".datz$102089bc")
unsigned int g_unSkipFrames;      /* 0x102089bc: how many frames of a track to leave out after each one, for "_chr" files */
#pragma bss_seg(".datz$102089c0")
unsigned int g_unWorldLoadOptimizationFlags;      /* 0x102089c0: what to leave out: t3dWorldLoadOptimization's flags */
#pragma bss_seg(".datz$102089c4")
unsigned int Persistant;   /* 0x102089c4: the flags t3dParseReadWorld was given, 0 when it is through; the name, with its
                                       spelling, is the Mac client's */
#pragma bss_seg()
