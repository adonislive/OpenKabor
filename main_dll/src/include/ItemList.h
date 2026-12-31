// ItemList.h -- the texts and choices of s989reg.txt for the registration pages, and lists of texts for rollouts (0x10031430..0x100317bf).
// s989reg.txt begins with the number of its entries. Each entry is a line with its text and a line with a number; when that number is over 1, as many
// lines follow, one for each choice. RegisterEntry and RegStrings are the DLL's own names (type records 0x10059730 and 0x10059750); the names of
// their members and functions are ours.
#ifndef ITEMLIST_H
#define ITEMLIST_H

#include <stddef.h>

#ifndef REGISTERENTRY_THROW                // 0x100316b0 sets it to throw(): the DLL has no exception frame there
#define REGISTERENTRY_THROW
#endif

class RegisterEntry {                      // 0x14 bytes, vtable 0x10051508
public:
    RegisterEntry(const wchar_t *name, int size) REGISTERENTRY_THROW;
    virtual ~RegisterEntry();
    int addItemToList(const wchar_t *text);
    wchar_t *getItemByIndex(int index);
    wchar_t *getName();
    wchar_t *getNextItem();

    wchar_t *name;                      // +0x04: its text, the label of a field
    int size;                           // +0x08: how many choices there is room for
    wchar_t **items;                    // +0x0c: the choices
    int index;                          // +0x10: how many choices were added; later the number of the one asked for last
};

