// Functions of game/ai/combat/CombatState in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include "shared/KeyObject.h"
#include "shared/NiPtrElem.h"
#include "shared/NiRefObj.h"

// @f4 0x142aba740  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatState {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatState();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatState() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatState);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatState

// @f4 0x142aba770  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatState()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aba780  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatState();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatState);
}

// @f4 0x142aba790  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatState {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatState();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatState);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatState

// @f4 0x142aba7a0  bsresource/bsresourcestreamer.h:162
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatState();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatState()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatState);
}

// @f4 0x142aba7b0  game/ai/combat/CombatEvent.inl:23
namespace ns_init_CombatEventT_CombatNewThreatEvent_uiEventID_CombatState {
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatNewThreatEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatNewThreatEvent_uiEventID_CombatState()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatNewThreatEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}
}   // namespace ns_init_CombatEventT_CombatNewThreatEvent_uiEventID_CombatState

// @f4 0x142aba7d0  game/ai/combat/CombatEvent.inl:23
extern "C" uint32_t CombatEvent_GenerateEventID_uiEventTypeCounter;
extern "C" uint32_t CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID;

extern "C" uint32_t init_CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID_CombatState()
{
    uint32_t value = CombatEvent_GenerateEventID_uiEventTypeCounter;
    CombatEventT_CombatUnreachableTargetAddedEvent_uiEventID = value;
    value++;
    CombatEvent_GenerateEventID_uiEventTypeCounter = value;

    return value;
}

// @f4 0x142aba7f0  game/ai/combat/CombatState.cpp:62
namespace ns_init_CombatDisarmedTimeStampKey {
extern char str_CombatDisarmedTimeStamp;

extern KeyObject CombatDisarmedTimeStampKey;
extern char CombatBlackboardKey_AITimeStamp_vftable;
extern __declspec(thread) int etMemContextS;

void CombatBlackboardMemberBase_ctor(KeyObject* object, const char* name);
void* BSTSingletonImplicit_CombatBlackboardManager_QInstance();
void CombatBlackboardManager_AddMember(void* manager, KeyObject* key);
void atexit_CombatDisarmedTimeStampKey();
int atexit_atonexit(void (*callback)());

// Registers one static key object and returns the registrar's result.
int init_CombatDisarmedTimeStampKey() {
    CombatBlackboardMemberBase_ctor(&CombatDisarmedTimeStampKey, &str_CombatDisarmedTimeStamp);
    CombatDisarmedTimeStampKey.vtable = &CombatBlackboardKey_AITimeStamp_vftable;
    int saved = etMemContextS;
    etMemContextS = 0x71;
    void* manager = BSTSingletonImplicit_CombatBlackboardManager_QInstance();
    CombatBlackboardManager_AddMember(manager, &CombatDisarmedTimeStampKey);
    etMemContextS = saved;
    return atexit_atonexit(atexit_CombatDisarmedTimeStampKey);
}
}   // namespace ns_init_CombatDisarmedTimeStampKey

// @f4 0x142aba870  bscore/bscoremath.h:47
extern float DEG_1_CombatState;
extern float DEG_15_CombatState;

// Derives one global setting from another at startup.
void init_DEG_15_CombatState()
{
    DEG_15_CombatState = DEG_1_CombatState * 15.0f;
}

// @f4 0x142aba890  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatState {
extern float DEG_TO_RAD_CombatState;
extern float DEG_1_CombatState;

void init_DEG_1_CombatState()
{
    DEG_1_CombatState = DEG_TO_RAD_CombatState;
}
}   // namespace ns_init_DEG_1_CombatState

// @f4 0x142aba8b0  bscore/bscoremath.h:49
extern float DEG_1_CombatState;
extern float DEG_45_CombatState;

// Derives one global setting from another at startup.
void init_DEG_45_CombatState()
{
    DEG_45_CombatState = DEG_1_CombatState * 45.0f;
}

// @f4 0x142aba8d0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatState[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatState()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatState, 0);
}

// @f4 0x142aba8e0  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_CombatState;
extern float fBS2HkScaleSC_CombatState;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_CombatState()
{
    fBS2HkScaleSC_CombatState = 1.0f / fHk2BSScaleSC_CombatState;
}

// @f4 0x142aba900  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatState {
extern float DEG_15_CombatState;
extern float fMaxAngleToConsiderForwardC_CombatState;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatState()
{
    fMaxAngleToConsiderForwardC_CombatState = DEG_15_CombatState;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatState

// @f4 0x142aba920  bspathfinding/MovementDefines.h:205
extern float DEG_1_CombatState;
extern float fSmallAngleS_CombatState;

void init_Movement_Constants_fSmallAngleS_CombatState()
{
    fSmallAngleS_CombatState = DEG_1_CombatState;
}

// @f4 0x142aba940  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatState {
extern float DEG_1_CombatState;
extern float fSmallAngleSpeedS_CombatState;

void init_Movement_Constants_fSmallAngleSpeedS_CombatState()
{
    fSmallAngleSpeedS_CombatState = DEG_1_CombatState;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatState

// @f4 0x142aba960  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_CombatState;
extern float vBS2HkScaleSC_CombatState;
extern float vBS2HkScaleSC_m128_f32_1_CombatState;
extern float vBS2HkScaleSC_m128_f32_2_CombatState;

void init_bhkConvert_vBS2HkScaleSC_CombatState()
{
	vBS2HkScaleSC_CombatState = fBS2HkScaleSC_CombatState;
	vBS2HkScaleSC_m128_f32_1_CombatState = fBS2HkScaleSC_CombatState;
	vBS2HkScaleSC_m128_f32_2_CombatState = fBS2HkScaleSC_CombatState;
}

// @f4 0x142aba990  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatState {
extern float fHk2BSScaleSC_CombatState;
extern float vHk2BSScaleSC_CombatState;
extern float vHk2BSScaleSC_m128_f32_1_CombatState;
extern float vHk2BSScaleSC_m128_f32_2_CombatState;

void init_bhkConvert_vHk2BSScaleSC_CombatState()
{
	vHk2BSScaleSC_CombatState = fHk2BSScaleSC_CombatState;
	vHk2BSScaleSC_m128_f32_1_CombatState = fHk2BSScaleSC_CombatState;
	vHk2BSScaleSC_m128_f32_2_CombatState = fHk2BSScaleSC_CombatState;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatState

// @f4 0x142beac10
extern "C" extern NiPtrElem BSTSingletonSDMBase_pinstanceS_Pathing[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray() {
    int i = 0x1fffff;
    NiPtrElem* p = BSTSingletonSDMBase_pinstanceS_Pathing;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}

// @f4 0x142beac70
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatState

// @f4 0x142beac80
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatState()
{
}

// @f4 0x142beac90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatState {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatState()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatState

// @f4 0x142beaca0
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char CombatDisarmedTimeStampKey;
void CombatBlackboardMemberBase_dtor(void *object);

void atexit_CombatDisarmedTimeStampKey() { CombatBlackboardMemberBase_dtor(&CombatDisarmedTimeStampKey); }
