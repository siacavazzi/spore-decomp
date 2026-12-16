// Slice s007e2520: eastl::vector<AutoRef> copy-construction of another vector.
// Allocates room for src's elements, copies them with the uninitialized_copy
// helper and publishes the new end pointer.
// It is the copy constructor over a base whose constructor (0x006a40a0) allocates; the EH frame
// (no frame pointer, state -1 unwind calls ~VecBase2 0x0070e320) comes from that base subobject
// and from the copy helper being a C++ (may-throw) function.
// Flags: /O2 /MD /Gy /EHsc /TP /arch:SSE /fp:fast /GS-
#include "types.h"

struct VecBase2 {
    char*         mpBegin;                      // +0x00
    char*         mpEnd;                        // +0x04
    char*         mpCapacity;                   // +0x08
    void*         mAllocator;                   // +0x0c
    VecBase2(int n, const void* alloc);         // 0x006a40a0: allocate n 8-byte elements, begin = end = block, capacity = block + n
    ~VecBase2();                                // 0x0070e320 (the unwind funclet calls it on this)
    int size() const { return (int)((mpEnd - mpBegin) >> 3); }
};

struct VecCopy2 : VecBase2 {
    VecCopy2(const VecCopy2& src);              // 0x007e2520
};

// eastl::generic_iterator<char*>: wraps a pointer; returned through a hidden pointer
struct CopyIter_7e2520 {
    char* mIterator;
    CopyIter_7e2520() {}
    explicit CopyIter_7e2520(char* p) : mIterator(p) {}
    char* base() const { return mIterator; }
};
struct CopyTag_7e2520 { CopyTag_7e2520() {} };   // eastl false_type: the element has a real copy constructor
CopyIter_7e2520 FUN_007e17a0(CopyIter_7e2520 first, CopyIter_7e2520 last, CopyIter_7e2520 dest, CopyTag_7e2520);   // 0x007e17a0

// eastl::uninitialized_copy_ptr
inline char* UninitializedCopyPtr_7e2520(char* first, char* last, char* result)
{
    const CopyIter_7e2520 i(FUN_007e17a0(CopyIter_7e2520(first), CopyIter_7e2520(last), CopyIter_7e2520(result), CopyTag_7e2520()));
    return i.base();
}

// @ 0x007e2520
VecCopy2::VecCopy2(const VecCopy2& src)
    : VecBase2(src.size(), &src.mAllocator)
{
    mpEnd = UninitializedCopyPtr_7e2520(src.mpBegin, src.mpEnd, mpBegin);
}
