// Functions of bshavok/bhkVisualDebugger in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include <new>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"

// @f4 0x141dc92b0  bshavok/bhkVisualDebugger.cpp:707
// Does nothing (an empty override or callback).
void bhkVisualDebugger_KillSDM()
{
}

// @f4 0x141dc92c0  bshavok/bhkVisualDebugger.cpp:732
// Does nothing (an empty override or callback).
void bhkVisualDebugger_AddWorld()
{
}

// @f4 0x141dc92d0  bshavok/bhkVisualDebugger.cpp:748
// Does nothing (an empty override or callback).
void bhkVisualDebugger_RemoveWorld()
{
}

// @f4 0x141dc92e0  bshavok/bhkVisualDebugger.cpp:762
// Does nothing (an empty override or callback).
void bhkVisualDebugger_Step()
{
}

// @f4 0x141dc92f0  bshavok/bhkVisualDebugger.cpp:932
namespace ns_bhkVisualDebugger_SetObjectColor {
extern __declspec(thread) volatile int etMemContextS;

// src: reasoned; touches the thread-local value (reads it and writes it back). Name unknown.
void bhkVisualDebugger_SetObjectColor()
{
    etMemContextS = etMemContextS;
}
}   // namespace ns_bhkVisualDebugger_SetObjectColor

// @f4 0x141dc9320  bshavok/bhkVisualDebugger.cpp:953
// Does nothing (an empty override or callback).
void bhkVisualDebugger_UpdateCamera()
{
}

// @f4 0x141dc9330  bshavok/bhkVisualDebugger.cpp:972
// Does nothing (an empty override or callback).
void bhkVisualDebugger_CaptureMovie()
{
}

// @f4 0x141dc9340  bshavok/bhkVisualDebugger.cpp:995
// Does nothing (an empty override or callback).
void bhkVisualDebugger_EndCurrentCapture()
{
}

// @f4 0x141dc9350  bshavok/bhkVisualDebugger.cpp:629
// Does nothing (an empty override or callback).
void bhkVisualDebugger_SetPortNumber()
{
}

// @f4 0x141dc9360  bshavok/bhkVisualDebugger.cpp:638
// Always returns -1.
int32_t bhkVisualDebugger_QPortNumber()
{
    return -1;
}

// @f4 0x141dc9370  bshavok/bhkVisualDebugger.cpp:726
extern void* pColorQuery;

void bhkVisualDebugger_SetColorQuery(void* rcx)
{
    pColorQuery = rcx;
}

// @f4 0x141dc9380  bshavok/bhkVisualDebugger.cpp:647
// Always false (a trivial override).
bool bhkVisualDebugger_QIsActive()
{
    return false;
}

// @f4 0x141dc9390  bshavok/bhkVisualDebugger.cpp:656
// Always false (a trivial override).
bool bhkVisualDebugger_QShowDisabledAsserts()
{
    return false;
}

// @f4 0x141dc93a0  bshavok/bhkVisualDebugger.cpp:1007
// Does nothing (an empty override or callback).
void bhkVisualDebugger_DrawFootIKGeometry()
{
}

// @f4 0x141dc93b0  bshavok/bhkVisualDebugger.cpp:1047
void bhkVisualDebugger_SetDebugDisplayNode()
{
}

// @f4 0x141dc93c0  bshavok/bhkVisualDebugger.cpp:1088
// Does nothing (an empty override or callback).
void bhkVisualDebugger_UpdateDebugDisplay()
{
}

// @f4 0x141dc93d0  bshavok/bhkVisualDebugger.cpp:1108
// Does nothing (an empty override or callback).
void bhkVisualDebugger_RefreshBody()
{
}

// @f4 0x141dc93e0  bshavok/bhkVisualDebugger.cpp:1133
// Does nothing (an empty override or callback).
void bhkVisualDebugger_ToggleLocalProcess()
{
}

// @f4 0x141dc93f0  bshavok/bhkVisualDebugger.cpp:902
// Does nothing (an empty override or callback).
void bhkVisualDebugger_AddThread()
{
}

// @f4 0x141dc9400  bshavok/bhkVisualDebugger.cpp:918
// Does nothing (an empty override or callback).
void bhkVisualDebugger_RemoveThread()
{
}

// @f4 0x141dc9410  bshavok/bhkVisualDebugger.cpp:145
// Does nothing (an empty override or callback).
void UpdateDebugColor()
{
}

