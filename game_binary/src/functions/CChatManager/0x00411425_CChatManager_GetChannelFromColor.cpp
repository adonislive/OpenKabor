
// 0x00411425 CChatManager_GetChannelFromColor
// Mac's, PPC's and MMOBUGS's list's name (__ZN12CChatManager19GetChannelFromColorEs,
// GetChannelFromColor__12CChatManagerFs, EQClasses.h:1124); ours: GetChatWindowIndexFromChannelID. It gives the chat
// channel (0-0x28) for a text colour 0x100-0x147, else 0x16. Caller: AddText 0x0041115f, which indexes ChannelMapWnd
// with it.
// __stdcall, 1 short arg

#include "CChatManager.h"
int CChatManager::GetChannelFromColor(short channelID)   // 0x00411425
{
    switch (channelID) {
    case 0x100: case 0x133: return 0;
    case 0x101: case 0x134: return 1;
    case 0x102: case 0x135: return 2;
    case 0x147: return 3;
    case 0x103: case 0x136: return 4;
    case 0x104: case 0x137: return 5;
    case 0x105: case 0x138: return 6;
    case 0x106: case 0x139: return 7;
    case 0x107: case 0x13a: return 8;
    case 0x123: case 0x13b: return 0xc;
    case 0x124: case 0x13c: return 0xd;
    case 0x125: case 0x13d: return 0xe;
    case 0x126: case 0x13e: return 0xf;
    case 0x127: case 0x13f: return 0x10;
    case 0x128: case 0x140: return 0x11;
    case 0x129: case 0x141: return 0x12;
    case 0x12a: case 0x142: return 0x13;
    case 0x12b: case 0x143: return 0x14;
    case 0x12c: case 0x144: return 0x15;
    case 0x10e: return 0xb;
    case 0x108: return 0xa;
    case 0x120: return 0x24;
    case 0x121: return 0x25;
    case 0x12e: return 0x26;
    case 0x11c: return 0x27;
    case 0x11b: return 0x28;
    case 0x109: return 9;
    case 0x10b: return 0x17;
    case 0x10a: return 0x18;
    case 0x10c: return 0x19;
    case 0x117: return 0x1a;
    case 0x118: return 0x1b;
    case 0x115: return 0x1c;
    case 0x116: return 0x1d;
    case 0x12d: return 0x1e;
    case 0x10f: return 0x1f;
    case 0x12f: return 0x20;
    case 0x130: return 0x21;
    case 0x131: return 0x22;
    case 0x132: return 0x23;
    default: return 0x16;
    }
}
