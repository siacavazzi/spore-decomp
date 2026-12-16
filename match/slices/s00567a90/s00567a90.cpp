// Slice s00567a90: EASTL rbtree/hashtable instantiations and range helpers emitted for the
// OTDB module. Unoptimized module: /Od /Ob1 /MD /Gy /TP /arch:SSE /fp:fast (no /EHsc).
#include "../s0055ce80/s0055ce80.h"

extern "C" void EASTL_allocator_deallocate(void* p); // 0x00f47380
void* FUN_0042dee0(void* a, int size, int align, int flags);
void FUN_00511f70(void* first, void* last, void* dst);
void FUN_0050eb40(void* first, void* last, void* dst);
void* FUN_0050f8b0(void* first, void* last, void* dst);
void FUN_00457450(void* dst, int bytes, void* value, void* unused);
void FUN_00512050(void* out, void* a, void* b, void* c, void* unused);
void* FUN_004554f0(void* first, void* last, void* dst);
void* FUN_00569980();
void* FUN_005699f0(void* src, void* dst);
void* FUN_00569b80(void* key);
void* FUN_00569b10(void* key);
void FUN_00566c50(void* node);
void FUN_00566900(void* node);
void FUN_00566900_();
void FUN_004e1780(void* p);
void FUN_005156b0(void* p);
void RBTreeInsert(void* node, void* where, void* anchor, int side);   // 0x009216a0 (equiv t2)
void RBTreeErase(void* node, void* anchor);

struct RBTreeIntStub { int CopyCtor(void* src); };
struct RBTreeFloatStub { int CopyCtor(void* src); int InsertFloat(int retval, void* pos, float* key, char flag); };
struct HashFreeStub { void DoFreeNodes(void** pArr, unsigned n); };
struct VecRangeStub { void RangeCtor(int* first, int* last, int flag); };

// Callees that are thiscall members: the original loads ecx before each call.
struct RBTreeOps {
    void* FUN_005699f0(void* src, void* dst);   // 0x5699f0
    void* FUN_00569b10(void* key);              // 0x569b10
    void* FUN_00569b80(void* src, void* dst);   // 0x569b80
};
struct NodeSlot {
    void FUN_00566c50(void* node);              // 0x566c50
};

// Vector helpers whose host is passed in ecx (the migrated markers omitted the hidden this).
struct Vec12Stub {
    void DoInsertValue(void* pos, int n, void* value);    // 0x567a90
};
struct Vec8Stub {
    void InsertOne(void* pos, void* value);               // 0x567e70
};

// @ 0x00567a90  (large vector DoInsertValue helper, 12-byte elements)
void Vec12Stub::DoInsertValue(void* pos, int n, void* value) {
    struct Vec12 { int a, b, c; };
    struct Hdr { char* b; char* e; char* c; };
    Hdr* h = (Hdr*)this;
    char* self = (char*)this;
    if ((unsigned)n > (unsigned)((h->c - h->e) / 0xc)) {
        // --- grow ---
        unsigned oldCount = (unsigned)((h->e - h->b) / 0xc);
        unsigned newCount = (oldCount > 0) ? oldCount * 2 : 1;
        unsigned grow = (newCount > oldCount + (unsigned)n) ? newCount : oldCount + (unsigned)n;
        char* mem = grow ? (char*)FUN_0042dee0(self + 0xc, grow * 0xc, 4, 0) : 0;
        char* mid = (char*)FUN_0050f8b0(h->b, pos, mem);
        FUN_00457450(mid, n, value, 0);
        char* end2 = (char*)FUN_0050f8b0(pos, h->e, mid + n * 0xc);
        if (h->b)
            EASTL_allocator_deallocate(h->b);
        h->b = mem;
        h->e = end2;
        h->c = mem + grow * 0xc;
    } else if (n != 0) {
        // --- insert in place ---
        Vec12 tmp = *(Vec12*)value;
        unsigned after = (unsigned)((h->e - (char*)pos) / 0xc);
        char* oldEnd = h->e;
        if ((unsigned)n < after) {
            char* split = oldEnd - n * 0xc;
            char out[8];
            FUN_00512050(out, split, oldEnd, oldEnd, 0);
            h->e += n * 0xc;
            char* dst = oldEnd;
            char* src = split;
            while (src != (char*)pos) {
                src -= 0xc;
                dst -= 0xc;
                *(Vec12*)dst = *(Vec12*)src;
            }
            for (char* it = (char*)pos; it != (char*)pos + n * 0xc; it += 0xc)
                *(Vec12*)it = tmp;
        } else {
            FUN_00457450(oldEnd, n - after, &tmp, 0);
            h->e += (n - after) * 0xc;
            FUN_0050eb40(pos, oldEnd, h->e);
            h->e += after * 0xc;
            for (char* it = (char*)pos; it != oldEnd; it += 0xc)
                *(Vec12*)it = tmp;
        }
    }
}

