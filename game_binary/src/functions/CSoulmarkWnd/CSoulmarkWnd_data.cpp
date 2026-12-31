// CSoulmarkWnd_data.cpp -- CSoulmarkWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Stored .data strings (DSTR): the bytes are the binary's, up to and including the NUL.
// Short strings whose callers declare them int: the whole string + NUL lies inside the 4 bytes, so an
// int with the binary's 4 bytes owns all of it (the comment shows the text).
__declspec(selectany) int g_0x005fe5bc = 17481;   // 0x005fe5bc; the bytes are the string "ID"; from 0x00433258; SF
// 0x005fe538..0x005fe567 the 12 short month names: the literals of g_0x005fe508 (order map), shared with the C runtime's strftime as in eqgame (0x005fe564, 0x005fe50c)
__declspec(selectany) int g_0x005fe508[12] = {(int)"Jan", (int)"Feb", (int)"Mar", (int)"Apr", (int)"May", (int)"Jun", (int)"Jul", (int)"Aug", (int)"Sep", (int)"Oct", (int)"Nov", (int)"Dec"};   // 0x005fe508 .data, the month-name table (0x005fe564, 0x005fe50c); from 0x00433536
