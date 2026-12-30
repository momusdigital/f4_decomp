// Functions of game/ai/combat/CombatAIFormulas in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <emmintrin.h>
#include "NiPoint3.h"
#include <math.h>
#include "BSTArray.h"
#include <intrin.h>
#include "shared/HandleEntry.h"
#include "shared/HandleOwner.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/ActorHandle.h"
#include "types/CombatTargetMap.h"
#include "enums/BSContainer.h"

// @f4 0x14123b650  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_lambda_3917b636_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_Streamer_RescheduleEntry_NiNode(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool CombatAIFormulas_lambda_3917b636_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_NiNode((char*)BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_CombatAIFormulas_lambda_3917b636_operator_call

// @f4 0x14123b6a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BSModelDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatAIFormulas_lambda_4b841932_operator_call

// @f4 0x14123b6f0  game/ai/combat/CombatAIFormulas.cpp:27
namespace ns_CombatAIFormulas_CalcOffensiveMult {
class Actor;
// The object passed in is forwarded unchanged to the helper; its result carries a
// float at offset 0x20 which is returned to the caller.
struct ResultWithFloatAt20 {
    char pad[0x20];
    float value;
};

extern "C" ResultWithFloatAt20* Actor_GetCombatStyle(void* object);

// CombatAIFormulas_CalcOffensiveMult: name unknown (flagged Q9).
float CombatAIFormulas_CalcOffensiveMult(Actor* apActor) {
    return Actor_GetCombatStyle(apActor)->value;
}
}   // namespace ns_CombatAIFormulas_CalcOffensiveMult

// @f4 0x14123b710  game/ai/combat/CombatAIFormulas.cpp:39
namespace ns_CombatAIFormulas_CalcDefensiveMult {
class Actor;
char* Actor_GetCombatStyle(void* object);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
float CombatAIFormulas_CalcDefensiveMult(Actor* apActor)
{
    char* combatStyle = Actor_GetCombatStyle(apActor);
    float v2 = *reinterpret_cast<float*>((combatStyle + 0x24));
    return v2;
}
}   // namespace ns_CombatAIFormulas_CalcDefensiveMult

// @f4 0x14123b730  game/ai/combat/CombatAIFormulas.cpp:51
extern "C" void* Actor_GetCombatStyle(void* self);

extern "C" float CombatAIFormulas_CalcOffensiveMultOffset(void* self)
{
    void* a = Actor_GetCombatStyle(self);
    float value = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(a) + 0x20);
    void* b = Actor_GetCombatStyle(self);
    value -= *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 0x24);
    return value;
}

// @f4 0x14123b770  game/ai/combat/CombatAIFormulas.cpp:59
namespace ns_CombatAIFormulas_CalcDefensiveMultOffset {
class Actor;
extern "C" void* Actor_GetCombatStyle(void* self);

extern "C" float CombatAIFormulas_CalcDefensiveMultOffset(Actor* apActor)
{
    void* a = Actor_GetCombatStyle(apActor);
    float hi = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(a) + 0x24);
    void* b = Actor_GetCombatStyle(apActor);
    float lo = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 0x20);
    return hi - lo;
}
}   // namespace ns_CombatAIFormulas_CalcDefensiveMultOffset

// @f4 0x14123b7b0  game/ai/combat/CombatAIFormulas.cpp:67
namespace ns_CombatAIFormulas_CalcModifiedOffensiveMult {
class Actor;
extern "C" void* Actor_GetCombatStyle(void* self);
extern "C" float CombatAIFormulas_CalcGroupOffensiveMult(void* self);
extern "C" float fCombatGroupOffensiveMultMin_uValue_str;

extern "C" float CombatAIFormulas_CalcModifiedOffensiveMult(Actor* apActor)
{
    void* obj = Actor_GetCombatStyle(apActor);
    float xmm6 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(obj) + 0x20);
    float xmm0 = CombatAIFormulas_CalcGroupOffensiveMult(apActor);
    float xmm1 = fCombatGroupOffensiveMultMin_uValue_str;
    if (!(xmm0 > xmm1)) {
        xmm0 = xmm1;
    }
    return xmm0 * xmm6;
}
}   // namespace ns_CombatAIFormulas_CalcModifiedOffensiveMult

