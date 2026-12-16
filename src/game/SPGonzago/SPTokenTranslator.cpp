// src/game/SPGonzago/SPTokenTranslator.cpp -- migrated from slice(s) s01049040, s0104a320 by tools/migrate/rewrite.py
// Object file: SPGonzago/SPTokenTranslator.obj.  Function bodies keep the slice's code; types, members and virtual calls use the
// canonical headers under src/game/include.  Each function keeps its '// @ 0xVA' marker.

#include "game/types.h"
#include "SP/cString.h"

// unnamed retail callees and globals (address in the comment)
extern int   g_attackRequestPlanetCount;
extern int   g_targetPlanetIndex;
#include <wchar.h>
#include <math.h>
struct SimCivObject_c7_s00b8_dab0 {  // defined in SPGonzago/SmallFunctions.cpp
    int GetRecordType();  // 0x00b8dab0
};
namespace SP { class cSPEditorSpeciesManager; }
namespace SP { SP::cSPEditorSpeciesManager* GetSpeciesManagerInstance(); }  // 0x00401090
struct cKey3;
struct cPlanetModel_s00b8_d190 {  // defined in SPGonzago/_at_00b80000.cpp
    cKey3* FUN_00b8e090();  // 0x00b8e090
};
namespace SP { class cPropertyList; }
namespace SP { class cString; }
namespace SP { extern "C" bool GetPropertyAsText(SP::cPropertyList const*, unsigned int, SP::cString*) throw(...); }  // 0x006a1360
namespace EA { namespace Hash { unsigned int FNV1_String16(wchar_t const*, unsigned int, int); } }  // 0x00932f30

// ---- items of slice s0104a320 begin (TODO(rewrite): local stubs, replace by canonical classes)
struct cString {
    void*          mpTableResource;   // +0x00 AutoRefCount<Resource>
    void*          mpLocalString;     // +0x04 eastl::basic_string<wchar_t>*
    const wchar_t* mpSourceCStr;      // +0x08
    unsigned int   mPlaceholderId;    // +0x0c
    bool           mbHasTokens;       // +0x10
    unsigned int   mTableId;          // +0x14
    unsigned int   mInstanceId;       // +0x18
    void assign(const wchar_t* text);
    void assign(const cString& other);
    const wchar_t* c_str();
};
struct cStringVector {
    cString* mpBegin;                 // +0x00
    cString* mpEnd;                   // +0x04
    cString* mpCapacity;              // +0x08
    void*    mAllocator;              // +0x0c
    int size() const { return (int)(mpEnd - mpBegin); }
    cString& at(int i) { return mpBegin[i]; }
};
struct cStarRecord;
struct cPlanetRecord;
struct cSpeciesProfile;
struct cCivData;
struct cEmpire;
struct cVehicle;
struct cBuilding;
struct cSPSpaceInventoryItem;
struct cSPSpaceToolData;
struct cSPSpaceEconomyTuning;
struct cSPMission;
struct cSPGameDataUFO;
void     Locale_SetNumberString(float v, wchar_t* out, int cap, int flags);
void     Locale_SetIntString(int v, int sign, wchar_t* out, int cap);
extern "C" void*    SpaceGameGet(uint32_t key) throw(...);
extern "C" void*    GetSpaceRelationshipTuning() throw(...);
void*    GetMissionManager(int a);
bool     GetPropertyAsKeyInstance(void* prop, uint32_t id, void** out);
bool     GetPropertyAsInt(void* localStr, uint32_t id, void** out);
cCivData*        GetPlayerEmpire();
int      cSPMission_GetNumNonEventMissions(void* mgr);
int      cSPSpaceToolData_GetUseCost(cSPSpaceToolData* t);
int      cSPSpaceEconomyTuning_GetPeaceOfferPrice(cSPSpaceEconomyTuning* t, int idx, cEmpire* e);
int      cSPSpaceEconomyTuning_CalcAttackRequestCost(cSPSpaceEconomyTuning* t, int v);
uint32_t SPIDFromName(const char* group, uint32_t id, const wchar_t* name);
const wchar_t* cSPEditorVerbIconTray_IsMaxValue(void* cell);        // cell text formatter
void     SetOutputString(cString* out, const wchar_t* s);
void*    GetPlayerInventory(void* game);
void*    GetToolFromToolID(void* inv, void* key);
bool     InventoryHasItem(void* inv, void* key);
void*    GetPlayerTribe(void* game);
void*    GetBadgeName(void* tribe, void* key, cString* out);
void*    GetAvatar(void* tribe);
void*    GetEmpireCities(void* civ);                  // cCivData::GetCities -> cString*
void*    GetHomePlanet(void* empire);
void*    GetSpeciesOfEmpire(void* empire);
void     GetSpeciesUiName(void* species, cString* out);
void*    GetPlanetName(void* planet);                 // FUN_00ecdba0 -> const wchar_t**
void     TerraformingManager(void* planet);
int      GetTerraformingLevel(void* planet);          // FUN_00bbc670
int      GetTechLevelIndex();                         // FUN_00b8dab0
int      GetStarTimeAlt(void* star);                  // FUN_00ffc4e0
int      GetConversationValueA(uint32_t key);         // FUN_00fe66f0
int      GetConversationValueB(uint32_t key);         // FUN_00fe6770
const wchar_t* GetUfoName(void* ufo);                 // FUN_00fe4230
const wchar_t* GetObjectName(void* obj);              // virtual +0x28
const wchar_t* GetBuildingName(void* b);              // virtual +0x74
const wchar_t* GetNounName(void* noun);               // FUN_00bb9de0
void*    InterfaceCast(void* obj, int kind);          // EA::COM::interface_cast
int      PlantCargoKind(void* cargo);                 // FUN_00b8f860
int      SpeciesDietKind(void* species);              // cSpeciesProfile::mHasRoots
int      CountListElems(void* list);                  // FUN_00acd9d0
extern "C" int      FUN_00ace2c0(void* mgr) throw(...);                    // FUN_00ace2c0
void     BuildUnlockList(uint32_t key, void* outVector);// FUN_00b3d3d0 + FUN_0103d110
void     FormatUnlockLine(cString* out, const wchar_t* fmt, const wchar_t* name);
bool     MissionTranslateToken(void* mission, uint32_t hash, const wchar_t* token, cString* out);
struct cSpaceTokenTranslator;
bool     BaseTranslateToken(cSpaceTokenTranslator*, uint32_t hash, const wchar_t* token, cString* out);
bool     MissionHasProperty(void* mission, uint32_t id);
bool     MissionPropertyUnlocked(void* mission, uint32_t id);
int      CountEmpireLevels();
float    EmpireLevel(int i);
bool     SameEmpireLevel(float a, float b);
int      CountAnimalSpecies(void* planet);
int      CountToolList(void* game);
void*    AttackPlanetAt(int idx);
void*    GetAvatarCiv(void* avatar);
int      SpeciesHerbivore(void* species);
int      AnimalCargoJump(void* cargo);
int      AnimalCargoHerbivore(void* cargo);
int      AnimalCargoType(void* cargo);
int      GetPlayerTribeIndex();
int      cSPSpaceEconomyTuning_GetTradeCaptureOfferPrice(cSPSpaceEconomyTuning* t, int idx);
void     FUN_01049f90(cString* out);
extern int   g_attackRequestPlanetCount;
extern int   g_targetPlanetIndex;
struct cGameTokenTranslator {
    virtual bool TranslateTokenBase(uint32_t hash, const wchar_t* token, cString* out); // +0x10
    void* mPad04;                     // +0x04
    void* mPropList;                  // +0x08 AutoRefCount<cPropertyList>
};