// eastl's DoInsertValue helpers for the 8-byte pair, as retail's /Od body inlines them
#ifndef __PLACEMENT_NEW_INLINE
#define __PLACEMENT_NEW_INLINE
inline void* operator new(unsigned int, void* p) { return p; }
#endif
namespace s8_567e70 {
template <int N> inline void ScratchSlots() { int s[N]; }
struct S8 { int a, b; S8() {} };
S8* UninitCopyPtr(S8* first, S8* last, S8* dest);   // 0x004554f0
struct copy_backward_impl {
    static S8* do_copy(S8* first, S8* last, S8* dest)
    {
        while (last != first)
            *--dest = *--last;
        return dest;
    }
};
inline void CopyBackward(S8* first, S8* last, S8* dest)
{
    const bool bHasTrivialAssign = false;
    const bool bIsPointer = false;
    const bool bIsTrivial = false;
    copy_backward_impl::do_copy(first, last, dest);
}
inline void FreeBlock(void* p, unsigned)
{
    void* pBlock = p;
    EASTL_allocator_deallocate(pBlock);
}
inline void DoFree(S8* p, unsigned n)
{
    if (p)
        FreeBlock(p, n * sizeof(S8));
}
struct VecS8 { S8* mpBegin; S8* mpEnd; S8* mpCapacity; int mAllocator; };
}  // namespace s8_567e70

// @ 0x00567e70  (eastl vector<8-byte element>::DoInsertValue(position, value))
#define position ((s8_567e70::S8*)pos)
#define mpBegin ((s8_567e70::VecS8*)this)->mpBegin
#define mpEnd ((s8_567e70::VecS8*)this)->mpEnd
#define mpCapacity ((s8_567e70::VecS8*)this)->mpCapacity
void Vec8Stub::InsertOne(void* pos, void* value)
{
    using s8_567e70::S8;
    if (mpEnd != mpCapacity) {
        const S8* pValue = (const S8*)value;
        if ((pValue >= position) && (pValue < mpEnd))
            ++pValue;
        ::new((void*)mpEnd) S8(*(mpEnd - 1));
        s8_567e70::CopyBackward(position, mpEnd - 1, mpEnd);
        *position = *pValue;
        ++mpEnd;
    } else {
        const unsigned nPrevSize = (unsigned)(mpEnd - mpBegin);
        const unsigned nNewSize = (nPrevSize > 0) ? (2 * nPrevSize) : 1;
        S8* const pNewData = nNewSize ? (S8*)FUN_0042dee0(&((s8_567e70::VecS8*)this)->mAllocator, nNewSize * sizeof(S8), 4, 0) : 0;
        S8* pNewEnd = s8_567e70::UninitCopyPtr(mpBegin, position, pNewData);
        ::new((void*)pNewEnd) S8(*(const S8*)value);
        pNewEnd = s8_567e70::UninitCopyPtr(position, mpEnd, ++pNewEnd);
        s8_567e70::ScratchSlots<16>();
        s8_567e70::DoFree(mpBegin, (unsigned)(mpCapacity - mpBegin));
        mpBegin = pNewData;
        mpEnd = pNewEnd;
        mpCapacity = pNewData + nNewSize;
    }
}
#undef position
#undef mpBegin
#undef mpEnd
#undef mpCapacity

struct RangeRecord80 {
    struct Parameters {
        char storage[0x1c];
        void Destroy_00564470();
    };

    struct Pairs {
        char storage[0x24];
        void Destroy_00553fb0();
    };

    unsigned* mpBegin;
    unsigned* mpEnd;
    unsigned* mpCapacity;
    unsigned mPad;
    Parameters mSet;
    Pairs mPairs;
};

static __forceinline void DestroyRangeRecord(RangeRecord80* record, unsigned flags)
{
    record->mPairs.Destroy_00553fb0();
    record->mSet.Destroy_00564470();
    if (flags & 1)
        EASTL_allocator_deallocate(record);
}

// @ 0x005680a0
RangeRecord80* FUN_005680a0(RangeRecord80* first, RangeRecord80* last, RangeRecord80* out)
{
    unsigned inlineFrame[8];  // Unused slots from the inlined range helper.
    bool tag = false;
    RangeRecord80* result = out;
    RangeRecord80* begin = first;
    for (; begin != last; ++begin, ++result)
        DestroyRangeRecord(begin, 0);
    return result;
}