// @f4 0x14123b800  game/ai/combat/CombatAIFormulas.cpp:80
namespace ns_CombatAIFormulas_CalcModifiedOffensiveMultOffset {
struct Actor;
struct MovementType;

struct MovementTuning
{
    const void* vtable;
    uint32_t referenceCount;
    const char* name;
    MovementType* type;
    float scale;
    float offset;
};

extern float fCombatGroupOffensiveMultMin_uValue_str;
const MovementTuning* Actor_GetCombatStyle(const Actor* actor);
float CombatAIFormulas_CalcGroupOffensiveMult(const Actor* actor);

float CombatAIFormulas_CalcModifiedOffensiveMultOffset(Actor* apActor)
{
    const float scale = Actor_GetCombatStyle(apActor)->scale;
    float movement = CombatAIFormulas_CalcGroupOffensiveMult(apActor);
    const float minimum = fCombatGroupOffensiveMultMin_uValue_str;
    if (!(movement > minimum))
    {
        movement = minimum;
    }
    const MovementTuning* tuning = Actor_GetCombatStyle(apActor);
    return movement * scale - tuning->offset;
}
}   // namespace ns_CombatAIFormulas_CalcModifiedOffensiveMultOffset

// @f4 0x14123b870  game/ai/combat/CombatAIFormulas.cpp:88
namespace ns_CombatAIFormulas_CalcModifiedDefensiveMultOffset {
class Actor;
extern "C" void* Actor_GetCombatStyle(void* self);
extern "C" float CombatAIFormulas_CalcGroupOffensiveMult(void* self);
extern "C" float fCombatGroupOffensiveMultMin_uValue_str;

extern "C" float CombatAIFormulas_CalcModifiedDefensiveMultOffset(Actor* apActor)
{
    void* a = Actor_GetCombatStyle(apActor);
    float xmm6 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(a) + 0x24);
    void* b = Actor_GetCombatStyle(apActor);
    float xmm7 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(b) + 0x20);
    float xmm0 = CombatAIFormulas_CalcGroupOffensiveMult(apActor);
    float xmm1 = fCombatGroupOffensiveMultMin_uValue_str;
    if (!(xmm0 > xmm1)) {
        xmm0 = xmm1;
    }
    xmm0 = xmm0 * xmm7;
    xmm6 = xmm6 - xmm0;
    return xmm6;
}
}   // namespace ns_CombatAIFormulas_CalcModifiedDefensiveMultOffset