void     __cdecl Locale_SetNumberStringD(double v, wchar_t* out, int cap, const wchar_t* fmt);  // 0x00881ea0
void     __cdecl Locale_SetNumberString64(__int64 v, wchar_t* out, int cap);                  // 0x00881ae0
struct __declspec(align(4)) NumBuf { wchar_t s[0x40]; };
static __forceinline void outNumberF(cString* out, float v)
{
    NumBuf buf;
    Locale_SetNumberStringD(v, buf.s, 0x40, 0);
    buf.s[0x3f] = 0;
    out->assign(buf.s);
}
#define outNumber(out_, v_) outNumberF((out_), (float)(v_))
#define outInt(out_, v_) do { NumBuf buf_; Locale_SetNumberString64((__int64)(v_), buf_.s, 0x40); buf_.s[0x3f] = 0; (out_)->assign(buf_.s); } while (0)
static const wchar_t* cellText(cString* c)
{
    return cSPEditorVerbIconTray_IsMaxValue(c);
}
static cString& cellAt(cStringVector& v, int i)
{
    if (i < 0) i = 0;
    if (i >= v.size()) i = 0;
    return v.at(i);
}
static cString g_nameString;
static cString* nameString(uint32_t id, const wchar_t* text)
{
    g_nameString.mTableId = id;
    g_nameString.mpSourceCStr = text;
    return &g_nameString;
}
// ---- items of slice s0104a320 end

// ---- items of slice s01049040 begin (TODO(rewrite): local stubs, replace by canonical classes)
extern const wchar_t kEmptyString16[];                          // 0x013ec468 (L"")
struct WString
{
	wchar_t* mpBegin;
	wchar_t* mpEnd;
	wchar_t* mpCapacity;
	WString& operator=(const WString& other);                     // 0x0057cb60
};
struct cString_s0104_9040
{
	uint32_t data[5];
	cString_s0104_9040();                                                  // 0x006b5060
	~cString_s0104_9040();                                                 // 0x006b5240
	bool Load(uint32_t tableID, uint32_t instanceID, int flags);// 0x006b54b0
	const wchar_t* GetText();                                   // 0x006b55c0
};
void operator delete(void* p);                                  // 0x00f47380
struct cStringVector_s0104_9040
{
	cString_s0104_9040* mpBegin;                                           // +0x00
	cString_s0104_9040* mpEnd;                                             // +0x04
	cString_s0104_9040* mpCapacity;                                        // +0x08
	uint32_t mField0C;                                          // +0x0c
	uint32_t mField10;                                          // +0x10

	cStringVector_s0104_9040() : mpBegin(0), mpEnd(0), mpCapacity(0) {}
	~cStringVector_s0104_9040()
	{
		cString_s0104_9040* end = mpEnd;
		for (cString_s0104_9040* p = mpBegin; p < end; ++p)
			p->~cString_s0104_9040();
		if (mpBegin && ((int*)mpBegin)[-1] != 0)
			operator delete(mpBegin);
	}
	int Size() const { return (int)(mpEnd - mpBegin); }
	void Index(uint32_t count);                                 // 0x00e2ca70
};
struct cKey3
{
	uint32_t m0, m4, m8;
};
struct cGameNounManager
{
	void* GetAvatar();                                          // 0x00b1fdb0
};
struct cPlanetRecord_s0104_9040
{
	cGameNounManager* GetNounManager();                         // 0x00b8de30
};
struct cStarManager
{
	void* GetEmpireByID(int id);                                // 0x00ba9370
};
cStarManager* StarManager();                                    // 0x00b3d2a0
struct cCivData_s0104_9040
{
	WString* GetCities();                                       // 0x005c65e0 (returns &this->mCities)
};
struct cSpeciesProfile_s0104_9040
{
	void GetUiName(WString* out);                               // 0x004da330
};
struct cSPEditorSpeciesManager
{
	cSpeciesProfile_s0104_9040* GetProfile(cKey3* key);                    // 0x004df550
};
namespace Simulator {
class cCivTokenTranslator
{
public:
	cCivTokenTranslator();                                      // 0x00b32470
	virtual ~cCivTokenTranslator();                             // 0x00b32490
	virtual void v04();                                         // slot 1
	virtual void v08();                                         // slot 2
	virtual void v0c();                                         // slot 3
	virtual bool TranslateToken(const wchar_t* token, WString* out);   // slot 4, 0x00b324f0
	uint32_t mField04;                                          // +0x04
	uint32_t mField08;                                          // +0x08
};  // namespace Simulator
}
class cSpaceTokenTranslator_s0104_9040 : public Simulator::cCivTokenTranslator
{
public:
	virtual void v14();                                         // slot 5 (0x010829f0)

