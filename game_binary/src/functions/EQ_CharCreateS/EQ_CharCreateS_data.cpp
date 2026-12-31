// EQ_CharCreateS_data.cpp -- EQ_CharCreateS's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// C names stored in .rdata: extern const inside extern "C" so each lands in .rdata like the binary
// (a C name carries no type or const); type = the one most referencing files declare (tie -> the lowest-address file).
extern "C" {
__declspec(selectany) extern const int g_0x005e76dc = 1167867904;   // 0x005e76dc .rdata; from 0x00443e40, 0x004490ef, 0x004abc45; RC: declared float / int; int in 2 of 3 files; MC 1 of 3 tie
}
// Zero-filled names inside another name's range or a declared table: the callers compile identical only as
// separate variables (measured: one table + element macros changed EQ_DragItem::draw, 4344 -> 4379 B), so each is its own datum.
extern "C" {  }   // 0x00795494 .data zero-fill; _g_0x00795494; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795494")
extern "C" { void* g_0x00795494; }   // 0x00795494 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795498 .data zero-fill; _g_0x00795498; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795498")
extern "C" { void* g_0x00795498; }   // 0x00795498 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0079549c .data zero-fill; _g_0x0079549c; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$0079549c")
extern "C" { void* g_0x0079549c; }   // 0x0079549c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954a0 .data zero-fill; _g_0x007954a0; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954a0")
extern "C" { void* g_0x007954a0; }   // 0x007954a0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954a4 .data zero-fill; _g_0x007954a4; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954a4")
extern "C" { void* g_0x007954a4; }   // 0x007954a4 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954a8 .data zero-fill; _g_0x007954a8; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954a8")
extern "C" { void* g_0x007954a8; }   // 0x007954a8 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954ac .data zero-fill; _g_0x007954ac; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954ac")
extern "C" { void* g_0x007954ac; }   // 0x007954ac zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954b0 .data zero-fill; _g_0x007954b0; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954b0")
extern "C" { void* g_0x007954b0; }   // 0x007954b0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954b4 .data zero-fill; _g_0x007954b4; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954b4")
extern "C" { void* g_0x007954b4; }   // 0x007954b4 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954b8 .data zero-fill; _g_0x007954b8; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954b8")
extern "C" { void* g_0x007954b8; }   // 0x007954b8 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954bc .data zero-fill; _g_0x007954bc; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954bc")
extern "C" { void* g_0x007954bc; }   // 0x007954bc zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954c0 .data zero-fill; _g_0x007954c0; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954c0")
extern "C" { void* g_0x007954c0; }   // 0x007954c0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954c4 .data zero-fill; _g_0x007954c4; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954c4")
extern "C" { void* g_0x007954c4; }   // 0x007954c4 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954c8 .data zero-fill; _g_0x007954c8; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954c8")
extern "C" { void* g_0x007954c8; }   // 0x007954c8 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954cc .data zero-fill; _g_0x007954cc; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954cc")
extern "C" { void* g_0x007954cc; }   // 0x007954cc zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954d0 .data zero-fill; _g_0x007954d0; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954d0")
extern "C" { void* g_0x007954d0; }   // 0x007954d0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954d4 .data zero-fill; _g_0x007954d4; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954d4")
extern "C" { void* g_0x007954d4; }   // 0x007954d4 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954d8 .data zero-fill; _g_0x007954d8; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954d8")
extern "C" { void* g_0x007954d8; }   // 0x007954d8 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954dc .data zero-fill; _g_0x007954dc; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954dc")
extern "C" { void* g_0x007954dc; }   // 0x007954dc zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954e0 .data zero-fill; _g_0x007954e0; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954e0")
extern "C" { void* g_0x007954e0; }   // 0x007954e0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954e4 .data zero-fill; _g_0x007954e4; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954e4")
extern "C" { void* g_0x007954e4; }   // 0x007954e4 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954e8 .data zero-fill; _g_0x007954e8; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954e8")
extern "C" { void* g_0x007954e8; }   // 0x007954e8 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954ec .data zero-fill; _g_0x007954ec; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954ec")
extern "C" { void* g_0x007954ec; }   // 0x007954ec zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954f0 .data zero-fill; _g_0x007954f0; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954f0")
extern "C" { void* g_0x007954f0; }   // 0x007954f0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954f4 .data zero-fill; _g_0x007954f4; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954f4")
extern "C" { void* g_0x007954f4; }   // 0x007954f4 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954f8 .data zero-fill; _g_0x007954f8; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954f8")
extern "C" { void* g_0x007954f8; }   // 0x007954f8 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007954fc .data zero-fill; _g_0x007954fc; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$007954fc")
extern "C" { void* g_0x007954fc; }   // 0x007954fc zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795504 .data zero-fill; _g_0x00795504; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795504")
extern "C" { void* g_0x00795504; }   // 0x00795504 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795508 .data zero-fill; _g_0x00795508; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795508")
extern "C" { void* g_0x00795508; }   // 0x00795508 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0079550c .data zero-fill; _g_0x0079550c; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$0079550c")
extern "C" { void* g_0x0079550c; }   // 0x0079550c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795510 .data zero-fill; _g_0x00795510; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795510")
extern "C" { void* g_0x00795510; }   // 0x00795510 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795530 .data zero-fill; _g_0x00795530; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795530")
extern "C" { void* g_0x00795530; }   // 0x00795530 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795534 .data zero-fill; _g_0x00795534; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795534")
extern "C" { void* g_0x00795534; }   // 0x00795534 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795538 .data zero-fill; _g_0x00795538; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795538")
extern "C" { void* g_0x00795538; }   // 0x00795538 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0079553c .data zero-fill; _g_0x0079553c; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$0079553c")
extern "C" { void* g_0x0079553c; }   // 0x0079553c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795540 .data zero-fill; _g_0x00795540; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795540")
extern "C" { void* g_0x00795540; }   // 0x00795540 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795544 .data zero-fill; _g_0x00795544; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795544")
extern "C" { void* g_0x00795544; }   // 0x00795544 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795548 .data zero-fill; _g_0x00795548; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795548")
extern "C" { void* g_0x00795548; }   // 0x00795548 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0079554c .data zero-fill; _g_0x0079554c; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$0079554c")
extern "C" { void* g_0x0079554c; }   // 0x0079554c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795550 .data zero-fill; _g_0x00795550; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795550")
extern "C" { void* g_0x00795550; }   // 0x00795550 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795554 .data zero-fill; _g_0x00795554; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795554")
extern "C" { void* g_0x00795554; }   // 0x00795554 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795558 .data zero-fill; _g_0x00795558; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795558")
extern "C" { void* g_0x00795558; }   // 0x00795558 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0079555c .data zero-fill; _g_0x0079555c; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$0079555c")
extern "C" { void* g_0x0079555c; }   // 0x0079555c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795560 .data zero-fill; _g_0x00795560; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795560")
extern "C" { void* g_0x00795560; }   // 0x00795560 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795564 .data zero-fill; _g_0x00795564; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795564")
extern "C" { void* g_0x00795564; }   // 0x00795564 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795568 .data zero-fill; _g_0x00795568; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795568")
extern "C" { void* g_0x00795568; }   // 0x00795568 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0079556c .data zero-fill; _g_0x0079556c; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$0079556c")
extern "C" { void* g_0x0079556c; }   // 0x0079556c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795578 .data zero-fill; _g_0x00795578; from 0x00443e40 (callers declare: EQ_Image_s*)
#pragma bss_seg(".datz$00795578")
extern "C" { void* g_0x00795578; }   // 0x00795578 zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled names the earlier groups held back: C++ type from the decoration; a C name carries no type,
// so its largest declared builtin type is used, any pointer (also function pointers) as void*.
extern "C" {  }   // 0x0079552c .data zero-fill; _g_0x0079552c; from 0x00443e40, 0x0053901e (callers declare: EQ_Image_s*; int)
#pragma bss_seg(".datz$0079552c")
extern "C" { void* g_0x0079552c; }   // 0x0079552c zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007f95a8 .data zero-fill; _g_0x007f95a8; from 0x00443e40, 0x0053901e (callers declare: CreateBS2*; int)
#pragma bss_seg(".datz$007f95a8")
extern "C" { void* g_0x007f95a8; }   // 0x007f95a8 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007f95ac .data zero-fill; _g_0x007f95ac; from 0x00443e40, 0x0053901e (callers declare: CreateBS3*; int)
#pragma bss_seg(".datz$007f95ac")
extern "C" { void* g_0x007f95ac; }   // 0x007f95ac zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007f95b0 .data zero-fill; _g_0x007f95b0; from 0x00443e40, 0x0053901e (callers declare: CreateBS4*; int)
#pragma bss_seg(".datz$007f95b0")
extern "C" { void* g_0x007f95b0; }   // 0x007f95b0 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007f95b4 .data zero-fill; _g_0x007f95b4; from 0x00443e40, 0x0053901e (callers declare: CreateBS5*; int)
#pragma bss_seg(".datz$007f95b4")
extern "C" { void* g_0x007f95b4; }   // 0x007f95b4 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x007f95b8 .data zero-fill; _g_0x007f95b8; from 0x00443e40, 0x0053901e (callers declare: CreateBS6*; int)
#pragma bss_seg(".datz$007f95b8")
extern "C" { void* g_0x007f95b8; }   // 0x007f95b8 zero-fill: placed by its section name
#pragma bss_seg()
// Zero-filled buffers / tables / struct bases used by address: the decorated type, or an array running to
// the next named address (a C name: char[gap]); the size only places the datum, the binary stores no bytes here.
extern "C" {  }   // 0x007f95a4 .data zero-fill, 4 bytes to the next named address; _g_0x007f95a4; reached at 1 address(es); from 0x00440de0, 0x00443e40, 0x0053901e
#pragma bss_seg(".datz$007f95a4")
extern "C" { char g_0x007f95a4[4]; }   // 0x007f95a4 zero-fill: placed by its section name
#pragma bss_seg()
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" {  }   // 0x00795500 zero-fill, 4 B no definition of ours covered (after _g_0x007954fc)
#pragma bss_seg(".datz$00795500")
extern "C" { unsigned char g_0x00795500[4]; }   // 0x00795500 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795514 zero-fill, 20 B no definition of ours covered (after _g_0x00795510)
#pragma bss_seg(".datz$00795514")
extern "C" { unsigned char g_0x00795514[20]; }   // 0x00795514 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x00795570 zero-fill, 8 B no definition of ours covered (after _g_0x0079556c)
#pragma bss_seg(".datz$00795570")
extern "C" { unsigned char g_0x00795570[8]; }   // 0x00795570 zero-fill: placed by its section name
#pragma bss_seg()
extern "C" {  }   // 0x0079557c zero-fill, 8 B no definition of ours covered (after _g_0x00795578)
#pragma bss_seg(".datz$0079557c")
extern "C" { unsigned char g_0x0079557c[8]; }   // 0x0079557c zero-fill: placed by its section name
#pragma bss_seg()