// @f4 0x141dc9770  bshavok/bhkVisualDebugger.cpp:219
namespace ns_GetLocalShapeViewer {
class hkProcess
{
public:
    virtual void Dummy();
    virtual int GetId();
};

struct Result
{
    char pad[0x10];
    hkProcess node;
};

extern hkProcess** LocalProcessA;
extern int LocalProcessA_m_size;
extern void* hkSingleton_hkProcessFactory_s_instance;

int hkProcessFactory_getProcessId(void* table, const char* name);

extern const char str_NP_Shapes_All[];  // "NP Shapes (All)"
extern const char str_NP_Shapes[];  // "NP Shapes"

inline bool HasShapeId(int i, const char* name)
{
    hkProcess* node = LocalProcessA[i];
    int id = hkProcessFactory_getProcessId(hkSingleton_hkProcessFactory_s_instance, name);
    return node->GetId() == id;
}

Result* GetLocalShapeViewer()
{
    Result* result = 0;
    int i = 0;
    do
    {
        if (i >= LocalProcessA_m_size)
            break;
        if (HasShapeId(i, str_NP_Shapes_All) || HasShapeId(i, str_NP_Shapes))
        {
            hkProcess* n = LocalProcessA[i];
            result = n ? (Result*)((char*)n - 0x10) : 0;
        }
        ++i;
    } while (!result);
    return result;
}
}   // namespace ns_GetLocalShapeViewer

// @f4 0x141dc9850  bshavok/bhkVisualDebugger.cpp:245
struct Target {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Unused4();
    virtual void Unused5();
    virtual void Unused6();
    virtual void Unused7();
    virtual void Unused8();
    virtual void Unused9();
    virtual void Unused10();
    virtual void Unused11();
    virtual void Unused12();
    virtual void Unused13();
    virtual void Unused14();
    virtual void Unused15();
    virtual void Unused16();
    virtual void Unused17();
    virtual void Unused18();
    virtual void Unused19();
    virtual void Unused20();
    virtual void Unused21();
    virtual void Unused22();
    virtual void Unused23();
    virtual void Unused24();
    virtual void Unused25();
    virtual void Unused26();
    virtual void Unused27();
    virtual void Unused28();
    virtual void Unused29();
    virtual void Unused30();
    virtual void Unused31();
    virtual void Unused32();
    virtual void Unused33();
    virtual void Unused34();
    virtual void Unused35();
    virtual void Unused36();
    virtual void Unused37();
    virtual void Unused38();
    virtual void Unused39();
    virtual void Unused40();
    virtual void Unused41();
    virtual void Unused42();
    virtual void Unused43();
    virtual void Unused44();
    virtual void Unused45();
    virtual void Unused46();
    virtual void Unused47();
    virtual void Unused48();
    virtual void Unused49();
    virtual void Unused50();
    virtual void Unused51();
    virtual void Unused52();
    virtual void Unused53();
    virtual void Unused54();
    virtual void Unused55();
    virtual void Unused56();
    virtual void Unused57();
    virtual void Apply(void* value, bool flag);
};

// Applies the value the second holder points to on the target the first holder points to (its virtual function 58,
// flag set); returns 1.
uint32_t bhkVisualDebugger_lambda_c9146813_operator_call(Target** target, void** value)
{
    (*target)->Apply(*value, true);
    return 1;
}

// @f4 0x142af8c90  bshavok/bhkVisualDebugger.cpp:84
extern int ColorLock_uiLockCount;

void init_ColorLock()
{
    ColorLock_uiLockCount = 0;
}

// @f4 0x142af8ca0  bshavok/bhkVisualDebugger.cpp:75
namespace ns_init_LocalProcessA {
void atexit_LocalProcessA();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_LocalProcessA()
{
    atexit_atonexit(atexit_LocalProcessA);
}
}   // namespace ns_init_LocalProcessA

// @f4 0x142af8cb0  bshavok/bhkVisualDebugger.cpp:87
extern int WorldLock_uiLockCount;

void init_WorldLock()
{
    WorldLock_uiLockCount = 0;
}

// @f4 0x142af8cc0  bshavok/bhkVisualDebugger.cpp:621
namespace ns_init_bhavokDebugS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bhavokDebugS;   // INISetting "bHavokDebug:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bhavokDebugS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bHavokDebug:HAVOK": registers it with the INISettingCollection.
// src: STRING "bHavokDebug:HAVOK" (the key of the setting at bhavokDebugS)
void InitINISetting_bHavokDebug_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bhavokDebugS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bhavokDebugS);
}
}   // namespace ns_init_bhavokDebugS

// @f4 0x142af8d20  bshavok/bhkVisualDebugger.cpp:78
namespace ns_init_bregisterAllVDBViewersS {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bregisterAllVDBViewersS;   // INISetting "bRegisterAllVDBViewers:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bregisterAllVDBViewersS();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bRegisterAllVDBViewers:HAVOK": registers it with the INISettingCollection.
// src: STRING "bRegisterAllVDBViewers:HAVOK" (the key of the setting at bregisterAllVDBViewersS)
void InitINISetting_bRegisterAllVDBViewers_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bregisterAllVDBViewersS);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bregisterAllVDBViewersS);
}
}   // namespace ns_init_bregisterAllVDBViewersS

