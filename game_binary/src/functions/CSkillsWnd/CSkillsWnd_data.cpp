// CSkillsWnd_data.cpp -- CSkillsWnd's data, each datum defined once under the exact name its callers spell.
// Placement at the address is a link step.
// Stored .data: the initial value is the binary's bytes at the address.
__declspec(selectany) int g_0x005fe444 = 11;   // 0x005fe444 .data stored (0b 00 00 00); ?g_0x005fe444@@3HA; from 0x004329d6 UpdateSkill (skillRankCount)
// Short strings whose callers declare them int: the whole string + NUL lies inside the 4 bytes, so an
// int with the binary's 4 bytes owns all of it (the comment shows the text).
__declspec(selectany) int g_0x005fe3ec = 10;   // 0x005fe3ec; the bytes are the string "\n"; from 0x004329d6; SF
__declspec(selectany) int g_0x005fe49c = 13878;   // 0x005fe49c; the bytes are the string "66"; from 0x004329d6; SF
// Tables the callers once spelled as their first element: callers now spell extern T g[]; the
// table runs to the next spelled address with the binary's bytes.
__declspec(selectany) int g_0x005fe418[11] = {0xc98,0xc99,0xc9a,0xc9b,0xc9c,0xc9d,0xc9e,0xc9f,0xca0,0xca1,0xca2};   // 0x005fe418 .data, 44 bytes to the next named address; ?g_0x005fe418@@3PAHA; from 0x004329d6
// Data placement (holefill.py): eqgame data no definition of ours covered, placed by name
extern "C" { __declspec(selectany) int g_0x005fe3f0[10] = {20, 30, 40, 50, 60, 70, 80, 90, 100, 2000}; }   // 0x005fe3f0 .data, 40 B no definition of ours covered (after ?g_0x005fe3ec@@3HA); typed (int)
