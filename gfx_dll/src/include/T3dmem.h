/* T3dmem.h -- the memory functions' shared parts. "T3dmem" is a hint from the Mac client's file list
   (SRC/support/T3dmem.c); nothing in this DLL names the file. */
#ifndef T3DMEM_H
#define T3DMEM_H

#include <windows.h>
#include <io.h>
#include <stdio.h>
#include <stdlib.h>

int stfdebug(const char* format, ...);           /* 0x10080f60 */
int t3dReleaseDevice(void);                      /* 0x1006e640 */

/* the same code stands in t3dAllocateMemory and t3dReallocateMemory: room on the disk first, then the advice. The name is the PPC
   client's */
static __inline void st_write_mem_error_textfile(void)
{
    FILE* file;

    _unlink("eq.tmp");
    file = fopen("memory.txt", "wt");
    if (file) {
        fprintf(file, "* ERROR *: Unable to allocate memory!\n");
        fprintf(file, "\nWe recommend that you maintain approximately 200 megabytes\n");
        fprintf(file, "of free space on your primary harddrive (usually C:).\n");
        fprintf(file, "\nAlso, please ensure that you are allowing Windows to manage\n");
        fprintf(file, "your swap file size.  This can be determined by right-clicking\n");
        fprintf(file, "on 'My Computer' on your desktop and selecting 'Properties', then\n");
        fprintf(file, "click on the 'Performance' tab, then on 'Virtual Memory'.\n");
        fprintf(file, "'Let Windows manage my virtual memory settings [recommended]'\n");
        fprintf(file, "should be selected (indicated by a black dot next to it). This\n");
        fprintf(file, "is the default setting for Windows, and needs to be set this way\n");
        fprintf(file, "for EverQuest (and many other products) to work properly.\n");
        fprintf(file, "\nPlease make sure this is selected, free up hardrive\n");
        fprintf(file, "space (if less than 200 megabytes free), and then run\n");
        fprintf(file, "EverQuest.exe again.\n");
        fclose(file);
    }
}

#endif