	void* mpPlanet;                                             // +0x0c
	void* mpStar;                                               // +0x10
	void* mpItem;                                               // +0x14
	void* mpMission;                                            // +0x18
	void* mpEmpire;                                             // +0x1c
	void* mpEmpire2;                                            // +0x20
	void* mpSpeciesProfile;                                     // +0x24
	void* mpBuilding;                                           // +0x28
	void* mpVehicle;                                            // +0x2c
	void* mpUFO;                                                // +0x30
	void* mpGenericName;                                        // +0x34
	int mCount;                                                 // +0x38
	int mField3C;                                               // +0x3c
	float mField40;                                             // +0x40
	uint32_t mField44;                                          // +0x44
	int mField48;                                               // +0x48
	cStringVector_s0104_9040 mTechLevelString;                             // +0x4c
	cStringVector_s0104_9040 mTerraformingLevelString;                     // +0x60
	cStringVector_s0104_9040 mAnimalTypeString;                            // +0x74
	cStringVector_s0104_9040 mPlantTypeString;                             // +0x88
	cString_s0104_9040 mMoneyFormatString;                                 // +0x9c
	cString_s0104_9040 mUiSpaceName;                                       // +0xb0

	cSpaceTokenTranslator_s0104_9040();                                    // 0x0104a020
	virtual ~cSpaceTokenTranslator_s0104_9040();                           // 0x0104a210

	const wchar_t* FUN_01049f50(int index);                     // 0x01049f50
	void FUN_01049f90(WString* out);                            // 0x01049f90
};
// ---- items of slice s01049040 end

// @ 0x01049f90
void cSpaceTokenTranslator_s0104_9040::FUN_01049f90(WString* out)
{
	((eastl::basic_string<wchar_t, eastl::allocator>*)out)->assign(kEmptyString16, kEmptyString16);
	if (mpPlanet)
	{
		if (((SimCivObject_c7_s00b8_dab0*)mpPlanet)->GetRecordType() > 1)
		{
			if (((SimCivObject_c7_s00b8_dab0*)mpPlanet)->GetRecordType() == 5)
			{
				cCivData_s0104_9040* civ = (cCivData_s0104_9040*)StarManager()->GetEmpireByID(
				                    (int)((cPlanetRecord_s0104_9040*)mpPlanet)->GetNounManager()->GetAvatar());
				if (civ)
					*out = *civ->GetCities();
			}
			else
			{
				cSpeciesProfile_s0104_9040* profile =
				    ((cSPEditorSpeciesManager*)SP::GetSpeciesManagerInstance())->GetProfile(((cPlanetModel_s00b8_d190*)mpPlanet)->FUN_00b8e090());
				if (profile)
					profile->GetUiName(out);
			}
		}
	}
}

// @ 0x0104a210
cSpaceTokenTranslator_s0104_9040::~cSpaceTokenTranslator_s0104_9040()
{
}