// @ 0x00568110
int RBTreeIntStub::CopyCtor(void* src) {
    void* this_ = this;
    *(int*)((char*)this_ + 4) = 0;
    *(int*)((char*)this_ + 8) = 0;
    *(int*)((char*)this_ + 0xc) = 0;
    *(int*)((char*)this_ + 0x10) = 0;
    *(int*)((char*)this_ + 0x14) = 0;
    *(int*)((char*)this_ + 4) = (int)((char*)this_ + 4);
    *(int*)((char*)this_ + 8) = (int)((char*)this_ + 4);
    *(int*)((char*)this_ + 0xc) = 0;
    *(char*)((char*)this_ + 0x10) = 0;
    *(int*)((char*)this_ + 0x14) = 0;
    if (*(int*)((char*)src + 0xc) != 0) {
        void* u = ((RBTreeOps*)this_)->FUN_005699f0(*(void**)((char*)src + 0xc), (char*)this_ + 4);
        *(void**)((char*)this_ + 0xc) = u;
        int* local_8;
        for (local_8 = *(int**)((char*)this_ + 0xc); *local_8 != 0; local_8 = (int*)*local_8) {
        }
        *(int**)((char*)this_ + 4) = local_8;
        int local_c;
        for (local_c = *(int*)((char*)this_ + 0xc); *(int*)(local_c + 4) != 0; local_c = *(int*)(local_c + 4)) {
        }
        *(int*)((char*)this_ + 8) = local_c;
        *(int*)((char*)this_ + 0x14) = *(int*)((char*)src + 0x14);
    }
    return (int)this_;
}

// rbtree<int> insert helper: the key node comes from 0x00569980 (thiscall), the tree is linked in with RBTreeInsert.
struct RBTreeIntInsert {
    void* FUN_00569980(int* key);                                        // 0x00569980 DoCreateNode
    int FUN_005681f0(int retval, void* pos, int* key, bool flag);        // 0x005681f0
};

// @ 0x005681f0
int RBTreeIntInsert::FUN_005681f0(int retval, void* pos, int* key, bool flag) {
    char* self = (char*)this;
    int local;
    if (flag == 0 && pos != self + 4 && *(int*)((char*)pos + 0x10) <= *key)
        local = 1;
    else
        local = 0;
    void* node = FUN_00569980(key);
    RBTreeInsert(node, pos, self + 4, local);
    *(int*)(self + 0x14) += 1;
    ((NodeSlot*)retval)->FUN_00566c50(node);
    return retval;
}

// @ 0x00568320
int RBTreeFloatStub::CopyCtor(void* src) {
    void* this_ = this;
    *(int*)((char*)this_ + 4) = 0;
    *(int*)((char*)this_ + 8) = 0;
    *(int*)((char*)this_ + 0xc) = 0;
    *(int*)((char*)this_ + 0x10) = 0;
    *(int*)((char*)this_ + 0x14) = 0;
    *(int*)((char*)this_ + 4) = (int)((char*)this_ + 4);
    *(int*)((char*)this_ + 8) = (int)((char*)this_ + 4);
    *(int*)((char*)this_ + 0xc) = 0;
    *(char*)((char*)this_ + 0x10) = 0;
    *(int*)((char*)this_ + 0x14) = 0;
    if (*(int*)((char*)src + 0xc) != 0) {
        void* u = ((RBTreeOps*)this_)->FUN_00569b80(*(void**)((char*)src + 0xc), (char*)this_ + 4);
        *(void**)((char*)this_ + 0xc) = u;
        int* local_8;
        for (local_8 = *(int**)((char*)this_ + 0xc); *local_8 != 0; local_8 = (int*)*local_8) {
        }
        *(int**)((char*)this_ + 4) = local_8;
        int local_c;
        for (local_c = *(int*)((char*)this_ + 0xc); *(int*)(local_c + 4) != 0; local_c = *(int*)(local_c + 4)) {
        }
        *(int*)((char*)this_ + 8) = local_c;
        *(int*)((char*)this_ + 0x14) = *(int*)((char*)src + 0x14);
    }
    return (int)this_;
}

// @ 0x00568400
int RBTreeFloatStub::InsertFloat(int retval, void* pos, float* key, char flag) {
    void* this_ = this;
    int local;
    if (flag == 0 && pos != (char*)this_ + 4 && !(*(float*)((char*)pos + 0x10) > *key))
        local = 1;
    else
        local = 0;
    void* node = ((RBTreeOps*)this_)->FUN_00569b10(key);
    RBTreeInsert(node, pos, (char*)this_ + 4, local);
    *(int*)((char*)this_ + 0x14) += 1;
    ((NodeSlot*)retval)->FUN_00566c50(node);
    return retval;
}

