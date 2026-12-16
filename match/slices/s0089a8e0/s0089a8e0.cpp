// eastl::vector<uint32_t>::insert(pos, n, value): the fill insert, with an inline buffer at mpPool.
typedef unsigned int uint32_t;
typedef unsigned int uint;

extern "C" char g_13ebb38[];   // EASTL allocator file name
extern "C" char g_13f2150[];   // allocator name
extern "C" void* __cdecl FUN_00f473a0(uint size, const char* name, int a, int b, const char* file, int line);  // operator new
extern "C" void __cdecl FUN_00f47380(void* p);                                                               // operator delete
extern "C" void* __cdecl FUN_011e0744(void* dst, const void* src, uint n);                                   // memcpy
extern "C" __declspec(dllimport) void* __cdecl memmove(void* dst, const void* src, uint n);   // 0x013cc480 msvcr90!memmove

struct u32vector {
    uint32_t* mpBegin;
    uint32_t* mpEnd;
    uint32_t* mpCapacity;
    uint32_t mAllocator;    // +0x0c
    uint32_t* mpPool;       // +0x10 inline buffer

    void insert(uint32_t* pos, uint n, const uint32_t& value);
};

static __forceinline uint32_t* VUCopy(uint32_t* first, uint32_t* last, uint32_t* dest)
{
    return (uint32_t*)FUN_011e0744(dest, first, (uint)((char*)last - (char*)first)) + (last - first);
}
static __forceinline void VCopyBack(uint32_t* first, uint32_t* last, uint32_t* resultEnd)
{
    memmove(resultEnd - (last - first), first, (uint)((char*)last - (char*)first));
}
static __forceinline void VFill(uint32_t* first, uint32_t* last, const uint32_t& value)
{
    for (; first != last; ++first)
        *first = value;
}
static __forceinline void VFillN(uint32_t* dest, uint n, const uint32_t& value)
{
    const uint32_t temp = value;
    for (; n > 0; --n, ++dest)
        *dest = temp;
}

// @ 0x0089a8e0
void u32vector::insert(uint32_t* pos, uint n, const uint32_t& value)
{
    if (n <= (uint)(mpCapacity - mpEnd)) {
        if (n > 0) {
            const uint32_t temp = value;
            const uint nExtra = (uint)(mpEnd - pos);
            uint32_t* const end = mpEnd;
            if (n < nExtra) {
                VUCopy(end - n, end, end);
                mpEnd += n;
                VCopyBack(pos, end - n, end);
                VFill(pos, pos + n, temp);
            } else {
                VFillN(end, n - nExtra, temp);
                mpEnd += n - nExtra;
                VUCopy(pos, end, mpEnd);
                mpEnd += nExtra;
                VFill(pos, end, temp);
            }
        }
    } else {
        const uint nPrevSize = (uint)(mpEnd - mpBegin);
        const uint nGrowSize = nPrevSize > 0 ? nPrevSize * 2 : 1;
        const uint nNewSize = nGrowSize > nPrevSize + n ? nGrowSize : nPrevSize + n;
        uint32_t* const pNewData = nNewSize ? (uint32_t*)FUN_00f473a0(nNewSize * 4, g_13f2150, 0, 0, g_13ebb38, 0xd1) : 0;
        uint32_t* pNewEnd = VUCopy(mpBegin, pos, pNewData);
        VFillN(pNewEnd, n, value);
        pNewEnd = VUCopy(pos, mpEnd, pNewEnd + n);
        if (mpBegin && mpBegin != mpPool)
            FUN_00f47380(mpBegin);
        mpBegin = pNewData;
        mpEnd = pNewEnd;
        mpCapacity = pNewData + nNewSize;
    }
}
