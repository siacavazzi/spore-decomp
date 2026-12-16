// Slice s00537390: eastl::vector<16-byte element>::DoInsertValue (unoptimized module:
// /Od /Ob1 /MD /Gy /TP /arch:SSE /fp:fast).
#include "game/types.h"
#include <new>

// 16-byte element with an out-of-line copy constructor (0x00537330) and trivial assignment
struct Elem16_537390 {
    uint32_t mData[4];
    Elem16_537390(const Elem16_537390& x);                                                   // 0x00537330
};

void* __cdecl EASTL_Allocate(void* allocator, uint32_t size, uint32_t alignment, int flags);   // 0x0042dee0
void __cdecl FreeRawBlock(void* block);                                                       // 0x00f47380
Elem16_537390* __cdecl CopyElems_537ac0(Elem16_537390* first, Elem16_537390* last, Elem16_537390* dest);   // 0x00537ac0

struct Vec16_537390 {
    Elem16_537390* mpBegin;     // +0x00
    Elem16_537390* mpEnd;       // +0x04
    Elem16_537390* mpCapacity;  // +0x08
    uint32_t mAllocator[2];     // +0x0c
    void DoInsertValue(Elem16_537390* position, const Elem16_537390& value);
    void DoFree(Elem16_537390* p, uint32_t n);
};

namespace ev_537390 {
template <int N> inline void ScratchSlots() { uint32_t s[N]; }
struct copy_backward_impl {
    template <typename T>
    static T* do_copy(T* first, T* last, T* dest)
    {
        while (last != first)
            *--dest = *--last;
        return dest;
    }
};
template <typename T>
inline void CopyBackward(T* first, T* last, T* dest)
{
    const bool bHasTrivialAssign = false;
    const bool bIsPointer = false;
    const bool bIsTrivial = false;
    copy_backward_impl::do_copy(first, last, dest);
}
inline void FreeBlock(void* p, uint32_t)
{
    void* pBlock = p;
    FreeRawBlock(pBlock);
}
}  // namespace ev_537390

inline void Vec16_537390::DoFree(Elem16_537390* p, uint32_t n)
{
    if (p && ((uint32_t*)p)[-1])
        ev_537390::FreeBlock(p, n * sizeof(Elem16_537390));
}

// @ 0x00537390
void Vec16_537390::DoInsertValue(Elem16_537390* position, const Elem16_537390& value)
{
    if (mpEnd != mpCapacity) {
        const Elem16_537390* pValue = &value;
        if ((pValue >= position) && (pValue < mpEnd))
            ++pValue;
        ::new ((void*)mpEnd) Elem16_537390(*(mpEnd - 1));
        ev_537390::CopyBackward(position, mpEnd - 1, mpEnd);
        *position = *pValue;
        ++mpEnd;
    } else {
        const uint32_t nPrevSize = (uint32_t)(mpEnd - mpBegin);
        const uint32_t nNewSize = (nPrevSize > 0) ? (2 * nPrevSize) : 1;
        Elem16_537390* const pNewData = nNewSize ? (Elem16_537390*)EASTL_Allocate(&mAllocator, nNewSize * sizeof(Elem16_537390), 4, 0) : 0;
        Elem16_537390* pNewEnd = CopyElems_537ac0(mpBegin, position, pNewData);
        ::new ((void*)pNewEnd) Elem16_537390(value);
        ++pNewEnd;
        pNewEnd = CopyElems_537ac0(position, mpEnd, pNewEnd);
        ev_537390::ScratchSlots<16>();
        DoFree(mpBegin, (uint32_t)(mpCapacity - mpBegin));
        mpBegin = pNewData;
        mpEnd = pNewEnd;
        mpCapacity = pNewData + nNewSize;
    }
}
