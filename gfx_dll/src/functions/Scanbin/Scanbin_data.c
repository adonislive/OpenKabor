/* COMPILE_FLAGS: /O2 */
/* Scanbin's constants; function_map\data_names.csv gives them their addresses. Names as in the Mac symbols; the bytes are the same there. */

const char _t3dWldFileBinarySignature[6] = { 0x02, 0x3D, 0x50, 0x00, 0x46, 0x01 };        /* 0x100c7410: how a binary world file starts */
const unsigned char _t3dWldFileStringMask[8] = { 0x95, 0x3A, 0xC5, 0x2A, 0x95, 0x7A, 0x95, 0x6A };   /* 0x100c7418: the key of its strings */
