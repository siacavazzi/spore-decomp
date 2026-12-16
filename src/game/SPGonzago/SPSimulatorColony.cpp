#include "EA/Allocator/GlobalOperators.h"
#include "game/types.h"
struct H_01029b50 {  // defined in SPGonzago/MoreSmallFunctions.cpp
    unsigned int f();  // 0x01029b50
};
struct Vec;
struct City_s00bd_8120 {  // defined in SPGonzago/SmallFunctions.cpp
    int GetCreatureCount();  // 0x00bd8120
};
struct S_00bd9b60 {  // defined in SPGonzago/SmallFunctions.cpp
    int Count() const;  // 0x00bd9b60
};
struct CColonyEntry_s00bd_9e30 {  // defined in SPGonzago/SmallFunctions.cpp
    void* GetCity();  // 0x00bd9e30
};
struct CCityGrow_s00c7_4860 {  // defined in SPGonzago/SmallFunctions.cpp
    void FUN_00c74860(int);  // 0x00c74860
};
struct City_s00c8_e810 {  // defined in SPGonzago/SmallFunctions.cpp
    Vec* GetMembers();  // 0x00c8e810
};
void operator delete[](void*);  // 0x00f47380
namespace SP {
struct cSPTimer {  // defined in SPGonzago/SPTimer.cpp
    void Restart();  // 0x00bc3130
}; }
struct cCity_s00bd_91e0 {  // defined in SPGonzago/SPCity.cpp
    void NotifySectionObject();  // 0x00bd9e50
};
struct CStub {  // defined in SPGonzago/SPCity.cpp
    int FUN_00bdb590(int*, int*);  // 0x00bdb590
};
struct cAgentAction {  // defined in SPGonzago/SPCity.cpp
    bool FaceTarget();  // 0x00be3850
};
struct City {  // defined in SPGonzago/SPCity.cpp
    unsigned int OverwriteNounsFromNounManager(unsigned int);  // 0x00be7370
};
namespace SP { class cGameNounManager; }
namespace SP { ::SP::cGameNounManager* NounManager(); }  // 0x00b3d300

// unnamed retail callees and globals (address in the comment)
extern char g_18c43e8[];    // [0x018c43e8] game-data selection key
extern char g_00cd7d10[];   // [0x00cd7d10] game-data selector
extern char g_00d3d420[];   // [0x00d3d420] game-data selector
extern char g_00acdff0[];   // [0x00acdff0] game-data selector
extern char g_00b1e500[];   // [0x00b1e500] game-data selector
extern void* g_vtbl_cColonySimulator;    // [0x01494ee4]
extern void* g_vtbl_cContentValidation;  // [0x013ec458]

// Local stand-in types for the retail classes this module pokes at.
struct VObj { void** vt; };
typedef void* (__thiscall *FnVp0)(void*);
typedef int   (__thiscall *FnVp0i)(void*);
typedef char  (__thiscall *FnVp0c)(void*);
struct CFileCountHolder {
    int __thiscall GetFileCount();   // 0x008e7f80
};
struct CNoun120 {
    void** mpVtbl;                          // +0x000
    char   pad04[0x120 - 0x04];
    CFileCountHolder mFileCount120;         // +0x120
    char   pad124[0x588 - 0x124];
    CFileCountHolder mFileCount588;         // +0x588
};
struct CTribe {
    void** mpVtbl;                          // +0x000
    char   pad04[0x354 - 0x04];
    CNoun120** mAgents;                     // +0x354
    CNoun120** mAgentsEnd;                  // +0x358

    int** __thiscall GetMembers();          // 0x00c8e810
};
struct cGonzagoTimer {
    void __thiscall ctor();                    // 0x00b63890
    void __thiscall dtor();                    // 0x00b638b0
    void __thiscall Start();                   // 0x00bc30f0
    long long __thiscall GetElapsedTime();     // 0x00bc3190
    char pad[0x40];
};
struct cColonySimulator {
    void* mpVtbl;                            // +0x00
    int   m04;                               // +0x04
    cGonzagoTimer mTimer;                    // +0x08

