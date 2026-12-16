// src/game/Havok/hkMoppLongRayVirtualMachine.cpp -- split out of _at_01100000.cpp. File name from evidence: Havok names each source file after its class (hkMoppLongRayVirtualMachine).
// Object file: Havok/_at_01100000.obj.  Function bodies keep the slice's code; types, members and virtual calls use the
// canonical headers under src/game/include.  Each function keeps its '// @ 0xVA' marker.

#include "game/types.h"
#include "hkVector4.h"
#include "ShapeKeyList.h"
#include <math.h>
#include <emmintrin.h>
#include <stddef.h>
#include <float.h>

// unnamed retail callees and globals (address in the comment)
extern void* g_hkPredGskAgent3_createFunc;            // 0x010FF820
extern void* g_hkPredGskAgent3_destroyFunc;           // 0x010FF800
extern void* g_hkPredGskAgent3_cleanupFunc;           // 0x010FF880
extern void* g_hkPredGskAgent3_removePointFunc;       // 0x010FF760
extern void* g_hkPredGskAgent3_commitPotentialFunc;   // 0x010FF7A0
extern void* g_hkPredGskAgent3_createZombieFunc;      // 0x010FF7D0
extern void* g_hkPredGskAgent3_sepNormalFunc;         // 0x010FF8C0
extern void* g_hkPredGskAgent3_processFunc;           // 0x010FF9E0

// ---- items of slice s01102010 begin (TODO(rewrite): local stubs, replace by canonical classes)
extern "C" char hkSolverCheckKeycode(int);   // 0x010bfbe0
char g_hkKeycodeOk = 0;                   // 0x016e5ac0
class hkBool_s0110_2010 { public:
    char m_b;
    hkBool_s0110_2010() {}
    hkBool_s0110_2010(bool b) : m_b(b) {}
    operator bool() const { return m_b != 0; }
};
struct hkShapeRayCastOutput { float m_pad[4]; int m_shapeKey; float m_hitFraction; };   // +0x10 key, +0x14 fraction
class hkRayShapeCollectionFilter_s0110_2010;
struct hkShapeRayCastInput {
    float m_from[4];                  // +0
    float m_to[4];                    // +0x10
    uint32_t m_filterInfo;            // +0x20
    hkRayShapeCollectionFilter_s0110_2010* m_rayShapeCollectionFilter;   // +0x24
};
class hkRayHitCollector { public: virtual void v0(); float m_earlyOutHitFraction; };
class hkCdBody_s0110_2010 { public: const void* m_shape; uint32_t m_shapeKey; const void* m_motion; const hkCdBody_s0110_2010* m_parent; };
struct hkCdBodyMotionHolder { uint8_t pad[8]; const void* m_motion; };
class hkShape_s0110_2010 { public:
virtual void s0();
virtual void s1();
virtual void s2();
virtual void s3();
virtual void s4();
    virtual hkBool_s0110_2010 castRay(const hkShapeRayCastInput& input, hkShapeRayCastOutput& output) const;          // slot 5 (+0x14)
    virtual void castRayWithCollector(const hkShapeRayCastInput& input, const hkCdBody_s0110_2010& body, hkRayHitCollector& collector) const;   // slot 6 (+0x18)
};
class hkShapeCollection { public:
virtual void v0();
virtual void v1();
virtual void v2();
virtual void v3();
virtual void v4();
virtual void v5();
virtual void v6();
virtual void v7();
virtual void v8();
virtual void v9();
    virtual const hkShape_s0110_2010* getChildShape(uint32_t key, void* buffer) const;                                // slot 10 (+0x28)
};
class hkRayShapeCollectionFilter_s0110_2010 { public:
    virtual hkBool_s0110_2010 isCollisionEnabled(const hkShapeRayCastInput& input, const hkShapeCollection& collection, uint32_t key) const;   // slot 0
};
struct hkMoppCodeRef { uint8_t pad[0x10]; float m_offset[4]; };
class hkOstream_s0110_2010 { public:
    hkOstream_s0110_2010(char* buf, int size, bool flag);
    ~hkOstream_s0110_2010();
    hkOstream_s0110_2010& operator<<(const char* s);
};
class hkError { public:
virtual void v0();
virtual void v1();
    virtual int message(int level, int id, const char* desc, const char* file, int line);   // slot 2
    static hkError* s_instance;      // 0x016e4184
};
struct __declspec(align(16)) hkMoppState {
    float m_off[4];       // +0x00 offset xyz, +0x0c w
    int   m_shift;        // +0x10
    float m_scale;        // +0x14
    int   m_primOffset;   // +0x18
    int   m_prop[1];      // +0x1c (word 7 is carried across the copy; ops 0x60..0x6b index past it, as retail does)
    void copyFrom(const hkMoppState& src);   // 0x01101fd0
};
struct hkMoppLongRayVirtualMachine {
    uint8_t m_pad0[0x10];
    const hkMoppCodeRef* m_code;                // +0x10
    float m_invScale;                           // +0x14
    uint8_t m_pad1[8];
    hkShapeRayCastInput m_rayInput;             // +0x20 (0x28 bytes)
    uint8_t m_pad2[8];
    hkBool_s0110_2010 m_hit;                               // +0x50
    uint8_t m_pad3[3];
    float m_hitFraction;                        // +0x54
    hkShapeRayCastOutput* m_output;             // +0x58
    hkRayHitCollector* m_collector;             // +0x5c
    const hkCdBody_s0110_2010* m_cdBody;                   // +0x60
    const hkShapeCollection* m_shapeCollection; // +0x64
    void queryRay(hkMoppState* st, const uint8_t* p, float* ray);
};
// ---- items of slice s01102010 end