// @f4 0x142af8d80  bshavok/bhkVisualDebugger.cpp:622
namespace ns_init_bshowDisabledAsserts {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting bshowDisabledAsserts;   // INISetting "bshowDisabledAsserts:HAVOK"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_bshowDisabledAsserts();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bshowDisabledAsserts:HAVOK": registers it with the INISettingCollection.
// src: STRING "bshowDisabledAsserts:HAVOK" (the key of the setting at bshowDisabledAsserts)
void InitINISetting_bshowDisabledAsserts_HAVOK()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&bshowDisabledAsserts);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_bshowDisabledAsserts);
}
}   // namespace ns_init_bshowDisabledAsserts

// @f4 0x142af8de0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_bhkVisualDebugger;
extern float fBS2HkScaleSC_bhkVisualDebugger;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkVisualDebugger()
{
    fBS2HkScaleSC_bhkVisualDebugger = 1.0f / fHk2BSScaleSC_bhkVisualDebugger;
}

// @f4 0x142af8e00  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkVisualDebugger {
extern float fBS2HkScaleSC_bhkVisualDebugger;
extern float vBS2HkScaleSC_bhkVisualDebugger;
extern float vBS2HkScaleSC_m128_f32_1_bhkVisualDebugger;
extern float vBS2HkScaleSC_m128_f32_2_bhkVisualDebugger;

void init_bhkConvert_vBS2HkScaleSC_bhkVisualDebugger()
{
	vBS2HkScaleSC_bhkVisualDebugger = fBS2HkScaleSC_bhkVisualDebugger;
	vBS2HkScaleSC_m128_f32_1_bhkVisualDebugger = fBS2HkScaleSC_bhkVisualDebugger;
	vBS2HkScaleSC_m128_f32_2_bhkVisualDebugger = fBS2HkScaleSC_bhkVisualDebugger;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_bhkVisualDebugger

// @f4 0x142af8e30  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_bhkVisualDebugger {
extern float fHk2BSScaleSC_bhkVisualDebugger;
extern float vHk2BSScaleSC_bhkVisualDebugger;
extern float vHk2BSScaleSC_m128_f32_1_bhkVisualDebugger;
extern float vHk2BSScaleSC_m128_f32_2_bhkVisualDebugger;

void init_bhkConvert_vHk2BSScaleSC_bhkVisualDebugger()
{
	vHk2BSScaleSC_bhkVisualDebugger = fHk2BSScaleSC_bhkVisualDebugger;
	vHk2BSScaleSC_m128_f32_1_bhkVisualDebugger = fHk2BSScaleSC_bhkVisualDebugger;
	vHk2BSScaleSC_m128_f32_2_bhkVisualDebugger = fHk2BSScaleSC_bhkVisualDebugger;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_bhkVisualDebugger

// @f4 0x142c00760
namespace ns_atexit_LocalProcessA {
// Stand-in (Q5 flagged until include/ has the class).
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void*, uint32_t);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
extern void* LocalProcessA;
extern uint32_t LocalProcessA_m_size;
extern uint32_t LocalProcessA_m_capacityAndFlags;

void atexit_LocalProcessA()
{
    uint32_t v = LocalProcessA_m_capacityAndFlags;
    LocalProcessA_m_size = 0;
    if ((int)v >= 0) {
        hkMemoryAllocator* gp = &hkContainerHeapAllocator_s_alloc;
        gp->bufFree(LocalProcessA, (v & 0x3fffffff) * 8);
    }
    LocalProcessA = 0;
    LocalProcessA_m_capacityAndFlags = 0x80000000u;
}
}   // namespace ns_atexit_LocalProcessA

// @f4 0x142c007c0
namespace ns_atexit_bhavokDebugS {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bhavokDebugS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bHavokDebug:HAVOK" (the key of the setting at bhavokDebugS)
void DestroyINISetting_bHavokDebug_HAVOK()
{
	bhavokDebugS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bhavokDebugS));
	Setting_dtor(&bhavokDebugS);
}
}   // namespace ns_atexit_bhavokDebugS

// @f4 0x142c00800


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bregisterAllVDBViewersS;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bRegisterAllVDBViewers:HAVOK" (the key of the setting at bregisterAllVDBViewersS)
void DestroyINISetting_bRegisterAllVDBViewers_HAVOK()
{
	bregisterAllVDBViewersS = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bregisterAllVDBViewersS));
	Setting_dtor(&bregisterAllVDBViewersS);
}

// @f4 0x142c00840
namespace ns_atexit_bshowDisabledAsserts {


extern INISettingCollection* SettingT_INISettingCollection_pCollection;
extern void* bshowDisabledAsserts;
extern unsigned char SettingT_INISettingCollection_vftable[];
void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bshowDisabledAsserts:HAVOK" (the key of the setting at bshowDisabledAsserts)
void DestroyINISetting_bshowDisabledAsserts_HAVOK()
{
	bshowDisabledAsserts = SettingT_INISettingCollection_vftable;
	SettingT_INISettingCollection_InitCollection();
	SettingT_INISettingCollection_pCollection->Remove(reinterpret_cast<Setting*>(&bshowDisabledAsserts));
	Setting_dtor(&bshowDisabledAsserts);
}
}   // namespace ns_atexit_bshowDisabledAsserts