    cColonySimulator* __thiscall ctor();                       // 0x00ff54e0
    void* __thiscall scalarDeletingDtor(char flags);           // 0x00ff5810
    void __thiscall DoGrowthSim(void* city);                   // 0x00ff5720
    void __thiscall OnTick(int a, int b, int c);               // 0x00ff5840
};
struct CCityGrow {
    void** mpVtbl;                       // +0x000
    char   pad04[0x120 - 0x04];
    void** mpCombatVtbl;                 // +0x120
    char   pad124[0x340 - 0x124];
    int    mCount340;                    // +0x340
    int    mCount344;                    // +0x344
    char   pad348[0x354 - 0x348];
    int    mCount354;                    // +0x354
    int    mCount358;                    // +0x358

    int  __thiscall FUN_00bd8110();      // 0x00bd8110
    void __thiscall FUN_00be2070(int a, int b); // 0x00be2070
    void __thiscall FUN_00be5130(int v); // 0x00be5130
    void* __thiscall FUN_00bd7ef0(int v);// 0x00bd7ef0
    bool __thiscall FUN_00bdb470(int v); // 0x00bdb470
};
void* __stdcall FUN_00b3d480(void* city, int flag);   // 0x00b3d480
struct CAc8cd0 { void* __thiscall FUN_00ac8cd0(); }; // 0x00ac8cd0
struct CNounManagerB {
    int* __thiscall GetGameDataVector(void* a, void* b, void* c, void* d, void* e); // 0x00b21340
};
extern "C" void* __cdecl GetSpaceCombatTuning() throw(...);      // 0x01029940  SP::GetSpaceCombatTuning
struct CCombatTuning {
    int __thiscall GetSecondsBetweenColonySimulatorTicks();   // 0x01029b50
};
struct CColonyEntry {
};

// Helper callees defined elsewhere in the same object file.
extern "C" void __cdecl FUN_00ff5330(int param_1, int* param_2, int* param_3, int* param_4, int* param_5, int* param_6) throw(...);  // 0x00ff5330
void __cdecl FUN_00ff5410(CTribe* param_1, int* param_2, int* param_3, int* param_4, int* param_5, int* param_6);  // 0x00ff5410

// Growth category id the population path keys on (guess: an unscoped retail message constant).
static const int kGrowthCategoryPopulation = 0x0436f315;

void TouchInt(int* p);

// @ 0x00ff5510
int __cdecl SP_DetermineCityGrowth(CCityGrow* param_1, int* param_2)
{
    int result = 0;
    if (param_1 == 0)
        return result;
    {
        char colonized = ((FnVp0c)((VObj*)&param_1->mpCombatVtbl)->vt[0x58 / 4])(&param_1->mpCombatVtbl);
        int target = param_1->FUN_00bd8110();

        int a1 = 0, a2 = 0, a3 = 0, a4 = 0, a5 = 0;
        FUN_00ff5410((CTribe*)param_1, &a1, &a2, &a3, &a4, &a5);
        int sum = a5 + a4 + a3 + a2 + a1;

        int b2 = 0, b3 = 0, b4 = 0, b5 = 0;
        FUN_00ff5330(target, &a5, &b2, &b3, &b4, &b5);

        if (colonized != 0) {
            if (b5 + b4 + b3 + b2 + a5 < sum) {
                if (sum - a4 < a4) {
                    *param_2 = 0x436f315;
                    result = -1;
                    return result;
                }
                int** members = ((int**)((City_s00c8_e810*)param_1)->GetMembers());
                int count = (int*)members[1] - (int*)members[0];
                int i = 0;
                if (i < count) {
                    do {
                        CNoun120* m = (CNoun120*)((int*)members[0])[i];
                        if (((FnVp0i)((VObj*)m)->vt[0x38 / 4])(m) != 0x1007ae63) {
                            *param_2 = ((FnVp0i)((VObj*)m)->vt[0x38 / 4])(m);
                            result = -1;
                            return result;
                        }
                        i++;
                    } while (i < count);
                    return result;
                }
            }
        } else {
            if (a1 < b2 || a1 > b2) {
                *param_2 = 0xff10521;
                result = b2 - a1;
            } else if (a2 < b3 || a2 > b3) {
                *param_2 = 0x1a55e4d;
                result = b3 - a2;
                return result;
            } else if (a3 < b4 || a3 > b4) {
                *param_2 = 0xecade42;
                result = b4 - a3;
                return result;
            } else if (a4 < b5 || a4 > b5) {
                *param_2 = 0x436f315;
                result = b5 - a4;
                return result;
            }
        }
    }
    return result;
}