// ---- items of slice s01102fc0 begin (TODO(rewrite): local stubs, replace by canonical classes)
#ifdef _WIN32
#endif
class hkBool_s0110_2fc0 {
public:
    hkBool_s0110_2fc0() {}
    hkBool_s0110_2fc0(int v) : m_bool((unsigned char)v) {}
    operator unsigned char() const { return m_bool; }
    unsigned char m_bool;
};
class hkTransform_s0110_2fc0 { public:
    hkVector4 m_rot[3];
    hkVector4 m_trans;
    void setMulInverseMul(const hkTransform_s0110_2fc0& a, const hkTransform_s0110_2fc0& b);   // this = inverse(a) * b
    void setInverse(const hkTransform_s0110_2fc0& t);
};
class hkSweptTransform { public: uint32_t m_data[20]; };                            // 0x50 bytes at hkMotionState+0x40
class hkMotionState { public:                                                       // hkCdBody::m_motion points at one
    hkTransform_s0110_2fc0 m_transform;                                                 // +0
    hkSweptTransform m_sweptTransform;                                       // +0x40
};

class hkCdBody_s0110_2fc0 { public:
    const void* m_shape; uint32_t m_shapeKey; const hkMotionState* m_motion; const hkCdBody_s0110_2fc0* m_parent;
};
class hkMoppCode_s0110_2fc0 : public hkReferencedObject_s0110_2fc0 { public:
    uint32_t m_pad0;                          // +8
    uint32_t m_pad1;                          // +0xc
    hkVector4 m_offset;                       // +0x10: xyz = offset, w = scale (CodeInfo::getScale)
    uint8_t* m_data;                          // +0x20 (hkArray<hkUint8>::m_data)
    int m_dataSize;
    int m_dataCapacityAndFlags;
};
struct hkShapeRayCastInput_s0110_2fc0 {                  // 40 bytes
    hkVector4 m_from;                         // +0
    hkVector4 m_to;                           // +0x10
    uint32_t m_filterInfo;                    // +0x20
    uint32_t m_userData;                      // +0x24
};
struct hkShapeRayCastOutput;
struct hkShapeCollection;
struct hkMoppLongRayVirtualMachine_s0110_2fc0 {
    uint8_t m_pad0[0x10];                     // +0
    const hkMoppCode_s0110_2fc0* m_code;                 // +0x10
    float m_invScale;                         // +0x14
    uint8_t m_pad1[8];                        // +0x18
    hkShapeRayCastInput_s0110_2fc0 m_rayInput;           // +0x20 .. 0x48
    uint8_t m_pad2[8];                        // +0x48
    hkBool_s0110_2fc0 m_hit;                             // +0x50
    uint8_t m_pad3[3];
    float m_hitFraction;                      // +0x54  (early out hit fraction)
    hkShapeRayCastOutput* m_output;           // +0x58
    hkRayHitCollector* m_collector;           // +0x5c
    const hkCdBody_s0110_2fc0* m_cdBody;                 // +0x60
    const hkShapeCollection* m_shapeCollection; // +0x64
    hkBool_s0110_2fc0 queryLongRay(const hkShapeCollection* collection, const hkMoppCode_s0110_2fc0* code, const hkShapeRayCastInput_s0110_2fc0& input, hkShapeRayCastOutput& output);
    void   queryLongRay(const hkShapeCollection* collection, const hkMoppCode_s0110_2fc0* code, const hkShapeRayCastInput_s0110_2fc0& input, const hkCdBody_s0110_2fc0& body, hkRayHitCollector& collector);
};
static const float HK_MOPP_RANGE_SCALE = 1.52587890625e-05f;

