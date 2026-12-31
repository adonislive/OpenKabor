
// 0x004d06f0 EQ_PC_numInParty
extern "C" int __cdecl _stricmp(const char *, const char *);  // 0x005ca3d0 __stricmp (the library_names.h prototype)
extern "C" class EQPlayer* __cdecl GetPlayerFromName(const char*);   // 0x005081db
#include "EQ_PC.h"
#include "EQPlayer.h"
// 0x004d06f0
int EQ_PC::numInParty() {
    int count = 1;
    char* myName = Name;
    int* mem = GroupMember;
    char* grp = GroupMemberName[0];
    int i = 6;
    do {
        *mem = 0;
        if(_stricmp(grp, myName)) {  // 0x005ca3d0
            if(*grp) {
                EQPlayer* found = GetPlayerFromName(grp);   // 0x005081db
                if(found && !(char)(found)->Type) {
                    *mem = (int)found;
                    count++;
                }
            }
        }
        mem++;
        grp += 0x40;
        i--;
    } while(i);
    return count;
}
