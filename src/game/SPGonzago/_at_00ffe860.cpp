// Functions near 0x00ffe860 whose own source file is not known yet.
#include "types.h"
#include "rw/math/fpu/VectorTemplates.h"
typedef rw::math::fpu::Vector3Template<float, 0> Vector3;


struct RefObj {
    virtual void AddRef();              // +0x00
    virtual void Release();             // +0x04
    virtual void v08();                 // +0x08
    virtual void v0c(int);              // +0x0c
};

struct AutoRef {
    RefObj* mpObject;

    AutoRef() : mpObject(0) {}
    AutoRef(RefObj* p) : mpObject(p) { if (mpObject) mpObject->AddRef(); }
    AutoRef(const AutoRef& o) : mpObject(o.mpObject) { if (mpObject) mpObject->AddRef(); }
    ~AutoRef() { if (mpObject) mpObject->Release(); }

    AutoRef& operator=(const AutoRef& o)
    {
        RefObj* pNew = o.mpObject;
        RefObj* old = mpObject;
        if (pNew != old) {
            if (pNew) pNew->AddRef();
            mpObject = pNew;
            if (old) old->Release();
        }
        return *this;
    }
};

struct PosLess {
    bool Less(RefObj* a, RefObj* b) const;
};

static inline bool LessAt(const Vector3& pos, RefObj* a, RefObj* b)
{
    return ((const PosLess*)&pos)->Less(a, b);
}

void PushHeap(AutoRef* base, int top, int hole, AutoRef value, Vector3 pos);

struct cEmpireRef {
    char  pad00[0x84];
    void* mpRecord;                     // +0x84
};

struct StarNode {
    StarNode* mpNext;                   // +0x00
    void*     mpPad04;                  // +0x04
    void*     mpRecord;                 // +0x08
};

struct cSPSimulatorSpaceGame {
    char     pad00[0x70];
    StarNode mStarList;                 // +0x70 (circular list head)
    bool     PlayerHasStarOf(cEmpireRef* pEmpire);
};

// @ 0x00fff270
bool cSPSimulatorSpaceGame::PlayerHasStarOf(cEmpireRef* pEmpire)
{
    void* rec = pEmpire->mpRecord;
    for (StarNode* n = mStarList.mpNext; n != &mStarList; n = n->mpNext) {
        if (n->mpRecord == rec)
            return true;
    }
    return false;
}

void SortInsertion(AutoRef* first, AutoRef* last, Vector3 pos);

// the object's reference counting lives in vtable slots 0x0/0x4
struct Obj_fff800 {
    virtual void AddRef();
    virtual void Release();
};
// an intrusive pointer (eastl-style assignment through the pTemp form)
struct Ref_fff800 {
    Obj_fff800* mpObject;
    Ref_fff800(const Ref_fff800& x) : mpObject(x.mpObject) { if (mpObject) mpObject->AddRef(); }
    ~Ref_fff800() { if (mpObject) mpObject->Release(); }
    Ref_fff800& operator=(const Ref_fff800& x) { return operator=(x.mpObject); }
    Ref_fff800& operator=(Obj_fff800* pObject) {
        if (pObject != mpObject) {
            Obj_fff800* const pTemp = mpObject;
            if (pObject) pObject->AddRef();
            mpObject = pObject;
            if (pTemp) pTemp->Release();
        }
        return *this;
    }
    operator Obj_fff800*() const { return mpObject; }
};
struct V3_fff800 {
    float x, y, z;
    V3_fff800(const V3_fff800& v) : x(v.x), y(v.y), z(v.z) {}
};
// orders objects by their distance from a point (the comparison itself is out of line)
struct Cmp_fff800 {
    V3_fff800 mP;
    bool operator()(Obj_fff800* a, Obj_fff800* b) const;   // 0x00000000
};
void AdjustHeap_fff800(Ref_fff800* first, int topPosition, int heapSize, int position, Ref_fff800 value, Cmp_fff800 compare); // 0x00fff440 eastl::adjust_heap
// @ 0x00fff800
void MakeHeap_fff800(Ref_fff800* first, Ref_fff800* last, Cmp_fff800 compare)
{
    // eastl::make_heap
    const int heapSize = (int)(last - first);
    if (heapSize >= 2) {
        int parentPosition = ((heapSize - 2) >> 1) + 1;
        do {
            --parentPosition;
            AdjustHeap_fff800(first, parentPosition, heapSize, parentPosition, *(first + parentPosition), compare);
        } while (parentPosition != 0);
    }
}