#include "MoppSettings.h"
static void __cdecl MoppCallInitA(hkMoppSettings* self, int preset)
{
    self->m_a.init(preset);
}
static void __cdecl MoppCallInitB(hkMoppSettings* self, int preset)
{
    self->m_b.init(preset);
}
static void (__cdecl* volatile g_moppInitA)(hkMoppSettings*, int) = MoppCallInitA;
static void (__cdecl* volatile g_moppInitB)(hkMoppSettings*, int) = MoppCallInitB;
// ---- items of slice s01102fc0 end

struct __declspec(align(16)) MoppV {
    float x, y, z, w;
    __forceinline void setSub4(const MoppV& a, const MoppV& b) { x = a.x - b.x; y = a.y - b.y; z = a.z - b.z; w = a.w - b.w; }
    __forceinline void mul4(float s) { x *= s; y *= s; z *= s; w *= s; }
    __forceinline void sub4(const MoppV& o) { x -= o.x; y -= o.y; z -= o.z; w -= o.w; }
    __forceinline void setSub3(const MoppV& a, float bx, float by, float bz) { x = a.x - bx; y = a.y - by; z = a.z - bz; w = a.w; }
};

// @ 0x01102010
void hkMoppLongRayVirtualMachine::queryRay(hkMoppState* stIn, const uint8_t* p, float* ray)
{
    hkMoppState local;
    float rayCopy[8];
    float a, b, lo, hi;
    int axis;
    uint32_t skipHi; volatile uint32_t skipLo;
    float u, t;
    int ax, hiIdx;
    float fa, fb, d, c[8];
    enum { kNone, kSplitShort, kSplit, kPlane, kLeaf, kProp };

    if (!g_hkKeycodeOk) {
        g_hkKeycodeOk = hkSolverCheckKeycode(4);
        if (!g_hkKeycodeOk) return;
    }
    hkMoppState* st = stIn;

    for (;;) {
        uint32_t op = p[0];
        axis = 999;
        int mode = kNone;

        switch (op) {
        if (0) {
        case 0x13:
            lo = (float)(p[1] << 1); hi = (float)(p[2] << 1);
            a = ray[2] + ray[1]; b = ray[6] + ray[5];
            skipHi = p[3]; p += 4; skipLo = 0;
        } else if (0) {
        case 0x14:
            lo = (float)(int)(p[1] * 2 - 0xff); hi = (float)(int)(p[2] * 2 - 0xff);
            a = ray[1] - ray[2]; b = ray[5] - ray[6];
            skipHi = p[3]; p += 4; skipLo = 0;
        } else if (0) {
        case 0x15:
            lo = (float)(p[1] << 1); hi = (float)(p[2] << 1);
            a = ray[2] + ray[0]; b = ray[6] + ray[4];
            skipHi = p[3]; p += 4; skipLo = 0;
        } else if (0) {
        case 0x16:
            lo = (float)(int)(p[1] * 2 - 0xff); hi = (float)(int)(p[2] * 2 - 0xff);
            a = ray[0] - ray[2]; b = ray[4] - ray[6];
            skipHi = p[3]; p += 4; skipLo = 0;
        } else if (0) {
        case 0x17:
            lo = (float)(p[1] << 1); hi = (float)(p[2] << 1);
            a = ray[1] + ray[0]; b = ray[5] + ray[4];
            skipHi = p[3]; p += 4; skipLo = 0;
        } else if (0) {
        case 0x18:
            lo = (float)(int)(p[1] * 2 - 0xff); hi = (float)(int)(p[2] * 2 - 0xff);
            a = ray[0] - ray[1]; b = ray[4] - ray[5];
            skipHi = p[3]; p += 4; skipLo = 0;
        } else if (0) {
        case 0x19:
            lo = (float)(p[1] * 3); hi = (float)(p[2] * 3);
            a = (ray[2] + ray[1]) + ray[0]; b = (ray[6] + ray[5]) + ray[4];
            skipHi = p[3]; p += 4; skipLo = 0;
        } else if (0) {
        case 0x1a:
            lo = (float)(int)((p[1] - 0x55) * 3); hi = (float)(int)((p[2] - 0x55) * 3);
            a = (ray[1] + ray[0]) - ray[2]; b = (ray[5] + ray[4]) - ray[6];
            skipHi = p[3]; p += 4; skipLo = 0;
        } else if (0) {
        case 0x1b:
            lo = (float)(int)((p[1] - 0x55) * 3); hi = (float)(int)((p[2] - 0x55) * 3);
            a = (ray[0] - ray[1]) + ray[2]; b = (ray[4] - ray[5]) + ray[6];
            skipHi = p[3]; p += 4; skipLo = 0;
        } else if (0) {
        case 0x1c:
            lo = (float)(int)((p[1] - 0xaa) * 3); hi = (float)(int)((p[2] - 0xaa) * 3);
            a = (ray[0] - ray[1]) - ray[2]; b = (ray[4] - ray[5]) - ray[6];
            skipHi = p[3]; p += 4; skipLo = 0;
        } else if (0) {
        case 0x20: case 0x21: case 0x22:
            skipHi = p[2];
            axis = op - 0x20;
            p += 3;
            hi = (float)p[-2];
            lo = hi + 1.0f;
            a = ray[axis]; b = ray[axis + 4];
            skipLo = 0;
        } else if (0) {
        case 0x23: case 0x24: case 0x25:
            lo = (float)p[1]; hi = (float)p[2];
            axis = op - 0x23;
            a = ray[axis];
            p += 7;
            b = ray[axis + 4];
            skipLo = (p[-4] << 8) + p[-3];
            skipHi = (p[-2] << 8) + p[-1];
        } else {
        case 0x10: case 0x11: case 0x12:
            axis = op - 0x10;
            lo = (float)p[1]; hi = (float)p[2];
            a = ray[axis]; b = ray[axis + 4];
            skipHi = p[3]; p += 4; skipLo = 0;
        }
        if (b < hi && a < hi) {
            p += skipLo;
            continue;
        }
        p += skipHi;
        if (a > lo && b > lo) continue;
        {
                float cal = a - lo;      // local_2c4
                float cah = a - hi;      // local_2bc
                float cbl = b - lo;      // local_2b4
                float cbh = b - hi;
                for (int i = 0; i < 8; i++) rayCopy[i] = ray[i];
                if (cal < cbl) {
                    if (cbl * cal < 0.0f) {
                        t = cal / (cal - cbl);
                        u = 1.0f - t;
                        rayCopy[4] = t * ray[4] + u * ray[0];
                        rayCopy[5] = u * ray[1] + t * ray[5];
                        rayCopy[6] = u * ray[2] + t * ray[6];
                        rayCopy[7] = u * ray[3] + t * ray[7];
                    }
                    queryRay(st, p + (skipLo - skipHi), rayCopy);
                    if (cbh * cah < 0.0f) {
                        t = cah / (cah - cbh);
                        u = 1.0f - t;
                        ray[0] = t * ray[4] + u * ray[0];
                        ray[1] = u * ray[1] + t * ray[5];
                        ray[2] = u * ray[2] + t * ray[6];
                        ray[3] = u * ray[3] + t * ray[7];
                    }
                    if (m_hitFraction < 1.0f) {
                        float f = m_hitFraction, g = 1.0f - f;
                        MoppV hit;
                        hit.x = f * m_rayInput.m_to[0] + g * m_rayInput.m_from[0];
                        hit.y = f * m_rayInput.m_to[1] + g * m_rayInput.m_from[1];
                        hit.z = f * m_rayInput.m_to[2] + g * m_rayInput.m_from[2];
                        hit.w = f * m_rayInput.m_to[3] + g * m_rayInput.m_from[3];
                        ((MoppV*)(ray + 4))->setSub4(hit, *(const MoppV*)m_code->m_offset);
                        ((MoppV*)(ray + 4))->mul4(st->m_scale);
                        ((MoppV*)(ray + 4))->sub4(*(const MoppV*)st->m_off);
                        if (axis < 3 && ray[axis + 4] < hi) return;
                    }
                } else {
                    if (cbh * cah < 0.0f) {
                        t = cah / (cah - cbh);
                        u = 1.0f - t;
                        rayCopy[4] = t * ray[4] + u * ray[0];
                        rayCopy[5] = u * ray[1] + t * ray[5];
                        rayCopy[6] = u * ray[2] + t * ray[6];
                        rayCopy[7] = u * ray[3] + t * ray[7];
                    }
                    queryRay(st, p, rayCopy);
                    if (cbl * cal < 0.0f) {
                        t = cal / (cal - cbl);
                        u = 1.0f - t;
                        ray[0] = u * ray[0] + t * ray[4];
                        ray[1] = u * ray[1] + t * ray[5];
                        ray[2] = u * ray[2] + t * ray[6];
                        ray[3] = u * ray[3] + t * ray[7];
                    }
                    if (m_hitFraction < 1.0f) {
                        float f = m_hitFraction, g = 1.0f - f;
                        MoppV hit;
                        hit.x = f * m_rayInput.m_to[0] + g * m_rayInput.m_from[0];
                        hit.y = f * m_rayInput.m_to[1] + g * m_rayInput.m_from[1];
                        hit.z = f * m_rayInput.m_to[2] + g * m_rayInput.m_from[2];
                        hit.w = f * m_rayInput.m_to[3] + g * m_rayInput.m_from[3];
                        ((MoppV*)(ray + 4))->setSub4(hit, *(const MoppV*)m_code->m_offset);
                        ((MoppV*)(ray + 4))->mul4(st->m_scale);
                        ((MoppV*)(ray + 4))->sub4(*(const MoppV*)st->m_off);
                        if (axis < 3 && lo < ray[axis + 4]) return;
                    }
                    p += skipLo - skipHi;
                }
        }
        continue;

        if (0) {
        case 0x29: case 0x2a: case 0x2b:
            ax = op - 0x29;
            a = ((float)(int)((((p[1] << 8) + p[2]) << 8) + p[3]) * m_invScale) * st->m_scale - ((float*)st)[ax];
            b = ((float)(int)((((p[4] << 8) + p[5]) << 8) + p[6]) * m_invScale) * st->m_scale - ((float*)st)[ax];
            p += 7;
        } else {
        case 0x26: case 0x27: case 0x28:
            ax = op - 0x26;
            a = (float)p[1];
            b = (float)p[2];
            p += 3;
        }
        fa = ray[ax]; fb = ray[ax + 4];
        if (fa < fb) {
            if (fb < a) return;
            if (fa > b) return;
            hiIdx = 0;
        } else {
            if (fa < a) return;
            if (fb > b) return;
            hiIdx = 1;
        }
        {
            MoppV c0 = ((MoppV*)ray)[0];
            MoppV c1 = ((MoppV*)ray)[1];
            d = fa - b;
            if (d * (fb - b) < 0.0f) {
                MoppV* q = (MoppV*)ray + (1 - hiIdx);
                t = d / (d - (fb - b));
                u = 1.0f - t;
                q->x = c0.x * u + c1.x * t;
                q->y = c0.y * u + c1.y * t;
                q->z = c0.z * u + c1.z * t;
                q->w = c0.w * u + c1.w * t;
            }
            fa = fa - a;
            if (fa * (fb - a) < 0.0f) {
                MoppV* q = (MoppV*)ray + hiIdx;
                t = fa / (fa - (fb - a));
                u = 1.0f - t;
                q->x = c0.x * u + c1.x * t;
                q->y = c0.y * u + c1.y * t;
                q->z = c0.z * u + c1.z * t;
                q->w = c0.w * u + c1.w * t;
            }
        }
        continue;

        case 5: p += p[1] + 2; continue;
        case 6: p += (uint32_t)p[1] * 0x100 + p[2] + 3; continue;
        case 7: p += (uint32_t)((p[1] << 8) + p[2]) * 0x100 + p[3] + 4; continue;
        case 1: case 2: case 3: case 4: {
            float x = (float)p[1], y = (float)p[2], z = (float)p[3];
            float f = (float)(1 << op);
            ((MoppV*)ray)->setSub3(*(MoppV*)ray, x, y, z);
            ((MoppV*)(ray + 4))->setSub3(*(MoppV*)(ray + 4), x, y, z);
            ((MoppV*)ray)->mul4(f);
            ((MoppV*)(ray + 4))->mul4(f);
            local.m_off[0] = x + st->m_off[0];
            local.m_off[1] = y + st->m_off[1];
            local.m_off[2] = z + st->m_off[2];
            local.m_off[3] = st->m_off[3];
            local.m_off[0] = local.m_off[0] * f;
            local.m_off[1] = local.m_off[1] * f;
            local.m_off[2] = local.m_off[2] * f;
            local.m_off[3] = local.m_off[3] * f;
            local.m_shift = st->m_shift + (int)op;
            p += 4;
            local.m_scale = f * st->m_scale;
            local.m_prop[0] = st->m_prop[0];
            local.m_primOffset = st->m_primOffset;
            st = &local;
            continue;
        }
        case 9: {
            uint32_t v = p[1];
            if (st != &local) { local.copyFrom(*st); st = &local; }
            local.m_primOffset += v;
            p += 2;
            continue;
        }
        case 10: {
            uint32_t v = (p[1] << 8) + p[2];
            if (st != &local) { local.copyFrom(*st); st = &local; }
            local.m_primOffset += v;
            p += 3;
            continue;
        }
        case 0xb: {
            uint32_t v = ((((((p[1] << 8) + p[2]) << 8) + p[3]) << 8) + p[4]);
            if (st != &local) { local.copyFrom(*st); st = &local; }
            local.m_primOffset = v;
            p += 5;
            continue;
        }
        case 0x60: case 0x61: case 0x62: case 0x63:
            local.m_prop[op - 0x60] = p[1];
            p += 2;
            mode = kProp; break;
        case 0x64: case 0x65: case 0x66: case 0x67:
            local.m_prop[op - 0x64] = (p[1] << 8) + p[2];
            p += 3;
            mode = kProp; break;
        case 0x68: case 0x69: case 0x6a: case 0x6b:
            local.m_prop[op - 0x68] = ((((((p[1] << 8) + p[2]) << 8) + p[3]) << 8) + p[4]);
            p += 5;
            mode = kProp; break;
        default: {
            char textBuf[0x200];
            hkOstream_s0110_2010 os(textBuf, 0x200, true);
            os << "Unknown command - This mopp data has been corrupted (check for memory trashing), or an hkMoppBvTreeShape has been pointed at invalid mopp data.\n";
            hkError::s_instance->message(3, 0x1298fedd, textBuf, ".\\collide\\mopp\\machine\\hkMoppLongRayVirtualMachine.cpp", 0x1c9);
            continue;
        }
        case 0x50: skipHi = p[1]; mode = kLeaf; break;
        case 0x51: skipHi = (p[1] << 8) + p[2]; mode = kLeaf; break;
        case 0x52: skipHi = ((((p[1] << 8) + p[2]) << 8) + p[3]); mode = kLeaf; break;
        case 0x53: skipHi = p[4] + (uint32_t)((p[1] << 8) + p[2]) * 0x10000 + (uint32_t)p[3] * 0x100; mode = kLeaf; break;
        case 0x30: case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
        case 0x38: case 0x39: case 0x3a: case 0x3b: case 0x3c: case 0x3d: case 0x3e: case 0x3f:
        case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47:
        case 0x48: case 0x49: case 0x4a: case 0x4b: case 0x4c: case 0x4d: case 0x4e: case 0x4f:
            skipHi = op - 0x30;
            mode = kLeaf; break;
        case 0:
            return;
        }

        // ---- ops 0x60..0x6b: property set ----
        if (mode == kProp) {
            int keep = local.m_prop[0];
            if (st != &local) { local.copyFrom(*st); st = &local; }
            local.m_prop[0] = keep;
            continue;
        }

        // ---- leaf: report primitive ----
        if (mode == kLeaf) {
            int key = (int)skipHi + st->m_primOffset;
            hkBool_s0110_2010 enabled;
            if (m_rayInput.m_rayShapeCollectionFilter) {
                if (!m_rayInput.m_rayShapeCollectionFilter->isCollisionEnabled(m_rayInput, *m_shapeCollection, key)) return;
            }
            char shapeBuf[0x100];
            const hkShape_s0110_2010* shape = m_shapeCollection->getChildShape(key, shapeBuf);
            if (m_output) {
                if (!shape->castRay(m_rayInput, *m_output)) return;
                m_hit = 1;
                m_hitFraction = m_output->m_hitFraction;
                m_output->m_shapeKey = key;
                return;
            }
            hkCdBody_s0110_2010 body;
            body.m_shape = shape;
            body.m_shapeKey = key;
            body.m_motion = ((const hkCdBodyMotionHolder*)m_cdBody)->m_motion;
            body.m_parent = m_cdBody;
            shape->castRayWithCollector(m_rayInput, body, *m_collector);
            m_hitFraction = m_collector->m_earlyOutHitFraction;
            return;
        }
    }
}

