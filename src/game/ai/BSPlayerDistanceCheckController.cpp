// Functions of game/ai/BSPlayerDistanceCheckController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MemoryManager.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <stdint.h>
#include "BSTArray.h"
#include <intrin.h>
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/TwoPointers.h"
#include "types/NiRTTI.h"

// @f4 0x140e91230  bsmain/BSModelDB.h:365
TwoPointers* BSPlayerDistanceCheckController_lambda_3763db3e_ctor(TwoPointers* ptr, void* first, void* second)
{
    ptr->first = first;
    ptr->second = second;
    return ptr;
}

// @f4 0x140e91250  bsmain/BSModelDB.h:365
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool BSPlayerDistanceCheckController_lambda_3763db3e_operator_call(void **item);
};

bool HolderStub::BSPlayerDistanceCheckController_lambda_3763db3e_operator_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}

// @f4 0x140e91290  bsmain/BSQueuedResourceCollection.h:216
struct Pair { int value; };

Pair* BSPlayerDistanceCheckController_lambda_3917b636_ctor(Pair* self, Pair* other)
{
    self->value = other->value;
    return self;
}

// @f4 0x140e912a0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSPlayerDistanceCheckController_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool BSPlayerDistanceCheckController_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSPlayerDistanceCheckController_lambda_3917b636_operator_call

// @f4 0x140e912f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSPlayerDistanceCheckController_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSPlayerDistanceCheckController_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSPlayerDistanceCheckController_lambda_4b841932_operator_call

// @f4 0x140e91340  game/ai/BSPlayerDistanceCheckController.cpp:123
namespace ns_BSPlayerDistanceCheckController_CreateClone {
class NiCloningProcess;
class NiObjectNET;

// src: PC_PDB_2019 (NiObject, 16 bytes)
// src: PC_PDB_2019 (NiTimeController, 0x48 bytes: its flags at 0x10)
class NiTimeController : public NiObject
{
public:
    NiTimeController() throw();

    static void* operator new(size_t auiSize) { return MemoryManager::Instance().Allocate(auiSize, 0, false); }
    void CopyMembers(NiTimeController* apDest, NiCloningProcess& kCloning);

    struct Flags
    {
        void Set(unsigned short ausMask) { usValue |= ausMask; }
        unsigned short usValue;
    };
    Flags m_uFlags;                            // 0x10
    NiObjectNET* m_pkTarget;                   // 0x18
    unsigned char unknown_0020[0x48 - 0x20];
};

// src: PC_PDB_2019 (BSPlayerDistanceCheckController, 96 bytes)
class BSPlayerDistanceCheckController : public NiTimeController
{
public:
    typedef void (*DistanceCheckCallback)();

    BSPlayerDistanceCheckController()
    {
        for (int i = 0; i < 2; ++i)
            fCheckDistance[i] = -1.0f;
        fLastDistance = -1.0f;
        pfnCallback = 0;
        m_uFlags.Set(0x100);
    }
    virtual NiObject* CreateClone(NiCloningProcess& kCloning);

    // The index is clamped to the last entry, as in the out-of-line copies of these two.
    void SetCheckDistance(unsigned int auiIndex, float afDistance)
    {
        if (auiIndex > 1)
            auiIndex = 1;
        fCheckDistance[auiIndex] = afDistance;
    }
    float GetCheckDistance(unsigned int auiIndex) const
    {
        unsigned int uiIndex = 1;
        if (auiIndex < uiIndex)
            uiIndex = auiIndex;
        return fCheckDistance[uiIndex];
    }

    float fCheckDistance[2];             // 0x48
    float fLastDistance;                 // 0x50
    DistanceCheckCallback pfnCallback;   // 0x58
};

// src: PC_PDB_2019 0x140e91340
NiObject* BSPlayerDistanceCheckController::CreateClone(NiCloningProcess& kCloning)
{
    BSPlayerDistanceCheckController* pClone = new BSPlayerDistanceCheckController;
    // Q14: the callback is read through a __restrict copy of this, so its load may pass the clone's stores.
    BSPlayerDistanceCheckController* __restrict pSrc = this;
    float fFirst = GetCheckDistance(0);
    pClone->SetCheckDistance(0, fFirst);
    float fSecond = GetCheckDistance(1);
    pClone->pfnCallback = pSrc->pfnCallback;
    pClone->SetCheckDistance(1, fSecond);

    NiTimeController::CopyMembers(pClone, kCloning);
    return pClone;
}
}   // namespace ns_BSPlayerDistanceCheckController_CreateClone

// @f4 0x140e91440  game/ai/BSPlayerDistanceCheckController.cpp:30
extern uint8_t BSPlayerDistanceCheckController_vftable[];
void NiTimeController_ctor();

