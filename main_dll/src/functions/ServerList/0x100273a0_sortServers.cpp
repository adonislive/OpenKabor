#include "ServerList.h"

// 0x100273a0 -- sorts the servers as serverSort says and has the lists drawn again
void __cdecl sortServers()
{
    switch (serverSort) {   // 0x100589cc
    case SERVERSORT_NAME:
        sortServersByName();
        break;
    case SERVERSORT_PLAYERS:
        sortServersByPlayers();
        break;
    }
    redrawServers = true;   // 0x101e85a4
}
