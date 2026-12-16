// Flags: /O2 /MD /Gy /TP /arch:SSE /fp:fast
// eastl::vector<T>::DoInsertValues(position, n, value) for a 24-byte planet-model record
// (int, three floats, two bools, int), "Simulator" allocator. Same EASTL shape as 0x00f2cb50.
typedef unsigned int uint;

extern "C" void* __cdecl operator_new_eastl(uint size, const char* name, int a, int b, const char* file, int line); // 0x00f473a0
extern "C" void __cdecl operator_delete_eastl(void* p);                                                            // 0x00f47380
extern "C" char g_13ebb38[];   // 0x013ebb38 eastl allocator.h path
extern "C" char g_13f09b4[];   // 0x013f09b4 "Simulator"

struct Rec18Vec3 {
    float x, y, z;
    Rec18Vec3(const Rec18Vec3& o) : x(o.x), y(o.y), z(o.z) {}
};
struct Rec18 {
    int       mA;      // +0x00
    Rec18Vec3 mPos;    // +0x04
    bool      mB0;     // +0x10
    bool      mB1;     // +0x11
    int       mC;      // +0x14
};
struct Rec18Tag {};
struct Rec18It { Rec18* p; Rec18It() {} };
extern "C" Rec18It Rec18UninitCopy(Rec18* first, Rec18* last, Rec18* dest, Rec18Tag);   // 0x00b7f5c0
extern "C" void Rec18UninitFillN(Rec18* dest, uint n, const Rec18& v, Rec18Tag);        // 0x00b7f860
extern "C" Rec18* Rec18CopyBackward(Rec18* first, Rec18* last, Rec18* dest);            // 0x00cc8b50
extern "C" void Rec18Fill(Rec18* first, Rec18* last, const Rec18& v);                   // 0x007144b0
extern "C" Rec18* Rec18UninitCopyPtr(Rec18* first, Rec18* last, Rec18* dest);           // 0x00b7f630

struct Rec18Vec {
    Rec18* mBegin;      // +0x00
    Rec18* mEnd;        // +0x04
    Rec18* mCapacity;   // +0x08
    void DoInsertValues(Rec18* position, uint n, const Rec18& value);   // 0x00b84e90
};

// @ 0x00b84e90
void Rec18Vec::DoInsertValues(Rec18* position, uint n, const Rec18& value)
{
    if (n <= (uint)(mCapacity - mEnd)) {
        if (n > 0) {
            const Rec18 temp = value;
            Rec18Tag tag;
            Rec18* const pEnd = mEnd;
            const uint nExtra = (uint)(pEnd - position);
            if (n < nExtra) {
                Rec18UninitCopy(pEnd - n, pEnd, pEnd, tag);
                mEnd += n;
                Rec18CopyBackward(position, pEnd - n, pEnd);
                Rec18Fill(position, position + n, temp);
            } else {
                Rec18UninitFillN(pEnd, n - nExtra, temp, tag);
                mEnd += n - nExtra;
                Rec18UninitCopy(position, pEnd, mEnd, tag);
                mEnd += nExtra;
                Rec18Fill(position, pEnd, temp);
            }
        }
    } else {
        const uint nPrevSize = (uint)(mEnd - mBegin);
        Rec18Tag tag;
        const uint nGrowSize = nPrevSize ? nPrevSize * 2 : 1;
        const uint nNewSize = nGrowSize > (nPrevSize + n) ? nGrowSize : (nPrevSize + n);
        Rec18* const pNewData = nNewSize ? (Rec18*)operator_new_eastl(nNewSize * sizeof(Rec18), g_13f09b4, 0, 0, g_13ebb38, 0xd1) : 0;
        Rec18* pNewEnd = Rec18UninitCopyPtr(mBegin, position, pNewData);
        Rec18UninitFillN(pNewEnd, n, value, tag);
        pNewEnd = Rec18UninitCopyPtr(position, mEnd, pNewEnd + n);
        if (mBegin && ((int*)mBegin)[-1]) operator_delete_eastl(mBegin);
        mBegin = pNewData;
        mEnd = pNewEnd;
        mCapacity = pNewData + nNewSize;
    }
}