uint64_t * BSPlayerDistanceCheckController_ctor(uint64_t *self)

{
  NiTimeController_ctor();
  *self = (uint64_t)BSPlayerDistanceCheckController_vftable;
  self[9] = 0xbf800000bf800000;
  *(uint32_t *)(self + 10) = 0xbf800000;
  self[0xb] = 0;
  *(uint16_t *)(self + 2) = *(uint16_t *)(self + 2) | 0x100;
  return self;
}

// @f4 0x140e914d0  game/ai/BSPlayerDistanceCheckController.cpp:57
struct TargetStruct
{
    uint8_t unk00[0x48];
    float unk48[0x10];
};

extern "C" void BSPlayerDistanceCheckController_SetCheckDistance(TargetStruct* self, float val, uint32_t index)
{
    uint32_t r8 = index;
    if (r8 > 1)
    {
        r8 = 1;
    }
    self->unk48[r8] = val;
}

// @f4 0x140e914f0  game/ai/BSPlayerDistanceCheckController.cpp:66
namespace ns_BSPlayerDistanceCheckController_GetCallback {
struct BSPlayerDistanceCheckController {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_pkTarget;
    uint64_t m_spNext;
    uint64_t fCheckDistance;
    uint64_t unk50;
    void* pfnCallback;
    void* GetCallback();
};

void* BSPlayerDistanceCheckController::GetCallback() {
    return pfnCallback;
}
}   // namespace ns_BSPlayerDistanceCheckController_GetCallback

// @f4 0x140e91500  game/ai/BSPlayerDistanceCheckController.cpp:74
namespace ns_BSPlayerDistanceCheckController_SetCallback {
struct BSPlayerDistanceCheckController {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t m_pkTarget;
    uint64_t m_spNext;
    uint64_t fCheckDistance;
    uint64_t unk50;
    void* pfnCallback;
    void SetCallback(void* value);
};

void BSPlayerDistanceCheckController::SetCallback(void* apfnCallback) {
    pfnCallback = apfnCallback;
}
}   // namespace ns_BSPlayerDistanceCheckController_SetCallback

// @f4 0x140e91680  game/ai/BSPlayerDistanceCheckController.cpp:114
namespace ns_BSPlayerDistanceCheckController_TargetIsRequiredType {
struct Node;

struct NiObjectNET
{
    virtual void unknown000();
    virtual void DeleteThis();
    virtual Node* GetRTTI();
};

struct BSPlayerDistanceCheckController
{
    uint8_t unknown000[0x38];
    NiObjectNET* m_pkTarget;
};

struct Node
{
    uint8_t unknown000[0x08];
    Node* unknown008;
};

extern Node NiAVObject_ms_RTTI;

bool BSPlayerDistanceCheckController_TargetIsRequiredType(const BSPlayerDistanceCheckController* object)
{
    NiObjectNET* child = object->m_pkTarget;
    if (child == nullptr)
        return false;
    Node* node = child->GetRTTI();
    if (node == nullptr)
        return false;
    do
    {
        if (node == &NiAVObject_ms_RTTI)
            return true;
        node = node->unknown008;
    } while (node != nullptr);
    return false;
}
}   // namespace ns_BSPlayerDistanceCheckController_TargetIsRequiredType

// @f4 0x140e916e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSPlayerDistanceCheckController_lambda_9c82fc24_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool BSPlayerDistanceCheckController_lambda_9c82fc24_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSPlayerDistanceCheckController_lambda_9c82fc24_operator_call

// @f4 0x140e91760  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSPlayerDistanceCheckController_lambda_300c817e_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool BSPlayerDistanceCheckController_lambda_300c817e_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_BSPlayerDistanceCheckController_lambda_300c817e_operator_call

// @f4 0x140e917f0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSPlayerDistanceCheckController_lambda_9e6a1fb1_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSPlayerDistanceCheckController_lambda_9e6a1fb1_operator_call(void*, void* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSPlayerDistanceCheckController_lambda_9e6a1fb1_operator_call

// @f4 0x140e91810  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* apManager, void* apArg);

bool BSPlayerDistanceCheckController_lambda_9e6a1fb1_helper_func_cdecl(void* apArg)
{
	BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, apArg);
	return true;
}

// @f4 0x140e91860  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSPlayerDistanceCheckController_lambda_9ed24e1d_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSPlayerDistanceCheckController_lambda_9ed24e1d_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BSPlayerDistanceCheckController_lambda_9ed24e1d_operator_call

// @f4 0x140e918b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSPlayerDistanceCheckController_lambda_9ed24e1d_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSPlayerDistanceCheckController_lambda_9ed24e1d_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BSPlayerDistanceCheckController_lambda_9ed24e1d_helper_func_cdecl

