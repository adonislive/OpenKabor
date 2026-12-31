/* 0x10080de0 t3dGetCPUName: gives the maker of the processor as t3dInitializeLibrary 0x10080650 found it: "INTEL", " AMD ", "CYRIX" or "OTHER";
   five spaces before that. */
extern char szPName[6];   /* 0x100f92ec */

char* t3dGetCPUName(void)
{
    return szPName;   /* 0x100f92ec */
}
