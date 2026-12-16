// Slice s008991f0: insert a range of 0x20-byte records into a vector, growing it when needed.
// Flags: /O2 /MD /Gy /TP /arch:SSE /fp:fast
#include "types.h"

typedef unsigned int u32;

struct cRecord20 {
    u32 mField00;                               // +0x00
    u32 mField04;                               // +0x04
    u32 mField08;                               // +0x08
    u32 mField0c;                               // +0x0c
    u32 mField10;                               // +0x10
    u32 mField14;                               // +0x14
    u32 mField18;                               // +0x18
    u32 mField1c;                               // +0x1c
};
typedef char cRecord20_size_check[(sizeof(cRecord20) == 0x20) ? 1 : -1];

// The allocator interface reached through the vector's +0x0c member.
struct cRecordAllocator {
    void* m_vtbl;                               // +0x00
    void* mField04;                             // +0x04
    void* mField08;                             // +0x08
    void* mField0c;                             // +0x0c
    void* mField10;                             // +0x10
};

struct cRecordVector {
    cRecord20*      mBegin;                     // +0x00
    cRecord20*      mEnd;                       // +0x04
    cRecord20*      mCapacity;                  // +0x08
    cRecordAllocator* mpAllocator;              // +0x0c
    u32             mField10;                   // +0x10

    cRecordVector* Grow(u32 nCount, cRecord20* pFirst, cRecord20* pLast);  // 0x00898e10
};

void __cdecl FUN_00c06600(cRecord20* pFirst, cRecord20* pLast, cRecord20* pDst);     // 0x00c06600
// eastl::generic_iterator<cRecord20*, void> and the false_type tag (has_trivial_copy)
// taken by eastl::uninitialized_copy_impl.
struct RecordIterator {
    cRecord20* mpNode;
    RecordIterator() : mpNode(0) {}
    explicit RecordIterator(cRecord20* const& x) : mpNode(x) {}
    cRecord20* base() const { return mpNode; }
};
struct false_type_s0089 {};
RecordIterator __cdecl FUN_00c04920(RecordIterator first, RecordIterator last, RecordIterator dest, false_type_s0089);  // 0x00c04920

// eastl::uninitialized_copy_ptr: the tag is never initialised, so it is read from
// whatever stack slot it lands in (retail reuses the dead pOther argument slot).
inline cRecord20* UninitializedCopyPtr(cRecord20* first, cRecord20* last, cRecord20* dest)
{
    false_type_s0089 tag;
    const RecordIterator i(FUN_00c04920(RecordIterator(first), RecordIterator(last), RecordIterator(dest), tag));
    return i.base();
}

// @ 0x008991f0
cRecordVector* __fastcall FUN_008991f0(cRecordVector* pThis, void* edxUnused, const cRecordVector* pOther)
{
    (void)edxUnused;
    if (pOther == pThis)
        return pThis;

    u32 nOther = (u32)(pOther->mEnd - pOther->mBegin);
    if (nOther > (u32)(pThis->mCapacity - pThis->mBegin)) {
        // the new range does not fit: allocate a new buffer, release the old one and swap it in
        cRecord20* pNew = (cRecord20*)pThis->Grow(nOther, pOther->mBegin, pOther->mEnd);
        if (pThis->mBegin != 0) {
            void** vtbl = *(void***)pThis->mpAllocator;
            ((void (__thiscall*)(cRecordAllocator*, cRecord20*, u32))vtbl[0x0c / 4])(
                pThis->mpAllocator, pThis->mBegin, (u32)(pThis->mCapacity - pThis->mBegin) * 0x20);
        }
        pThis->mBegin = pNew;
        pThis->mCapacity = pThis->mBegin + nOther;
    } else if (nOther > (u32)(pThis->mEnd - pThis->mBegin)) {
        // copy over the live part, construct the rest at the end
        FUN_00c06600(pOther->mBegin, pOther->mBegin + (pThis->mEnd - pThis->mBegin), pThis->mBegin);
        UninitializedCopyPtr(pOther->mBegin + (pThis->mEnd - pThis->mBegin), pOther->mEnd, pThis->mEnd);
    } else {
        FUN_00c06600(pOther->mBegin, pOther->mEnd, pThis->mBegin);
    }
    pThis->mEnd = pThis->mBegin + nOther;
    return pThis;
}
