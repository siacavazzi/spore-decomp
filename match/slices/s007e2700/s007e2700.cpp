// Slice s007e2700 -- select the "current" object of a UI owner.
//
//  0x007e2700  Owner::SetCurrent(int id):
//              * ask the object factory (0x838320) for the instance of id (mask 1),
//              * notify the owner's map through its virtual slot +0x38 with the
//                object's first word; the call returns the value to record,
//              * if the owner already has a selection, look it up in the owner's
//                selection map (0x645ed0) and, when the mapped slot is not the
//                built-in one, store the value in that slot's table (the slot's
//                index +4, entries 0xa0 bytes apart, field +0x4c),
//              * record the value as the current selection.
#include "types.h"

// compile with /O2 /MD /Gy /TP /arch:SSE /fp:fast

struct SelNode {
    int      mKey;         // +0x00
    int      mIndex;       // +0x04
    SelNode* mpNext;       // +0x08
};

// eastl hashtable iterator (node, bucket); a class with a ctor, so find() returns it via sret.
struct SelIter {
    SelNode*  mpNode;
    SelNode** mpBucket;
    SelIter() {}
};

struct SelHash {           // eastl::hash_map<int, int> at SelMap+0xb8
    int       mPad;            // +0x00
    SelNode** mpBucketArray;   // +0x04
    int       mnBucketCount;   // +0x08
    SelIter find(const int& key);  // 0x00645ed0
};

struct SelEntry {          // 0x50 bytes
    char  pad0[0x4c];
    int   mCur;            // +0x4c
};

struct SelMap {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34();
    virtual int  Resolve(int obj);     // +0x38
    char   pad04[0x7c - 0x04];
    int    mCurrent;       // +0x7c
    char   pad80[0xa4 - 0x80];
    SelEntry* mTable;      // +0xa4
    char   padA8[0xb8 - 0xa8];
    SelHash mHash;         // +0xb8
};

struct Owner {
    char    pad0[0x0c];
    SelMap* mMap;        // +0x0c

    void SetCurrent(int id);
};

// 0x838320 is a __thiscall thunk: ecx = id, one stack argument (the mask).
struct Factory {
    int* Get(int arg);   // 0x00838320
};

// @ 0x007e2700
void Owner::SetCurrent(int id)
{
    int* obj = ((Factory*)id)->Get(1);
    int cur = mMap->Resolve(*obj);
    SelMap* map = mMap;
    if (map->mCurrent != -1) {
        SelIter it = map->mHash.find(map->mCurrent);
        if (it.mpNode != map->mHash.mpBucketArray[map->mHash.mnBucketCount])
            map->mTable[it.mpNode->mIndex].mCur = cur;
    }
    mMap->mCurrent = cur;
}
