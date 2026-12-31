// 0x004195c0 SendCommandB6_trail v26
// v25 was +9B: redundant outer if(count>0) made 3 count-checks vs original's 2.
// Remove outer if -- let the for-loop's own entry guard be the count>0 check (like CListWnd).

typedef int (*FuncPtr)(int target, int* pflag);
extern "C" FuncPtr _imp__g_0x007f9bc0;   // 0x007f9bc0

struct Item {
    char first;        // offset 0
    char pad[0x83];
    int  m84;          // offset 0x84
};                     // sizeof = 0x88

// Left on purpose (measured): ArrayClass<T> is a local copy of ArrayClass.h's template (its field names) with
// the dtor out of line, as eqgame calls it (0x00419b8a defines it). On ArrayClass.h, whose dtor is inline, this object
// defines its own ??1?$ArrayClass@UItem@@@@QAE@XZ and references operator delete, even with the specialization declared.
template <class T> class ArrayClass {
public:
    T*  data;       // +0
    int count;       // +4
    int alloc;       // +8
    ~ArrayClass();     // = clearMemoryAndResetPointers @ 0x419b8a
    T& operator[](int index) {
        if (index >= count || index < 0 || data == 0) {
            return data[0];
        }
        return data[index];
    }
};

// m_block's own type: eqgame's unwind for m_block (funclet 0x005d8d3c) calls 0x00419b4c, a function that only
// jumps to ~ArrayClass<Item> 0x00419b8a -- the implicit destructor of a class derived from ArrayClass<Item> (in the body it inlines to
// the direct calls). No attested name: named TextureItemArray for what it holds (was the address placeholder g_0x00419b4c_t).
class TextureItemArray : public ArrayClass<Item> {   // 0x00419b4c
};

// Left on purpose (replaces a note copied from the texture helpers, which did not fit this file):
// 0x004195c0 is ~SendCommandB6 (the file's label; called by the thunk 0x004195b6). SendCommandB6 is this file's own class, with
// no header in include/; the dtor is defined under the link name name_va.txt lists, which its caller uses. It is not a texture
// or frame class.
class SendCommandB6 {
public:
    int              m_0;       // +0
    int              m_target;  // +4
    TextureItemArray   m_block;   // 0x00419b4c; +8 (data@+8, count@+0xc, alloc@+0x10)
    ~SendCommandB6();
};

#pragma optimize("t", off)
#pragma optimize("s", on)
#pragma optimize("g", on)

// 0x004195c0 SendCommandB6_trail
SendCommandB6::~SendCommandB6()
{
    if (m_target != 0) {
        for (int i = 0; i < m_block.count; i++) {
            if (m_block[i].m84 != 0) {
                (_imp__g_0x007f9bc0)(m_target, &m_block[i].m84);   // 0x007f9bc0
                m_block[i].m84 = 0;
            }
            *(char*)&m_block[i] = 0;
        }
    }
    m_block.ArrayClass<Item>::~ArrayClass();   // the base destructor, called directly (0x00419b8a)
}

#pragma optimize("", on)