// @f4 0x14123b8e0  game/ai/combat/CombatAIFormulas.cpp:96
namespace ns_CombatAIFormulas_CalcGroupOffensiveMult {
class TESCombatStyle {
public:
    uint8_t unk000[0x28];
    float fOffensiveMult;
};
class CombatTargetLocation;
bool CombatTargetLocation_CheckAngle(const CombatTargetLocation* pLoc, const NiPoint3& akOrigin, const NiPoint3& akTarget, float afAngle);
class Actor {
public:
    uint8_t unk000[0x14];
    uint32_t uiHandle;
    uint8_t unk018[0xd0 - 0x18];
    NiPoint3 kLocation;
    uint8_t unkdc[0x380 - 0xdc];
    uint32_t uiProcessStamp;
    uint8_t unk384[0x490 - 0x384];
};
class PlayerCharacter : public Actor {
public:
    uint8_t unk490[0xcc4 - 0x490];
    uint32_t uiGroupCount;
};
CombatTargetLocation* CombatTargetMap_GetReservedTargetLocation(const CombatTargetMap* pMap, uint32_t auiID, const ActorHandle& arHandle);
ActorHandle* BSPointerHandleManagerInterface_Actor_HandleManager_GetCurrentHandle(ActorHandle* apOut, const Actor* apActor);
TESCombatStyle* Actor_GetCombatStyle(const Actor* apActor);
bool Actor_IsPointInAimCone(const Actor* pActor, const NiPoint3& akPoint, float afAngle);
extern uint32_t hPlayer_2;
extern PlayerCharacter* pPlayer_2;
extern CombatTargetMap* BSTSingletonSDMBase_pinstanceS_CombatTargetMap;
extern const float real_3f800000;
extern const float fCombatGroupOffensiveMultMinimumAngle_uValue_str;
extern const float DEG_1_CombatAIFormulas;
extern const float real_40000000;
class CombatAIFormulas {
public:
    static float CalcGroupOffensiveMult(const Actor* apActor);
};
// src: PC_PDB_2019 0x14123b8e0
float CombatAIFormulas::CalcGroupOffensiveMult(const Actor* apActor)
{
    float fMult = real_3f800000;
    if (apActor->uiProcessStamp == hPlayer_2 && pPlayer_2->uiGroupCount > 1) {
        TESCombatStyle* pStyle = Actor_GetCombatStyle(apActor);
        if (pStyle->fOffensiveMult < fMult) {
            float fCone = DEG_1_CombatAIFormulas * fCombatGroupOffensiveMultMinimumAngle_uValue_str * real_40000000;
            if (Actor_IsPointInAimCone(pPlayer_2, apActor->kLocation, fCone)) {
                ActorHandle kHandle;
                uint32_t uiPlayerID = pPlayer_2->uiHandle;
                CombatTargetLocation* pLoc = CombatTargetMap_GetReservedTargetLocation(BSTSingletonSDMBase_pinstanceS_CombatTargetMap, uiPlayerID, *BSPointerHandleManagerInterface_Actor_HandleManager_GetCurrentHandle(&kHandle, apActor));
                if (pLoc) {
                    if (!CombatTargetLocation_CheckAngle(pLoc, pPlayer_2->kLocation, apActor->kLocation, fMult))
                        return powf(pStyle->fOffensiveMult, (float)pPlayer_2->uiGroupCount - fMult);
                }
                return fMult;
            }
            return powf(pStyle->fOffensiveMult, (float)pPlayer_2->uiGroupCount - fMult);
        } else {
            return fMult;
        }
    }
    return fMult;
}
}   // namespace ns_CombatAIFormulas_CalcGroupOffensiveMult

// @f4 0x14123ba30  game/ai/combat/CombatAIFormulas.cpp:127
// Linear interpolation from start to end by t, with t passed first.  src: reasoned name
float LerpByFactor(float t, float start, float end)
{
    return (end - start) * t + start;
}

// @f4 0x14123ba90  game/ai/combat/CombatAIFormulas.cpp:150
// Blends between the two ranges depending on the factor.  src: reasoned name
float CombatAIFormulas_Interpolate_3(float fFactor, float fFrom, float fMiddle, float fTo)
{
    float fResult;

    if (fFactor > 0.0f)
        fResult = (fTo - fMiddle) * fFactor + fMiddle;
    else
        fResult = (fMiddle - fFrom) * (fFactor + 1.0f) + fFrom;

    return fResult;
}

// @f4 0x14123bb50  game/ai/combat/CombatAIFormulas.cpp:185
// Linear interpolation from start to end by t.  src: reasoned name
float Lerp(float start, float end, float t)
{
    return (end - start) * t + start;
}

// @f4 0x14123bb70  game/ai/combat/CombatMathUtilities.h:346
// A comparer whose test is whether a 16-bit key equals the value it is given.
struct KeyComparer
{
	bool CombatAIFormulas_lambda_b234320d_operator_call(const unsigned short& a_key, unsigned short a_value) const;
};

bool KeyComparer::CombatAIFormulas_lambda_b234320d_operator_call(const unsigned short& a_key, unsigned short a_value) const
{
	return a_key == a_value;
}

// @f4 0x14123bb80  game/ai/combat/CombatMathUtilities.h:346
struct UnkObject {
    uint16_t unk00;
};

// Compares the object's 16-bit value with a candidate.
bool CombatAIFormulas_lambda_b234320d_helper_func_cdecl(UnkObject* obj, uint16_t candidate)
{
    return obj->unk00 == candidate;
}

// @f4 0x14123bb90  game/ai/combat/CombatMathUtilities.h:346
// A global singleton instance.
extern char CombatAIFormulas_lambda_b234320d_helper_func_cdecl_address[];

