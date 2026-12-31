/* 0x10010b90 _t3dVerifyBMInfoFileList: each file of the bitmap that is not there is looked for along the folders of the WLDPATH
   environment variable, but not one with a backslash and no slash in its name; one that is found takes the place of the name. Gives 0,
   also when a file is not found. The -49858 for no memory, with which all names are let go, never comes: t3dAllocateMemory 0x10081140
   ends the program instead. */
#include <sys/types.h>
#include <sys/stat.h>
#include "Bminfo.h"

extern "C" char* t3dgpszSearchPathEnvVar;          /* "WLDPATH" */   /* 0x100f9320 */

extern "C" int __cdecl _t3dVerifyBMInfoFileList(T3D_WORLD* world, T3D_tagBMINFO* info)   /* 0x10010b90 */
{
    unsigned int count = info->extraLevels + 1;
    char** names;
    unsigned int i;
    unsigned int j;
    char* name;
    char* file;
    char* copy;
    struct _stat status;
    char folders[MAX_PATH + 1];
    char found[MAX_PATH + 1];

    if (count > 1)
        names = (char**)info->fileName;
    else
        names = &info->fileName;
    memset(folders, 0, sizeof(folders));
    if (t3dgpszSearchPathEnvVar && GetEnvironmentVariableA(t3dgpszSearchPathEnvVar, folders, MAX_PATH + 1)) {
        for (i = 0; i < count; i++) {
            name = names[i];
            if (_stat(name, &status) && (!strchr(name, '\\') || strchr(name, '/'))
                && SearchPathA(folders, name, NULL, MAX_PATH + 1, found, &file)) {
                copy = (char*)t3dAllocateMemory(strlen(found) + 1);
                if (!copy) {
                    for (j = 0; j < count; j++) {
                        t3dFreeMemory(names[j]);
                        names[j] = 0;
                    }
                    if (count > 1)
                        t3dFreeMemory(names);
                    return -49858;
                }
                t3dFreeMemory(names[i]);
                names[i] = copy;
                strcpy(copy, found);
            }
        }
    }
    return 0;
}