// @ 0x01102fc0
hkBool_s0110_2fc0 hkMoppLongRayVirtualMachine_s0110_2fc0::queryLongRay(const hkShapeCollection* collection, const hkMoppCode_s0110_2fc0* code, const hkShapeRayCastInput_s0110_2fc0& input, hkShapeRayCastOutput& output)
{
    m_output = &output;
    m_shapeCollection = collection;
    m_hitFraction = 1.0f;                                   // 0x3f800000
    m_code = code;
    float zero[4] = { 0.0f, 0.0f, 0.0f, 0.0f };             // esp+0x30..0x3c (ints 0)
    uint32_t zeroBits[4] = { 0, 0, 0, 0 };
    (void)zero;
    m_invScale = 1.0f / code->m_offset.w;                   // fdiv, rounded to float on fstp
    float s = code->m_offset.w * HK_MOPP_RANGE_SCALE;       // esp+0x44
    // Ray in MOPP space: (v - offset) * (scale * 2^-16), 4 components each for from and to.
    // X87-PRECISION: for from.x and from.y the (v-offset) difference stays in an 80-bit register and is multiplied
    // by s before being stored; every other component is stored to float after the subtraction and re-loaded.
    float fromTo[8];
    fromTo[2] = input.m_from.z - code->m_offset.z;
    fromTo[3] = input.m_from.w - code->m_offset.w;
    fromTo[4] = input.m_to.x - code->m_offset.x;
    fromTo[5] = input.m_to.y - code->m_offset.y;
    fromTo[6] = input.m_to.z - code->m_offset.z;
    fromTo[7] = input.m_to.w - code->m_offset.w;
    fromTo[0] = (input.m_from.x - code->m_offset.x) * s;    // X87-PRECISION: unrounded difference
    fromTo[1] = (input.m_from.y - code->m_offset.y) * s;    // X87-PRECISION: unrounded difference
    fromTo[2] = fromTo[2] * s;
    fromTo[3] = fromTo[3] * s;
    fromTo[4] = fromTo[4] * s;
    fromTo[5] = fromTo[5] * s;
    fromTo[6] = fromTo[6] * s;
    fromTo[7] = fromTo[7] * s;
    m_rayInput = input;                                     // 10 dwords
    m_hit.m_bool = 0;
    ((hkMoppLongRayVirtualMachine*)this)->queryRay((hkMoppState*)((const hkVector4*)zeroBits), code->m_data, (float*)fromTo);
    return m_hit;
}