// ---- retail-shaped helpers for 0x0104a320 (callees named by address)
#define C7_V4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
struct C7Key { uint32_t inst, type, group; C7Key(uint32_t i, uint32_t t, uint32_t g) : inst(i), type(t), group(g) {} };
struct C7Out {
    wchar_t* mpBegin; wchar_t* mpEnd; wchar_t* mpCap;
    void Assign(const wchar_t* s);                             // 0x005c3d90
    void AssignRange(const wchar_t* b, const wchar_t* e);      // 0x00423650
    void Copy(const C7Out& o);                                 // 0x0057cb60
    void Clear();                                              // 0x005726c0
    void Append(const wchar_t* s);                             // 0x00599bb0
};
struct C7CStr {
    uint32_t d[5];
    C7CStr();                                                  // 0x006b5060
    C7CStr(uint32_t table, uint32_t inst, const wchar_t* text);// 0x006b5770
    ~C7CStr();                                                 // 0x006b5240
    const wchar_t* GetText();                                  // 0x006b55c0
};
struct __declspec(align(4)) C7Buf { wchar_t s[0x40]; };
struct C7Tool { C7_V4(a) C7_V4(b) virtual void c0(); virtual void c1(); virtual const wchar_t* Name(); };  // +0x28
struct C7Inv {
    C7_V4(a) C7_V4(b) C7_V4(c) C7_V4(d) C7_V4(e) C7_V4(f) C7_V4(g) virtual void h0();
    virtual bool Has(const C7Key& k);                          // +0x74
    C7Tool* Tool(const C7Key& k);                              // 0x00ff3d40
};
struct C7Conv {
    bool     Unlocked(uint32_t k);                             // 0x00fe4180
    int      Val4230(uint32_t k);                              // 0x00fe4230
    uint32_t ValA(uint32_t k);                                 // 0x00fe66f0
    uint32_t ValB(uint32_t k);                                 // 0x00fe6770
    int      Index();                                          // 0x00fe42a0
    void     Badge(uint32_t k, C7Out* out);                    // 0x00fe4710
};
struct C7Vec { void** b; void** e; };
struct C7Game {
    char pad[0x30]; char* m30;
    C7Inv*  Inv();                                             // 0x00a1ad60
    C7Conv* Conv();                                            // 0x00bfc5f0
};
struct C7E12 { int a, b, c; };
struct C7Home {
    C7Out* Name();                                             // 0x00ecdba0
};
struct C7Species {
    char pad[0x57c]; uint32_t mDiet; char pad2[0x608 - 0x580]; uint32_t m608; uint32_t m60c;
    void UiName(C7Out* out);                                   // 0x004da330
};
struct C7Empire {
    C7Out*     Cities();                                       // 0x005c65e0
    C7Home*    Home();                                         // 0x00c31730
    C7Species* Species();                                      // 0x00c30c80
    int        Count();                                        // 0x00c30cb0
};
struct C7Planet {
    char pad[0x2c]; uint32_t mFlags; char pad2[0xd0 - 0x30]; C7E12* mB; C7E12* mE;
    int    Tech();                                             // 0x00b8dab0
    C7Out* Name();                                             // 0x00ecdba0
};
struct C7Noun {
    void* Avatar();                                            // 0x00b1fdb0
    C7Out* Name();                                             // 0x00bb9de0
};
struct C7Rec {
    C7Noun* Noun();                                            // 0x00b8de30
};
struct C7Star {
    C7Out* Name();                                             // 0x00bb9de0
};
struct C7MapNode { char pad[0x14]; void* val; };
struct C7MapIt {
    C7MapNode* n;
    void Next();                                               // 0x01022b90
};
struct C7Map { void* pad; C7MapNode* hdrSelf; C7MapNode* left; };
struct C7StarMgr {
    C7Map*    Empires();                                       // 0x00ba6430
    C7Rec*    Record(uint32_t id);                             // 0x00ba6dc0
    C7Empire* EmpireOf(void* avatar);                          // 0x00ba9370
};
struct C7Rel {
    bool Contact(void* a, void* b);                            // 0x00d01ff0
};
struct C7Nouns {
    C7Vec* ListA();                                            // 0x00ace2c0
    C7Vec* ListB();                                            // 0x00acd9d0
};
struct C7IdVec {
    uint32_t* b; uint32_t* e; uint32_t* c;
    C7IdVec() : b(0), e(0), c(0) {}
    ~C7IdVec();                                                // 0x004e1bf0
};
struct C7Miss {
    void Unlocks(uint32_t k, C7IdVec* v);                      // 0x0103d110
    bool Done(void* m);                                        // 0x01039990
    bool Done2(void* m, int x);                                // 0x01039520
};
struct C7Terra {
    int Level(void* p);                                        // 0x00bbc670
};
struct C7Tune { char pad[0x78]; int m78, m7c, m80; };
struct C7Econ {
    int Trade(int i);                                          // 0x0102fa30
    int Peace(int i, void* e);                                 // 0x01030930
    int Attack(void* p);                                       // 0x01030650
};
struct C7StarTime {
    float Timer(void* e, void* s);                             // 0x00ffc490
    int Time(void* e, void* s);                                // 0x00ffc4e0
};
struct C7MisMgr {
    int Count(int x);                                          // 0x00fedd80
};
struct C7ToolData {
    int Cost();                                                // 0x01050020
};
struct C7Plant {
    uint32_t Kind();                                           // 0x00b8f860
};
struct C7Animal {
    char pad[0x14];
    int mType;
    bool A();                                                  // 0x00ac0c30
    bool B();                                                  // 0x00ac0c50
};
struct C7PropTarget {
    void* p;
    void** Out();                                              // 0x00a16f40
};
struct C7Props { C7_V4(a) C7_V4(b) virtual void c0(); virtual void c1(); virtual void c2();
                 virtual void Get(uint32_t id, uint32_t type, void** out); };   // +0x2c
struct C7Unk { virtual void a0(); virtual void Release(); };
struct C7Fmt { C7_V4(a) C7_V4(b) virtual void c0();
               virtual C7Key Make(int mv, void* a, void* b, void* m); };     // +0x24
struct C7Fmt2 { virtual void a0(); virtual void a1(); virtual void a2();
                virtual void Run(int m48, uint32_t h, const C7Key& k, C7CStr* out); };  // +0x0c
struct C7Item { C7_V4(a) C7_V4(b) virtual void c0(); virtual void c1(); virtual const wchar_t* Name();  // +0x28
                char pad[0x30 - 4]; void* mProps; };
struct C7Bld { C7_V4(a) C7_V4(b) C7_V4(c) C7_V4(d) C7_V4(e) C7_V4(f) C7_V4(g) virtual void h0();
               virtual const wchar_t* Name(); };               // +0x74
struct C7Cnt { C7_V4(a) virtual void b0(); virtual void b1(); virtual void b2(); virtual bool HasProp(uint32_t id); };  // +0x1c
struct C7Mission {
    C7_V4(a) C7_V4(b) C7_V4(c) C7_V4(d) C7_V4(e) C7_V4(f) C7_V4(g) C7_V4(h) C7_V4(i) C7_V4(j)
    C7_V4(k) C7_V4(l) C7_V4(m) C7_V4(n) C7_V4(o) C7_V4(p) C7_V4(q) virtual void r0(); virtual void r1();
    virtual bool Translate(uint32_t h, C7Out* out);            // +0x118
    int Value();                                               // 0x00c451e0
};
struct C7Vehicle { char pad[0xcc8]; const wchar_t* mName; };
struct C7Ufo { char pad[0x7e0]; const wchar_t* mName; };

extern "C" {
C7Game*    C7_1002bd0();
C7Empire*  C7_1021240();
C7Empire*  C7_1021300();
void*      C7_10212a0();
C7StarMgr* C7_b3d2a0();
C7Rel*     C7_b3d2c0();
C7Nouns*   C7_b3d300();
C7Miss*    C7_b3d3d0();
C7Terra*   C7_b3d430();
C7Tune*    C7_10407c0();
C7Econ*    C7_102f810();
C7Props*   C7_67de30();
C7Fmt*     C7_aed4d0();
C7StarTime* C7_ffbe50();
C7MisMgr*  C7_feb9f0();
bool       C7_6a12a0(void* p, uint32_t id, uint32_t* out);
void       C7_6a1360(void* p, uint32_t id, C7CStr* out);
void       C7_410370(void* p, uint32_t id, int* out);
int        C7_c705c0(void* p, int x);
C7Plant*   C7_c60990(void* item);
C7Animal*  C7_c609b0(void* item);
C7ToolData* C7_c87070(void* item);
void       C7_1066630(C7Out* s, float* a, float* b);
uint32_t   C7_571cf0(const char* group);
void       C7_4e0850(C7Out* out, const wchar_t* fmt, const wchar_t* a);
uint32_t   C7_572c50(const wchar_t* s);
void       C7_881ea0(double v, wchar_t* buf, int cap, const wchar_t* fmt);
void       C7_881ae0(__int64 v, wchar_t* buf, int cap);
void       C7_b33c30(double v, wchar_t* buf, int cap);
}
extern uint32_t* g_C7List;      // 0x016decac
extern uint32_t* g_C7ListEnd;   // 0x016decb0

