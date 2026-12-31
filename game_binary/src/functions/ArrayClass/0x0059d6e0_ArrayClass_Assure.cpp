
// 0x0059d6e0 ArrayClass<T>::Assure (Mac names it for ArrayClass<SListWndLine>, 0x0057d6c0) for the 4-byte element types, whose
// copies the linker folded here: grows to n * 2 + 8 elements when n passes the allocated count (our earlier name:
// resizeArrayDynamicArray). No source says which element type's copy was kept, so its file name has none. On the stand-in
// DynArr_d6e0 (the note below).

#pragma optimize("t", on)
// Left on purpose: DynArr_d6e0 carries this function's link name (?ResizeDynamicArray@DynArr_d6e0@@QAEXH@Z, name_va.txt). The function is
// ArrayClass<T>::Assure for a 4-byte element, and eqgame has this one copy for arrays of several element types: CSidlManager's
// Textures / ButtonDrawTemplates / ScrollbarTemplates / SliderDrawTemplates (LoadSidl 0x005992c0), Animations (0x0059b600),
// FrameDraws (0x0059b780) and ScreenPieceTemplates (0x0059b830), CXWndManager's window list (0x0059e410), CTabWnd's pages
// (0x00593b20) and CRadioGroup's buttons (0x0056f150) all call this address. Defined as one type's ArrayClass<T>::Assure,
// the other types' calls would each need a definer of their own (the original's per-type copies, which the linker folded into
// this one): several functions in one file, where each file holds one.
struct DynArr_d6e0 {
    int* data;
    int count;
    int alloc;
    char flag;
    void ResizeDynamicArray(int requiredSize);   // 0x0059d6e0
};

void DynArr_d6e0::ResizeDynamicArray(int requiredSize)   // 0x0059d6e0
{
    if (requiredSize != 0) {
        if (requiredSize > alloc || data == 0) {
            int* newBuf = (int*)::operator new(requiredSize * 8 + 0x20);  // 0x005c675d
            if (newBuf) {
                if (data != 0) {
                    int i = 0;
                    if (count > 0) {
                        do {
                            newBuf[i] = data[i];
                            i++;
                        } while (i < count);
                    }
                }
                ::operator delete((void*)data);  // 0x005c63b3
                data = newBuf;
                alloc = requiredSize * 2 + 8;
                return;
            }
            ::operator delete((void*)data);  // 0x005c63b3
            data = 0;
            alloc = 0;
            flag = 0;
        }
    }
}
