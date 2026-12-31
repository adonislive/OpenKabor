// HostList.h -- the login and registration servers' addresses from eqhost.txt (0x10030320..0x100307a8, ExtractConfigString at 0x1002b9b0).
// HostList is the DLL's own name (type record 0x10059718, vtable 0x10051500); ReadConfigFile, SetLoginHost, SetRegistrationHost and the globals'
// names are the Mac client's, ExtractConfigString is the PPC client's; the others are ours.
#ifndef HOSTLIST_H
#define HOSTLIST_H

#include <stdio.h>

extern FILE *config_fp;                 // 0x1028cdcc: eqhost.txt
extern char *config_mem;                // 0x1028cdd0: its text
extern wchar_t sisa_address[];          // 0x1028ccc4: the server's address in use
extern int sisa_port;                   // 0x1028cd64: its port

class HostList {                 // 0x21c bytes, vtable 0x10051500; one object, 0x101eb1f0
public:
    HostList();
    virtual ~HostList();
    void ReadConfigFile();
    void releaseConfigFileContent();
    const char *findSectionContentStart(const char *section);
    const char *ExtractConfigString(const char *text, char *value);
    int SetLoginHost(int restart);
    int SetRegistrationHost(int restart);

    int loginIndex;                      // +0x04: the place of the login address whose turn is next
    int registrationIndex;               // +0x08: the same for registration
    int loginStart;                      // +0x0c: the place of the login address that comes first, picked by chance
    int registrationStart;               // +0x10: the same for registration
    int loginCount;                      // +0x14: number of login addresses
    int registrationCount;               // +0x18: number of registration addresses
    wchar_t *loginAddresses[32];         // +0x1c
    int loginPorts[32];                  // +0x9c
    wchar_t *registrationAddresses[32];  // +0x11c
    int registrationPorts[32];           // +0x19c
};

extern HostList host;   // 0x101eb1f0: the registration and login servers' addresses

#endif
