// Slice s00e5a910: SP cell-game height clamp helper. /O2 /arch:SSE /fp:fast (the compares
// still come out as ucomiss + lahf + test ah,0x44).
#include "game/types.h"

extern float kFloorLevel;   // @ 0x013eb1bc
struct cCellGame {
    char pad00[0x7c];
    int mHeightMode;        // +0x7c
};
struct cCellGameOwner {
    char pad00[0x5190];
    cCellGame* mpCellGame;  // +0x5190
};
extern cCellGameOwner* gspCellGame;    // @ 0x016b3c04

static inline const float& NotFloorOr(const float& v, const float& fallback)
{
    return (v != kFloorLevel) ? v : fallback;
}

// @ 0x00e5a910
// a2/a3/a4 all at the floor level: 1.0f when a1 is too, else fall through to the mode
// switch; otherwise a floor-level a1 becomes 0.0f. Mode 0/1/2 pick a2/a3/a4 unless that
// one is at the floor level (then a1); any other mode gives 1.0f.
float HeightBlend(float a1, float a2, float a3, float a4)
{
    if (a2 == kFloorLevel && a3 == kFloorLevel && a4 == kFloorLevel) {
        if (a1 == kFloorLevel)
            return 1.0f;
    } else if (a1 == kFloorLevel) {
        a1 = 0.0f;
    }

    switch (gspCellGame->mpCellGame->mHeightMode) {
    case 0:  return NotFloorOr(a2, a1);
    case 1:  return NotFloorOr(a3, a1);
    case 2:  return NotFloorOr(a4, a1);
    }
    return 1.0f;
}
