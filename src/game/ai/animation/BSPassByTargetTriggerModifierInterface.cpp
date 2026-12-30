// Functions of game/ai/animation/BSPassByTargetTriggerModifierInterface in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <intrin.h>
#include <emmintrin.h>
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <cstdlib>
#include <cstring>
#include <new>
#include "shared/ManagedObject.h"
#include "hkPlanarPrelude.h"
#include "IMovementState.h"

// @f4 0x140f9b590  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSPassByTargetTriggerModifierInterface_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BSPassByTargetTriggerModifierInterface_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_lambda_3917b636_operator_call

// @f4 0x140f9b5e0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSPassByTargetTriggerModifierInterface_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSPassByTargetTriggerModifierInterface_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSPassByTargetTriggerModifierInterface_lambda_4b841932_operator_call

// @f4 0x140f9b630  game/ai/animation/BSPassByTargetTriggerModifierInterface.cpp:46
namespace ns_BSPassByTargetTriggerModifierInterface_ctor {
class BSPassByTargetTriggerModifierInterface;

extern BSPassByTargetTriggerModifierInterface* BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface;
extern const void* BSPassByTargetTriggerModifierInterface_vftable[];

struct BSIPassByTargetTriggerModifierSingleton
{
    const void* const* vtable;  // 00
};

BSIPassByTargetTriggerModifierSingleton* BSIPassByTargetTriggerModifierSingleton_ctor(BSIPassByTargetTriggerModifierSingleton* self);

template <class T>
struct BSTSingletonSDM
{
    void Register() { BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface = static_cast<T*>(this); }
};

class BSPassByTargetTriggerModifierInterface :
    public BSIPassByTargetTriggerModifierSingleton,
    public BSTSingletonSDM<BSPassByTargetTriggerModifierInterface>
{
public:
    BSPassByTargetTriggerModifierInterface* BSPassByTargetTriggerModifierInterface_ctor();
};

// Constructs the interface: base singleton, registers the instance, then installs the vtable.
BSPassByTargetTriggerModifierInterface* BSPassByTargetTriggerModifierInterface::BSPassByTargetTriggerModifierInterface_ctor()
{
    BSIPassByTargetTriggerModifierSingleton_ctor(this);
    Register();
    vtable = BSPassByTargetTriggerModifierInterface_vftable;
    return this;
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_ctor

// @f4 0x140f9b6b0  game/ai/animation/BSPassByTargetTriggerModifierInterface.cpp:59
namespace ns_BSPassByTargetTriggerModifierInterface_GetEnabledImpl {
// src: modding community (BSHandleRefObject: reference count in the low 10 bits at +8, DeleteThis is vtable slot 1)
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long handleRefCount;  // 08
};

// src: modding community (TESObjectREFR: its BSHandleRefObject base at +0x20)
struct PassByReference {
    uint8_t unk00[0x20];
    NiRefObject handleRef;  // 20
};

extern PassByReference* pPlayer_2;  // the player's reference

// src: modding community (an NiPointer to a reference: releasing it drops the handle reference count)
struct PassByReferencePointer {
    PassByReference* object;

    PassByReferencePointer() : object(0) {}
    ~PassByReferencePointer()
    {
        if (object) {
            NiRefObject* ref = &object->handleRef;
            if ((_InterlockedDecrement(&ref->handleRefCount) & 0x3FF) == 0) {
                ref->DeleteThis();
            }
        }
    }
};

// src: reasoned layout from this function: a form whose type byte (+0x1A) is 0x41
struct PassByForm {
    uint8_t unk00[0x1a];
    uint8_t formType;  // 1A
};

// src: reasoned layout from this function
struct PassByObjectData {
    uint8_t unk000[0x380];
    PassByForm* form;  // 380
};

// src: reasoned layout from this function
struct hkbBehaviorGraph {
    uint8_t unk00[0x30];
    PassByObjectData* data;  // 30
};

// src: reasoned layout from this function
struct hkbCharacter {
    uint8_t unk00[0x80];
    hkbBehaviorGraph* object;  // 80
};

// src: reasoned layout from this function: the trigger arguments (an owner, and the object that passed by)
struct hkbContext {
    hkbCharacter* owner;    // 00
    hkbBehaviorGraph* object;  // 08
};

bool Actor_GetRider(PassByForm* form, PassByReferencePointer& reference) throw();  // the reference the form stands for

class BSPassByTargetTriggerModifierInterface;

// src: RTTI (slot 1 of BSPassByTargetTriggerModifierInterface's vtable); the function's name is not known. True
// unless the passing object (or else the owner's) is backed by a type-0x41 form whose reference is the player.
bool BSPassByTargetTriggerModifierInterface_GetEnabledImpl(BSPassByTargetTriggerModifierInterface* modifier, const hkbContext& arguments)
{
    bool result = true;
    hkbBehaviorGraph* object = arguments.object ? arguments.object : arguments.owner->object;
    if (object && object->data) {
        PassByForm* form = object->data->form;
        form = form->formType == 0x41 ? form : 0;
        if (form) {
            PassByReferencePointer reference;
            if (Actor_GetRider(form, reference)) {
                result = reference.object != pPlayer_2;
            }
        }
    }
    return result;
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_GetEnabledImpl

// @f4 0x140f9b750  game/ai/animation/BSPassByTargetTriggerModifierInterface.cpp:79
// Callees and data bound by address in the shared symbol map.
void  PlayerCamera_GetCameraPosition(void* context, void* out, bool flag);
extern void* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern __m128 DirectX_g_XMMask3;

struct Vec3 {
    float x;
    float y;
    float z;
};

struct OutVec {
    float x;
    float y;
    float z;
    int   unused;
};

struct TriggerNode {
    char     pad0[0x1a];
    uint8_t  kind;
    char     pad1[0xd0 - 0x1b];
    float    bounds[4];
};

struct MidNode {
    char         pad0[0x30];
    MidNode*     child;
    char         pad1[0x380 - 0x38];
    TriggerNode* trigger;
};

struct Owner {
    char     pad0[0x30];
    MidNode* child;
};

struct IndirectRef {
    char     pad0[0x80];
    Owner*   owner;
};

struct SourceRef {
    IndirectRef* direct;
    Owner*       indirect;
};

// BSPassByTargetTriggerModifierInterface, virtual function slot 2.  src: RTTI
void BSPassByTargetTriggerModifierInterface_GetInfoImpl(void* self, SourceRef* source, __m128* result, OutVec* out)
{
    TriggerNode* found = 0;
    Vec3 tmp;
    PlayerCamera_GetCameraPosition(BSTSingletonSDMBase_pinstanceS_PlayerCamera, &tmp, true);

    out->unused = 0;
    out->x = tmp.x;
    out->y = tmp.y;
    out->z = tmp.z;

    Owner* owner = source->indirect ? source->indirect : source->direct->owner;
    if (!owner)
        return;
    MidNode* node = owner->child;
    if (!node)
        return;
    TriggerNode* trigger = node->trigger;
    found = trigger->kind == 0x41 ? trigger : 0;
    if (!found)
        return;

    __m128 v = _mm_load_ps(found->bounds);
    _mm_store_ps((float*)result, _mm_and_ps(v, DirectX_g_XMMask3));
}

// @f4 0x140f9b800  game/ai/animation/BSPassByTargetTriggerModifierInterface.cpp:101
namespace ns_BSPassByTargetTriggerModifierInterface_GetMovementDirectionImpl {


enum
{
	FORM_TYPE_ACHR = 0x41
};

// Stand-in for TESObjectREFR and the other bases that precede IMovementState in Actor.
class TESObjectREFR
{
public:
	virtual ~TESObjectREFR();

	char pad08[0x1a - 0x8];
	uint8_t formType;
	char pad1b[0x128 - 0x1b];
};

class Actor : public TESObjectREFR, public IMovementState
{
};

class BShkbAnimationGraph
{
public:
	char pad00[0x380];
	TESObjectREFR* pHolder;
};

class hkbBehaviorGraph
{
public:
	char pad00[0x30];
	BShkbAnimationGraph* m_userData;
};

class hkbCharacter
{
public:
	char pad00[0x80];
	hkbBehaviorGraph* m_behaviorGraph;
};

class hkbContext
{
public:
	hkbCharacter* m_character;
	hkbBehaviorGraph* m_rootBehavior;
};

class BSPassByTargetTriggerModifierInterface
{
public:
	virtual void GetMovementDirectionImpl(const hkbContext& arContext, hkVector4f& arMovementDirection);
};

// src: PC_PDB_2019 0x140f9b800
void BSPassByTargetTriggerModifierInterface::GetMovementDirectionImpl(const hkbContext& arContext, hkVector4f& arMovementDirection)
{
	hkbBehaviorGraph* pGraph = arContext.m_rootBehavior ? arContext.m_rootBehavior : arContext.m_character->m_behaviorGraph;
	if (!pGraph)
		return;
	BShkbAnimationGraph* pAnimGraph = pGraph->m_userData;
	if (!pAnimGraph)
		return;
	TESObjectREFR* pHolder = pAnimGraph->pHolder;
	Actor* pActor = pHolder->formType == FORM_TYPE_ACHR ? static_cast<Actor*>(pHolder) : 0;
	if (pActor)
	{
		NiPoint3 directionVec;
		pActor->GetDirectionVector(directionVec, false);
		arMovementDirection.m_quad.m128_f32[3] = 0.0f;
		arMovementDirection.m_quad.m128_f32[0] = directionVec.x;
		arMovementDirection.m_quad.m128_f32[1] = directionVec.y;
		arMovementDirection.m_quad.m128_f32[2] = directionVec.z;
	}
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_GetMovementDirectionImpl

// @f4 0x140f9b8e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSPassByTargetTriggerModifierInterface_lambda_a67e05a2_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BSPassByTargetTriggerModifierInterface_lambda_a67e05a2_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_lambda_a67e05a2_operator_call

// @f4 0x140f9b960  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSPassByTargetTriggerModifierInterface_lambda_6a1fcb24_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BSPassByTargetTriggerModifierInterface_lambda_6a1fcb24_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_lambda_6a1fcb24_operator_call

// @f4 0x140f9b9f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSPassByTargetTriggerModifierInterface_lambda_ef322c1d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSPassByTargetTriggerModifierInterface_lambda_ef322c1d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSPassByTargetTriggerModifierInterface_lambda_ef322c1d_operator_call

// @f4 0x140f9ba40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSPassByTargetTriggerModifierInterface_lambda_ef322c1d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSPassByTargetTriggerModifierInterface_lambda_ef322c1d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BSPassByTargetTriggerModifierInterface_lambda_ef322c1d_helper_func_cdecl

// @f4 0x140f9bac0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSPassByTargetTriggerModifierInterface_lambda_b2a7e7ab_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool BSPassByTargetTriggerModifierInterface_lambda_b2a7e7ab_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_lambda_b2a7e7ab_operator_call

// @f4 0x140f9bae0  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* owner, void* entry);

bool BSPassByTargetTriggerModifierInterface_lambda_b2a7e7ab_helper_func_cdecl(void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x140f9bbb0
namespace ns_BSPassByTargetTriggerModifierInterface_scalar_deleting_dtor {
extern void* BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface;
extern const void* const BSPassByTargetTriggerModifierInterface_vftable[];
void BSIPassByTargetTriggerModifierSingleton_dtor(void* object);
extern unsigned char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSPassByTargetTriggerModifierInterface; REASONED; destroys the object and conditionally releases its storage.
void* DeleteBSPassByTargetTriggerModifierInterface(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = BSPassByTargetTriggerModifierInterface_vftable;
    BSTSingletonSDMBase_pinstanceS_BSPassByTargetTriggerModifierInterface = nullptr;
    BSIPassByTargetTriggerModifierSingleton_dtor(object);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, object, false);
    }
    return object;
}
}   // namespace ns_BSPassByTargetTriggerModifierInterface_scalar_deleting_dtor

// @f4 0x142ab4040  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPassByTargetTriggerModifierInterface {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPassByTargetTriggerModifierInterface();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPassByTargetTriggerModifierInterface() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPassByTargetTriggerModifierInterface);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab4070  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSPassByTargetTriggerModifierInterface()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142ab4080  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSPassByTargetTriggerModifierInterface {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSPassByTargetTriggerModifierInterface();

void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSPassByTargetTriggerModifierInterface()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSPassByTargetTriggerModifierInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab4090  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSPassByTargetTriggerModifierInterface {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSPassByTargetTriggerModifierInterface();

void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSPassByTargetTriggerModifierInterface()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSPassByTargetTriggerModifierInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab40a0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPassByTargetTriggerModifierInterface {
void atexit_atonexit(void (*)());
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPassByTargetTriggerModifierInterface();

void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPassByTargetTriggerModifierInterface()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPassByTargetTriggerModifierInterface);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab40b0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSPassByTargetTriggerModifierInterface {
extern float DEG_1_BSPassByTargetTriggerModifierInterface;
extern float DEG_15_BSPassByTargetTriggerModifierInterface;

// Derives one global setting from another at startup.
void init_DEG_15_BSPassByTargetTriggerModifierInterface()
{
    DEG_15_BSPassByTargetTriggerModifierInterface = DEG_1_BSPassByTargetTriggerModifierInterface * 15.0f;
}
}   // namespace ns_init_DEG_15_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab40d0  bscore/bscoremath.h:44
extern float DEG_TO_RAD_BSPassByTargetTriggerModifierInterface;
extern float DEG_1_BSPassByTargetTriggerModifierInterface;

void init_DEG_1_BSPassByTargetTriggerModifierInterface()
{
    DEG_1_BSPassByTargetTriggerModifierInterface = DEG_TO_RAD_BSPassByTargetTriggerModifierInterface;
}

// @f4 0x142ab40f0  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSPassByTargetTriggerModifierInterface[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSPassByTargetTriggerModifierInterface()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSPassByTargetTriggerModifierInterface, 0);
}

// @f4 0x142ab4100  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface {
extern float fHk2BSScaleSC_BSPassByTargetTriggerModifierInterface;
extern float fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface()
{
    fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface = 1.0f / fHk2BSScaleSC_BSPassByTargetTriggerModifierInterface;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab4120  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPassByTargetTriggerModifierInterface {
extern float DEG_15_BSPassByTargetTriggerModifierInterface;
extern float fMaxAngleToConsiderForwardC_BSPassByTargetTriggerModifierInterface;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPassByTargetTriggerModifierInterface()
{
    fMaxAngleToConsiderForwardC_BSPassByTargetTriggerModifierInterface = DEG_15_BSPassByTargetTriggerModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab4140  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSPassByTargetTriggerModifierInterface {
extern float DEG_1_BSPassByTargetTriggerModifierInterface;
extern float fSmallAngleS_BSPassByTargetTriggerModifierInterface;

void init_Movement_Constants_fSmallAngleS_BSPassByTargetTriggerModifierInterface()
{
    fSmallAngleS_BSPassByTargetTriggerModifierInterface = DEG_1_BSPassByTargetTriggerModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab4160  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPassByTargetTriggerModifierInterface {
extern float DEG_1_BSPassByTargetTriggerModifierInterface;
extern float fSmallAngleSpeedS_BSPassByTargetTriggerModifierInterface;

void init_Movement_Constants_fSmallAngleSpeedS_BSPassByTargetTriggerModifierInterface()
{
    fSmallAngleSpeedS_BSPassByTargetTriggerModifierInterface = DEG_1_BSPassByTargetTriggerModifierInterface;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab4180  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSPassByTargetTriggerModifierInterface {
extern float fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface;
extern float vBS2HkScaleSC_BSPassByTargetTriggerModifierInterface;
extern float vBS2HkScaleSC_m128_f32_1_BSPassByTargetTriggerModifierInterface;
extern float vBS2HkScaleSC_m128_f32_2_BSPassByTargetTriggerModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vBS2HkScaleSC_BSPassByTargetTriggerModifierInterface()
{
    vBS2HkScaleSC_BSPassByTargetTriggerModifierInterface = fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface;
    vBS2HkScaleSC_m128_f32_1_BSPassByTargetTriggerModifierInterface = fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface;
    vBS2HkScaleSC_m128_f32_2_BSPassByTargetTriggerModifierInterface = fBS2HkScaleSC_BSPassByTargetTriggerModifierInterface;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSPassByTargetTriggerModifierInterface

// @f4 0x142ab41b0  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSPassByTargetTriggerModifierInterface {
extern float fHk2BSScaleSC_BSPassByTargetTriggerModifierInterface;
extern float vHk2BSScaleSC_BSPassByTargetTriggerModifierInterface;
extern float vHk2BSScaleSC_m128_f32_1_BSPassByTargetTriggerModifierInterface;
extern float vHk2BSScaleSC_m128_f32_2_BSPassByTargetTriggerModifierInterface;

// Fills three global settings from one at startup.
void init_bhkConvert_vHk2BSScaleSC_BSPassByTargetTriggerModifierInterface()
{
    vHk2BSScaleSC_BSPassByTargetTriggerModifierInterface = fHk2BSScaleSC_BSPassByTargetTriggerModifierInterface;
    vHk2BSScaleSC_m128_f32_1_BSPassByTargetTriggerModifierInterface = fHk2BSScaleSC_BSPassByTargetTriggerModifierInterface;
    vHk2BSScaleSC_m128_f32_2_BSPassByTargetTriggerModifierInterface = fHk2BSScaleSC_BSPassByTargetTriggerModifierInterface;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSPassByTargetTriggerModifierInterface

// @f4 0x142be8010
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPassByTargetTriggerModifierInterface {
// Compiler intrinsic for the atomic count-down on an engine object.
extern "C" long _InterlockedDecrement(long volatile* value);

// A handle-referenced engine object.  The reference count shares its dword
// with the object's handle index, which the table validation reads from the
// upper bits.  src: RTTI (BSHandleRefObject)
class BSHandleRefObject {
public:
    BSHandleRefObject();
    virtual ~BSHandleRefObject();   // +0x00, vtable slot 0
    virtual void DeleteThis();      // +0x00, vtable slot 1
    long refCountAndIndex;          // +0x08
};

// One slot of the process-wide reference handle table: a flags word and the
// object the handle points at.  src: reasoned name (handle table entry)
struct ReferenceHandleEntry {
    uint32_t flags;                  // +0x00
    uint32_t pad04;                  // +0x04
    BSHandleRefObject* object;       // +0x08
};

// The reference handle table, one 16-byte entry per 21-bit handle index.
extern "C" ReferenceHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[0x200000];

// Drops the handle's reference to every object still registered in the
// reference handle table, from the last entry back to the first, and deletes
// the objects whose reference count reaches zero.
// src: reasoned name (reference handle table release at shutdown)
void ReleaseAllReferenceHandles()
{
    int index = 0x1fffff;
    ReferenceHandleEntry* entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries + 0x200000;
    for (; index >= 0; --index) {
        BSHandleRefObject* object = (--entry)->object;
        if (object != 0) {
            if ((_InterlockedDecrement(&object->refCountAndIndex) & 0x3ff) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPassByTargetTriggerModifierInterface

// @f4 0x142be8070
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSPassByTargetTriggerModifierInterface()
{
}

// @f4 0x142be8080
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSPassByTargetTriggerModifierInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSPassByTargetTriggerModifierInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSPassByTargetTriggerModifierInterface

// @f4 0x142be8090
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPassByTargetTriggerModifierInterface {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPassByTargetTriggerModifierInterface()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPassByTargetTriggerModifierInterface
