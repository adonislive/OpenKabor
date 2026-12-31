// AccountRegistration.h -- the account being made: what was typed in the three registration forms (SCREEN_REGISTER_...). It is sent to the server as
// one block (0x100311b0), or comes from there when the account exists (0x1002d360). All names are ours: from the DLL's error texts, from what fills a
// field, or from its label in the forms, a REGTEXT_ word of ItemList.h.
#ifndef ACCOUNTREGISTRATION_H
#define ACCOUNTREGISTRATION_H

struct AccountRegistration {            // 0x678 bytes
    char handle[0x14];                  // +0x000: the chat handle
    char handleAgain[0x11];             // +0x014: the same again
    char lastName[0x20];                // +0x025
    char firstName[0x20];               // +0x045
    char middleInitial[0x4];            // +0x065
    char address[0x80];                 // +0x069
    char city[0x40];                    // +0x0e9
    char state[0x40];                   // +0x129: state or province; "XX" when none is chosen
    char zip[0x20];                     // +0x169
    char country[0x20];                 // +0x189: "US", "CA" ...
    char dayPhone[0x28];                // +0x1a9: REGTEXT_DAY_PHONE
    char eveningPhone[0x28];            // +0x1d1: REGTEXT_EVENING_PHONE
    char email[0x80];                   // +0x1f9
    char workOrSchool[0x40];            // +0x279: REGTEXT_WORK_OR_SCHOOL
    char heardWhere[0x40];              // +0x2b9: REGTEXT_HEARD_WHERE
    char videoCard[0x20];               // +0x2f9: REGTEXT_VIDEO_CARD
    char provider[0x40];                // +0x319: REGTEXT_PROVIDER, the internet provider
    char accountKey[0x1a];              // +0x359: the key from the CD case
    char birthDate[0xc];                // +0x373: month/day/year
    char sex[0x4];                      // +0x37f: "M", "F" or empty
    char pressMember[0x4];              // +0x383: "Y" or "N", REGTEXT_PRESS_MEMBER
    char gameDeveloper[0x4];            // +0x387: "Y" or "N", REGTEXT_GAME_DEVELOPER
    char mailChoices[0x4];              // +0x38b: two letters, Y or N each, for REGTEXT_STATION_MAIL and REGTEXT_SHARE_NAME
    char cpuSpeed[0x40];                // +0x38f: a line of the list REGTEXT_CPU_SPEED; at first the one for the MHz measured
    char cpuMaker[0x40];                // +0x3cf: a line of the list REGTEXT_CPU_MAKER; at first the one with cpuMaker's number
    char memory[0x40];                  // +0x40f: a line of the list REGTEXT_MEMORY; at first the one for the memory found
    char chipset3D[0x40];               // +0x44f: the value of a line of REGTEXT_CHIPSET_3D, a list of pairs
    char cardMemory3D[0x40];            // +0x48f: a line of the list REGTEXT_CARD_MEMORY_3D
    char soundCard[0x40];               // +0x4cf: the value of a line of REGTEXT_SOUND_CARD, a list of pairs
    char connectionSpeed[0x40];         // +0x50f: a line of the list REGTEXT_CONNECTION_SPEED
    char gameSystems[0x80];             // +0x54f: a number with a bit for each checkbox of REGTEXT_GAME_SYSTEMS that is ticked
    char gameTypes[0x80];               // +0x5cf: a number with a bit for each checkbox of REGTEXT_GAME_TYPES that is ticked
    char stationName[0x14];             // +0x64f
    char stationPassword[0x15];         // +0x663
};

extern AccountRegistration accountRegistration;  // 0x10292e18: what was typed in the registration forms

#endif