// Returns the global instance at CombatAIFormulas_lambda_b234320d_helper_func_cdecl_address.
void* CombatAIFormulas_lambda_b234320d_operator_bool_cdecl_CombatMathUtilities_GenericShape_const_ptr64_unsigned_short()
{
    return CombatAIFormulas_lambda_b234320d_helper_func_cdecl_address;
}

// @f4 0x14123bba0  game/ai/combat/CombatPathingRequest.h:70
void* CombatAIFormulas_lambda_463b270b_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x14123bbb0  game/ai/combat/CombatPathingRequest.h:70
namespace ns_CombatAIFormulas_lambda_463b270b_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatAIFormulas_lambda_463b270b_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatAIFormulas_lambda_463b270b_operator_call

// @f4 0x14123bc20  game/ai/combat/CombatPathingRequest.h:71
namespace ns_CombatAIFormulas_lambda_5c6f8434_operator_call {
struct Node
{
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*MatchFunc)(Node* a_node, Node* a_other);

extern MatchFunc** CombatMathUtilities_pCheckIntersectionFunctionArray;

struct NodeRef
{
    Node* node;
};

uint32_t CombatAIFormulas_lambda_5c6f8434_operator_call(NodeRef* a_this, Node* arShape)
{
    if ((arShape->flags & 0x80) ||
        CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][a_this->node->type](arShape, a_this->node) != (bool)(arShape->flags & 1))
    {
        return BSContainer::Continue;
    }
    return BSContainer::Stop;
}
}   // namespace ns_CombatAIFormulas_lambda_5c6f8434_operator_call

// @f4 0x14123bc90  game/ai/combat/CombatPathingRequest.h:72
namespace ns_CombatAIFormulas_lambda_fca7c645_operator_call {
struct Node {
    uint8_t unk00;
    uint8_t unk01;
    uint8_t type;
    uint8_t flags;
};

typedef bool (*PredFn)(Node*, Node*);
extern PredFn** CombatMathUtilities_pCheckIntersectionFunctionArray;

// src: reasoned name (evaluate node predicate via 2D dispatch table)
int CombatAIFormulas_lambda_fca7c645_operator_call(Node** a, Node* arShape) {
    if ((arShape->flags & 0x80) != 0) {
        Node* n = *a;
        if (CombatMathUtilities_pCheckIntersectionFunctionArray[arShape->type][n->type](arShape, n) != ((arShape->flags & 1) != 0)) {
            return false;
        }
    }
    return true;
}
}   // namespace ns_CombatAIFormulas_lambda_fca7c645_operator_call

// @f4 0x14123bd00  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_lambda_e0b06ff4_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_lambda_e0b06ff4_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_lambda_e0b06ff4_operator_call

// @f4 0x14123bd80  bsmain/BSQueuedResourceCollection.h:216
namespace ns_CombatAIFormulas_lambda_f7b691ae_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool CombatAIFormulas_lambda_f7b691ae_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_CombatAIFormulas_lambda_f7b691ae_operator_call

// @f4 0x14123be10  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_lambda_133d217a_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool CombatAIFormulas_lambda_133d217a_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_CombatAIFormulas_lambda_133d217a_operator_call

// @f4 0x14123be30  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool CombatAIFormulas_lambda_133d217a_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x14123be80  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_lambda_e285622f_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_lambda_e285622f_operator_call(void* context, ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatAIFormulas_lambda_e285622f_operator_call

// @f4 0x14123bed0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_CombatAIFormulas_lambda_e285622f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool CombatAIFormulas_lambda_e285622f_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_CombatAIFormulas_lambda_e285622f_helper_func_cdecl

// @f4 0x142ac1740  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas

// @f4 0x142ac1770  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_CombatAIFormulas()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ac1780  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas

// @f4 0x142ac1790  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas

// @f4 0x142ac17a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas

// @f4 0x142ac17b0  bscore/bscoremath.h:47
extern float DEG_1_CombatAIFormulas;
extern float real_41700000;
extern float DEG_15_CombatAIFormulas;

void init_DEG_15_CombatAIFormulas()
{
	DEG_15_CombatAIFormulas = real_41700000 * DEG_1_CombatAIFormulas;
}

// @f4 0x142ac17d0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_CombatAIFormulas {
extern float DEG_TO_RAD_CombatAIFormulas;
extern float DEG_1_CombatAIFormulas;

