// Slice s00f19d10 -- scenario play progress bar: overall progress fraction.
//
//   0x00f19d10  ScanFrac: slot index plus the summed per-entry progress, over the definition count
//
// Flags: /O2 /MD /Gy /TP /arch:SSE /fp:fast /Isrc/game/include

struct ProgressCount_s00f1_9d10 {
    int  mDone;                                 // +0x00
    char pad4[0x28];
    int  mTotal;                                // +0x2c
};
struct ProgressEntry_s00f1_9d10 {
    char pad0[4];
    ProgressCount_s00f1_9d10 mCount;            // +0x04
    char pad34[0x1ac - 0x34];
};

struct cDefTable_s00f1_9d10 {
    int GetCount();                             // 0x00f3be30
};

struct GameGlobals_s00f1_9d10 {
    char pad[0x74];
    cDefTable_s00f1_9d10* mpDefs;               // +0x74
};

extern "C" GameGlobals_s00f1_9d10* g_16c7aa4;   // 0x016c7aa4
extern const float g_1485720;                   // 0x01485720 (1.0f)

template <class T> inline const T& Smaller(const T& a, const T& b) { return (a < b) ? a : b; }
template <class T> inline const T& Larger(const T& a, const T& b) { return (a < b) ? b : a; }

struct EntryVec_s00f1_9d10 {
    ProgressEntry_s00f1_9d10* mpBegin;
    ProgressEntry_s00f1_9d10* mpEnd;
    int size() const { return (int)(mpEnd - mpBegin); }
    const ProgressEntry_s00f1_9d10& operator[](int i) const { return mpBegin[i]; }
};
struct cScenarioPlayProgressBar_s00f1_9d10 {
    char pad[0x64];
    EntryVec_s00f1_9d10 mEntries;               // +0x64
    char pad6c[0x24];
    int  mPlayState;                            // +0x90
    char pad94[0x24];
    int  mSlotIndex;                            // +0xb8

    float ScanFrac();                           // 0x00f19d10
};

// @ 0x00f19d10
float __thiscall cScenarioPlayProgressBar_s00f1_9d10::ScanFrac()
{
    float sum = 0.0f;
    int n = mEntries.size();
    if (n == 0 && mPlayState == 5) {
        sum = g_1485720;
    } else {
        for (int i = 0; i < n; ++i) {
            const ProgressCount_s00f1_9d10& e = mEntries[i].mCount;
            int done = e.mDone;
            int total = e.mTotal;
            if (total > 0) {
                float a = (float)done / (float)total;
                float one = g_1485720;
                sum = sum + Smaller(a, one);
            }
        }
    }
    const int one = 1;
    float d = (float)Larger(one, n);
    float frac = (float)mSlotIndex + sum / d;
    int count = g_16c7aa4->mpDefs->GetCount();
    return frac / (float)count;
}
