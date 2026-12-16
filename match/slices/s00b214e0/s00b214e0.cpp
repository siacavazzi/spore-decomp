// Flags: /O2 /MD /Gy /TP /arch:SSE /fp:fast /GS- /Isrc/game/include
#include <string.h>
// Look a class name up in the by-name map and return the id stored in the found entry, or -1.
extern "C" void* __cdecl EAAllocate(unsigned int size, const char* name, int a, int b, const char* pAlloc, unsigned int line); // 0x00f473a0
extern "C" void __cdecl EAFree(void* p);       // 0x00f47380
extern "C" char g_13ebb38[];   // 0x013ebb38 eastl allocator.h path
extern "C" char g_13f09b4[];   // 0x013f09b4 "Simulator"

struct String8 { char* mpBegin; char* mpEnd; char* mpCap; int mAllocator; };
struct MapNode { char pad[0x20]; int mId; };
struct MapStrFind {
    void Find(MapNode** out, String8* key);   // 0x00b20930 (ret 8)
};
extern "C" MapStrFind g_1568530;               // 0x01568530 the by-name map
extern "C" MapNode g_1568534;                  // 0x01568534 its end sentinel

static __forceinline char* CopyChars(const char* src, const char* srcEnd, char* dst)
{
    memcpy(dst, src, (size_t)(srcEnd - src));
    return dst + (srcEnd - src);
}

// @ 0x00b214e0
extern "C" int __cdecl FUN_00b214e0(const char* name)
{
    const char* end = name + strlen(name);
    unsigned int len = (unsigned int)(end - name);
    String8 s;
    MapNode* it;
    char* pBegin;
    char* pCap;
    unsigned int n = len + 1;
    if (n > 1) {
        pBegin = (char*)EAAllocate(n, g_13f09b4, 0, 0, g_13ebb38, 0xd1);
        pCap = pBegin + n;
    } else {
        pBegin = (char*)0x1667bac;     // retail's empty-string storage is a plain constant here
        pCap = (char*)0x1667bad;
    }
    s.mpBegin = pBegin;
    s.mpCap = pCap;
    char* pEnd = CopyChars(name, end, pBegin);
    s.mpEnd = pEnd;
    *pEnd = 0;
    g_1568530.Find(&it, &s);
    if (pCap - pBegin > 1 && pBegin)
        EAFree(pBegin);
    if (it != &g_1568534)
        return it->mId;
    return -1;
}