// @ 0x00ff5720
void __thiscall cColonySimulator::DoGrowthSim(void* city)
{
    if (city == 0)
        return;

    int code;
    int r = SP_DetermineCityGrowth((CCityGrow*)city, &code);
    CCityGrow* c = (CCityGrow*)city;

    if (r > 0) {
        if (code == kGrowthCategoryPopulation) {
            if (!c->FUN_00bdb470(code))
                ((cAgentAction*)c)->FaceTarget();
        } else if (!c->FUN_00bdb470(code)) {
            void* a = c->FUN_00bd7ef0(code);
            if (((CStub*)c)->FUN_00bdb590((int*)a, 0) != 0)
                ((City*)c)->OverwriteNounsFromNounManager(code);
        }
    } else if (r < 0) {
        if (code == kGrowthCategoryPopulation)
            c->FUN_00be2070(0, 0);
        else
            c->FUN_00be5130(code);
        ((cCity_s00bd_91e0*)c)->NotifySectionObject();
    }

    int v = ((c->mCount358 - c->mCount354) >> 2) + ((c->mCount344 - c->mCount340) >> 2);
    v -= ((S_00bd9b60*)c)->Count();
    v = v * 5;
    if (v > 100)
        v = 100;
    if (v != ((City_s00bd_8120*)c)->GetCreatureCount()) {
        ((CCityGrow_s00c7_4860*)c)->FUN_00c74860(v);
        void* o = FUN_00b3d480(city, 0);
        ((CAc8cd0*)o)->FUN_00ac8cd0();
    }
}

// @ 0x00ff5810
void* __thiscall cColonySimulator::scalarDeletingDtor(char flags)
{
    mpVtbl = &g_vtbl_cColonySimulator;
    mTimer.dtor();
    mpVtbl = &g_vtbl_cContentValidation;
    if ((flags & 1) != 0)
        operator delete[](this);
    return this;
}

// @ 0x00ff5840
void __thiscall cColonySimulator::OnTick(int a, int b, int c)
{
    CNounManagerB* nm = (CNounManagerB*)SP::NounManager();
    int* vecBase = (int*)nm->GetGameDataVector(g_00cd7d10, g_00d3d420, g_00acdff0,
                                               g_00b1e500, g_18c43e8);
    int* vec = vecBase + 1;

    CCombatTuning* tuning = (CCombatTuning*)GetSpaceCombatTuning();
    long long interval = tuning->GetSecondsBetweenColonySimulatorTicks() * 1000;

    long long elapsed = mTimer.GetElapsedTime();
    if ((unsigned long long)elapsed > (unsigned long long)interval) {
        ((SP::cSPTimer*)&mTimer)->Restart();
        int n = (vec[1] - vec[0]) >> 2;
        for (int i = 0; i < n; ++i) {
            int* city = (int*)((int*)vec[0])[i];
            if (city[0x74c / 4] == -1)      // city whose growth sim has not run yet
                DoGrowthSim(city);
        }
    }

    int n2 = (vec[1] - vec[0]) >> 2;
    for (int i = 0; i < n2; ++i) {
        CColonyEntry* e = (CColonyEntry*)((int*)vec[0])[i];
        void* p = ((CColonyEntry_s00bd_9e30*)e)->GetCity();
        if (p != 0) {
            // ask the +0x34 sub-object whether it is ready, then tick the city itself
            char ok = ((FnVp0c)((VObj*)((char*)p + 0x34))->vt[0x50 / 4])((char*)p + 0x34);
            if (ok != 0)
                ((FnVp0)((VObj*)p)->vt[0x68 / 4])(p);
        }
    }
}