struct cSpaceTokenTranslator : Simulator::cCivTokenTranslator {
    C7Planet*  mPlanet;        // +0x0c
    C7Star*    mStar;          // +0x10
    C7Item*    mItem;          // +0x14
    C7Mission* mMission;       // +0x18
    C7Empire*  mEmpire;        // +0x1c
    C7Empire*  mEmpire2;       // +0x20
    C7Species* mSpecies;       // +0x24
    C7Bld*     mBuilding;      // +0x28
    C7Vehicle* mVehicle;       // +0x2c
    C7Ufo*     mUfo;           // +0x30
    const wchar_t* mGeneric;   // +0x34
    C7Cnt*     mCount;         // +0x38
    int        m3c;            // +0x3c
    float      m40;            // +0x40
    uint32_t   mKey;           // +0x44
    int        m48;            // +0x48
    cStringVector_s0104_9040 mTech;    // +0x4c
    cStringVector_s0104_9040 mTerra;   // +0x60
    cStringVector_s0104_9040 mAnimal;  // +0x74
    cStringVector_s0104_9040 mPlant;   // +0x88
    cString_s0104_9040 mUnknownTech;   // +0x9c
    cString_s0104_9040 mUi;            // +0xb0
    virtual bool TranslateToken(const wchar_t* token, cString* out);
};

#define C7_INT(v_)  { int iv_ = (v_); C7_881ae0((__int64)iv_, buf.s, 0x40); buf.s[0x3f] = 0; out->Assign(buf.s); return true; }
#define C7_INTX(v_) { C7_881ae0((__int64)(v_), buf.s, 0x40); buf.s[0x3f] = 0; out->Assign(buf.s); return true; }
#define C7_UINT(v_) { uint32_t iv_ = (v_); C7_881ae0((__int64)iv_, buf.s, 0x40); buf.s[0x3f] = 0; out->Assign(buf.s); return true; }
#define C7_SPID(id_, s_) { C7CStr cs_(C7_571cf0("SpaceGame"), (id_), (s_)); out->Assign(cs_.GetText()); return true; }
#define C7_SPIDN(id_, s_) { C7CStr cs_(C7_571cf0("SpaceGame"), (id_), (s_)); out->Assign(cs_.GetText()); }
#define C7_LIST(n_) \
    if ((uint32_t)(g_C7ListEnd - g_C7List) < (n_)) return true;

