// 0x00d49950: copies one effect component's settings onto another's (first read from the
// lifted il2c source, rewritten against the disassembly).

struct Vec3f { float x, y, z, w; };

// the settings sub-object at +0x0c of each component (getters on the source, setters on the target)
struct ISettings {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual int  GetI(int i);                    // +0x10
    virtual void SetI(int i, int v);             // +0x14
    virtual int  GetA();                         // +0x18
    virtual void SetA(int v);                    // +0x1c
    virtual int  GetB();                         // +0x20
    virtual void SetB(int v);                    // +0x24
    virtual void v28();
    virtual void SetC(int v);                    // +0x2c
    virtual int  GetD();                         // +0x30
    virtual void SetD(int v);                    // +0x34
    virtual float GetE();                        // +0x38
    virtual void SetE(float v);                  // +0x3c
};

struct Component {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual int  GetC(int* out);                 // +0x20
    char      pad04[8];
    ISettings mSettings;                         // +0x0c (vptr at +0x0c)

    int  F830c80(unsigned int i);                // 0x00830c80
    int  F830d10(unsigned int i);                // 0x00830d10
    Vec3f* F830d30(Vec3f* out, unsigned int i);  // 0x00830d30
    void F831170(unsigned int i, int v);         // 0x00831170
    int  F8311f0(unsigned int i, int v);         // 0x008311f0
    void F8312f0(unsigned int i, const Vec3f* v);// 0x008312f0
};

struct IComponentQuery {
    virtual void v00(); virtual void v04(); virtual void v08();
    virtual Component* Cast(unsigned int id);    // +0x0c
};

struct IEffectNode {
    virtual void s00(); virtual void s04(); virtual void s08(); virtual void s0c();
    virtual void s10(); virtual void s14(); virtual void s18(); virtual void s1c();
    virtual void s20(); virtual void s24(); virtual void s28(); virtual void s2c();
    virtual void s30(); virtual void s34();
    virtual const Vec3f* GetRange();             // +0x38
    virtual void s3c(); virtual void s40(); virtual void s44(); virtual void s48();
    virtual void s4c(); virtual void s50(); virtual void s54(); virtual void s58();
    virtual void s5c(); virtual void s60(); virtual void s64(); virtual void s68();
    virtual void s6c(); virtual void s70(); virtual void s74(); virtual void s78();
    virtual void s7c(); virtual void s80(); virtual void s84(); virtual void s88();
    virtual void s8c(); virtual void s90(); virtual void s94(); virtual void s98();
    virtual void s9c(); virtual void sa0(); virtual void sa4();
    virtual IComponentQuery* GetComponents();    // +0xa8

    IEffectNode* Find(unsigned int id, unsigned int b);   // 0x008105b0
};

template <class T> static inline const T& MaxRef(const T& a, const T& b) { return (a < b) ? b : a; }

// @ 0x00d49950
extern "C" void __cdecl FUN_00d49950(IEffectNode* parent, IEffectNode* node)
{
    IEffectNode* found = parent->Find(0x6283c92, 1);

    IComponentQuery* q = found->GetComponents();
    Component* src = q ? q->Cast(0x53eb526) : 0;
    IComponentQuery* q2 = node->GetComponents();
    Component* dst = q2 ? q2->Cast(0x53eb526) : 0;
    if (!src || !dst)
        return;

    ISettings* to = &dst->mSettings;
    ISettings* from = &src->mSettings;
    to->SetA(from->GetA());
    to->SetB(from->GetB());
    Vec3f v;
    to->SetC(src->GetC((int*)&v));
    to->SetD(from->GetD());
    to->SetE(from->GetE());

    const Vec3f* r = node->GetRange();
    v.x = r->x;
    v.z = r->z;
    const Vec3f* fr = found->GetRange();
    float range = fr->z - fr->x;
    float one = 1.0f;
    float scale = (v.z - v.x) / MaxRef(one, range);

    for (unsigned int i = 0; i < 8; i++) {
        to->SetI(i, from->GetI(i));
        dst->F831170(i, src->F830c80(i));
        src->F830d30(&v, i);
        v.x = v.x * scale;
        v.y = v.y * scale;
        dst->F8312f0(i, &v);
        dst->F8311f0(i, src->F830d10(i));
    }
}