// The entries of s989reg.txt by their numbers; the words are ours. This copy of the game doesn't have the file, so the texts here are those of an
// English s989reg.txt from another copy. Its 50 entries fit what the code does with each number, and also which lists are pairs of a value and the
// text shown for it.
// In three of the lists the code picks a line by what it finds in the computer. The processor's speed: Don't Know, 133 or less, 166, 200, 233, 266,
// 300, 333, 400, 433, 466, 500, 533, 550, 600, 650, 700, 733, 750, 800, 850 or Higher; its type: Don't Know, Intel, Intel Celeron, AMD, AMD Athlon,
// Cyrix; the memory: Don't Know, < 16M, 16M, 24M, 32M, 48M, 64M, 80M, 96M, 128M, 192M, 256M, > 256M
#define REGTEXT_LAST_NAME 0x00         // "Last Name :"
#define REGTEXT_FIRST_NAME 0x01        // "First Name:"
#define REGTEXT_MIDDLE_INITIAL 0x02    // "M.I.:"
#define REGTEXT_ADDRESS 0x03           // "Address :"
#define REGTEXT_CITY 0x04              // "City :"
#define REGTEXT_STATE 0x05             // "State/Province :"
#define REGTEXT_ZIP 0x06               // "Zip/Postal Code :"
#define REGTEXT_COUNTRY 0x07           // "Country :"
#define REGTEXT_DAY_PHONE 0x08         // "Phone Number (Day) :"
#define REGTEXT_EVENING_PHONE 0x09     // "Phone Number (Eve) :"
#define REGTEXT_EMAIL 0x0a             // "Email Address :"
#define REGTEXT_BIRTH_DATE 0x0b        // "Date of Birth MM/DD/YYYY :"
#define REGTEXT_SEX 0x0c               // "Sex :"; Male, Female
#define REGTEXT_WORK_OR_SCHOOL 0x0d    // "Where do you attend Work/School?"
#define REGTEXT_PRESS_MEMBER 0x0e      // "Are you a member of the Press?"; No, Yes
#define REGTEXT_GAME_DEVELOPER 0x0f    // "Are you a game Developer?"; No, Yes
#define REGTEXT_HEARD_WHERE 0x10       // "Where did you hear about EverQuest?"
#define REGTEXT_CPU_SPEED 0x11         // "Processor Speed :"; 21 choices, see above
#define REGTEXT_CPU_MAKER 0x12         // "Processor Type :"; 6 choices, see above
#define REGTEXT_MEMORY 0x13            // "System RAM :"; 13 choices, see above
#define REGTEXT_VIDEO_CARD 0x14        // "2D Video Card :"
#define REGTEXT_CHIPSET_3D 0x15        // "3D Card Chipset :"; 24 pairs, "3dfx Banshee" and so on
#define REGTEXT_CARD_MEMORY_3D 0x16    // "3D Video Card Texture Memory :"; Don't Know, 2M, 4M, 6M, 8M, 16M, 32M, > 32M
#define REGTEXT_SOUND_CARD 0x17        // "Sound Card :"; 26 pairs, "Sound Blaster Live!" and so on
#define REGTEXT_CONNECTION_SPEED 0x18  // "Internet Connection Speed :"; Don't Know, < 28.8, 28.8, 33.6, 56.6, ISDN, Cable Modem, DSL, T1 or faster
#define REGTEXT_PROVIDER 0x19          // "Internet Service Provider :"
#define REGTEXT_GAME_SYSTEMS 0x1a      // "Game Systems Owned :"; 9 checkboxes: PC, Sony PlayStation and so on
#define REGTEXT_GAME_TYPES 0x1b        // "Favorite Game Type :"; 9 checkboxes: Adventure, Fighting and so on
#define REGTEXT_STATION_MAIL 0x1c      // "Do you want to recieve future Station E-mails"
#define REGTEXT_STATION_MAIL_2 0x1d    // "with announcements of new games, contests, and more?"
#define REGTEXT_CHAT_HANDLE 0x1e       // "Choose a Chat Handle :"
#define REGTEXT_ACCOUNT_KEY 0x1f       // "Enter Account Key:"
#define REGTEXT_PLANS 0x20             // "Subscription Options:"
#define REGTEXT_PAYMENT 0x21           // "Method of Payment:"; 5 choices: "Credit Card - VISA" and so on
#define REGTEXT_CARD_TYPE 0x22         // "Card Type:"
#define REGTEXT_CARD_NUMBER 0x23       // "Card Number:"
#define REGTEXT_CARD_EXPIRES 0x24      // "Card Expiration Date:"
#define REGTEXT_CARD_FIRST_NAME 0x25   // "FIRST Name on Card:"
#define REGTEXT_CARD_LAST_NAME 0x26    // "LAST Name on Card:"
#define REGTEXT_MAIDEN_NAME 0x27       // "Mother's Maiden Name:"
#define REGTEXT_CARD_ADDRESS 0x28      // "Billing Address (For Card):"
#define REGTEXT_COUPON 0x29            // "Enter Coupon Number:"
#define REGTEXT_STATION_NAME 0x2a      // "Station Name  (Login Name):"
#define REGTEXT_STATION_PASSWORD 0x2b  // "Station Password:"
#define REGTEXT_STATES_USA 0x2c        // "US States"; 58 pairs, XX for "Select a State...", then AL and "AL - Alabama" and so on
#define REGTEXT_PROVINCES_CANADA 0x2d  // "Canada Provinces"; 14 pairs in the same way
#define REGTEXT_COUNTRIES 0x2e         // "Country"; 201 pairs, XX for "Select a Country...", then AL and "Albania" and so on
#define REGTEXT_CARD_DATES 0x2f        // "Expiration Date (MM/YY):"; 209 pairs, 0801 and "08/01 - August, 2001" to 1218 and "12/18 - December, 2018"
#define REGTEXT_SHARE_NAME 0x30        // "Do you want to share your name and E-mail address with"
#define REGTEXT_SHARE_NAME_2 0x31      // "others, which will allow you to recieve select offers via e-mail?"

class RegStrings {                         // 0x10 bytes, vtable 0x10051510
public:
    RegStrings();
    virtual ~RegStrings();
    int readTextFile(wchar_t **text, int *size);
    int loadEntries();
    RegisterEntry *getEntry(int id);

    int count;                          // +0x04: number of entries
    RegisterEntry **entries;            // +0x08: the entries
    int index;                          // +0x0c: the one asked for last; nothing reads it
};

#endif