// @ 0x01103140
void hkMoppLongRayVirtualMachine_s0110_2fc0::queryLongRay(const hkShapeCollection* collection, const hkMoppCode_s0110_2fc0* code, const hkShapeRayCastInput_s0110_2fc0& input, const hkCdBody_s0110_2fc0& body, hkRayHitCollector& collector)
{
    m_shapeCollection = collection;
    m_cdBody = &body;
    m_collector = &collector;
    m_output = 0;
    m_hitFraction = collector.m_earlyOutHitFraction;
    m_code = code;
    uint32_t zeroBits[4] = { 0, 0, 0, 0 };
    m_invScale = 1.0f / code->m_offset.w;
    float s = code->m_offset.w * HK_MOPP_RANGE_SCALE;
    float fromTo[8];
    fromTo[2] = input.m_from.z - code->m_offset.z;
    fromTo[3] = input.m_from.w - code->m_offset.w;
    fromTo[4] = input.m_to.x - code->m_offset.x;
    fromTo[5] = input.m_to.y - code->m_offset.y;
    fromTo[6] = input.m_to.z - code->m_offset.z;
    fromTo[7] = input.m_to.w - code->m_offset.w;
    fromTo[0] = (input.m_from.x - code->m_offset.x) * s;    // X87-PRECISION: unrounded difference
    fromTo[1] = (input.m_from.y - code->m_offset.y) * s;    // X87-PRECISION: unrounded difference
    fromTo[2] = fromTo[2] * s;
    fromTo[3] = fromTo[3] * s;
    fromTo[4] = fromTo[4] * s;
    fromTo[5] = fromTo[5] * s;
    fromTo[6] = fromTo[6] * s;
    fromTo[7] = fromTo[7] * s;
    m_rayInput = input;
    m_hit.m_bool = 0;
    ((hkMoppLongRayVirtualMachine*)this)->queryRay((hkMoppState*)((const hkVector4*)zeroBits), code->m_data, (float*)fromTo);
}