void init_DEG_1_CombatAIFormulas()
{
    DEG_1_CombatAIFormulas = DEG_TO_RAD_CombatAIFormulas;
}
}   // namespace ns_init_DEG_1_CombatAIFormulas

// @f4 0x142ac17f0  bscore/bscoremath.h:58
namespace ns_init_DEG_360_CombatAIFormulas {
extern float DEG_1_CombatAIFormulas;
extern float real_43b40000;
extern float DEG_360_CombatAIFormulas;

void init_DEG_360_CombatAIFormulas()
{
	DEG_360_CombatAIFormulas = real_43b40000 * DEG_1_CombatAIFormulas;
}
}   // namespace ns_init_DEG_360_CombatAIFormulas

// @f4 0x142ac1810  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_CombatAIFormulas[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_CombatAIFormulas()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_CombatAIFormulas, 0);
}

// @f4 0x142ac1820  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_CombatAIFormulas;
extern float fBS2HkScaleSC_CombatAIFormulas;

float init_bhkConvert_fBS2HkScaleSC_CombatAIFormulas()
{
    fBS2HkScaleSC_CombatAIFormulas = 1.0f / fHk2BSScaleSC_CombatAIFormulas;
    return 1.0f / fHk2BSScaleSC_CombatAIFormulas;
}

// @f4 0x142ac1840  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas {
extern float DEG_15_CombatAIFormulas;
extern float fMaxAngleToConsiderForwardC_CombatAIFormulas;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas()
{
    fMaxAngleToConsiderForwardC_CombatAIFormulas = DEG_15_CombatAIFormulas;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_CombatAIFormulas

// @f4 0x142ac1860  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas {
extern float DEG_1_CombatAIFormulas;
extern float fSmallAngleS_CombatAIFormulas;

void init_Movement_Constants_fSmallAngleS_CombatAIFormulas()
{
    fSmallAngleS_CombatAIFormulas = DEG_1_CombatAIFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_CombatAIFormulas

// @f4 0x142ac1880  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas {
extern float DEG_1_CombatAIFormulas;
extern float fSmallAngleSpeedS_CombatAIFormulas;

void init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas()
{
    fSmallAngleSpeedS_CombatAIFormulas = DEG_1_CombatAIFormulas;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_CombatAIFormulas

// @f4 0x142ac18a0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_CombatAIFormulas;
extern float vBS2HkScaleSC_CombatAIFormulas;
extern float vBS2HkScaleSC_m128_f32_1_CombatAIFormulas;
extern float vBS2HkScaleSC_m128_f32_2_CombatAIFormulas;

void init_bhkConvert_vBS2HkScaleSC_CombatAIFormulas()
{
	vBS2HkScaleSC_CombatAIFormulas = fBS2HkScaleSC_CombatAIFormulas;
	vBS2HkScaleSC_m128_f32_1_CombatAIFormulas = fBS2HkScaleSC_CombatAIFormulas;
	vBS2HkScaleSC_m128_f32_2_CombatAIFormulas = fBS2HkScaleSC_CombatAIFormulas;
}

// @f4 0x142ac18d0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas {
extern float fHk2BSScaleSC_CombatAIFormulas;
extern float vHk2BSScaleSC_CombatAIFormulas;
extern float vHk2BSScaleSC_m128_f32_1_CombatAIFormulas;
extern float vHk2BSScaleSC_m128_f32_2_CombatAIFormulas;

void init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas()
{
	vHk2BSScaleSC_CombatAIFormulas = fHk2BSScaleSC_CombatAIFormulas;
	vHk2BSScaleSC_m128_f32_1_CombatAIFormulas = fHk2BSScaleSC_CombatAIFormulas;
	vHk2BSScaleSC_m128_f32_2_CombatAIFormulas = fHk2BSScaleSC_CombatAIFormulas;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_CombatAIFormulas

// @f4 0x142bedf30
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_CombatAIFormulas

// @f4 0x142bedf90
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_CombatAIFormulas

// @f4 0x142bedfa0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_CombatAIFormulas()
{
}

// @f4 0x142bedfb0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_CombatAIFormulas
