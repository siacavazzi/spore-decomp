// eastl::map<AutoRefCount<RefObj>, float>::operator[](key): descend the tree to the first node whose key is not
// below `key`; when it is missing, insert (key, 0.0f) and return the new node's mapped value.
// Flags: /O2 /MD /Gy /TP /arch:SSE /fp:fast

struct IRefObj {
    virtual int AddRef();       // +0
    virtual int Release();      // +4
};

struct RefKey {
    IRefObj* mp;
    RefKey(const RefKey& x) : mp(x.mp) { if (mp) mp->AddRef(); }
    ~RefKey() { if (mp) mp->Release(); }
};

struct MapNode {
    MapNode* mpRight;           // +0
    MapNode* mpLeft;            // +4
    MapNode* mpParent;          // +8
    int mColor;                 // +0xc
    RefKey mKey;                // +0x10
    float mValue;               // +0x14
};

struct ValueType {
    RefKey first;
    float second;
    ValueType(const RefKey& k, float v) : first(k), second(v) {}
};

struct RefFloatMap {
    int mCompare;               // +0
    MapNode mAnchor;            // +4: header node; its parent link (map +0xc) is the root
    float& operator[](const RefKey& key);
    struct iterator { MapNode* mpNode; iterator() {} iterator(MapNode* p) : mpNode(p) {}
        iterator(const iterator& x) : mpNode(x.mpNode) {} };
    struct FalseTag { char c; FalseTag() : c(0) {} };
    iterator DoInsertValueIt(iterator pos, const ValueType& v, FalseTag);  // 0x005f0710 as eastl declares it
    struct RawValue { IRefObj* first; float second; };
    void DoInsertOut(iterator* out, iterator pos, const RawValue& v, FalseTag);  // 0x005f0710
    struct Hold { IRefObj* p; Hold(IRefObj* x) : p(x) { if (p) p->AddRef(); } ~Hold() { if (p) p->Release(); } };
    struct CValue { const RefKey first; float second; CValue(const RefKey& k, const float& v) : first(k), second(v) {} };
    iterator DoInsertC(iterator pos, const CValue& v, FalseTag);           // 0x005f0710
    iterator DoInsertRaw(iterator pos, const RawValue& v, FalseTag);       // 0x005f0710
    void DoInsertValue(MapNode** pResult, MapNode* pPosition, const ValueType& v, int tag);   // 0x005f0710
};

// @ 0x005f0bc0 ??ARefFloatMap@@QAEAAMABURefKey@@@Z
float& RefFloatMap::operator[](const RefKey& key)
{
    MapNode* pCurrent = mAnchor.mpParent;
    MapNode* pLowerBound = &mAnchor;
    while (pCurrent) {
        if (!(pCurrent->mKey.mp < key.mp)) {
            pLowerBound = pCurrent;
            pCurrent = pCurrent->mpLeft;
        } else {
            pCurrent = pCurrent->mpRight;
        }
    }
    if (pLowerBound == &mAnchor || key.mp < pLowerBound->mKey.mp) {
        RawValue v;
        v.first = key.mp;
        RefKey guard(key);
        v.second = 0.0f;
        pLowerBound = DoInsertRaw(iterator(pLowerBound), v, FalseTag()).mpNode;
    }
    return pLowerBound->mValue;
}