// @ 0x0104a320
bool cSpaceTokenTranslator::TranslateToken(const wchar_t* token, cString* out_)
{
    C7Out* out = (C7Out*)out_;
    C7Buf buf;
    uint32_t h = EA::Hash::FNV1_String16(token, 0x811c9dc5u, 1);
    switch (h) {
    case 0xeef69c2u: {
        C7Planet* p = mPlanet;
        if (!p) return true;
        cString_s0104_9040* s;
        if (p->mFlags & 0x800) s = &mUnknownTech;
        else s = &mTech.mpBegin[p->Tech()];
        out->Assign(s->GetText());
        return true;
    }
    case 0xdafe873u: {
        C7Planet* p = mPlanet;
        if (!p) return true;
        out->Assign(p->Name()->mpBegin);
        return true;
    }
    case 0x76e04c2u: {
        C7Cnt* m = mCount;
        if (!m) return true;
        uint32_t k;
        C7_6a12a0(m, 0x5107707, &k);
                C7Tool* t = C7_1002bd0()->Inv()->Tool(C7Key(k, 0, 0));
        if (!t) return true;
        out->Assign(t->Name());
        return true;
    }
    case 0x1702a67cu: {
        C7Planet* p = mPlanet;
        int v = 9999;
        if (p) v = C7_c705c0(p, 0);
        C7_INT(v)
    }
    case 0x19a99ac5u: {
        C7Empire* e = C7_1021300();
        if (!e) return true;
        out->Copy(*e->Cities());
        return true;
    }
    case 0x19566813u: {
        C7Empire* me = C7_1021300();
        int n = 0;
        C7Map* m = C7_b3d2a0()->Empires();
        C7MapIt it;
        it.n = m->left;
        C7MapNode* end = (C7MapNode*)&m->hdrSelf;
        for (; it.n != end; it.Next()) {
            void* e = it.n->val;
            if (e && e != me && C7_b3d2c0()->Contact(e, me))
                ++n;
        }
        C7_INT(n)
    }
    case 0x1d0ffcc4u: {
        C7Empire* e = C7_1021240();
        if (!e) return true;
        float f; float x;
        C7_1066630(e->Cities(), &f, &x);
        C7_881ea0(f, buf.s, 0x40, 0); buf.s[0x3f] = 0; out->Assign(buf.s);
        return true;
    }
    case 0x1dc3939fu: {
        C7Ufo* u = mUfo;
        if (u) { out->Assign(u->mName); return true; }
        out->Assign(L"Error: No UFO Name");
        return true;
    }
    case 0x3245123eu: {
        C7Cnt* m = mCount;
        if (!m) return true;
        uint32_t k;
        C7_6a12a0(m, 0x5107708, &k);
                C7Tool* t = C7_1002bd0()->Inv()->Tool(C7Key(k, 0, 0));
        if (!t) return true;
        out->Assign(t->Name());
        return true;
    }
    case 0x27647858u:
        C7_INT(C7_1002bd0()->Conv()->Val4230(mKey))
    case 0x36854075u:
        C7_INT(C7_feb9f0()->Count(0))
    case 0x38ea8121u: {
        C7CStr s;
        C7Item* it = mItem;
        if (it) C7_6a1360(it->mProps, 0x3c72dc4, &s);
        out->Assign(s.GetText());
        return true;
    }
    case 0x39be76f5u: {
        out->Assign(kEmptyString16);
        C7Plant* c = C7_c60990(mItem);
        int i;
        if (c) {
            i = 0;
            switch (c->Kind()) {
            case 0x6d60a1ccu: i = 2; break;
            case 0x3a8be428u: i = 0; break;
            case 0x29c388au:  i = 1; break;
            }
            out->Assign(mPlant.mpBegin[i].GetText());
            return true;
        }
        C7Species* sp = mSpecies;
        if (!sp) return true;
        i = 0;
        switch (sp->mDiet) {
        case 0xb8669ec9u: i = 1; break;
        case 0xbcd73e89u: i = 2; break;
        case 0x37148141u: break;
        default: break;
        }
        out->Assign(mPlant.mpBegin[i].GetText());
        return true;
    }
    case 0x3d592eecu:
        return true;
    case 0x3a474b32u:
        m40 = (float)C7_10407c0()->m78;
        out->Assign(mUi.GetText());
        return true;
    case 0x45454c4cu:
        m40 = (float)C7_10407c0()->m7c;
        out->Assign(mUi.GetText());
        return true;
    case 0x9468b53eu:
        m40 = (float)C7_10407c0()->m80;
        out->Assign(mUi.GetText());
        return true;
    case 0x4b25ed41u: {
        C7CStr s;
        C7Item* it = mItem;
        if (it) C7_6a1360(it->mProps, 0x3068d95d, &s);
        out->Assign(s.GetText());
        return true;
    }
    case 0x45de404cu: {
        if (!mCount) return true;
        uint32_t k;
        bool a;
        if (C7_6a12a0(mCount, 0x5107709, &k) && !C7_1002bd0()->Conv()->Unlocked(k)) a = true; else a = false;
        bool b;
        if (C7_6a12a0(mCount, 0x510770a, &k) && !C7_1002bd0()->Conv()->Unlocked(k)) b = true; else b = false;
        bool c;
        if (C7_6a12a0(mCount, 0x510770b, &k) && !C7_1002bd0()->Conv()->Unlocked(k)) c = true; else c = false;
        if (a && b) {
            if (c) C7_SPIDN(0x65b8f44, L"~commodity_badge_req~ and ~commodity_badge_and_req~ or ~commodity_badge_or_req~ badge")
            else C7_SPIDN(0x65b8f3d, L"~commodity_badge_req~ and ~commodity_badge_and_req~ badge")
        } else if (c) C7_SPIDN(0x65b8f36, L"~commodity_badge_req~ or ~commodity_badge_or_req~ badge")
        else C7_SPIDN(0x65bd251, L"~commodity_badge_req~ badge")
        return true;
    }
    case 0x59d5597fu: {
        if (!mCount) return true;
        uint32_t k;
        bool a;
        if (C7_6a12a0(mCount, 0x5107706, &k) && !C7_1002bd0()->Inv()->Has(C7Key(k, 0, 0))) a = true; else a = false;
        bool b;
        if (C7_6a12a0(mCount, 0x5107707, &k) && !C7_1002bd0()->Inv()->Has(C7Key(k, 0, 0))) b = true; else b = false;
        bool c;
        if (C7_6a12a0(mCount, 0x5107708, &k) && !C7_1002bd0()->Inv()->Has(C7Key(k, 0, 0))) c = true; else c = false;
        if (a && b) {
            if (c) C7_SPIDN(0x65b9960, L"~commodity_tool_req~ and ~commodity_tool_and_req~ or ~commodity_tool_or_req~")
            else C7_SPIDN(0x65b995c, L"~commodity_tool_req~ and ~commodity_tool_and_req~")
        } else if (c) C7_SPIDN(0x65b9958, L"~commodity_tool_req~ or ~commodity_tool_or_req~")
        else C7_SPIDN(0x65b9952, L"~commodity_tool_req~")
        return true;
    }
    case 0x5683c9f5u: {
        C7Item* it = mItem;
        int cost = 0x1538;
        if (it) {
            C7ToolData* t = C7_c87070(it);
            if (t) cost = t->Cost();
        }
        C7_b33c30(cost, buf.s, 0x40); buf.s[0x3f] = 0; out->Assign(buf.s);
        return true;
    }
    case 0x64b06c36u:
        C7_UINT(C7_1002bd0()->Conv()->ValA(mKey))
    case 0x64c46e43u: {
        C7Item* it = mItem;
        if (!it) return true;
        out->Assign(it->Name());
        return true;
    }
    case 0x6fcbce96u: {
        C7Empire* e = mEmpire;
        if (e) { out->Copy(*e->Cities()); return true; }
        out->Assign(L"Error: No Empire");
        return true;
    }
    case 0x692837bfu: {
        C7Vehicle* v = mVehicle;
        if (v) { out->Assign(v->mName); return true; }
        out->Assign(L"Error: No Vehicle Name");
        return true;
    }
    case 0x702299b5u: {
        C7Star* s = (C7Star*)mStar;
        float v = 7777.0f;
        if (s) v = C7_ffbe50()->Timer(C7_1021240(), s);
        C7_881ea0(v, buf.s, 0x40, 0); buf.s[0x3f] = 0;
        const wchar_t* e = buf.s;
        while (*e) ++e;
        out->AssignRange(buf.s, buf.s + (e - buf.s));
        return true;
    }
    case 0x834ff9d4u: {
        C7Vec* v = C7_b3d300()->ListA();
        C7_INT(v->e - v->b)
    }
    case 0x71037a25u: {
        C7Item* it = mItem;
        int v = 0;
        if (it) C7_410370(it->mProps, 0x3c72dc5, &v);
        C7_INT(v)
    }
    case 0x8805a225u: {
        C7Cnt* m = mCount;
        if (!m) return true;
        uint32_t k;
        C7_6a12a0(m, 0x5107709, &k);
        if (C7_1002bd0()->Conv()->Unlocked(k))
            C7_6a12a0(mCount, 0x510770a, &k);
        C7_1002bd0()->Conv()->Badge(k, out);
        return true;
    }
    case 0x88b17e38u: {
        out->Clear();
        C7IdVec list;
        C7_b3d3d0()->Unlocks(mKey, &list);
        if (list.b != list.e) {
            C7CStr hdr(C7_571cf0("SpaceGame"), 0x65b76ef, L"Unlocks:");
            out->Append(hdr.GetText());
            int n = (int)(list.e - list.b);
            for (int i = 0; i < n; i++) {
                uint32_t id = list.b[i];
                C7PropTarget pt; pt.p = 0;
                C7_67de30()->Get(id, 0x34d97fa, pt.Out());
                if (pt.p) {
                    C7CStr s;
                    C7_6a1360(pt.p, 0x3068d95d, &s);
                    C7_4e0850(out, L"\n%ls", s.GetText());
                }
                if (pt.p) ((C7Unk*)pt.p)->Release();
            }
        }
        return true;
    }
    case 0x88d3a6e0u: {
        C7Planet* p = mPlanet;
        if (!p) return true;
        out->Assign(mTerra.mpBegin[C7_b3d430()->Level(p)].GetText());
        return true;
    }
    case 0x8b7e6fd5u:
        out->Copy(*mStar->Name());
        return true;
    case 0x8dee7e1fu: C7_INT(C7_102f810()->Trade(0))
    case 0x8dee7e1cu: C7_INT(C7_102f810()->Trade(1))
    case 0x8dee7e1du: C7_INT(C7_102f810()->Trade(2))
    case 0x8dee7e1au: C7_INT(C7_102f810()->Trade(3))
    case 0x8dee7e1bu: C7_INT(C7_102f810()->Trade(4))
    case 0x93d63610u: {
        C7Empire* e = mEmpire2;
        if (e) { out->Copy(*e->Cities()); return true; }
        out->Assign(L"Error: No Empire");
        return true;
    }
    case 0x9446c931u: {
        uint32_t ids[11] = { 0x5ac5b01, 0x5ac5b1b, 0x5ac5b20, 0x5ac5b2e, 0x5ac5b58, 0x5ac5b5f,
                             0x5ac5b64, 0x5ac5b68, 0x5ac5b6f, 0x5ac5b73, 0x5ac5b78 };
        uint32_t id = ids[C7_1002bd0()->Conv()->Index()];
        C7CStr cs(0x2db6dad3, id, 0);
        out->Assign(cs.GetText());
        return true;
    }
    case 0xad26b2a3u: {
        C7Star* s = mStar;
        int v = 0x22b8;
        if (s) v = C7_ffbe50()->Time(C7_1021240(), s);
        C7_INT(v)
    }
    case 0xac984678u: {
        C7Species* sp = mSpecies;
        if (!sp) return true;
        sp->UiName(out);
        return true;
    }
    case 0x9df5e5b3u: {
        C7Vec* v = C7_b3d300()->ListB();
        C7_INTX(v->e - v->b)
    }
    case 0xaf289042u:
        C7_INTX(m3c)
    case 0xb4f91211u: {
        C7Planet* p = mPlanet;
        if (!p) return true;
        C7_INTX(p->mE - p->mB)
    }
    case 0xb11b4f0cu: {
        C7Empire* e = C7_1021300();
        if (!e) return true;
        if (!e->Species()) return true;
        e->Species()->UiName(out);
        return true;
    }
    case 0xb6d0fd01u:
        C7_LIST(1)
        out->Copy(*C7_b3d2a0()->Record(g_C7List[0])->Noun()->Name());
        return true;
    case 0xb6d0fd02u:
        C7_LIST(2)
        out->Copy(*C7_b3d2a0()->Record(g_C7List[1])->Noun()->Name());
        return true;
    case 0xb6d0fd03u:
        C7_LIST(3)
        out->Copy(*C7_b3d2a0()->Record(g_C7List[2])->Noun()->Name());
        return true;
    case 0xb6d0fd04u:
        C7_LIST(4)
        out->Copy(*C7_b3d2a0()->Record(g_C7List[3])->Noun()->Name());
        return true;
    case 0xbabe3de1u: {
        C7Cnt* m = mCount;
        if (!m) return true;
        uint32_t k;
        C7_6a12a0(m, 0x510770b, &k);
        C7_1002bd0()->Conv()->Badge(k, out);
        return true;
    }
    case 0xbe0a21a8u: {
        C7Empire* e = mEmpire;
        if (!e) { out->Assign(L"Error: No Empire"); return true; }
        C7Home* hp = e->Home();
        if (!hp) { out->Assign(L"Error: No Home Planet"); return true; }
        out->Copy(*hp->Name());
        return true;
    }
    case 0xbe20391au:
        out->Assign(mGeneric);
        return true;
    case 0xc7bc7862u: C7_INT(C7_102f810()->Peace(0, mEmpire))
    case 0xc7bc7861u: C7_INT(C7_102f810()->Peace(1, mEmpire))
    case 0xc7bc7860u: C7_INT(C7_102f810()->Peace(2, mEmpire))
    case 0xc7bc7866u: C7_INT(C7_102f810()->Peace(3, mEmpire))
    case 0xc7bc7867u: C7_INT(C7_102f810()->Peace(4, mEmpire))
    case 0xc81ef8beu: {
        uint32_t a = C7_1002bd0()->Conv()->ValA(mKey);
        uint32_t b = C7_1002bd0()->Conv()->ValB(mKey);
        C7_UINT(b - a)
    }
    case 0xcf241a44u: {
        if (!mCount) return true;
        uint32_t k;
        C7_6a12a0(mCount, 0x5107706, &k);
        C7Inv* inv = C7_1002bd0()->Inv();
                if (inv->Has(C7Key(k, 0, 0)))
            C7_6a12a0(mCount, 0x5107707, &k);
                C7Tool* t = C7_1002bd0()->Inv()->Tool(C7Key(k, 0, 0));
        if (!t) return true;
        out->Assign(t->Name());
        return true;
    }
    case 0xcfaec259u:
        C7_LIST(1)
        out->Copy(*C7_b3d2a0()->EmpireOf(C7_b3d2a0()->Record(g_C7List[0])->Noun()->Avatar())->Cities());
        return true;
    case 0xcfaec25au:
        C7_LIST(2)
        out->Copy(*C7_b3d2a0()->EmpireOf(C7_b3d2a0()->Record(g_C7List[1])->Noun()->Avatar())->Cities());
        return true;
    case 0xcfaec25bu:
        C7_LIST(3)
        out->Copy(*C7_b3d2a0()->EmpireOf(C7_b3d2a0()->Record(g_C7List[2])->Noun()->Avatar())->Cities());
        return true;
    case 0xcfaec25cu:
        C7_LIST(4)
        out->Copy(*C7_b3d2a0()->EmpireOf(C7_b3d2a0()->Record(g_C7List[3])->Noun()->Avatar())->Cities());
        return true;
    case 0xd020f18du: {
        C7Bld* b = mBuilding;
        if (b) { out->Assign(b->Name()); return true; }
        out->Assign(L"Error: No Building Name");
        return true;
    }
    case 0xda0e7227u: {
        C7Cnt* m = mCount;
        if (!m) return true;
        uint32_t k;
        C7_6a12a0(m, 0x510770a, &k);
        C7_1002bd0()->Conv()->Badge(k, out);
        return true;
    }
    case 0xd696f412u: {
        out->Assign(kEmptyString16);
        bool x = true, y = false, z = false;
        C7Animal* c = C7_c609b0(mItem);
        if (c) {
            x = c->A();
            y = c->B();
            z = c->mType == 6;
        } else {
            C7Species* sp = mSpecies;
            if (sp) { x = sp->m60c > 0; y = sp->m608 > 0; }
        }
        int i;
        if (z) i = 0;
        else i = (y ? 2 : 0) + (x ? 1 : 0);
        out->Assign(mAnimal.mpBegin[i].GetText());
        return true;
    }
    case 0xe0c5a5c2u: {
        C7_b33c30(m40, buf.s, 0x40); buf.s[0x3f] = 0; out->Assign(buf.s);
        return true;
    }
    case 0xe326ad6cu: {
        C7Empire* e = C7_1021300();
        if (!e) { out->Assign(L"Error: No Empire"); return true; }
        C7Home* hp = e->Home();
        if (!hp) { out->Assign(L"Error: No Player Home Planet"); return true; }
        out->Copy(*hp->Name());
        return true;
    }
    case 0xead4e966u: {
        C7Empire* e = C7_1021240();
        if (!e) return true;
        float x; float f;
        C7_1066630(e->Cities(), &x, &f);
        C7_881ea0(f, buf.s, 0x40, 0); buf.s[0x3f] = 0; out->Assign(buf.s);
        return true;
    }
    case 0xe4be0075u: {
        C7Item* it = mItem;
        if (it) { out->Assign(it->Name()); return true; }
        C7Species* sp = mSpecies;
        if (!sp) return true;
        sp->UiName(out);
        return true;
    }
    case 0xf0ad1a9bu: {
        C7Vec* v = (C7Vec*)(C7_1002bd0()->m30 + 0x2c);
        C7_INT(v->e - v->b)
    }
    case 0xf1236e74u:
        C7_UINT(C7_1002bd0()->Conv()->ValA(mKey))
    case 0xf5304968u: {
        int v = 0x4d2;
        C7Empire* e = C7_1021300();
        if (e) v = e->Count();
        C7_INT(v)
    }
    case 0xfa226892u:
        C7_UINT(C7_1002bd0()->Conv()->ValB(mKey))
    case 0xfbfdff77u: {
        if (!mCount) return true;
        bool badge = mCount->HasProp(0x5107706) && !C7_b3d3d0()->Done(mCount);
        bool tool = mCount->HasProp(0x5107709) && !C7_b3d3d0()->Done2(mCount, 0);
        if (badge) {
            if (tool) C7_SPID(0x65b9969, L"~commodity_badge_reqs~, and ~commodity_tool_reqs~")
            return ((Simulator::cCivTokenTranslator*)this)->TranslateToken(L"commodity_tool_reqs", (WString*)out);
        }
        if (!tool) return true;
        return ((Simulator::cCivTokenTranslator*)this)->TranslateToken(L"commodity_badge_reqs", (WString*)out);
    }
    case 0xff5da022u:
        ((cSpaceTokenTranslator_s0104_9040*)this)->FUN_01049f90((WString*)out);
        return true;
    case 0xff78ba8fu: {
        C7Rec* r = C7_b3d2a0()->Record(g_C7List[g_targetPlanetIndex]);
        m40 = (float)C7_102f810()->Attack(r);
        out->Assign(mUi.GetText());
        return true;
    }
    }

    C7Mission* mi = mMission;
    if (mi && mi->Translate(h, out))
        return true;
    if (m48 && wcsncmp(token, L"group:", 6) == 0) {
        const wchar_t* rest = token + 6;
        C7CStr tmp;
        int mv;
        if (mMission) mv = mMission->Value();
        else mv = 0;
        C7Fmt* a = C7_aed4d0();
        C7Fmt2* b = (C7Fmt2*)C7_aed4d0();
        b->Run(m48, C7_572c50(rest), a->Make(mv, C7_1021300(), C7_10212a0(), mMission), &tmp);
        out->Assign(tmp.GetText());
        return true;
    }
    return Simulator::cCivTokenTranslator::TranslateToken(token, (WString*)out);
}


// globals this file uses, with the values the game starts with
int g_targetPlanetIndex = -1;  // 0x015b751c
