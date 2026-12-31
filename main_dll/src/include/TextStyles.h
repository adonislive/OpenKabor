// TextStyles.h -- the text colors, and the font sizes that font_select 0x1000ac80 and what calls it take. The names are ours.
// Only #defines: a few declarations more here change 0x100044f0, 0x1001fc80 and 0x10022d70.
#ifndef TEXTSTYLES_H
#define TEXTSTYLES_H

// Colors as Windows has them, 0xbbggrr. The letter is the color's code in a text: <w> (text_set_color 0x1000b990)
#define TEXTCOLOR_WHITE 0xf3f2f2        // w
#define TEXTCOLOR_YELLOW 0x3cd9f5       // y
#define TEXTCOLOR_BROWN 0x22650         // o
#define TEXTCOLOR_RED 0x1818f0          // r
#define TEXTCOLOR_GREEN 0x6410          // g
#define TEXTCOLOR_BLUE 0xc81000         // b
#define TEXTCOLOR_TEAL 0x626308         // x
#define TEXTCOLOR_BLACK 0               // k
// These have no code
#define TEXTCOLOR_DARK_BROWN 0x21a3c    // labels, checkboxes
#define TEXTCOLOR_LIGHT_BROWN 0x22d69   // lists, input fields
#define TEXTCOLOR_LAVENDER 0xe8c9cc     // the password and chat room dialogs, serverMessageLine
#define TEXTCOLOR_GRAY 0x646464         // the splash screen, some rows of the chat lists

// Font sizes; any other number is the height in pixels. The weight is always a separate argument
#define TEXTSIZE_SMALL -1               // 12 pixels
#define TEXTSIZE_NORMAL 0               // 14
#define TEXTSIZE_LARGE 1                // 25
#define TEXTSIZE_BOLD 2                 // 20, the height of boldFont
#define TEXTSIZE_SMALL_BOLD 3           // 16, the height of smallBoldFont; nothing passes it

#endif
