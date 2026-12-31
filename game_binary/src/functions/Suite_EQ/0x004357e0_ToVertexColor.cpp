
// 0x004357e0 ToVertexColor
// Our code's name; no source names this address (the file was getColorFromIndex). It returns the colour as a vertex
// colour, its four bytes copied in order. The first of the Suite_EQ module's free functions (0x004357e0-0x0043764e).

extern "C" unsigned int __cdecl ToVertexColor(unsigned int color)   // 0x004357e0
{
    unsigned int result;
    *(char*)((char*)&result + 0) = (char)(color);
    *(char*)((char*)&result + 1) = (char)(color >> 8);
    *(char*)((char*)&result + 2) = (char)(color >> 16);
    *(char*)((char*)&result + 3) = (char)(color >> 24);
    return result;
}