// A tree member (anchor at +0xc of the tree) cleared by 0x00566900 before its owner is freed.
struct OwnedTree {
    char pad[0xc];
    void* mpRoot;                      // +0xc
    void FUN_00566900(void* node);     // 0x00566900 DoNukeSubtree
};
struct TreeOwner {
    char pad[0x14];
    OwnedTree mTree;                   // +0x14
};
struct TreeOwnerOps {
    void FUN_005684b0(TreeOwner* p);   // 0x005684b0
};

// @ 0x005684b0
void TreeOwnerOps::FUN_005684b0(TreeOwner* p) {
    p->mTree.FUN_00566900(p->mTree.mpRoot);
    EASTL_allocator_deallocate(p);
}

// A reference-counted object with Release in slot 2.
struct RefCountedObj {
    virtual void v0();
    virtual void v1();
    virtual void Release();            // +8
};
struct RefOwner {
    char pad[0x14];
    RefCountedObj* mpRef;              // +0x14
};
struct RefOwnerOps {
    void FUN_00568590(RefOwner* p);    // 0x00568590
};

// @ 0x00568590
void RefOwnerOps::FUN_00568590(RefOwner* p) {
    if (p->mpRef != 0)
        p->mpRef->Release();
    EASTL_allocator_deallocate(p);
}

struct RangeRecord40 {
    struct Constraints {
        unsigned storage[5];
        void Destroy_004e1780();
    };

    unsigned mHeader[5];
    Constraints mConstraints;

    RangeRecord40* Copy_00565920(const RangeRecord40& source);
};

static __forceinline void DestroyRangeRecord(RangeRecord40* record, unsigned flags)
{
    record->mConstraints.Destroy_004e1780();
    if (flags & 1)
        EASTL_allocator_deallocate(record);
}

// @ 0x00568680
RangeRecord40* FUN_00568680(RangeRecord40* first, RangeRecord40* last, RangeRecord40* out)
{
    // The inlined copy and destroy helpers leave their dispatch tags and unused slots in this frame.
    RangeRecord40* copyEnd;
    bool copyTag = false;
    RangeRecord40* storageValue;
    unsigned copyReservedFrame[2];
    RangeRecord40* copyTo = out;
    RangeRecord40* copyBeginLocal = first;
    bool destroyTag;
    unsigned destroySlotsRecord[5];
    RangeRecord40* sourcePtr;
    RangeRecord40* destroyTo;
    RangeRecord40* copiedElement;
    for (; copyBeginLocal != last; ++copyBeginLocal, ++copyTo) {
        storageValue = copyTo;
        if (storageValue)
            copiedElement = storageValue->Copy_00565920(*copyBeginLocal);
        else
            copiedElement = 0;
    }

    copyEnd = copyTo;
    destroyTag = false;
    destroyTo = out;
    sourcePtr = first;
    for (; sourcePtr != last; ++sourcePtr, ++destroyTo)
        DestroyRangeRecord(sourcePtr, 0);
    return copyEnd;
}

// @ 0x00568740
void VecRangeStub::RangeCtor(int* first, int* last, int flag) {
    int* dst = (int*)this;
    (void)flag;
    int n = (int)(last - first) >> 2;
    int* mem;
    if (n == 0)
        mem = 0;
    else
        mem = (int*)FUN_0042dee0((char*)dst + 0xc, n << 2, 4, 0);
    dst[0] = (int)mem;
    dst[2] = (int)mem + n * 4;
    dst[1] = dst[2];
    FUN_00511f70(first, last, (void*)dst[0]);
}

// @ 0x005687d0
void HashFreeStub::DoFreeNodes(void** pArr, unsigned n) {
    for (unsigned i = 0; i < n; ++i) {
        void* node = pArr[i];
        while (node) {
            void* next = *(void**)((char*)node + 8);
            EASTL_allocator_deallocate(node);
            node = next;
        }
        pArr[i] = 0;
    }
}

// @ 0x00568840  (lower_bound over 0x10-stride elements: primary key at +4, secondary at +0)
unsigned* FUN_00568840(unsigned* first, int last, unsigned* value) {
    int len = (last - (int)first) >> 4;
    while (len > 0) {
        int half = len >> 1;
        unsigned* mid = first + half * 4;
        int moveRight;
        if ((int)value[1] < (int)mid[1] ||
            ((int)value[1] <= (int)mid[1] && *value <= *mid))
            moveRight = 0;
        else
            moveRight = 1;
        if (moveRight) {
            first = mid + 4;
            len = len - (half + 1);
        } else {
            len = half;
        }
    }
    return first;
}
// --- equivalence checker address annotations

// --- equivalence checker address annotations (dummy declarations) ---
namespace __equiv_ann {
}
