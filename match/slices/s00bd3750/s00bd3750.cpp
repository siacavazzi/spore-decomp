// Slice s00bd3750: eastl::vector<cSPTransform-bearing 0xc64-byte record>::DoInsertValue.
// Flags: /O2 /MD /Gy /TP /arch:SSE /fp:fast (no /EHsc).
#include "types.h"

#define ALLOC_FILE \
    "c:\\BuildAgent\\max-spore001-spore\\CMBuild\\SporeEP1_RL\\Core\\UTFKernel\\EASTL\\include\\EASTL/allocator.h"

void* __cdecl operator_new_eastl(unsigned int size, const char* name, int flags, int align,
                                 const char* file, int line);   // 0x00f473a0
void __cdecl operator_delete_eastl(void* p);                    // 0x00f47380

// cSPTransform-like head (+0x00..+0x38) assigned out of line.
struct XformHead {
    uint32_t w[0x0e];
    XformHead& operator=(const XformHead& o);                   // 0x00537dc0
};
// Trailing block at +0x4c assigned out of line.
struct RecordTail {
    uint32_t w[(0xc64 - 0x4c) / 4];
    RecordTail& operator=(const RecordTail& o);                 // 0x00473500
};
struct Record {
    XformHead mHead;     // +0x00
    float     m38;       // +0x38
    float     m3c;       // +0x3c
    uint32_t  m40;       // +0x40
    uint32_t  m44;       // +0x44
    uint32_t  m48;       // +0x48
    RecordTail mTail;    // +0x4c
    void CopyFrom(const Record& o);                             // 0x00b778b0 (copy constructor)
};
struct RecordVec {
    Record* mpBegin;
    Record* mpEnd;
    Record* mpCapacity;
    void DoInsertValue(Record* position, const Record& value);
};
void    RecordCopyBackward(Record* first, Record* last, Record* dest);   // 0x00bd2a80
Record* RecordUninitMove(Record* first, Record* last, Record* dest);     // 0x00bd29d0
void    RecordDestroyMoved(Record* first, Record* last, Record* dest);   // 0x00bd0d80

template <class V, class T>
static __forceinline void RecDoInsertValue(V* self, T* position, const T& value)
{
    if (self->mpEnd != self->mpCapacity) {
        const T* pValue = &value;
        if (pValue >= position && pValue < self->mpEnd)
            ++pValue;
        if (self->mpEnd)
            self->mpEnd->CopyFrom(*(self->mpEnd - 1));
        RecordCopyBackward(position, self->mpEnd - 1, self->mpEnd);
        *position = *pValue;
        ++self->mpEnd;
    } else {
        const unsigned int nPrevSize = (unsigned int)(self->mpEnd - self->mpBegin);
        const unsigned int nNewSize = nPrevSize ? 2 * nPrevSize : 1;
        T* const pNewData = nNewSize ? (T*)operator_new_eastl(nNewSize * sizeof(T), "Simulator", 0, 0, ALLOC_FILE, 0xd1) : 0;
        T* const pBegin = self->mpBegin;
        T* pNewEnd = RecordUninitMove(pBegin, position, pNewData);
        RecordDestroyMoved(pBegin, position, pNewData);
        T* const pMid = pNewEnd;
        if (pMid)
            pMid->CopyFrom(value);
        T* const pEnd = self->mpEnd;
        pNewEnd = RecordUninitMove(position, pEnd, pMid + 1);
        RecordDestroyMoved(position, pEnd, pMid + 1);
        if (self->mpBegin && *((int*)self->mpBegin - 1) != 0)
            operator_delete_eastl(self->mpBegin);
        self->mpBegin = pNewData;
        self->mpEnd = pNewEnd;
        self->mpCapacity = pNewData + nNewSize;
    }
}

// @ 0x00bd3f10  RecordVec::DoInsertValue
void RecordVec::DoInsertValue(Record* position, const Record& value)
{
    RecDoInsertValue(this, position, value);
}