// @f4 0x140e91910
namespace ns_BSPlayerDistanceCheckController_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void NiTimeController_dtor(void* object);

// src: RTTI (BSPlayerDistanceCheckController, vtable slot 0 is its scalar deleting destructor)
class BSPlayerDistanceCheckController
{
public:
	virtual ~BSPlayerDistanceCheckController() { NiTimeController_dtor(this); }

	void* BSPlayerDistanceCheckController_scalar_deleting_dtor(unsigned int flags);
};

void* BSPlayerDistanceCheckController::BSPlayerDistanceCheckController_scalar_deleting_dtor(unsigned int flags)
{
	this->BSPlayerDistanceCheckController::~BSPlayerDistanceCheckController();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_BSPlayerDistanceCheckController_scalar_deleting_dtor

// @f4 0x140e91970  game/ai/BSPlayerDistanceCheckController.h:42
namespace ns_BSPlayerDistanceCheckController_GetRTTI {
extern const NiRTTI BSPlayerDistanceCheckController_ms_RTTI;

class BSPlayerDistanceCheckController {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSPlayerDistanceCheckController::GetRTTI() const
{
    return &BSPlayerDistanceCheckController_ms_RTTI;
}
}   // namespace ns_BSPlayerDistanceCheckController_GetRTTI

// @f4 0x140e91980  gamebryo/corelibs/nimain/NiTimeController.inl:180
namespace ns_NiTimeController_SetMandatoryUpdate {
// NiTimeController_SetMandatoryUpdate: sets or clears flag 0x100 of the 16-bit flags at +0x10.
// src: reasoned (name unknown)
struct NiTimeController {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint16_t m_uFlags;  // 10

    void NiTimeController_SetMandatoryUpdate(bool a_set);
};

void NiTimeController::NiTimeController_SetMandatoryUpdate(bool abUpdate)
{
    if (abUpdate) {
        m_uFlags |= 0x100;
    } else {
        m_uFlags &= ~0x100;
    }
}
}   // namespace ns_NiTimeController_SetMandatoryUpdate

// @f4 0x142aa9490  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPlayerDistanceCheckController {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPlayerDistanceCheckController();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPlayerDistanceCheckController() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPlayerDistanceCheckController);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPlayerDistanceCheckController

// @f4 0x142aa94c0  bsmain/bspointerhandlemanager.h:614
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSPlayerDistanceCheckController()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142aa94d0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSPlayerDistanceCheckController {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSPlayerDistanceCheckController();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSPlayerDistanceCheckController()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSPlayerDistanceCheckController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSPlayerDistanceCheckController

// @f4 0x142aa94e0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSPlayerDistanceCheckController {
void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSPlayerDistanceCheckController();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSPlayerDistanceCheckController()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSPlayerDistanceCheckController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSPlayerDistanceCheckController

// @f4 0x142aa94f0  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPlayerDistanceCheckController {
void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPlayerDistanceCheckController();
void atexit_atonexit(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPlayerDistanceCheckController()
{
    atexit_atonexit(atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPlayerDistanceCheckController);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPlayerDistanceCheckController

// @f4 0x142aa9500  game/ai/BSPlayerDistanceCheckController.cpp:26
extern "C" {
void NiRTTI_ctor(void* a, const char* name, void* c);
extern uint8_t BSPlayerDistanceCheckController_ms_RTTI;
extern uint8_t NiTimeController_ms_RTTI;
}

// src: string BSPlayerDistanceCheckController; registers this Gamebryo type.
void RegisterType_BSPlayerDistanceCheckController()
{
    NiRTTI_ctor(&BSPlayerDistanceCheckController_ms_RTTI, "BSPlayerDistanceCheckController", &NiTimeController_ms_RTTI);
}

// @f4 0x142aa9520  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSPlayerDistanceCheckController {
extern float DEG_1_BSPlayerDistanceCheckController;
extern float real_41700000;
extern float DEG_15_BSPlayerDistanceCheckController;

void init_DEG_15_BSPlayerDistanceCheckController()
{
	DEG_15_BSPlayerDistanceCheckController = real_41700000 * DEG_1_BSPlayerDistanceCheckController;
}
}   // namespace ns_init_DEG_15_BSPlayerDistanceCheckController

// @f4 0x142aa9540  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSPlayerDistanceCheckController {
extern float DEG_TO_RAD_BSPlayerDistanceCheckController;
extern float DEG_1_BSPlayerDistanceCheckController;

void init_DEG_1_BSPlayerDistanceCheckController()
{
    DEG_1_BSPlayerDistanceCheckController = DEG_TO_RAD_BSPlayerDistanceCheckController;
}
}   // namespace ns_init_DEG_1_BSPlayerDistanceCheckController

// @f4 0x142aa9560  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSPlayerDistanceCheckController[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSPlayerDistanceCheckController()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSPlayerDistanceCheckController, 0);
}

// @f4 0x142aa9570  bshavok/bhkconvert.h:58
extern float fHk2BSScaleSC_BSPlayerDistanceCheckController;
extern float fBS2HkScaleSC_BSPlayerDistanceCheckController;

float init_bhkConvert_fBS2HkScaleSC_BSPlayerDistanceCheckController()
{
    fBS2HkScaleSC_BSPlayerDistanceCheckController = 1.0f / fHk2BSScaleSC_BSPlayerDistanceCheckController;
    return 1.0f / fHk2BSScaleSC_BSPlayerDistanceCheckController;
}

// @f4 0x142aa9590  bspathfinding/MovementDefines.h:247
namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPlayerDistanceCheckController {
extern float DEG_15_BSPlayerDistanceCheckController;
extern float fMaxAngleToConsiderForwardC_BSPlayerDistanceCheckController;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPlayerDistanceCheckController()
{
    fMaxAngleToConsiderForwardC_BSPlayerDistanceCheckController = DEG_15_BSPlayerDistanceCheckController;
}
}   // namespace ns_init_Movement_Constants_fMaxAngleToConsiderForwardC_BSPlayerDistanceCheckController

// @f4 0x142aa95b0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSPlayerDistanceCheckController {
extern float DEG_1_BSPlayerDistanceCheckController;
extern float fSmallAngleS_BSPlayerDistanceCheckController;

void init_Movement_Constants_fSmallAngleS_BSPlayerDistanceCheckController()
{
    fSmallAngleS_BSPlayerDistanceCheckController = DEG_1_BSPlayerDistanceCheckController;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSPlayerDistanceCheckController

// @f4 0x142aa95d0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPlayerDistanceCheckController {
extern float DEG_1_BSPlayerDistanceCheckController;
extern float fSmallAngleSpeedS_BSPlayerDistanceCheckController;

void init_Movement_Constants_fSmallAngleSpeedS_BSPlayerDistanceCheckController()
{
    fSmallAngleSpeedS_BSPlayerDistanceCheckController = DEG_1_BSPlayerDistanceCheckController;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSPlayerDistanceCheckController

// @f4 0x142aa95f0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_BSPlayerDistanceCheckController;
extern float vBS2HkScaleSC_BSPlayerDistanceCheckController;
extern float vBS2HkScaleSC_m128_f32_1_BSPlayerDistanceCheckController;
extern float vBS2HkScaleSC_m128_f32_2_BSPlayerDistanceCheckController;

void init_bhkConvert_vBS2HkScaleSC_BSPlayerDistanceCheckController()
{
	vBS2HkScaleSC_BSPlayerDistanceCheckController = fBS2HkScaleSC_BSPlayerDistanceCheckController;
	vBS2HkScaleSC_m128_f32_1_BSPlayerDistanceCheckController = fBS2HkScaleSC_BSPlayerDistanceCheckController;
	vBS2HkScaleSC_m128_f32_2_BSPlayerDistanceCheckController = fBS2HkScaleSC_BSPlayerDistanceCheckController;
}

// @f4 0x142aa9620  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSPlayerDistanceCheckController {
extern float fHk2BSScaleSC_BSPlayerDistanceCheckController;
extern float vHk2BSScaleSC_BSPlayerDistanceCheckController;
extern float vHk2BSScaleSC_m128_f32_1_BSPlayerDistanceCheckController;
extern float vHk2BSScaleSC_m128_f32_2_BSPlayerDistanceCheckController;

void init_bhkConvert_vHk2BSScaleSC_BSPlayerDistanceCheckController()
{
	vHk2BSScaleSC_BSPlayerDistanceCheckController = fHk2BSScaleSC_BSPlayerDistanceCheckController;
	vHk2BSScaleSC_m128_f32_1_BSPlayerDistanceCheckController = fHk2BSScaleSC_BSPlayerDistanceCheckController;
	vHk2BSScaleSC_m128_f32_2_BSPlayerDistanceCheckController = fHk2BSScaleSC_BSPlayerDistanceCheckController;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSPlayerDistanceCheckController

// @f4 0x142bdffd0
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPlayerDistanceCheckController {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPlayerDistanceCheckController()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSPlayerDistanceCheckController

// @f4 0x142be0030
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSPlayerDistanceCheckController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSPlayerDistanceCheckController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSPlayerDistanceCheckController

// @f4 0x142be0040
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSPlayerDistanceCheckController()
{
}

// @f4 0x142be0050
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPlayerDistanceCheckController {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPlayerDistanceCheckController()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSPlayerDistanceCheckController
