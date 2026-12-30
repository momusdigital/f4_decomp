// Functions of game/ai/AIProcess_High in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "MagicTarget.h"
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include <new>
#include <stdint.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "Actor.h"
#include "BSFixedString.h"
#include <float.h>
#include <type_traits>
#include "NiAVObject.h"
#include "BSFaceGenAnimationData.h"
#include <cstdint>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "Setting.h"
#include "shared/BGSDefaultObjectManager.h"
#include "shared/FixedString.h"
#include "shared/ManagedObject.h"
#include "shared/Point3.h"
#include "shared/SubgraphIdentifier.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "shared/RefBase.h"
#include "shared/TargetStruct.h"
#include "BSHandleRefObject.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "shared/HandleManager.h"
#include "shared/SubgraphHandle.h"
#include "ActorState.h"
#include "IKeywordFormBase.h"
#include "BSSoundHandle.h"
#include "shared/Part.h"
#include "fields/AIProcess.h"
#include "fields/Actor.h"
#include "types/MiddleHighProcessData.h"
#include "types/HighProcessData.h"
#include "types/CachedValues.h"
#include "enums/BUMP_TYPE.h"
#include "enums/COMMAND_TYPE.h"
#include "enums/DEFAULT_OBJECT.h"
#include "enums/DETECTION_PRIORITY.h"
#include "enums/DIALOGUE_SUBTYPE.h"
#include "enums/DIALOGUE_TYPE.h"
#include "enums/FALLOUT_BEHAVIORS.h"
#include "enums/QUEUED_SUB_BUFFER_TYPE.h"
#include "enums/RESET_3D_FLAGS.h"
#include "enums/VOICE_STATE.h"
#include "types/IMovementSelectIdle.h"
#include "types/TESShout.h"

// @f4 0x140e34a20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_AIProcess_High_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool AIProcess_High_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_AIProcess_High_lambda_3917b636_operator_call

// @f4 0x140e34a70  bsmain/BSQueuedResourceCollection.h:251
namespace ns_AIProcess_High_lambda_4b841932_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool AIProcess_High_lambda_4b841932_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_AIProcess_High_lambda_4b841932_operator_call

// @f4 0x140e34ac0  game/ai/AIProcess_High.cpp:562
// src: reasoned - clear the global flag byte at bWanderStarted
extern "C" char bWanderStarted;

void AIProcessUtils_ClearWanderStarted()
{
    bWanderStarted = 0;
}

// @f4 0x140e34ad0  game/ai/AIProcess_High.cpp:1719
// The "was empty" flag.  src: reasoned name
extern "C" uint8_t AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests;

// The reset counter.  src: reasoned name
extern "C" uint32_t AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed;

// The remembered empty state.  src: reasoned name
extern "C" bool AIProcessUtils_GreetingIdleChatterTicket_bGrantingTickets;

// Clears the state and remembers whether it was already empty.
// src: reasoned name
void AIProcessUtils_UpdateGreetingIdleChatterTickets()
{
    AIProcessUtils_GreetingIdleChatterTicket_bGrantingTickets = AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests == 0;

    AIProcessUtils_GreetingIdleChatterTicket_NumQueriesAllowed = 0;
    AIProcessUtils_GreetingIdleChatterTicket_bDeniedAnyRequests = 0;
}

// @f4 0x140e34b00  game/ai/AIProcess_High.cpp:1784
namespace ns_AIProcess_dtor {
struct AIProcess;
struct HighProcessData;
struct Object3;
struct Object4;
struct Object5;

class MiddleLowProcessData;
class MiddleHighProcessData;
class CachedValues;
class TESObjectREFR;
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    unsigned char m18;
    uint8_t pad19[0x3f];
    CachedValues* pCachedValues;
    uint8_t pad60[0x8];
    unsigned char m68;
    uint8_t pad69[0xf];
    TESObjectREFR* GenericLocationsList_m_item;
    Object3* GenericLocationsList_m_pkNext;
};

struct HighProcessData
{
    uint8_t pad0[0x308];
    unsigned char m308;
};

struct Object3
{
    uint8_t pad0[0x8];
    void* m8;
};

extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSSimpleList_TESObjectREFR_dtor(void*);
void ActorPackage_dtor(void*);
void ActorPackage_NullOut(void*);
void BSSimpleList_ObjectstoAcquire_dtor(void*);
void AIProcess_ClearData(void*);
void MiddleHighUtil_ClearReservation(AIProcess*, void*);
void ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(void*, bool);
void HighProcessData_dtor(void*);
void AIProcess_RemoveAllQueuedItems(AIProcess*);
void MiddleHighProcessData_dtor(void*);
void CachedValues_dtor(void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

static inline void free_memory(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void AIProcess_dtor(AIProcess* apArg1)
{
    if (apArg1->pHigh != 0)
    {
        ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(&apArg1->pHigh->m308, true);
        void* highData = apArg1->pHigh;
        if (highData != 0)
        {
            HighProcessData_dtor(highData);
            free_memory(highData);
        }
    }
    if (apArg1->pMiddleHigh != 0)
    {
        MiddleHighUtil_ClearReservation(apArg1, apArg1->pMiddleHigh);
        AIProcess_RemoveAllQueuedItems(apArg1);
        void* middleData = apArg1->pMiddleHigh;
        if (middleData != 0)
        {
            MiddleHighProcessData_dtor(middleData);
            free_memory(middleData);
        }
    }
    void* baseData = apArg1->pMiddleLow;
    if (baseData != 0)
    {
        free_memory(baseData);
    }
    ActorPackage_NullOut(&apArg1->m18);
    AIProcess_ClearData(apArg1);
    void* cached = apArg1->pCachedValues;
    if (cached != 0)
    {
        CachedValues_dtor(cached);
        free_memory(cached);
        (&apArg1->pCachedValues)[0] = 0;
    }
    if (apArg1->GenericLocationsList_m_pkNext != 0)
    {
        void* next;
        do
        {
            Object3* node = apArg1->GenericLocationsList_m_pkNext;
            next = node->m8;
            (&node->m8)[0] = 0;
            void* listNode = apArg1->GenericLocationsList_m_pkNext;
            if (listNode != 0)
            {
                BSSimpleList_TESObjectREFR_dtor(listNode);
                free_memory(listNode);
            }
            (&apArg1->GenericLocationsList_m_pkNext)[0] = (Object3*)next;
        } while (next != 0);
    }
    (&apArg1->GenericLocationsList_m_item)[0] = 0;
    BSSimpleList_ObjectstoAcquire_dtor(&apArg1->m68);
    ActorPackage_dtor(&apArg1->m18);
}
}   // namespace ns_AIProcess_dtor

// @f4 0x140e34d00  game/ai/AIProcess_High.cpp:11197
namespace ns_AIProcess_MoveToHigh {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct MiddleLowProcessData {
    MiddleLowProcessData() : value(0) {}

    uint32_t value;
};




// Lazily created sub-objects.
struct AIProcess {
    MiddleLowProcessData* pMiddleLow;     // 0x00
    MiddleHighProcessData* pMiddleHigh;         // 0x08
    HighProcessData* pHigh;         // 0x10
    uint8_t unk18[0x40];
    CachedValues* pCachedValues;         // 0x58
    uint8_t unk60[0x7f];
    uint8_t ucProcessLevel;                  // 0xdf
    void MoveToHigh();
};

MiddleHighProcessData* MiddleHighProcessData_ctor(void* memory);
HighProcessData* HighProcessData_ctor(void* memory);
CachedValues* CachedValues_ctor(void* memory);

void AIProcess::MoveToHigh()
{
    ucProcessLevel = 0;
    if (pMiddleLow == 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 4, 0, false);
        pMiddleLow = memory ? new (memory) MiddleLowProcessData : 0;
    }
    if (pMiddleHigh == 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x4c0, 0, false);
        pMiddleHigh = memory ? MiddleHighProcessData_ctor(memory) : 0;
    }
    if (pHigh == 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x5a0, 0, false);
        pHigh = memory ? HighProcessData_ctor(memory) : 0;
    }
    if (pCachedValues == 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
        pCachedValues = memory ? CachedValues_ctor(memory) : 0;
    }
}
}   // namespace ns_AIProcess_MoveToHigh

// @f4 0x140e34fd0  game/ai/AIProcess_High.cpp:11221
namespace ns_AIProcess_MoveToMiddleLow {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

struct MiddleLowProcessData {
    MiddleLowProcessData() : value(0) {}

    uint32_t value;
};

struct MiddleHighProcessData {
    uint8_t unk00[0x4c0];
};

struct HighProcessData {
    uint8_t unk00[0x5a0];
};

struct CachedValues {
    uint8_t unk00[0x60];
};

// Lazily created sub-objects.
struct AIProcess {
    MiddleLowProcessData* pMiddleLow;     // 0x00
    MiddleHighProcessData* pMiddleHigh;         // 0x08
    HighProcessData* pHigh;         // 0x10
    uint8_t unk18[0x40];
    CachedValues* pCachedValues;         // 0x58
    uint8_t unk60[0x7f];
    uint8_t ucProcessLevel;                  // 0xdf
    void MoveToMiddleLow();
};

void HighProcessData_dtor(HighProcessData* part);
void MiddleHighProcessData_dtor(MiddleHighProcessData* part);
void CachedValues_dtor(CachedValues* part);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void AIProcess::MoveToMiddleLow()
{
    HighProcessData* part2 = pHigh;
    ucProcessLevel = 2;
    if (part2) {
        HighProcessData_dtor(part2);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, part2, false);
        pHigh = 0;
    }
    MiddleHighProcessData* part1 = pMiddleHigh;
    if (part1) {
        MiddleHighProcessData_dtor(part1);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, part1, false);
        CachedValues* part3 = pCachedValues;
        pMiddleHigh = 0;
        if (part3) {
            CachedValues_dtor(part3);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, part3, false);
        }
        pCachedValues = 0;
    }
    if (pMiddleLow == 0) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        void* memory = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 4, 0, false);
        pMiddleLow = memory ? new (memory) MiddleLowProcessData : 0;
    }
}
}   // namespace ns_AIProcess_MoveToMiddleLow

// @f4 0x140e35130  game/ai/AIProcess_High.cpp:11229
namespace ns_AIProcess_MoveToLow {
// Forward declarations for types referenced by offset
struct HighProcessData; // src: PDB 1.10.155
struct MiddleHighProcessData; // src: PDB 1.10.155
struct CachedValues; // src: PDB 1.10.155
struct MiddleLowProcessData; // src: PDB 1.10.155

// AIProcess layout (src: PDB 1.10.155)
// Offset 0x00: MiddleLowProcessData *pMiddleLow
// Offset 0x08: MiddleHighProcessData *pMiddleHigh
// Offset 0x10: HighProcessData *pHigh
// Offset 0x58: CachedValues *pCachedValues
// Offset 0xDF: unsigned char ucProcessLevel
struct AIProcess // src: PDB 1.10.155
{
    MiddleLowProcessData *pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;
    HighProcessData *pHigh;
    char pad_0x18[0x58 - 0x18];
    CachedValues *pCachedValues;
    char pad_0x60[0xDF - 0x60];
    unsigned char ucProcessLevel;
    void MoveToLow();
};

// Callees
extern void HighProcessData_dtor(HighProcessData *pHigh); // src: PDB 1.10.155 (HighProcessData::~HighProcessData)
extern void MiddleHighProcessData_dtor(MiddleHighProcessData *pMiddleHigh); // src: PDB 1.10.155 (MiddleHighProcessData::~MiddleHighProcessData)
extern void CachedValues_dtor(CachedValues *pCachedValues); // src: PDB 1.10.155 (CachedValues::~CachedValues)
extern void MemoryManager_Deallocate(void *cbuffer, void *ptr, int b); // MemoryManager::Deallocate
extern void MemoryManager_UpdateInitState(void *cbuffer, unsigned *uiinitFence); // MemoryManager::UpdateInitState

// Globals
extern unsigned char MemoryManager_Instance_cbuffer[]; // MemoryManager cbuffer
extern unsigned int MemoryManager_Instance_uiinitFence; // MemoryManager uiinitFence

// AIProcess::MoveToLow  // src: PDB 1.10.155
void AIProcess::MoveToLow()
{
    HighProcessData *pHigh = this->pHigh;
    ucProcessLevel = 3;
    if (pHigh != nullptr)
    {
        HighProcessData_dtor(pHigh);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pHigh, 0);
        this->pHigh = nullptr;
    }
    MiddleHighProcessData *pMiddleHigh = this->pMiddleHigh;
    if (pMiddleHigh != nullptr)
    {
        MiddleHighProcessData_dtor(pMiddleHigh);
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pMiddleHigh, 0);
        CachedValues *pCachedValues = this->pCachedValues;
        this->pMiddleHigh = nullptr;
        if (pCachedValues != nullptr)
        {
            CachedValues_dtor(pCachedValues);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pCachedValues, 0);
        }
        this->pCachedValues = nullptr;
    }
    MiddleLowProcessData *pMiddleLow = this->pMiddleLow;
    if (this->pMiddleLow != nullptr)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, pMiddleLow, 0);
        this->pMiddleLow = nullptr;
    }
}
}   // namespace ns_AIProcess_MoveToLow

// @f4 0x140e35270  game/ai/AIProcess_High.cpp:10048
namespace ns_AIProcess_SetActivateReady {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetActivateReady(bool v);
};

void AIProcess::SetActivateReady(bool abFlag) { if (pHigh) pHigh[0x57c] = abFlag; }
}   // namespace ns_AIProcess_SetActivateReady

// @f4 0x140e35290  game/ai/AIProcess_High.cpp:10054
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57C(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1404]) {
        return true;
    }
    return false;
}

// @f4 0x140e352b0  game/ai/AIProcess_High.cpp:1847
namespace ns_AIProcess_GetReplayDelayArray {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's member at +0x20.  src: reasoned name
struct HighProcessData {
    char unknown000[0x20];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    Member* AIProcess_GetReplayDelayArray() const;
};

// The part's member, or the default when there is no part.
Member* AIProcess::AIProcess_GetReplayDelayArray() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_AIProcess_GetReplayDelayArray

// @f4 0x140e35d50  game/ai/AIProcess_High.cpp:2098
void AIProcess_SetPickNewIdle(uint64_t self, uint64_t abNew)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (value1 == 0) {
        return;
    }
    *reinterpret_cast<uint8_t*>(value1 + 0x571) = static_cast<uint8_t>(abNew);
    if (static_cast<uint8_t>(abNew) == 0) {
        return;
    }
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (value3 == 0) {
        return;
    }
    *reinterpret_cast<uint8_t*>(value3 + 0x596) = 1;
    return;
}

// @f4 0x140e35d80  game/ai/AIProcess_High.cpp:2112
namespace ns_AIProcess_GetPickNewIdle {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x571.  src: reasoned name
struct HighProcessData {
    char unknown000[0x571];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    bool AIProcess_GetPickNewIdle() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_GetPickNewIdle() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_GetPickNewIdle

// @f4 0x140e35da0  game/ai/AIProcess_High.cpp:2119
struct AIProcess_ToggleDonotInterruptAnimation_Target
{
    uint8_t unk00[0x10];
    void* ptr_rdx;
};

struct AIProcess_ToggleDonotInterruptAnimation_Data
{
    uint8_t unk00[0x59c];
    uint8_t flag;
};

extern "C" void AIProcess_ToggleDonotInterruptAnimation(AIProcess_ToggleDonotInterruptAnimation_Target* self)
{
    AIProcess_ToggleDonotInterruptAnimation_Data* data = (AIProcess_ToggleDonotInterruptAnimation_Data*)self->ptr_rdx;
    if (data != nullptr)
    {
        data->flag = (data->flag == 0);
    }
}

// @f4 0x140e35dd0  game/ai/AIProcess_High.cpp:2132
namespace ns_AIProcess_GetDonotInterruptAnimation {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59c.  src: reasoned name
struct HighProcessData {
    char unknown000[0x59c];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    bool AIProcess_GetDonotInterruptAnimation() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_GetDonotInterruptAnimation() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_GetDonotInterruptAnimation

// @f4 0x140e35df0  game/ai/AIProcess_High.cpp:2138
namespace ns_AIProcess_IsQueueDialogueInterrupt {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59d.  src: reasoned name
struct HighProcessData {
    char unknown000[0x59d];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    bool AIProcess_IsQueueDialogueInterrupt() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_IsQueueDialogueInterrupt() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_IsQueueDialogueInterrupt

// @f4 0x140e35e10  game/ai/AIProcess_High.cpp:2143
namespace ns_AIProcess_QueueDialogueInterrupt {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void QueueDialogueInterrupt(bool v);
};

void AIProcess::QueueDialogueInterrupt(bool abQueued) { if (pHigh) pHigh[0x59d] = abQueued; }
}   // namespace ns_AIProcess_QueueDialogueInterrupt

// @f4 0x140e35e30  game/ai/AIProcess_High.cpp:2232
namespace ns_AIProcess_SetSkipVoiceEndIdleStop {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetSkipVoiceEndIdleStop(bool v);
};

void AIProcess::SetSkipVoiceEndIdleStop(bool abValue) { if (pHigh) pHigh[0x572] = abValue; }
}   // namespace ns_AIProcess_SetSkipVoiceEndIdleStop

// @f4 0x140e35e50  game/ai/AIProcess_High.cpp:2239
namespace ns_AIProcess_GetSkipVoiceEndIdleStop {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x572.  src: reasoned name
struct HighProcessData {
    char unknown000[0x572];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    bool AIProcess_GetSkipVoiceEndIdleStop() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_GetSkipVoiceEndIdleStop() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_GetSkipVoiceEndIdleStop

// @f4 0x140e35e70  game/ai/AIProcess_High.cpp:2246
namespace ns_AIProcess_SetLastCrippledValue {
// The part's setting at +0x458.  src: reasoned name
class ActorValueInfo;
struct HighProcessData {
    char unknown000[0x458];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_SetLastCrippledValue(void* value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetLastCrippledValue(void* apActorValue)
{
    if (pHigh)
        pHigh->setting = apActorValue;
}
}   // namespace ns_AIProcess_SetLastCrippledValue

// @f4 0x140e35e90  game/ai/AIProcess_High.cpp:2254
namespace ns_AIProcess_GetLastCrippledValue {
// The part's value at +0x458.  src: reasoned name
class ActorValueInfo;
struct HighProcessData {
    char unknown000[0x458];
    ActorValueInfo* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    const ActorValueInfo* AIProcess_GetLastCrippledValue() const;
};

// The part's value, or null when there is no part.
const ActorValueInfo* AIProcess::AIProcess_GetLastCrippledValue() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetLastCrippledValue

// @f4 0x140e35eb0  game/ai/AIProcess_High.cpp:2172
namespace ns_AIProcess_SetReturnFaceTimer {
// AIProcess_SetReturnFaceTimer: sets the float at +0x544 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t pLastGreeting;  // 400
    uint64_t pNextGreeting;  // 408
    uint64_t pIdleToPlay;  // 410
    uint64_t pTalkIdle;  // 418
    uint64_t LoadingDynamicIdleFilename;  // 420
    uint64_t unk428;  // 428
    uint64_t pCommandPackage;  // 430
    uint64_t pGreetTopic;  // 438
    uint64_t unk440;  // 440
    uint64_t hFaceGenGeomHandle;  // 448
    uint64_t unk450;  // 450
    uint64_t pLastCrippleValue;  // 458
    uint64_t unk460;  // 460
    uint64_t spHealthBarNode;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t pLeveledSpellList;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t hLipSynchAnim;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t pActorsGeneratedDetectionEvent;  // 4B8
    uint64_t spDetectionListener;  // 4C0
    uint64_t UpdateDetectionTimer;  // 4C8
    uint64_t spRequest;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t QueuedActionA_ExtendedBuffer_Core_Buffer;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t QueuedAdjustmentA_pBuffer;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t LastQueuedAdjustmentA_pBuffer;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint32_t fHitReactionTimer;  // 540
    float    value;  // 544
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetReturnFaceTimer(float a_value);
};

void AIProcess::AIProcess_SetReturnFaceTimer(float afDelay)
{
    if (pHigh) {
        pHigh->value = afDelay;
    }
}
}   // namespace ns_AIProcess_SetReturnFaceTimer

// @f4 0x140e35ed0  game/ai/AIProcess_High.cpp:2180
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset544(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[337];
    }
    return 0.0f;
}

// @f4 0x140e35ef0  game/ai/AIProcess_High.cpp:18857
namespace ns_AIProcess_UpdateHoldFaceTimer {
class Actor;
struct AIProcess;

struct HighProcessData {
    uint8_t unk000[0x544];
    float fHoldFaceTimer;
};

struct AIProcess {
    uint8_t unk00[0x10];
    HighProcessData* pHigh;
    void UpdateHoldFaceTimer(Actor* target);
};

extern float appTimer_fDelta;

void Actor_SetFaceToArchetypeExpression(void* target);

void AIProcess::UpdateHoldFaceTimer(Actor* apActor)
{
    if (apActor == 0)
        return;

    if (pHigh != 0 && pHigh->fHoldFaceTimer > 0.0f)
    {
        pHigh->fHoldFaceTimer -= appTimer_fDelta;
        if (0.0f >= pHigh->fHoldFaceTimer)
        {
            Actor_SetFaceToArchetypeExpression(apActor);
            pHigh->fHoldFaceTimer = 0.0f;
        }
    }
}
}   // namespace ns_AIProcess_UpdateHoldFaceTimer

// @f4 0x140e35f60  game/ai/AIProcess_High.cpp:2193
namespace ns_AIProcess_SetTryTalkTimer {
// Sets the float at +0x548 of the object at +0x10, when there is one.

struct HighProcessData
{
	uint64_t NonMorphChannelsInstance;  // 000
	uint64_t GunState_CollisionRequest;  // 008
	uint64_t GunState_UpdateTimer;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t pCurrentShout;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t pSandBoxLocation;  // 070
	uint64_t LastSpokenToArray_pBuffer;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t AnimSequencer_ActionsM_pTerminator;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t AnimSequencer_ActionsM_pTable;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t PathingIdleSelectionEnums_FromState;  // 110
	uint64_t PathingIdleSelectionEnums_ToState;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t MyReanimateData_pReanimateSpell;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t CurrentMovementType_TypeName;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t pTeleportFadeRef;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t CachedPathingLocation_pNavMesh;  // 288
	uint64_t CachedPathingLocation_pNavMeshes;  // 290
	uint64_t CachedPathingLocation_spCell;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t pCachedPathingLocationNavmesh;  // 2A8
	uint64_t CachedPathingLocationLock;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t pAvoidAreas;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t strVoiceSubtitle;  // 2E0
	uint64_t KnowledgeArray_pBuffer;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t KnowledgeLock;  // 300
	uint64_t QueueofGreetingsArray_pBuffer;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t spAttackData;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t pOutputModel;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t pNode;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t pLastGreeting;  // 400
	uint64_t pNextGreeting;  // 408
	uint64_t pIdleToPlay;  // 410
	uint64_t pTalkIdle;  // 418
	uint64_t LoadingDynamicIdleFilename;  // 420
	uint64_t unk428;  // 428
	uint64_t pCommandPackage;  // 430
	uint64_t pGreetTopic;  // 438
	uint64_t unk440;  // 440
	uint64_t hFaceGenGeomHandle;  // 448
	uint64_t unk450;  // 450
	uint64_t pLastCrippleValue;  // 458
	uint64_t unk460;  // 460
	uint64_t spHealthBarNode;  // 468
	uint64_t unk470;  // 470
	uint64_t unk478;  // 478
	uint64_t pLeveledSpellList;  // 480
	uint64_t unk488;  // 488
	uint64_t unk490;  // 490
	uint64_t unk498;  // 498
	uint64_t hLipSynchAnim;  // 4A0
	uint64_t unk4A8;  // 4A8
	uint64_t unk4B0;  // 4B0
	uint64_t pActorsGeneratedDetectionEvent;  // 4B8
	uint64_t spDetectionListener;  // 4C0
	uint64_t UpdateDetectionTimer;  // 4C8
	uint64_t spRequest;  // 4D0
	uint64_t unk4D8;  // 4D8
	uint64_t QueuedActionA_ExtendedBuffer_Core_Buffer;  // 4E0
	uint64_t unk4E8;  // 4E8
	uint64_t QueuedAdjustmentA_pBuffer;  // 4F0
	uint64_t unk4F8;  // 4F8
	uint64_t unk500;  // 500
	uint64_t LastQueuedAdjustmentA_pBuffer;  // 508
	uint64_t unk510;  // 510
	uint64_t unk518;  // 518
	uint64_t unk520;  // 520
	uint64_t unk528;  // 528
	uint64_t unk530;  // 530
	uint64_t unk538;  // 538
	uint64_t unk540;  // 540
	float value;  // 548
};

struct AIProcess
{
	void AIProcess_SetTryTalkTimer(float a_value);

	uint64_t pMiddleLow;   // 00
	uint64_t pMiddleHigh;   // 08
	HighProcessData* pHigh;   // 10
};

void AIProcess::AIProcess_SetTryTalkTimer(float afDelay)
{
	if (pHigh)
		pHigh->value = afDelay;
}
}   // namespace ns_AIProcess_SetTryTalkTimer

// @f4 0x140e35f80  game/ai/AIProcess_High.cpp:2201
namespace ns_AIProcess_GetTryTalkTimer {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x548.  src: reasoned name
struct HighProcessData {
    char unknown000[0x548];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    float AIProcess_GetTryTalkTimer() const;
};

// The part's value, or the default when there is no part.
float AIProcess::AIProcess_GetTryTalkTimer() const
{
    return part ? part->value : -1.0f;
}
}   // namespace ns_AIProcess_GetTryTalkTimer

// @f4 0x140e35fb0  game/ai/AIProcess_High.cpp:2212
struct AIProcess_SetTryTalkAmount_Data
{
    uint8_t  unk000[0x54c];
    uint16_t value; // 0x54c
};

// Reasoned: updates the 16-bit value of the optional data at 0x10.
struct AIProcess_SetTryTalkAmount_Owner
{
    void AIProcess_SetTryTalkAmount(uint16_t v);

    uint8_t        unk00[0x10];
    AIProcess_SetTryTalkAmount_Data* data; // 0x10
};

void AIProcess_SetTryTalkAmount_Owner::AIProcess_SetTryTalkAmount(uint16_t v)
{
    if (data)
        data->value = v;
}

// @f4 0x140e35fd0  game/ai/AIProcess_High.cpp:2220
struct AIProcess_GetTryTalkAmount_Data
{
    uint8_t  unk000[0x54c];
    uint16_t value; // 0x54c
};

// Reasoned: the 16-bit value of the data at 0x10, or 0.
struct AIProcess_GetTryTalkAmount_Owner
{
    uint16_t AIProcess_GetTryTalkAmount() const;

    uint8_t             unk00[0x10];
    AIProcess_GetTryTalkAmount_Data* data; // 0x10
};

uint16_t AIProcess_GetTryTalkAmount_Owner::AIProcess_GetTryTalkAmount() const
{
    uint16_t result = 0;
    if (data)
        result = data->value;
    return result;
}

// @f4 0x140e36080  game/ai/AIProcess_High.cpp:2286
void AIProcess_SetLastSeenLocation(uint64_t self, uint64_t loc)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value1 == 0)) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(loc);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        *reinterpret_cast<uint32_t*>(value3 + 0xe8) = value2;
        const uint32_t value5 = *reinterpret_cast<const uint32_t*>(loc + 0x4);
        *reinterpret_cast<uint32_t*>(value3 + 0xec) = value5;
        const uint32_t value7 = *reinterpret_cast<const uint32_t*>(loc + 0x8);
        *reinterpret_cast<uint32_t*>(value3 + 0xf0) = value7;
    }
}

// @f4 0x140e360b0  game/ai/AIProcess_High.cpp:2292

extern "C" uint64_t AIProcess_GetLastSeenLocation(TargetStruct* self)
{
    if (self->unk10 != 0)
    {
        return self->unk08 + 0xe8;
    }

    return 0;
}

// @f4 0x140e368f0  game/ai/AIProcess_High.cpp:2773
namespace ns_AIProcess_SetDoingSayTo {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetDoingSayTo(bool v);
};

void AIProcess::SetDoingSayTo(bool abFlag) { if (pHigh) pHigh[0x584] = abFlag; }
}   // namespace ns_AIProcess_SetDoingSayTo

// @f4 0x140e374c0  game/ai/AIProcess_High.cpp:2688
namespace ns_AIProcess_CallVampireFeedAttack {
class Actor;
struct AIProcess;
struct Object2;
struct Object3;
struct NiRefObject;

struct AIProcess
{
    uint8_t pad0[0xbc];
    unsigned char mbc; // +0xbc
    void CallVampireFeedAttack(Actor* apArg2);
};

struct Object2
{
    uint8_t pad0[0x1a];
    unsigned char m1a; // +0x1a
};

struct Object3
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

struct NiRefObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount; // +0x8
};


extern void* pPlayer_2;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(void*, void*);
void* Actor_Kill(void*, void*, float, unsigned char, unsigned char);
void* SandmanKill_NotifyOfSandmanKill();

void AIProcess::CallVampireFeedAttack(Actor* apActor)
{
    Object2* sptarget;
    sptarget = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&mbc, &sptarget);
    void* value11 = 0;
    void* value12 = sptarget;
    if (sptarget != 0)
    {
        void* value6 = (sptarget->m1a == 0x41 ? sptarget : 0);
        Object3* value7 = (Object3*)sptarget;
        if ((sptarget->m1a == 0x41 ? sptarget : 0) != 0)
        {
            void* value2 = (sptarget->m1a == 0x41 ? sptarget : 0);
            void* value3 = sptarget;
            Actor_Kill((sptarget->m1a == 0x41 ? sptarget : 0), apActor, 0.0f, 1, 0);
            if (apActor == pPlayer_2)
            {
                SandmanKill_NotifyOfSandmanKill();
            }
            value6 = value2;
            value7 = (Object3*)value3;
        }
        NiRefObject* sub = (NiRefObject*)&value7->m20;
        long result4 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result4 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value11 = value6;
        value12 = value7;
    }
}
}   // namespace ns_AIProcess_CallVampireFeedAttack

// @f4 0x140e37560  game/ai/AIProcess_High.cpp:2704
namespace ns_AIProcess_ProcessCannibal {
extern const unsigned BSUntypedPointerHandle_21_5_hNull;
class TESBoundObject;
class BGSAction;
class TESPackage;
class AIProcess;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char referenceComponents[0x90];
  OBJ_REFR data;
  bool TestFlag(unsigned bit) const { return ((iFormFlags >> bit) & 1) != 0; }
  void ReenableInputForPlayer();
  bool GetEditorDead() const;
};
class Actor : public TESObjectREFR {
public:
  char actorComponents[0x134 - 0xf0];
  unsigned bReanimating : 1;
  unsigned nWeaponState : 3;
  int GetWeaponState() const { return nWeaponState; }
  char actorData[0x300 - 0x138];
  AIProcess *pCurrentProcess;
  struct Methods {
    void *actorMethods[201];
    void (*DrawWeaponMagicHands)(Actor *, bool);
  };
  void DrawWeaponMagicHands(bool draw) {
    (*reinterpret_cast<Methods **>(this))->DrawWeaponMagicHands(this, draw);
  }
  bool PerformAction(BGSAction *, TESObjectREFR *);
  void SetHasBeenEaten(bool);
  void AttackAlarm(Actor *, bool);
};
class PlayerCharacter : public Actor {
public:
  void SetAIControlledPackage(bool);
};
class PlayerCamera {
public:
  void StopTempForced3rdPerson();
};
extern PlayerCharacter *pPlayer_2;
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCamera *BSTSingletonSDMBase_pinstanceS_PlayerCamera;
namespace CorpseEaten {
void NotifyOfCorpseEaten();
}
extern BGSAction *AnimationSystemUtils_GetDefaultObjectForActionPerkCannibal();
template <class T> class NiPointer {
public:
  NiPointer() : m_pObject(0) {}
  explicit NiPointer(T *object) : m_pObject(object) {
    if (object)
      object->IncRefCount();
  }
  NiPointer(const NiPointer &rhs) : m_pObject(rhs.m_pObject) {
    if (m_pObject)
      m_pObject->IncRefCount();
  }
  ~NiPointer() throw() {
    if (m_pObject)
      m_pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) {
    if (m_pObject != apObject) {
      T *pOld = m_pObject;
      if (apObject)
        apObject->IncRefCount();
      m_pObject = apObject;
      if (pOld)
        pOld->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return m_pObject; }
  T *m_pObject;
};

template <int I, int J> class BSUntypedPointerHandle {
public:
  BSUntypedPointerHandle() : iBits(BSUntypedPointerHandle_21_5_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &aRhs)
      : iBits(aRhs.iBits) {}
  unsigned int iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut);
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut);
};
// @f4-second-body 0x14000ab60
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
    NiPointer<T> &spSmartPointerOut) {
  const unsigned int iBits = aHandle.iBits;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex) {
      aHandle.iBits = 0;
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.m_pObject != 0;
}
typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    ReferenceHandles;

struct HighProcessData {
  char processState[0x17c];
  float fActivationHeight;
  char animationAndIdleState[0x571 - 0x180];
  bool bPlayIdle;
};
class AIProcess {
public:
  void *lowAndMiddleData[2];
  HighProcessData *pHigh;
  char packageState[0xbc - 0x18];
  ObjectHandle hTarget;
  void ProcessCannibal(Actor *apActor) throw();
  bool SetTargetForPackage(Actor *);
  bool GetCurrentActionComplete() const;
  void SetCurrentActionComplete(bool);
  void AddToProcedureIndexRunning(Actor *, int);
  void SetRunOncePackage(TESPackage *, Actor *);
  bool StopCurrentIdle(Actor &, bool, bool);
};
// src: PC_PDB_2019 0x140e37560
void AIProcess::ProcessCannibal(Actor *apActor) throw() {
  if (!pHigh)
    return;
  if (apActor->nWeaponState) {
    apActor->DrawWeaponMagicHands(false);
    return;
  }
  NiPointer<TESObjectREFR> sptarget;
  ReferenceHandles::GetSmartPointer(hTarget, sptarget);
  if (!sptarget) {
    SetTargetForPackage(apActor);
    ReferenceHandles::GetSmartPointer(hTarget, sptarget);
  }
  if (sptarget && !sptarget.m_pObject->TestFlag(11) &&
      !sptarget.m_pObject->TestFlag(5)) {
    if (apActor->GetWeaponState() >= 3)
      apActor->DrawWeaponMagicHands(false);
    Actor *target = sptarget.m_pObject->cFormType == 0x41
                        ? static_cast<Actor *>(sptarget.m_pObject)
                        : 0;
    if (!GetCurrentActionComplete()) {
      if (pHigh)
        pHigh->fActivationHeight =
            sptarget.m_pObject->data.Location.z - apActor->data.Location.z;
      if (apActor->PerformAction(AnimationSystemUtils_GetDefaultObjectForActionPerkCannibal(), target)) {
        if (apActor == TESObjectREFR_pPlayerRefr)
          CorpseEaten::NotifyOfCorpseEaten();
        if (target)
          target->SetHasBeenEaten(true);
        SetCurrentActionComplete(true);
        if (pHigh)
          pHigh->bPlayIdle = false;
        if (pHigh)
          pHigh->fActivationHeight = 0;
      }
    } else if (pHigh && pHigh->bPlayIdle) {
      AddToProcedureIndexRunning(apActor, 1);
      pPlayer_2->ReenableInputForPlayer();
      if (target) {
        if (!target->GetEditorDead()) {
          target->AttackAlarm(apActor, false);
          target->pCurrentProcess->SetRunOncePackage(0, target);
        }
        apActor->pCurrentProcess->SetRunOncePackage(0, pPlayer_2);
        pPlayer_2->SetAIControlledPackage(false);
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->StopTempForced3rdPerson();
      }
    }
  } else {
    apActor->pCurrentProcess->StopCurrentIdle(*apActor, true, true);
    AddToProcedureIndexRunning(apActor, 1);
    apActor->pCurrentProcess->SetRunOncePackage(0, pPlayer_2);
    pPlayer_2->SetAIControlledPackage(false);
  }
}
}   // namespace ns_AIProcess_ProcessCannibal

// @f4 0x140e37830  game/ai/AIProcess_High.cpp:2785
extern "C" {
    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
}

struct AIProcess_ClearDialogTarget_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void AIProcess_ClearDialogTarget(AIProcess_ClearDialogTarget_Struct* self)
{
    uint64_t rdx = self->unk10;

    if (rdx != 0)
    {
        uint32_t val = BSUntypedPointerHandle_21_5_hNull;
        uint32_t* target = (uint32_t*)rdx;
        target[0x440 / 4] = val;
    }
}

// @f4 0x140e37850  game/ai/AIProcess_High.cpp:2260
// AIProcess_GetSandboxLocation: returns the value at +0x70 of the linked object, or null without one.

struct LinkedObject
{
    unsigned char pad00[0x70];
    void* value;
};

struct LinkHolder
{
    void* AIProcess_GetSandboxLocation() const;

    unsigned char pad00[0x10];
    LinkedObject* linked;
};

void* LinkHolder::AIProcess_GetSandboxLocation() const
{
    LinkedObject* object = linked;
    if (object) {
        return object->value;
    }
    return object;
}

// @f4 0x140e37870  game/ai/AIProcess_High.cpp:2267
namespace ns_AIProcess_SetSandboxLocation {
// The part's setting at +0x70.  src: reasoned name
class IAIWorldLocation;
struct HighProcessData {
    char unknown000[0x70];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_SetSandboxLocation(void* value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetSandboxLocation(void* apLocation)
{
    if (pHigh)
        pHigh->setting = apLocation;
}
}   // namespace ns_AIProcess_SetSandboxLocation

// @f4 0x140e37890  game/ai/AIProcess_High.cpp:2791
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset384(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[225];
    }
    return 0.0f;
}

// @f4 0x140e378b0  game/ai/AIProcess_High.cpp:2797
namespace ns_AIProcess_SetSocialTalkTimer {
// AIProcess_SetSocialTalkTimer: sets the float at +0x384 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint32_t fProcedureEvalTimer;  // 380
    float    value;  // 384
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetSocialTalkTimer(float a_value);
};

void AIProcess::AIProcess_SetSocialTalkTimer(float afTime)
{
    if (pHigh) {
        pHigh->value = afTime;
    }
}
}   // namespace ns_AIProcess_SetSocialTalkTimer

// @f4 0x140e378d0  game/ai/AIProcess_High.cpp:2803
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset573(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1395]) {
        return true;
    }
    return false;
}

// @f4 0x140e378f0  game/ai/AIProcess_High.cpp:2809
namespace ns_AIProcess_SetDetectAlert {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetDetectAlert(bool v);
};

void AIProcess::SetDetectAlert(bool abflag) { if (pHigh) pHigh[0x573] = abflag; }
}   // namespace ns_AIProcess_SetDetectAlert

// @f4 0x140e37910  game/ai/AIProcess_High.cpp:2815
namespace ns_AIProcess_SetFistsDrawn {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetFistsDrawn(bool v);
};

void AIProcess::SetFistsDrawn(bool abFistsDrawn) { if (pHigh) pHigh[0x58b] = abFistsDrawn; }
}   // namespace ns_AIProcess_SetFistsDrawn

// @f4 0x140e37e80  game/ai/AIProcess_High.cpp:2875
namespace ns_AIProcess_ResetSearchChatterTimer {
// The part's setting at +0x36c.  src: reasoned name
struct HighProcessData {
    char unknown000[0x36c];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_ResetSearchChatterTimer();
};

// Sets the part's setting to 2139095039, if there is a part.
void AIProcess::AIProcess_ResetSearchChatterTimer()
{
    if (pHigh)
        pHigh->setting = 2139095039;
}
}   // namespace ns_AIProcess_ResetSearchChatterTimer

// @f4 0x140e37ea0  game/ai/AIProcess_High.cpp:2881
namespace ns_AIProcess_GetActorsDetectionEvent {
class DetectionEvent;
struct HighProcessData
{
    uint8_t unk000[0x4b8];
    DetectionEvent* pActorsGeneratedDetectionEvent;  // 0x4b8
};

class MiddleLowProcessData;
class MiddleHighProcessData;
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;  // 0x10
    DetectionEvent* GetActorsDetectionEvent() const;
};

// Returns the target of the holder's data, or null when there is no data.
DetectionEvent* AIProcess::GetActorsDetectionEvent() const
{
    HighProcessData* data = pHigh;
    return data ? data->pActorsGeneratedDetectionEvent : 0;
}
}   // namespace ns_AIProcess_GetActorsDetectionEvent

// @f4 0x140e38000  game/ai/AIProcess_High.cpp:2908
namespace ns_AIProcess_RemoveDetectionEvent {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct AIProcess {
    uint8_t unk00[0x10];
    uint8_t* pHigh;
};

extern "C" void AIProcess_RemoveDetectionEvent(AIProcess* self)
{
    uint8_t* rax = self->pHigh;
    if (rax == nullptr) {
        return;
    }
    void* rbx = *reinterpret_cast<void**>(rax + 0x4b8);
    if (rbx == nullptr) {
        return;
    }
    *reinterpret_cast<void**>(rax + 0x4b8) = nullptr;
    if (MemoryManager_Instance_uiinitFence != 2U) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rbx, false);
}
}   // namespace ns_AIProcess_RemoveDetectionEvent

// @f4 0x140e38070  game/ai/AIProcess_High.cpp:2918
namespace ns_AIProcess_CheckForExpiredDetectionEvent {
extern float AITimer_fTimer;
extern float fDetectionEventExpireTime_uValue_str;

struct FadeNode
{
    char pad00[0x10];
    float fadeValue;
};

class HighProcessData;
struct AIProcess
{
    char pad00[0x10];
    HighProcessData* pHigh;
    void CheckForExpiredDetectionEvent();
};

// src: RTTI
struct Actor
{
    char pad00[0x4b8];
    FadeNode* fadeNode;
};

void AIProcess_RemoveDetectionEvent(AIProcess* owner);

void AIProcess::CheckForExpiredDetectionEvent()
{
    Actor* actor = (Actor*)pHigh;
    if (actor == NULL)
        return;
    FadeNode* fadeNode = actor->fadeNode;
    if (fadeNode == NULL)
        return;
    float diff = AITimer_fTimer - fadeNode->fadeValue;
    if (diff > fDetectionEventExpireTime_uValue_str)
        AIProcess_RemoveDetectionEvent(this);
}
}   // namespace ns_AIProcess_CheckForExpiredDetectionEvent

// @f4 0x140e380b0  game/ai/AIProcess_High.cpp:2928
namespace ns_AIProcess_ResetDelayTimer {
// The part's setting at +0x398.  src: reasoned name
struct HighProcessData {
    char unknown000[0x398];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_ResetDelayTimer();
};

// Sets the part's setting to 0, if there is a part.
void AIProcess::AIProcess_ResetDelayTimer()
{
    if (pHigh)
        pHigh->setting = 0;
}
}   // namespace ns_AIProcess_ResetDelayTimer

// @f4 0x140e380d0  game/ai/AIProcess_High.cpp:2934
extern "C" {
    extern float fAItalktoNPCtimer_uValue_str;
}

struct AIProcess_ResetTalkTimer_Object {
    uint8_t unk00[0x10];
    void* ptr;
};

extern "C" void AIProcess_ResetTalkTimer(AIProcess_ResetTalkTimer_Object* self) {
    void* target = self->ptr;

    if (target != nullptr) {
        float val = fAItalktoNPCtimer_uValue_str;
        *reinterpret_cast<float*>(static_cast<uint8_t*>(target) + 0x364) = val;
    }
}

// @f4 0x140e38100  game/ai/AIProcess_High.cpp:3082
namespace ns_AIProcess_ClearSubGraphs {

class BSTSmallArrayHeapAllocatorCore {
public:
    void Deallocate();

    uint32_t capacity;
};

template <class T, unsigned int InlineCount>
class BSTSmallArray;

template <>
class BSTSmallArray<SubgraphHandle, 2> {
public:
    const void* Data() const
    {
        return (allocator.capacity & 0x80000000u) ? storage.inlineData : storage.heapData;
    }

    void Clear()
    {
        if (Data()) {
            allocator.Deallocate();
            size = 0;
        }
    }

    BSTSmallArrayHeapAllocatorCore allocator;
    union Storage {
        void* heapData;
        uint64_t inlineData[2];
    } storage;
    uint32_t size;
};

namespace BGSAnimationSystemUtils {
void ReleaseSubGraph(const Actor& actor, BSTSmallArray<SubgraphHandle, 2>& subgraphs, bool releaseAssets);
}

struct SubgraphArray : BSTArrayHeapAllocator, BSTArrayBase {
    BSTSmallArray<SubgraphHandle, 2>& operator[](uint32_t index)
    {
        return static_cast<BSTSmallArray<SubgraphHandle, 2>*>(data)[index];
    }
};

struct MiddleHighProcessData {
    char reserved[0x2b8];
    SubgraphArray subgraphs;
    BSTSmallArray<SubgraphHandle, 2> activeSubgraphs;
    BSTSmallArray<SubgraphHandle, 2> previousSubgraphs;
    BSTSmallArray<SubgraphHandle, 2> queuedSubgraphs;
    BSTSmallArray<SubgraphHandle, 2> pendingSubgraphs;
};

class MiddleLowProcessData;
class AIProcess {
public:
    void ClearSubGraphs(const Actor& actor, bool releaseAssets);

    MiddleLowProcessData* high;
    MiddleHighProcessData* middleHigh;
};

// src: PC_PDB_2019 0x140e38100
void AIProcess::ClearSubGraphs(const Actor& arActorC, bool abKeepingGraphManagerC)
{
    if (middleHigh) {
        for (uint32_t index = 0; index < middleHigh->subgraphs.size; ++index) {
            if (middleHigh->subgraphs[index].size != 0) {
                BGSAnimationSystemUtils::ReleaseSubGraph(arActorC, middleHigh->subgraphs[index], abKeepingGraphManagerC);
            }
        }
        middleHigh->activeSubgraphs.Clear();
        middleHigh->previousSubgraphs.Clear();
        middleHigh->queuedSubgraphs.Clear();
        middleHigh->pendingSubgraphs.Clear();
    }
}
}   // namespace ns_AIProcess_ClearSubGraphs

// @f4 0x140e38270  game/ai/AIProcess_High.cpp:3148
namespace ns_AIProcess_SetPreloadedInitialSubgraphs {
void BGSAnimationSystemUtils_ReleaseSubGraph(uint64_t, uint64_t, uint8_t);
void BSTArray_CopyTo_SubgraphHandle_16(uint64_t, uint64_t);
void BSTArray_CopyTo_SubgraphIdentifier(uint64_t, uint64_t);
void BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaHeapAlloc(uint64_t, uint64_t);

void AIProcess_SetPreloadedInitialSubgraphs(int64_t self,uint64_t arActorC,int64_t arPreloadExtra)

{
  uint64_t value1;
  int64_t value2;
  int64_t value3;

  value1 = *(uint64_t *)(arPreloadExtra + 0x30);
  if (*(int64_t *)&((fields::AIProcess *)self)->pMiddleHigh != 0) {
    value2 = *(int64_t *)(*(int64_t *)&((fields::AIProcess *)self)->pMiddleHigh + 0x2b8);
    if (*(int *)(value2 + 0x18) != 0) {
      BGSAnimationSystemUtils_ReleaseSubGraph((uint64_t)(arActorC),(uint64_t)(value2),(uint8_t)(1));
    }
    BSTArray_CopyTo_SubgraphHandle_16((uint64_t)(value1),(uint64_t)(*(uint64_t *)(*(int64_t *)&((fields::AIProcess *)self)->pMiddleHigh + 0x2b8)));
    BSTArray_CopyTo_SubgraphIdentifier((uint64_t)(arPreloadExtra + 0xf0),(uint64_t)(*(int64_t *)&((fields::AIProcess *)self)->pMiddleHigh + 0x2d0));
  }
  value2 = *(int64_t *)(arPreloadExtra + 0x30);
  if (*(int64_t *)&((fields::AIProcess *)self)->pMiddleHigh != 0) {
    value3 = *(int64_t *)(*(int64_t *)&((fields::AIProcess *)self)->pMiddleHigh + 0x2b8);
    if (*(int *)(value3 + 0x58) != 0) {
      BGSAnimationSystemUtils_ReleaseSubGraph((uint64_t)(arActorC),(uint64_t)(value3 + 0x40),(uint8_t)(1));
    }
    BSTArray_CopyTo_SubgraphHandle_16((uint64_t)(value2 + 0x40),(uint64_t)(*(int64_t *)(*(int64_t *)&((fields::AIProcess *)self)->pMiddleHigh + 0x2b8) + 0x40));
    BSTArray_CopyTo_SubgraphIdentifier((uint64_t)(arPreloadExtra + 0x110),(uint64_t)(*(int64_t *)&((fields::AIProcess *)self)->pMiddleHigh + 0x310));
  }
  BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaHeapAlloc((uint64_t)(arPreloadExtra + 0x48),(uint64_t)(self));
  BGSAnimationSystemUtils_AddSubgraphIdleManagerRootsToProcess_BSTObjectArenaHeapAlloc((uint64_t)(arPreloadExtra + 0x80),(uint64_t)(self));
  *(uint8_t *)(arPreloadExtra + 0x154) = 1;
  return;
}
}   // namespace ns_AIProcess_SetPreloadedInitialSubgraphs

// @f4 0x140e384c0  game/ai/AIProcess_High.cpp:3031
namespace ns_AIProcess_LoadInitialSubGraphs {
struct AIProcess;
struct Actor;
struct Local8;

struct AIProcess
{
	char pad00[0x8];
	unsigned __int64 pMiddleHigh;
    unsigned char LoadInitialSubGraphs(Actor* apArg1, unsigned __int64 auiArg2);
};

struct Actor
{
	char pad00[0xb8];
	unsigned __int64 pParentCell;
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

extern unsigned __int64 tes_2;
unsigned int TES_GetCellPriority(unsigned __int64, unsigned __int64, unsigned int);
unsigned char LoadInitialSubgraphsHelper(Actor*, unsigned __int64, void*, unsigned __int64);

unsigned char AIProcess::LoadInitialSubGraphs(Actor* arActorC, unsigned __int64 arAnimationGraphManagerC)
{
	Local8 epriority;
	if (pMiddleHigh)
	{
	unsigned int cellPriority = TES_GetCellPriority(tes_2, arActorC->pParentCell, 0);
	unsigned __int64 v0 = pMiddleHigh;
	epriority.u0 = (unsigned int)cellPriority;
	unsigned char r1 = LoadInitialSubgraphsHelper(arActorC, arAnimationGraphManagerC, &epriority, v0);
	return (unsigned char)r1;
	}
	return 0;
}
}   // namespace ns_AIProcess_LoadInitialSubGraphs

// @f4 0x140e386a0  game/ai/AIProcess_High.cpp:3070
namespace ns_AIProcess_AreInitialSubGraphsLoaded {
struct AIProcess;
struct MiddleHighProcessData;
struct Object3;

struct AIProcess
{
    uint8_t pad0[0x8];
    MiddleHighProcessData* pMiddleHigh; // +0x8
    bool AreInitialSubGraphsLoaded(void* apArg2, int apArg3);
};

struct MiddleHighProcessData
{
    uint8_t pad0[0x2b8];
    Object3* SubGraphHandleA_pBuffer; // +0x2b8
};

struct Object3
{
    uint8_t pad0[0x40];
    unsigned char m40; // +0x40
    uint8_t pad41[0x5f];
    unsigned char ma0; // +0xa0
};

unsigned char BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(void*, void*, void*);

bool AIProcess::AreInitialSubGraphsLoaded(void* arActor, int aePriority)
{
    if (pMiddleHigh != 0)
    {
        Object3* hoist0 = pMiddleHigh->SubGraphHandleA_pBuffer;
        if ((BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(arActor, hoist0, &aePriority)) != 0)
        {
            if ((BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(arActor, &pMiddleHigh->SubGraphHandleA_pBuffer->m40, &aePriority)) != 0)
            {
                if ((BGSAnimationSystemUtils_IsAnimationSubGraphLoaded(arActor, &pMiddleHigh->SubGraphHandleA_pBuffer->ma0, &aePriority)) != 0)
                {
                    return true;
                }
            }
        }
        return false;
    }
    return true;
}
}   // namespace ns_AIProcess_AreInitialSubGraphsLoaded

// @f4 0x140e38740  game/ai/AIProcess_High.cpp:3219
namespace ns_AIProcess_LoadInstantInteractionAnimations {
// addr: 0x140e38740
// src: reasoned from PC_PDB_2019 0x140e38740 (AIProcess::LoadInstantInteractionAnimations)

class TESObjectCELL;
class SubgraphHandleArray;

enum IO_TASK_PRIORITY { kPriorityDefault = 0 };
enum Role { kRoleFurniture = 2 };


class TESObjectREFR {
public:
    char pad00[0x20];
    BSHandleRefObject handleRef;    // 0x20
    char pad30[0x20];
    IKeywordFormBase keywordForm;   // 0x50
    char pad58[0x60];
    TESObjectCELL* pParentCell;     // 0xb8
    char padC0[0x74];
    unsigned int uiFormFlags;                 // 0x134
};

class Actor : public TESObjectREFR {
public:
};

template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->handleRef.DecRefCount();
    }
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

struct BSPointerHandle {
    unsigned int uiHandle;
};

// GetSmartPointer
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const BSPointerHandle& arHandle, TESObjectREFR*& arOut) throw();

class TES {
public:
    IO_TASK_PRIORITY TES_GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPos) throw(); // GetCellPriority
};

extern TES* tes_2;

// RequestAnimationSubGraph
bool BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSubGraphDataSingleton_Role(const Actor& arActor, const Role& arRole,
                   const IKeywordFormBase& arKeyword, const IO_TASK_PRIORITY& arPriority,
                   SubgraphHandleArray& arHandles) throw();
// InitializeActorInstant
bool BGSAnimationSystemUtils_InitializeActorInstant(Actor& arActor, bool abInstant) throw();

struct HighProcessData {
    char pad000[0xa0];
    char subGraphs[0x20]; // 0xa0
};

struct MiddleHighProcessData {
    char pad000[0x2b8];
    HighProcessData* pHighData;     // 0x2b8
    char pad2c0[0x3a4 - 0x2c0];
    BSPointerHandle hFurniture;     // 0x3a4
    char pad3a8[0x4b8 - 0x3a8];
    bool bInstantInteractionLoaded;           // 0x4b8
};

class MiddleLowProcessData;
class AIProcess {
public:
    bool AIProcess_LoadInstantInteractionAnimations(Actor& arActor);
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh; // 0x08
};

bool AIProcess::AIProcess_LoadInstantInteractionAnimations(Actor& arActor)
{
    bool bloaded = false;
    if (pMiddleHigh) {
        TESObjectREFR* pfurniture = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(pMiddleHigh->hFurniture, pfurniture);
        IO_TASK_PRIORITY epriority = tes_2->TES_GetCellPriority(arActor.pParentCell, 0);
        NiPointer<TESObjectREFR> spfurniture;
        spfurniture.m_pObject = pfurniture;
        if (spfurniture) {
            if (BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSubGraphDataSingleton_Role(arActor, kRoleFurniture, spfurniture->keywordForm, epriority,
                              *(SubgraphHandleArray*)pMiddleHigh->pHighData->subGraphs)) {
                pMiddleHigh->bInstantInteractionLoaded = true;
                bloaded = true;
            }
        }
    }
    if (!bloaded) {
        if (BGSAnimationSystemUtils_InitializeActorInstant(arActor, true))
            bloaded = (arActor.uiFormFlags & 0xc0000) == 0x80000;
    }
    return bloaded;
}
}   // namespace ns_AIProcess_LoadInstantInteractionAnimations

// @f4 0x140e38a80  game/ai/AIProcess_High.cpp:3346
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4B8(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1208]) {
        return true;
    }
    return false;
}

// @f4 0x140e38aa0  game/ai/AIProcess_High.cpp:3196
namespace ns_AIProcess_IsCurrentFurnitureSubgraphFinishedLoading {
class TESObjectCELL;
enum IO_TASK_PRIORITY : int;
class TES {
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};
extern TES* tes_2;

template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

class TESObjectREFR {
public:
    TESObjectCELL* GetParentCell() const { return FieldAt<TESObjectCELL*>(this, 0xb8); }
};
class Actor : public TESObjectREFR {};
template <class T, unsigned N>
struct SmallArrayStorage {
    uint32_t capacityAndFlags;
    union { T* heap; T local[N]; } storage;
};
template <class T, unsigned N>
class BSTSmallArray : public SmallArrayStorage<T, N>, public BSTArrayBase {};
typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandles;
namespace BGSAnimationSystemUtils {
    bool IsAnimationSubGraphLoaded(const Actor&, const SubgraphHandles&, const IO_TASK_PRIORITY&);
}

struct ActorSubgraphs {
    const SubgraphHandles& CurrentFurniture() const { return FieldAt<SubgraphHandles>(this, 0xa0); }
};
struct MiddleHighProcessData {
    const ActorSubgraphs* Subgraphs() const { return FieldAt<ActorSubgraphs*>(this, 0x2b8); }
};
class AIProcess {
public:
    bool IsCurrentFurnitureSubgraphFinishedLoading(const Actor&) const;
private:
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

static inline bool IsSubgraphLoaded(const Actor& actor, const SubgraphHandles& handles, IO_TASK_PRIORITY priority)
{
    return handles.size && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(actor, handles, priority);
}

// src: PC_PDB_2019 0x140e38aa0
bool AIProcess::IsCurrentFurnitureSubgraphFinishedLoading(const Actor& arActor) const
{
    if (const MiddleHighProcessData* middleHigh = pMiddleHigh) {
        const SubgraphHandles& furniture = middleHigh->Subgraphs()->CurrentFurniture();
        if (IsSubgraphLoaded(arActor, furniture, tes_2->GetCellPriority(arActor.GetParentCell(), 0)))
            return true;
    }
    return false;
}
}   // namespace ns_AIProcess_IsCurrentFurnitureSubgraphFinishedLoading

// @f4 0x140e38b20  game/ai/AIProcess_High.cpp:3203
namespace ns_AIProcess_IsDefaultSubgraphFinishedLoading {
enum IO_TASK_PRIORITY : int;
class TES {
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};
extern TES* tes_2;

template <class T, unsigned N>
struct SmallArrayStorage {
    uint32_t capacityAndFlags;
    union { T* heap; T local[N]; } storage;
};
template <class T, unsigned N>
class BSTSmallArray : public SmallArrayStorage<T, N>, public BSTArrayBase {};
typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandles;
namespace BGSAnimationSystemUtils {
    bool IsAnimationSubGraphLoaded(const Actor&, const SubgraphHandles&, const IO_TASK_PRIORITY&);
}

static inline bool IsPendingSubgraphLoaded(const Actor& actor, const SubgraphHandles& pending, IO_TASK_PRIORITY priority)
{
    return pending.size && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(actor, pending, priority);
}
struct ActorSubgraphs {
    SubgraphHandles currentDefault;
    SubgraphHandles pendingDefault;
    SubgraphHandles currentWeapon;
    SubgraphHandles pendingWeapon;
};
struct MiddleHighProcessData {
    char precedingSubgraphs[0x2b8];
    ActorSubgraphs* subgraphs;
};
class AIProcess {
public:
    bool IsDefaultSubgraphFinishedLoading(const Actor&) const;
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e38b20
bool AIProcess::IsDefaultSubgraphFinishedLoading(const Actor& arActor) const
{
    if (const MiddleHighProcessData* middleHigh = pMiddleHigh) {
        const SubgraphHandles& pending = middleHigh->subgraphs->pendingDefault;
        if (IsPendingSubgraphLoaded(arActor, pending, tes_2->GetCellPriority(arActor.pParentCell, 0)))
            return true;
    }
    return false;
}
}   // namespace ns_AIProcess_IsDefaultSubgraphFinishedLoading

// @f4 0x140e38ba0  game/ai/AIProcess_High.cpp:3421
namespace ns_AIProcess_RequestLoadAnimationsForDefaultChange {
struct AIProcess;
struct MiddleHighProcessData;
struct Object3;
struct Object4;
struct Actor;

struct AIProcess
{
    uint8_t pad0[0x8];
    MiddleHighProcessData* pMiddleHigh;
    char RequestLoadAnimationsForDefaultChange(Actor* __restrict apArg2);
};

struct MiddleHighProcessData
{
    uint8_t pad0[0x2b8];
    Object3* __restrict m2b8;
    uint8_t pad2c0[0x10];
    unsigned char m2d0;
    bool pad2d1[0x1f];
    unsigned char m2f0;
};

struct Object3
{
    uint8_t pad0[0x20];
    bool m20;
    uint8_t pad21[0x17];
    uint32_t m38;
};

struct Object4
{
    int m0;
    int8_t pad4[4];
    void* m8;
    uint8_t pad10[0x8];
    int m18;
};

struct Actor
{
    uint8_t pad0[184];
    void* __restrict mb8;
};

extern void* TESObjectREFR_pPlayerRefr;
extern void* tes_2;
extern "C" int TES_GetCellPriority(void*, void*, int) throw();
extern "C" bool RequestDefaultSubGraph_AIProcess_High(void*, void*, void*, void*) throw();
extern "C" unsigned char IsDefaultAnimationChangeNecessary(void*, void*);
extern "C" void BGSAnimationSystemUtils_ReleaseSubGraph(void*, void*, unsigned char);
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void*) throw();
char AIProcess::RequestLoadAnimationsForDefaultChange(Actor* __restrict arActor)
{
    bool ret_p2;

    if ((&pMiddleHigh)[0] != 0)
    {

        Object3* value = (&pMiddleHigh->m2b8)[0];
        unsigned char result;
        Object4* value2 = (Object4*)&pMiddleHigh->m2f0;
        result = IsDefaultAnimationChangeNecessary(arActor, &pMiddleHigh->m2d0);
        if (0 != result)
        {
            int tmp;
            if (0 != (&value->m38)[0])
            {
                {
                  unsigned char result2 = IsDefaultAnimationChangeNecessary(arActor, value2);
                  if (0 == result2)
                  {
                      { ret_p2 = true; goto exit_p2; }
                  }
                  BGSAnimationSystemUtils_ReleaseSubGraph(arActor, &value->m20, 1);
                }
                void* value6 = &value2->m8;
                if ((0x80000000 & value2->m0) != 0)
                {
                    value6 = &value2->m8;
                }
                else
                {
                    value6 = (&value2->m8)[0];
                }
                if (value6 != 0)
                {
                    BSTSmallArrayHeapAllocatorCore_Deallocate(value2);
                    (&value2->m18)[0] = 0;
                }
            }
            if (arActor == TESObjectREFR_pPlayerRefr)
            {
                tmp = 0;
            }
            else
            {
                tmp = (TES_GetCellPriority(tes_2, (&arActor->mb8)[0], 0));
            }
            unsigned char result6 = RequestDefaultSubGraph_AIProcess_High(arActor, &tmp, &value->m20, value2);
            if (result6 != 0)
            {
                { ret_p2 = true; goto exit_p2; }
            }
        }
    }
    ret_p2 = false;
    exit_p2:
    return ret_p2;
}
}   // namespace ns_AIProcess_RequestLoadAnimationsForDefaultChange

// @f4 0x140e38ca0  game/ai/AIProcess_High.cpp:3475
namespace ns_AIProcess_ClearUnusedDefaultAnimationSet {
uint64_t ClearUnusedSubgraph_bool_cdecl_Actor_BSTSmallArray_SubgraphIdentifier_2(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char IsDefaultAnimationChangeNecessary_address[];

void AIProcess_ClearUnusedDefaultAnimationSet(uint64_t self, uint64_t arActor)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x2b8);
    ClearUnusedSubgraph_bool_cdecl_Actor_BSTSmallArray_SubgraphIdentifier_2(arActor, reinterpret_cast<uintptr_t>(IsDefaultAnimationChangeNecessary_address), (value1 + 0x2d0), value2, value1 + 0x2f0, value2 + 0x20);
    return;
}
}   // namespace ns_AIProcess_ClearUnusedDefaultAnimationSet

// @f4 0x140e38cf0  game/ai/AIProcess_High.cpp:3482
namespace ns_AIProcess_HasDefaultAnimationSet {
struct AIProcess;
struct MiddleHighProcessData;
struct Type2_2b8;

struct AIProcess
{
	char pad00[0x8];
	MiddleHighProcessData* pMiddleHigh;
    unsigned char HasDefaultAnimationSet();
};

struct MiddleHighProcessData
{
	char pad00[0x2b8];
	Type2_2b8* SubGraphHandleA_pBuffer;
};

struct Type2_2b8
{
	char pad00[0x18];
	unsigned int u18;
	char pad1c[0x1c];
	unsigned int u38;
};

unsigned char AIProcess::HasDefaultAnimationSet()
{
	MiddleHighProcessData* v0 = pMiddleHigh;
	if (v0)
	{
	Type2_2b8* p2b82 = v0->SubGraphHandleA_pBuffer;
	if (p2b82->u18 || p2b82->u38)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_AIProcess_HasDefaultAnimationSet

// @f4 0x140e38d20  game/ai/AIProcess_High.cpp:3496
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalDwordAt8Offset308(const uint32_t* const* fields) {
    const uint32_t* values = fields[1];
    if (values && values[194]) {
        return true;
    }
    return false;
}

// @f4 0x140e38d40  game/ai/AIProcess_High.cpp:3211
namespace ns_AIProcess_IsWeaponSubgraphFinishedLoading {
enum IO_TASK_PRIORITY : int;
class TES {
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL*, NiPoint3*);
};
extern TES* tes_2;

template <class T, unsigned N>
struct SmallArrayStorage {
    uint32_t capacityAndFlags;
    union { T* heap; T local[N]; } storage;
};
template <class T, unsigned N>
class BSTSmallArray : public SmallArrayStorage<T, N>, public BSTArrayBase {};
typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandles;
namespace BGSAnimationSystemUtils {
    bool IsAnimationSubGraphLoaded(const Actor&, const SubgraphHandles&, const IO_TASK_PRIORITY&);
}

static inline bool IsPendingSubgraphLoaded(const Actor& actor, const SubgraphHandles& pending, IO_TASK_PRIORITY priority)
{
    return pending.size && BGSAnimationSystemUtils::IsAnimationSubGraphLoaded(actor, pending, priority);
}
struct ActorSubgraphs {
    SubgraphHandles currentDefault;
    SubgraphHandles pendingDefault;
    SubgraphHandles currentWeapon;
    SubgraphHandles pendingWeapon;
};
struct MiddleHighProcessData {
    char precedingSubgraphs[0x2b8];
    ActorSubgraphs* subgraphs;
};
class AIProcess {
public:
    bool IsWeaponSubgraphFinishedLoading(const Actor&) const;
    class MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
};

// src: PC_PDB_2019 0x140e38d40
bool AIProcess::IsWeaponSubgraphFinishedLoading(const Actor& arActor) const
{
    if (const MiddleHighProcessData* middleHigh = pMiddleHigh) {
        const SubgraphHandles& pending = middleHigh->subgraphs->pendingWeapon;
        if (IsPendingSubgraphLoaded(arActor, pending, tes_2->GetCellPriority(arActor.pParentCell, 0)))
            return true;
    }
    return false;
}
}   // namespace ns_AIProcess_IsWeaponSubgraphFinishedLoading

// @f4 0x140e38dc0  game/ai/AIProcess_High.cpp:3431
namespace ns_AIProcess_RequestLoadAnimationsForWeaponChange {
// src: PC_PDB_2019 0x140e38dc0
// bool AIProcess::RequestLoadAnimationsForWeaponChange(Actor& arActor) (Game/AI/Process/AIProcess.cpp): when the
// equipped weapon needs other animations, releases the weapon subgraphs held so far and requests the new ones at the
// actor's cell priority (the player's at the highest).


// src: PC_PDB_2019 (IO_TASK_PRIORITY)
enum IO_TASK_PRIORITY
{
    IO_TASK_PRIORITY_CRITICAL = 0
};

// src: PC_PDB_2019 (TES)
class TES
{
public:
    IO_TASK_PRIORITY GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPosition);
};


// src: PC_PDB_2019 (BSTSmallArrayHeapAllocatorCore)
class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();

    unsigned int uiCapacity : 31;    // 00
    unsigned int bLocal : 1;
};

// src: PC_PDB_2019 (BSTSmallArrayHeapAllocator<N>: N bytes of local storage, heap beyond that)
template <unsigned int N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    void* GetBuffer() const { return bLocal ? (void*)Local : pHeap; }

    union
    {
        void* pHeap;
        char Local[N];
    };                               // 08
};

// src: PC_PDB_2019 (BSTArray<T, Allocator>)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    __forceinline void Clear()
    {
        if (this->GetBuffer()) {
            this->Deallocate();
            this->size = 0;
        }
    }
};

// src: PC_PDB_2019 (BSTSmallArray<T, N>)
template <class T, unsigned int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * N> >
{
};

typedef BSTSmallArray<SubgraphHandle, 2> SubgraphHandleArray;

namespace BGSAnimationSystemUtils
{
    void ReleaseSubGraph(const Actor& arActor, SubgraphHandleArray& arSubGraphs, bool abForce);
}

// `anonymous namespace'::IsWeaponAnimationChangeNecessary
bool IsWeaponAnimationChangeNecessary(Actor& arActor, SubgraphHandleArray& arSubGraphs);
// `anonymous namespace'::RequestWeaponSubGraph
bool RequestWeaponSubGraph_AIProcess_High(Actor& arActor, const IO_TASK_PRIORITY& aePriority, SubgraphHandleArray& arReleased,
                   SubgraphHandleArray& arRequested);

// src: PC_PDB_2019 (the weapon animation state, reduced)
struct WeaponAnimationData
{
    char unk00[0x60];
    SubgraphHandleArray WeaponSubGraphs;   // 60
};

// src: PC_PDB_2019 (MiddleHighProcessData, reduced)
class MiddleHighProcessData
{
public:
    char unk000[0x2B8];
    WeaponAnimationData* pWeaponAnimation;       // 2B8
    char unk2C0[0x310 - 0x2C0];
    SubgraphHandleArray CurrentWeaponSubGraphs;  // 310
    SubgraphHandleArray LoadingWeaponSubGraphs;  // 330
};

class PlayerCharacter;
extern Actor* TESObjectREFR_pPlayerRefr;   // PlayerCharacter::Singleton
extern TES* tes_2;     // TES singleton

class MiddleLowProcessData;
class AIProcess
{
public:
    bool RequestLoadAnimationsForWeaponChange(Actor& arActor);

    MiddleLowProcessData* pMiddleLow;                      // 00
    MiddleHighProcessData* pMiddleHigh;    // 08
};

bool AIProcess::RequestLoadAnimationsForWeaponChange(Actor& arActor)
{
    MiddleHighProcessData* pData = pMiddleHigh;
    if (pData) {
        WeaponAnimationData* pWeapon = pData->pWeaponAnimation;
        SubgraphHandleArray& rLoading = pData->LoadingWeaponSubGraphs;
        if (IsWeaponAnimationChangeNecessary(arActor, pData->CurrentWeaponSubGraphs)) {
            if (pWeapon->WeaponSubGraphs.size) {
                if (!IsWeaponAnimationChangeNecessary(arActor, rLoading))
                    goto Requested;
                BGSAnimationSystemUtils::ReleaseSubGraph(arActor, pWeapon->WeaponSubGraphs, true);
                rLoading.Clear();
            }
            IO_TASK_PRIORITY ePriority;
            if (&arActor == TESObjectREFR_pPlayerRefr)
                ePriority = IO_TASK_PRIORITY_CRITICAL;
            else
                ePriority = tes_2->GetCellPriority(arActor.pParentCell, 0);
            if (RequestWeaponSubGraph_AIProcess_High(arActor, ePriority, pWeapon->WeaponSubGraphs, rLoading)) {
            Requested:
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_AIProcess_RequestLoadAnimationsForWeaponChange

// @f4 0x140e38ec0  game/ai/AIProcess_High.cpp:3489
uint64_t ClearUnusedSubgraph_bool_cdecl_Actor_BSTSmallArray_SubgraphIdentifier_2(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char IsWeaponAnimationChangeNecessary_address[];

void AIProcess_ClearUnusedWeaponAnimationSet(uint64_t self, uint64_t arActor)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x2b8);
    ClearUnusedSubgraph_bool_cdecl_Actor_BSTSmallArray_SubgraphIdentifier_2(arActor, reinterpret_cast<uintptr_t>(IsWeaponAnimationChangeNecessary_address), (value1 + 0x310), (value2 + 0x40), value1 + 0x330, value2 + 0x60);
    return;
}

// @f4 0x140e38f20  game/ai/AIProcess_High.cpp:3502
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalDwordAt8Offset348(const uint32_t* const* fields) {
    const uint32_t* values = fields[1];
    if (values && values[210]) {
        return true;
    }
    return false;
}

// @f4 0x140e38f40  game/ai/AIProcess_High.cpp:3508
namespace ns_AIProcess_GetWeaponSubgraphID {
// addr: 0x140e38f40
// src: public symbols, PC_PDB_2019 0x140e38f40 (AIProcess::GetWeaponSubgraphID)

SubgraphIdentifier* SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier* apOut);

struct MiddleHighProcessData {
    char pad[0x310];
    unsigned int capacity;
    unsigned int pad2;
    union { SubgraphIdentifier* heap; SubgraphIdentifier inl; } data;
    unsigned int pad3[2];
    unsigned int size;
};

class MiddleLowProcessData;
class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    SubgraphIdentifier AIProcess_GetWeaponSubgraphID();
};

SubgraphIdentifier AIProcess::AIProcess_GetWeaponSubgraphID()
{
    SubgraphIdentifier tmp;
    SubgraphIdentifier* p;
    if (pMiddleHigh && pMiddleHigh->size) {
        const SubgraphIdentifier* e = (pMiddleHigh->capacity & 0x80000000) ? &pMiddleHigh->data.inl : pMiddleHigh->data.heap;
        tmp = *e;
        p = &tmp;
    } else {
        p = SubgraphIdentifier_ctor_BSSubGraphDataTypes(&tmp);
    }
    return *p;
}
}   // namespace ns_AIProcess_GetWeaponSubgraphID

// @f4 0x140e38fd0  game/ai/AIProcess_High.cpp:3514
namespace ns_AIProcess_QueueItemEquip {
struct HighProcessData {
    uint8_t unk000[0x594];
    uint8_t bItemEquipQueued;
};

struct AIProcess {
    uint64_t pMiddleLow;
    uint64_t pMiddleHigh;
    HighProcessData* pHigh;
};

extern "C" bool AIProcess_QueueItemEquip(AIProcess* self)
{
    HighProcessData* sub = self->pHigh;
    bool result = sub != nullptr;
    if (result)
    {
        sub->bItemEquipQueued = 1;
    }
    return result;
}
}   // namespace ns_AIProcess_QueueItemEquip

// @f4 0x140e38ff0  game/ai/AIProcess_High.cpp:3523
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset594(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1428]) {
        return true;
    }
    return false;
}

// @f4 0x140e39010  game/ai/AIProcess_High.cpp:3528
namespace ns_AIProcess_ClearItemEquipQueued {
// The part's setting at +0x594.  src: reasoned name
struct HighProcessData {
    char unknown000[0x594];
    uint8_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_ClearItemEquipQueued();
};

// Sets the part's setting to 0, if there is a part.
void AIProcess::AIProcess_ClearItemEquipQueued()
{
    if (pHigh)
        pHigh->setting = 0;
}
}   // namespace ns_AIProcess_ClearItemEquipQueued

// @f4 0x140e39030  game/ai/AIProcess_High.cpp:3535
namespace ns_AIProcess_SetProcessingForceEquip {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetProcessingForceEquip(bool v);
};

void AIProcess::SetProcessingForceEquip(bool abProcessingC) { if (pHigh) pHigh[0x599] = abProcessingC; }
}   // namespace ns_AIProcess_SetProcessingForceEquip

// @f4 0x140e39050  game/ai/AIProcess_High.cpp:3542
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset599(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1433]) {
        return true;
    }
    return false;
}

// @f4 0x140e39070  game/ai/AIProcess_High.cpp:3556
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset595(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1429]) {
        return true;
    }
    return false;
}

// @f4 0x140e39090  game/ai/AIProcess_High.cpp:3548
namespace ns_AIProcess_SetDoingCommand {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetDoingCommand(bool v);
};

void AIProcess::SetDoingCommand(bool bDoingCommand) { if (pHigh) pHigh[0x595] = bDoingCommand; }
}   // namespace ns_AIProcess_SetDoingCommand

// @f4 0x140e390b0  game/ai/AIProcess_High.cpp:3563
namespace ns_AIProcess_IsPCapLineFired {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x596.  src: reasoned name
struct HighProcessData {
    char unknown000[0x596];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    bool AIProcess_IsPCapLineFired() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_IsPCapLineFired() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_IsPCapLineFired

// @f4 0x140e390d0  game/ai/AIProcess_High.cpp:3572
namespace ns_AIProcess_SetPCapLineFired {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetPCapLineFired(bool v);
};

void AIProcess::SetPCapLineFired(bool abLineFired) { if (pHigh) pHigh[0x596] = abLineFired; }
}   // namespace ns_AIProcess_SetPCapLineFired

// @f4 0x140e390f0  game/ai/AIProcess_High.cpp:3598
namespace ns_AIProcess_IsPlayingPCap {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59a.  src: reasoned name
struct HighProcessData {
    char unknown000[0x59a];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    bool AIProcess_IsPlayingPCap() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_IsPlayingPCap() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_IsPlayingPCap

// @f4 0x140e39110  game/ai/AIProcess_High.cpp:3607
namespace ns_AIProcess_SetPlayingPCap {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetPlayingPCap(bool v);
};

void AIProcess::SetPlayingPCap(bool abPlaying) { if (pHigh) pHigh[0x59a] = abPlaying; }
}   // namespace ns_AIProcess_SetPlayingPCap

// @f4 0x140e39130  game/ai/AIProcess_High.cpp:3579
namespace ns_AIProcess_IsPCapLineFailed {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59e.  src: reasoned name
struct HighProcessData {
    char unknown000[0x59e];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    bool AIProcess_IsPCapLineFailed() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_IsPCapLineFailed() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_IsPCapLineFailed

// @f4 0x140e39150  game/ai/AIProcess_High.cpp:3588
namespace ns_AIProcess_SetPCapLineFailed {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetPCapLineFailed(bool v);
};

void AIProcess::SetPCapLineFailed(bool abFailed) { if (pHigh) pHigh[0x59e] = abFailed; }
}   // namespace ns_AIProcess_SetPCapLineFailed

// @f4 0x140e39170  game/ai/AIProcess_High.cpp:3688
namespace ns_AIProcess_LoadFurnitureSubGraph {
class TESObjectCELL;
class SubgraphHandleArray;

enum IO_TASK_PRIORITY { kPriorityDefault = 0 };

enum Role { kRoleFurniture = 2 };

class IKeywordFormBase {
public:
    void* vtbl;
};

class TESFormData {
public:
    char pad00[0x50];
};

class TESObjectREFR : public TESFormData, public IKeywordFormBase {
public:
    char pad58[0x60];
    TESObjectCELL* pParentCell; // 0xb8
};

class Actor : public TESObjectREFR {
public:
    TESObjectCELL* GetParentCell() const { return pParentCell; }
};

class TES {
public:
    IO_TASK_PRIORITY TES_GetCellPriority(const TESObjectCELL* apCell, NiPoint3* apPos); // GetCellPriority
};

extern TES* tes_2;

// ReleaseSubGraph
void BGSAnimationSystemUtils_ReleaseSubGraph(const Actor& arActor, SubgraphHandleArray& arHandles, bool abFlag);
// RequestAnimationSubGraph
bool BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSubGraphDataSingleton_Role(const Actor& arActor, const Role& arRole,
                   const IKeywordFormBase& arKeyword, const IO_TASK_PRIORITY& arPriority,
                   SubgraphHandleArray& arHandles);

struct HighProcessData {
    char pad000[0xc0];
    char furnitureSubGraphs[0x20]; // 0xc0
};

struct MiddleHighProcessData {
    char pad000[0x2b8];
    HighProcessData* pHighData; // 0x2b8
    char pad2c0[0x1f7];
    bool bFurnitureAnimPlayed; // 0x4b7
};

class MiddleLowProcessData;
class AIProcess {
public:
    void AIProcess_LoadFurnitureSubGraph(const Actor& arActor, TESObjectREFR& arFurniture, bool abResetFurnitureAnimPlayed);
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh; // 0x08
};

// addr: 0x140e39170
// src: reasoned from PC_PDB_2019 0x140e39170 (AIProcess::LoadFurnitureSubGraph)
void AIProcess::AIProcess_LoadFurnitureSubGraph(const Actor& arActor, TESObjectREFR& arFurniture, bool abResetFurnitureAnimPlayed)
{
    if (pMiddleHigh) {
        BGSAnimationSystemUtils_ReleaseSubGraph(arActor, *(SubgraphHandleArray*)pMiddleHigh->pHighData->furnitureSubGraphs, true);
        pMiddleHigh->bFurnitureAnimPlayed = !abResetFurnitureAnimPlayed && pMiddleHigh->bFurnitureAnimPlayed;
        IO_TASK_PRIORITY epriority = tes_2->TES_GetCellPriority(arActor.GetParentCell(), 0);
        BGSAnimationSystemUtils_RequestAnimationSubGraph_BGSAnimationSubGraphDataSingleton_Role(arActor, kRoleFurniture, *(IKeywordFormBase*)&arFurniture, epriority, *(SubgraphHandleArray*)pMiddleHigh->pHighData->furnitureSubGraphs);
    }
}
}   // namespace ns_AIProcess_LoadFurnitureSubGraph

// @f4 0x140e39250  game/ai/AIProcess_High.cpp:3705
uint64_t BGSAnimationSystemUtils_SwapSubGraphContainers(uint64_t, uint64_t);

void AIProcess_SwapFurnitureSubGraphs(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value1 == 0) {
        return;
    }
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x2b8);
    BGSAnimationSystemUtils_SwapSubGraphContainers((value2 + 0xa0), value2 + 0xc0);
    return;
}

// @f4 0x140e39280  game/ai/AIProcess_High.cpp:3718
namespace ns_AIProcess_ReleaseFurnitureSubGraphs {
// The part of the owner this function uses.  src: reasoned name
struct MiddleHighProcessData
{
    char pad0[0x2B8];
    void* SubGraphHandleA_pBuffer;  // +0x2B8
};

// The owner of the attachment target.  src: reasoned name
struct AIProcess
{
    char pad0[8];
    MiddleHighProcessData* pMiddleHigh;  // +0x08
    void ReleaseFurnitureSubGraphs(void* aObject, bool aFirst, bool aSecond);
};

// Applies one attachment point to the object.  src: reasoned name
extern "C" void BGSAnimationSystemUtils_ReleaseSubGraph(void* aObject, void* aPoint, bool aFlag);

// Applies the two requested attachment points.
// src: reasoned name
void AIProcess::ReleaseFurnitureSubGraphs(void* arActor, bool aReleaseLoading, bool aReleaseCurrent)
{
    MiddleHighProcessData* target = pMiddleHigh;
    if (!target)
        return;

    if (aReleaseLoading)
        BGSAnimationSystemUtils_ReleaseSubGraph(arActor, (char*)target->SubGraphHandleA_pBuffer + 0xC0, true);

    if (aReleaseCurrent)
    {
        MiddleHighProcessData* again = pMiddleHigh;
        BGSAnimationSystemUtils_ReleaseSubGraph(arActor, (char*)again->SubGraphHandleA_pBuffer + 0xA0, true);
    }
}
}   // namespace ns_AIProcess_ReleaseFurnitureSubGraphs

// @f4 0x140e39300  game/ai/AIProcess_High.cpp:3615
extern "C" {
    extern void BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_Add(void* rcx);
}

extern "C" void AIProcess_QueueAnimationAction(void* rcx)
{
    void* unk10 = *(void* *)&((fields::AIProcess *)rcx)->pHigh;

    if (unk10 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk10 + 0x4d8;
        BSTArray_DEFAULT_OBJECT_BSTSmallArrayHeapAllocator_8_Add(adjusted_ptr);
    }
}

// @f4 0x140e39320  game/ai/AIProcess_High.cpp:3622
namespace ns_AIProcess_QueueAnimationGraphAdjustments {
// The record kept at +0x4f0 inside the object that Holder points to at +0x10 (its layout is not known).
struct Record4F0;
void BSTObjectArena_AppendTo_AnimationSpeedInformationTypes(void* a_out, Record4F0* a_record);

class MiddleLowProcessData;
class MiddleHighProcessData;
struct AIProcess
{
	MiddleLowProcessData* pMiddleLow;
	MiddleHighProcessData* pMiddleHigh;
	char* pHigh;

	void AIProcess_QueueAnimationGraphAdjustments(void* a_out);
};

// Fills a_out from the record at +0x4f0 of the object at +0x10, when there is an object.
void AIProcess::AIProcess_QueueAnimationGraphAdjustments(void* arAdjustmentAC)
{
	if (pHigh)
		BSTObjectArena_AppendTo_AnimationSpeedInformationTypes(arAdjustmentAC, reinterpret_cast<Record4F0*>(pHigh + 0x4f0));
}
}   // namespace ns_AIProcess_QueueAnimationGraphAdjustments

// @f4 0x140e39350  game/ai/AIProcess_High.cpp:3629
extern "C" {
    extern void BSTArray_CopyTo_AnimationStateAdjustment(void* rcx);
}

extern "C" void AIProcess_GetLastQueuedAnimationGraphAdjustments(void* rcx)
{
    void* unk10 = *(void* *)&((fields::AIProcess *)rcx)->pHigh;

    if (unk10 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk10 + 0x508;
        BSTArray_CopyTo_AnimationStateAdjustment(adjusted_ptr);
    }
}

// @f4 0x140e39370  game/ai/AIProcess_High.cpp:3638
namespace ns_AIProcess_RunQueuedAnimationActionAndAdjustments {
class BGSAction;
class TESObjectREFR;
extern void BSFixedString_ctor(BSFixedString*) throw();
extern void BSFixedString_dtor(BSFixedString*) throw();
extern unsigned BSFixedString_QLength(const BSFixedString*) throw();
struct ActionString : BSFixedString {
    ActionString() { BSFixedString_ctor(this); }
    ~ActionString() { BSFixedString_dtor(this); }
};
class ActionInput {
public:
    enum ACTIONPRIORITY { Normal = 2 };
    struct Data {
        union {
            float f;
            unsigned u;
        };
        Data(float value) : f(value) {}
    };

protected:
    ActionInput(ACTIONPRIORITY, TESObjectREFR*, BGSAction*, TESObjectREFR*, Data) throw();

public:
    virtual ~ActionInput() throw();
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    TESObjectREFR* spRef;
    TESObjectREFR* spTargetRef;
    BGSAction* pAction;
    unsigned ePriority;
    Data ActionData;
};
class TESIdleForm;
class ActionOutput {
public:
    ActionString AnimEvent, TargetAnimEvent;
    unsigned iResult;
    TESIdleForm* pSequence;
    const TESIdleForm* pAnimObjIdle;
    unsigned uiSequenceIndex;
    ActionOutput() throw() : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
    virtual ~BGSActionData() throw() {}
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    unsigned uiFlags;
    BGSActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data) throw()
        : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
    virtual void* GetSourceContext() const;
    virtual void* GetTargetContext() const;
    virtual void* GetSourceObject() const;
    virtual BGSActionData* CreateCopy() const;
    virtual bool DoIt() throw();
    TESActionData(ACTIONPRIORITY priority, TESObjectREFR* source, BGSAction* action, TESObjectREFR* target,
                  Data data) throw()
        : BGSActionData(priority, source, action, target, data) {}
};

class TESObjectREFR {
public:
    char formAndReference[0x48];
};
struct IAnimationGraphManagerHolder {
    virtual ~IAnimationGraphManagerHolder();
    virtual bool NotifyAnimationGraph(const BSFixedString&);
};
class Actor : public TESObjectREFR { public: IAnimationGraphManagerHolder graph; };
struct Adjustment {
    BSFixedString name;
    union { int i; float f; } value;
    bool isFloat, isVariable;
};
struct Adjustments : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    Adjustment* begin() const { return empty() ? 0 : static_cast<Adjustment*>(data); }
    Adjustment* end() const { return empty() ? 0 : static_cast<Adjustment*>(data)+size; }
    void clear() {
        Adjustment* p = static_cast<Adjustment*>(data);
        if (p) {
            unsigned n = size;
            if (n) {
                size_t count = n;
                do {
                    BSFixedString_dtor(&p->name);
                    ++p;
                } while (--count);
            }
            size = 0;
        }
    }
};
struct ActionQueue {
    unsigned capacity;
    union { int* external; int local[2]; };
    unsigned size;
    int* buffer() { return capacity & 0x80000000 ? local : external; }
};
struct HighProcessData {
    char state[0x4d8];
    ActionQueue queuedActions;
    Adjustments queuedAdjustments, previousAdjustments;
};
class AIProcess {
public:
    char lowerProcess[16];
    HighProcessData* pHigh;
    void SetDesiredPathingDataFromMovementController(const Actor&) throw();
    void ClearDesiredPathingData() throw();
    void RunQueuedAnimationActionAndAdjustments(Actor& arActor);
};
struct BGSDefaultObjectManager { char formState[32]; BGSAction* objects[394]; };
extern BGSDefaultObjectManager& BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
extern bool IsInArray_AnimationSpeedInformationTypes(const Adjustments&,const Adjustment&) throw();
extern bool IAnimationGraphManagerHolder_SetGraphVariable_float(IAnimationGraphManagerHolder*,const BSFixedString&,float) throw();
extern bool IAnimationGraphManagerHolder_SetGraphVariable_int(IAnimationGraphManagerHolder*,const BSFixedString&,int) throw();
extern bool bAllowQueuedEventsSentS_uValue_str;
template<class T> inline void Swap(T& a,T& b) { T tmp=a; a=b; b=tmp; }

// src: PC_PDB_2019 0x140e39370
void AIProcess::RunQueuedAnimationActionAndAdjustments(Actor& arActor) {
    if (!pHigh) return;
    if (pHigh->queuedActions.size || pHigh->queuedAdjustments.size) {
        SetDesiredPathingDataFromMovementController(arActor);
        for (const Adjustment& item : pHigh->queuedAdjustments) {
            if (!IsInArray_AnimationSpeedInformationTypes(pHigh->previousAdjustments,item) && BSFixedString_QLength(&item.name)) {
                if (item.isVariable) {
                    if (item.isFloat) IAnimationGraphManagerHolder_SetGraphVariable_float(&arActor.graph,item.name,item.value.f);
                    else IAnimationGraphManagerHolder_SetGraphVariable_int(&arActor.graph,item.name,item.value.i);
                } else if (bAllowQueuedEventsSentS_uValue_str) arActor.graph.NotifyAnimationGraph(item.name);
            }
        }
        for (unsigned i=0;i<pHigh->queuedActions.size;++i) {
            int key=pHigh->queuedActions.buffer()[i];
            BGSAction* action = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance().objects[key];
            if (action) {
                TESActionData actionData(ActionInput::Normal,&arActor,action,0,ActionInput::Data(0));
                actionData.DoIt();
            }
        }
    }
    if (pHigh->queuedActions.buffer()) pHigh->queuedActions.size=0;
    HighProcessData* high=pHigh;
    Swap(high->previousAdjustments.size,high->queuedAdjustments.size);
    Swap(high->previousAdjustments.capacity,high->queuedAdjustments.capacity);
    Swap(high->previousAdjustments.data,high->queuedAdjustments.data);
    pHigh->queuedAdjustments.clear();
    ClearDesiredPathingData();
}
}   // namespace ns_AIProcess_RunQueuedAnimationActionAndAdjustments

// @f4 0x140e398c0  game/ai/AIProcess_High.cpp:3821
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3F8(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[254];
    }
    return 0.0f;
}

// @f4 0x140e398e0  game/ai/AIProcess_High.cpp:3827
void AIProcess_ModAwarePlayerTimer(uint64_t self, float afTimer)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value1 == 0)) {
        const float value2 = *reinterpret_cast<const float*>(value1 + 0x3f8);
        *reinterpret_cast<float*>(value1 + 0x3f8) = (afTimer + value2);
    }
}

// @f4 0x140e39910  game/ai/AIProcess_High.cpp:3815
namespace ns_AIProcess_SetAwarePlayerTimer {
// AIProcess_SetAwarePlayerTimer: sets the float at +0x3F8 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    float    value;  // 3F8
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetAwarePlayerTimer(float a_value);
};

void AIProcess::AIProcess_SetAwarePlayerTimer(float afTimer)
{
    if (pHigh) {
        pHigh->value = afTimer;
    }
}
}   // namespace ns_AIProcess_SetAwarePlayerTimer

// @f4 0x140e39930  game/ai/AIProcess_High.cpp:3803
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3FC(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[255];
    }
    return 0.0f;
}

// @f4 0x140e39950  game/ai/AIProcess_High.cpp:3809
struct AIProcess_ModHelloTimer_Target
{
    uint8_t unk00[0x10];
    float* float_ptr;
};

extern "C" void AIProcess_ModHelloTimer(AIProcess_ModHelloTimer_Target* self, float value)
{
    float* target = self->float_ptr;
    if (target != nullptr)
    {
        float* offset_ptr = reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(target) + 0x3fc);
        *offset_ptr += value;
    }
}

// @f4 0x140e39980  game/ai/AIProcess_High.cpp:3797
namespace ns_AIProcess_SetHelloTimer {
// AIProcess_SetHelloTimer: sets the float at +0x3FC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint32_t fAwarePlayerTimer;  // 3F8
    float    value;  // 3FC
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetHelloTimer(float a_value);
};

void AIProcess::AIProcess_SetHelloTimer(float afTimer)
{
    if (pHigh) {
        pHigh->value = afTimer;
    }
}
}   // namespace ns_AIProcess_SetHelloTimer

// @f4 0x140e399a0  game/ai/AIProcess_High.cpp:3833
namespace ns_AIProcess_ComputeCanInitiateDialogueWithNPC {
struct AIProcess;
struct Actor;
struct Object3;
struct ActorState;
struct Object5;
struct TESObjectREFR;

class HighProcessData;
struct AIProcess
{
    uint8_t pad0[0x10];
    HighProcessData* pHigh;
    bool ComputeCanInitiateDialogueWithNPC(Actor* apArg2, Object3* apArg3, bool apArg4);
};

struct Actor
{
    uint8_t pad0[0x128];
    unsigned char m128;
    uint8_t pad129[0x313];
    unsigned int uiFlags;
};

struct Object3
{
    uint8_t pad0[0x300];
    void* m300;
    uint8_t pad308[0x134];
    unsigned int m43c;
};

struct ActorState
{
    virtual void vf0();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual int DoGetSitSleepState();
};

struct Object5
{
    uint8_t pad0[0x30];
    unsigned char m30;
};

struct TESObjectREFR
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void vf112();
    virtual void vf113();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void vf139();
    virtual void* vf140();
};

extern void* pPlayer_2;
extern void* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern float fDistancetoPlayerforConversations_uValue_str;
float TESObjectREFR_GetDistanceSqFromReference(void*, void*, int, int, unsigned char);
unsigned char Actor_ShouldSkipFallOutBehavior(void*, int);
unsigned char Actor_ShouldTalkTo(void*, void*);
int Actor_RequestDetectionLevel(void*, void*, int);
unsigned char Actor_IsInActiveCombat(void*);
unsigned char AIProcess_ComputeCanRespondToDialogueFromNPC(void*, void*, void*);
unsigned char PlayerCharacter_IsImportantConversationRunning(void*);

bool AIProcess::ComputeCanInitiateDialogueWithNPC(Actor* apActor, Object3* apTalkToActor, bool abMustDetect)
{
    bool result = 0;
    if (pHigh != 0 && apTalkToActor != (Object3*)apActor && apTalkToActor != pPlayer_2)
    {
        if (((uint8_t)(apActor->uiFlags >> 0xd) & 1) != 0)
        {
            if (((uint8_t)(apTalkToActor->m43c >> 0xd) & 1) != 0)
            {
                if (Actor_IsInActiveCombat(apActor) == 0)
                {
                    if (Actor_IsInActiveCombat(apTalkToActor) == 0)
                    {
                        if (Actor_ShouldSkipFallOutBehavior(apActor, FALLOUT_BEHAVIORS_RANDOM_CONVERSATIONS) == 0)
                        {
                            if (PlayerCharacter_IsImportantConversationRunning(pPlayer_2) == 0)
                            {
                                ActorState* sub = (ActorState*)&apActor->m128;
                                if (sub->DoGetSitSleepState() != 7)
                                {
                                    TESObjectREFR* obj = (TESObjectREFR*)apTalkToActor;
                                    if (obj->vf140() != 0)
                                    {
                                        if (Actor_ShouldTalkTo(apTalkToActor, apActor) != 0)
                                        {
                                            float range = fDistancetoPlayerforConversations_uValue_str;
                                            float dist = TESObjectREFR_GetDistanceSqFromReference(pPlayer_2, apTalkToActor, 0, 0, 1);
                                            if (dist > range * range)
                                            {
                                                result = result;
                                            }
                                            else if (apTalkToActor->m300 != 0)
                                            {
                                                if (AIProcess_ComputeCanRespondToDialogueFromNPC(apTalkToActor->m300, apTalkToActor, apActor) != 0)
                                                {
                                                    if (abMustDetect == 0 || ((Object5*)BSTSingletonSDMBase_pinstanceS_ProcessLists)->m30 == 0)
                                                    {
                                                        result = 1;
                                                    }
                                                    else
                                                    {
                                                        result = Actor_RequestDetectionLevel(apActor, apTalkToActor, DETECTION_PRIORITY_NORMAL) > 0;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return result;
}
}   // namespace ns_AIProcess_ComputeCanInitiateDialogueWithNPC

// @f4 0x140e39b30  game/ai/AIProcess_High.cpp:3886
namespace ns_AIProcess_ComputeCanRespondToDialogueFromNPC {
extern "C" void* AIProcess_GetCommandingActor(void* self, void* out);
extern "C" bool Actor_ShouldSkipFallOutBehavior(void* self, int flag);
extern "C" bool TESPackage_IsInterruptPackage(void* self);

class HighProcessData;
class TESPackage;
struct AIProcess {
    uint8_t unk00[0x10];
    HighProcessData* pHigh;
    uint8_t unk18[8];
    TESPackage* CurrentPackage_pPackage;
};

struct Cls_570 {
    uint8_t unk00[0x570];
    uint8_t unk570;
};

extern "C" bool AIProcess_ComputeCanRespondToDialogueFromNPC(AIProcess* self, void* apActor)
{
    if (self->pHigh != nullptr) {
        void* out;
        void* rax = AIProcess_GetCommandingActor(self, &out);
        if (*reinterpret_cast<int*>(rax) == 0) {
            void* p = self->pHigh;
            if (p != nullptr) {
                if (reinterpret_cast<Cls_570*>(p)->unk570 != 0) {
                    return false;
                }
            }
            if (Actor_ShouldSkipFallOutBehavior(apActor, FALLOUT_BEHAVIORS_RANDOM_CONVERSATIONS)) {
                return false;
            }
            void* q = self->CurrentPackage_pPackage;
            if (q != nullptr) {
                if (TESPackage_IsInterruptPackage(q)) {
                    return false;
                }
            }
            return true;
        }
    }
    return false;
}
}   // namespace ns_AIProcess_ComputeCanRespondToDialogueFromNPC

// @f4 0x140e39bb0  game/ai/AIProcess_High.cpp:3895
namespace ns_AIProcess_RemoveSpokenToActor {
uint32_t* TESObjectREFR_GetHandle(void* obj, void* out);
void BSTArray_Remove_Actor(void* arr, uint32_t index, uint32_t count);

struct IdArray {
    uint32_t* data;
    uint64_t cap;
    uint32_t size;
};

struct Inner {
    uint8_t pad[0x78];
    IdArray ids;
};

struct Owner {
    uint64_t unk00;
    uint64_t unk08;
    Inner* inner;

    void Remove(void* obj);
};

void Owner::Remove(void* apActor)
{
    if (inner && apActor) {
        uint64_t scratch;
        uint32_t* key = TESObjectREFR_GetHandle(apActor, &scratch);
        IdArray* arr = &inner->ids;
        uint32_t found = 0xffffffff;
        for (uint32_t i = 0; i < arr->size; ++i) {
            if (found == 0xffffffff) {
                if (arr->data[i] == *key) {
                    found = i;
                }
            } else {
                break;
            }
        }
        if (found != 0xffffffff) {
            BSTArray_Remove_Actor(arr, found, 1);
        }
    }
}
}   // namespace ns_AIProcess_RemoveSpokenToActor

// @f4 0x140e39c40  game/ai/AIProcess_High.cpp:3907
namespace ns_AIProcess_AddSpokenToActor {

template <unsigned int FREE_LIST_BITS, unsigned int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& o) : iBits(o.iBits) {}
    uint32_t iBits;
};


typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

class ActorHandleArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;      // 0x10 relative

    void push_back(const ActorHandle& item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, 4);
        if (index != 0xFFFFFFFF)
        {
            ActorHandle* slot = (ActorHandle*)data + index;
            new (slot) ActorHandle(item);
        }
    }
};

class HighProcessData
{
public:
    char pad00[0x78];
    ActorHandleArray SpokenToActors;    // 0x78
};

class MiddleLowProcessData;
class MiddleHighProcessData;
class AIProcess
{
public:
    void AddSpokenToActor(ActorHandle ahActor);

    MiddleLowProcessData* pMiddleLow;               // 0x00
    MiddleHighProcessData* pMiddleHigh;              // 0x08
    HighProcessData* pHigh;         // 0x10
};

// src: PC_PDB_2019 0x140e39c40
void AIProcess::AddSpokenToActor(ActorHandle ahActor)
{
    if (pHigh)
        pHigh->SpokenToActors.push_back(ahActor);
}
}   // namespace ns_AIProcess_AddSpokenToActor

// @f4 0x140e39cd0  game/ai/AIProcess_High.cpp:3919
namespace ns_AIProcess_ClearSpokenList {
// src: PDB 1.10.155
struct LastSpokenArray {
    BSTArrayHeapAllocator allocator;  // data pointer + capacity
    uint32_t iSize;
};

// src: PDB 1.10.155
struct HighProcessData {
    char pad[0x78];
    LastSpokenArray LastSpokenToArray;
};

// src: PDB 1.10.155
struct AIProcess {
    char pad[0x10];
    HighProcessData* pHigh;
    void ClearSpokenList();
};

// BSTArrayHeapAllocator::Deallocate  // src: PDB 1.10.155
extern "C" void BSTArrayHeapAllocator_Deallocate(LastSpokenArray* array);

// AIProcess::ClearSpokenList  // src: PDB 1.10.155
void AIProcess::ClearSpokenList()
{
    HighProcessData* pHigh = this->pHigh;
    if (pHigh == nullptr)
        return;
    LastSpokenArray& array = pHigh->LastSpokenToArray;
    if (array.allocator.data == nullptr)
        return;
    BSTArrayHeapAllocator_Deallocate(&array);
    array.iSize = 0;
}
}   // namespace ns_AIProcess_ClearSpokenList

// @f4 0x140e39d10  game/ai/AIProcess_High.cpp:3927
namespace ns_AIProcess_IsActorInSpokenList {
struct AIProcess;
struct Local8;
struct HighProcessData;

struct AIProcess
{
	char pad00[0x10];
	HighProcessData* pHigh;
    unsigned char IsActorInSpokenList(unsigned __int64 auiArg1);
};

struct Local8
{
	char pad00[0x8];
};

struct Member78_Type2_10
{
	char data[0x8];
};

struct HighProcessData
{
	char pad00[0x78];
	Member78_Type2_10 LastSpokenToArray;
};

unsigned __int64 TESObjectREFR_GetHandle(unsigned __int64, void*);
unsigned char IsInArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_TESObjectREFR(void*, unsigned __int64);

unsigned char AIProcess::IsActorInSpokenList(unsigned __int64 apActor)
{
	Local8 kLocal8;
	if (pHigh)
	{
	if (apActor)
	{
	unsigned __int64 handle = TESObjectREFR_GetHandle(apActor, &kLocal8);
	unsigned char tESObjectREFR = IsInArray_BSPointerHandle_Actor_BSUntypedPointerHandle_21_5_TESObjectREFR(&pHigh->LastSpokenToArray, handle);
	if ((unsigned char)tESObjectREFR)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_AIProcess_IsActorInSpokenList

// @f4 0x140e39da0  game/ai/AIProcess_High.cpp:3945
namespace ns_AIProcess_IsActorInsideAmbushArea {
// addr: 0x140e39da0
// src: public symbol name, PC_PDB_2019 0x140e39da0
// AIProcess::IsActorInsideAmbushArea(apActor, apTarget): asks the current package
// whether the target is inside its ambush area as seen from the actor.

struct Actor;

struct TESPackage {
	virtual void v00();
	virtual void GetFormComponentType();
	virtual void InitializeDataComponent();
	virtual void ClearDataComponent();
	virtual void InitComponent();
	virtual void v05();
	virtual void v06();
	virtual void InitializeData();
	virtual void ClearData();
	virtual void Load();
	virtual void LoadPartial();
	virtual void LoadEdit();
	virtual void CreateDuplicateForm();
	virtual void AddChange();
	virtual void RemoveChange();
	virtual void FindInFileFast();
	virtual void CheckSaveGame();
	virtual void SaveGame();
	virtual void LoadGame();
	virtual void InitLoadGame();
	virtual void FinishLoadGame();
	virtual void Revert();
	virtual void InitItemImpl();
	virtual void GetRevertFile();
	virtual void GetDescriptionOwnerFile();
	virtual void GetSavedFormType();
	virtual void GetFormDetailedString();
	virtual void GetKnown();
	virtual void GetRandomAnim();
	virtual void GetPlayable();
	virtual void IsHeadingMarker();
	virtual void IsHeadtrackMarker();
	virtual void GetDangerous();
	virtual void QHasCurrents();
	virtual void GetObstacle();
	virtual void QIsLODLandObject();
	virtual void GetOnLocalMap();
	virtual void GetMustUpdate();
	virtual void SetOnLocalMap();
	virtual void GetIgnoredBySandbox();
	virtual void SetDelete();
	virtual void SetAltered();
	virtual void SaveObjectBound();
	virtual void LoadObjectBound();
	virtual void SavePreviewTransform();
	virtual void LoadPreviewTransform();
	virtual void IsBoundObject();
	virtual void IsObject();
	virtual void IsMagicItem();
	virtual void IsWater();
	virtual void v32();
	virtual void v33();
	virtual void GetRefCount();
	virtual void GetTextForParsedSubTag();
	virtual void Copy();
	virtual void BelongsInGroup();
	virtual void CreateGroupData();
	virtual void GetFormEditorIDLength();
	virtual void GetFormEditorID();
	virtual void SetFormEditorID();
	virtual void IsParentForm();
	virtual void IsParentFormTree();
	virtual void IsFormTypeChild();
	virtual void LoopingActivate();
	virtual void Activate();
	virtual void SetFormID();
	virtual void GetObjectTypeName();
	virtual void QAvailableInGame();
	virtual void GetObjectTemplate();
	virtual void GetPreviewTransform();
	virtual void GetSoundTagComponent();
	virtual void GetFilledSlots();
	virtual void GetFilledSlotsImpl();
	virtual void GetDesirability();
	virtual void IsActorAtLocation();
	virtual bool IsInside(Actor* apTarget, Actor* apActor, void* apUnk, float afDistance, bool abFlag);
};

class HighProcessData;
struct AIProcess {
	__int64 pMiddleLow;
	__int64 pad8;
	HighProcessData* pHigh;
};

TESPackage* __fastcall AIProcess_GetPackageThatIsRunning_2(AIProcess* thisPtr);

bool __fastcall AIProcess_IsActorInsideAmbushArea(AIProcess* thisPtr, Actor* apActor, Actor* apTarget)
{
	if (thisPtr->pHigh) {
		TESPackage* area = AIProcess_GetPackageThatIsRunning_2(thisPtr);
		if (!area)
			return false;
		if (area->IsInside(apTarget, apActor, 0, -1.0f, false))
			return true;
	}
	return false;
}
}   // namespace ns_AIProcess_IsActorInsideAmbushArea

// @f4 0x140e39e10  game/ai/AIProcess_High.cpp:3957
namespace ns_AIProcess_CheckIfThereSomeoneTalkWith {
struct Actor
{
    virtual void Unk000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unk005();
    virtual void Unk006();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void Unk032();
    virtual void Unk033();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void Unk04c();
    virtual void Unk04d();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void* GetCurrentTarget();         // 0x2e0
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void Unk070();
    virtual void Unk071();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void Unk08b();
    virtual void Unk08c();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void Unk0a1();
    virtual void Unk0a2();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void Unk0b3();
    virtual void Unk0b4();
    virtual void Unk0b5();
    virtual void Unk0b6();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
    virtual void SetAlpha();
    virtual void GetAlpha();
    virtual bool IsBusy();                    // 0x7f0
};

struct HighProcessData
{
    uint8_t pad000[0x384];
    float timer;            // 0x384
    int32_t target;         // 0x388
};

struct Object;

struct Manager
{
    bool ProcessLists_IsInRandomDialogueActorList(uint32_t* handle);
    void ProcessLists_InsertRandomDialogueActorList(uint32_t* handle);
};

extern Manager* BSTSingletonSDMBase_pinstanceS_ProcessLists;
extern float fAISocialTimerForConversationsMax_uValue_str;
extern float fAISocialTimerForConversationsMin_uValue_str;

bool TESPackage_IsInterruptPackage(Object* object);
bool Actor_ShouldSkipFallOutBehavior(Actor* actor, uint32_t flag);
uint32_t* Actor_GetActorHandle(Actor* actor, uint32_t* handle);
float CombatFormulas_GetRandomBetween(float low, float high);

class MiddleLowProcessData;
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    uint64_t pMiddleHigh;
    HighProcessData* data;   // 0x10

    Object* AIProcess_GetPackageThatIsRunning_2();
    bool AIProcess_CheckIfThereSomeoneTalkWith(Actor* actor);
};

bool AIProcess::AIProcess_CheckIfThereSomeoneTalkWith(Actor* apActor)
{
    if (data)
    {
        Object* object = AIProcess_GetPackageThatIsRunning_2();
        if (object && !TESPackage_IsInterruptPackage(object) && !Actor_ShouldSkipFallOutBehavior(apActor, FALLOUT_BEHAVIORS_RANDOM_CONVERSATIONS) && !apActor->IsBusy())
        {
            Manager* manager = BSTSingletonSDMBase_pinstanceS_ProcessLists;
            uint32_t handle;
            if (!manager->ProcessLists_IsInRandomDialogueActorList(Actor_GetActorHandle(apActor, &handle)) &&
                data->timer <= 0.0f && data->target == -1 && !apActor->GetCurrentTarget())
            {
                manager = BSTSingletonSDMBase_pinstanceS_ProcessLists;
                manager->ProcessLists_InsertRandomDialogueActorList(Actor_GetActorHandle(apActor, &handle));
                data->timer = CombatFormulas_GetRandomBetween(fAISocialTimerForConversationsMin_uValue_str, fAISocialTimerForConversationsMax_uValue_str);
            }
        }
    }
    return false;
}
}   // namespace ns_AIProcess_CheckIfThereSomeoneTalkWith

// @f4 0x140e39f20  game/ai/AIProcess_High.cpp:3981
namespace ns_AIProcess_SendRandomDialogue {
namespace BSContainer {enum ForEachResult {Stop,Continue};}
template<unsigned IndexBits,unsigned AgeBits>class BSUntypedPointerHandle {public:unsigned iBits;BSUntypedPointerHandle(const BSUntypedPointerHandle&o):iBits(o.iBits){}};
template<class T,class H=BSUntypedPointerHandle<21,5> >class BSPointerHandle:public H {public:BSPointerHandle(const BSPointerHandle&o):H(o){}};
typedef BSPointerHandle<Actor> ActorHandle;
namespace {struct RandomDialogueFunctor {Actor*pStartActor;};}
extern BSContainer::ForEachResult RandomDialogueFunctor_operator_call(RandomDialogueFunctor*,ActorHandle);
template<class T,class A=BSTArrayHeapAllocator>class BSTArray:public A,public BSTArrayBase {
public:const T*begin()const{if(size==0)return 0;return static_cast<const T*>(this->data);}const T*end()const{if(size==0)return 0;return static_cast<const T*>(this->data)+size;}
};
class ProcessLists {public:const BSTArray<ActorHandle>& HighActors()const{return *reinterpret_cast<const BSTArray<ActorHandle>*>(this+64);}};
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;
class AIProcess {public:void SendRandomDialogue(Actor*);};
// src: PC_PDB_2019 0x140e39f20
// ProcessLists::HighActorHandleArray at64; RandomDialogueFunctor captures the requesting actor.
void AIProcess::SendRandomDialogue(Actor*apActor){
 RandomDialogueFunctor func={apActor};
 const BSTArray<ActorHandle>&actors=BSTSingletonSDMBase_pinstanceS_ProcessLists->HighActors();
 const ActorHandle*current=actors.begin();const ActorHandle*finish=actors.end();
 for(;current!=finish;++current){if(RandomDialogueFunctor_operator_call(&func,*current)!=BSContainer::Continue)break;}
}
}   // namespace ns_AIProcess_SendRandomDialogue

// @f4 0x140e39fa0  game/ai/AIProcess_High.cpp:3991
struct AIProcess_ClearGreetingInfoData_State
{
    uint8_t unk000[0x438];
    void*   target; // 0x438
};

// Reasoned: clears the state's target (0x10 -> 0x438) and refreshes, when there is a state.
struct AIProcess_ClearGreetingInfoData_Owner
{
    void AIProcess_ClearSubtitleItem();
    void AIProcess_ClearGreetingInfoData();

    uint8_t              unk00[0x10];
    AIProcess_ClearGreetingInfoData_State* state; // 0x10
};

void AIProcess_ClearGreetingInfoData_Owner::AIProcess_ClearGreetingInfoData()
{
    if (state)
    {
        state->target = NULL;
        AIProcess_ClearSubtitleItem();
    }
}

// @f4 0x140e39fd0  game/ai/AIProcess_High.cpp:4046
namespace ns_AIProcess_SetupNewPackage {
uint64_t AIProcess_SetCurrentActionComplete(uint64_t, uint32_t);
uint64_t AIProcess_SetTargetActivated(uint64_t, uint32_t);
uint64_t AIProcess_SetPackageIdleDone(uint64_t, uint32_t);
uint64_t AIProcess_SetPackageDoneOnce(uint64_t, uint32_t);
uint64_t AIProcess_SetFollowTarget(uint64_t, uint64_t);
uint64_t AIProcess_SetEscortingPlayer(uint64_t, uint32_t);
uint64_t AIProcess_ClearTarget(uint64_t);
uint64_t AIProcess_ClearAcquireList(uint64_t);
uint64_t MiddleHighUtil_ClearReservation(uint64_t, uint64_t);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void AIProcess_SetupNewPackage(uint64_t self)
{
    uint32_t outputValue1;
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0xa8) = static_cast<uint64_t>(0);
    if (!(value101 == 0)) {
        *reinterpret_cast<uint16_t*>(value101 + 0x494) = static_cast<uint16_t>(2);
        const uint64_t value471 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        if (!(value471 == 0)) {
            *reinterpret_cast<uint8_t*>(value471 + 0x577) = static_cast<uint8_t>(0);
        }
        AIProcess_SetCurrentActionComplete(self, 0);
        AIProcess_SetTargetActivated(self, 0);
        AIProcess_SetPackageIdleDone(self, 0);
        AIProcess_SetPackageDoneOnce(self, 0);
        const uint32_t value1031 = BSUntypedPointerHandle_21_5_hNull;
        outputValue1 = value1031;
        AIProcess_SetFollowTarget(self, reinterpret_cast<uintptr_t>(&outputValue1));
        AIProcess_SetEscortingPlayer(self, 0);
        AIProcess_ClearTarget(self);
        AIProcess_ClearAcquireList(self);
        const uint64_t value1521 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        MiddleHighUtil_ClearReservation(self, value1521);
        const uint64_t value1641 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        *reinterpret_cast<uint64_t*>(value1641 + 0x3b0) = static_cast<uint64_t>(0);
    }
    const uint64_t value1751 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value1751 == 0)) {
        *reinterpret_cast<uint8_t*>(value1751 + 0x578) = static_cast<uint8_t>(0);
        const uint64_t value1911 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        *reinterpret_cast<uint32_t*>(value1911 + 0x450) = 0;
        const uint64_t value2011 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        *reinterpret_cast<uint32_t*>(value2011 + 0x37c) = 0;
        const uint64_t value2111 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        *reinterpret_cast<uint8_t*>(value2111 + 0x579) = static_cast<uint8_t>(0);
        const uint64_t value2221 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        *reinterpret_cast<uint32_t*>(value2221 + 0x3a4) = 0;
        const uint64_t value2321 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        *reinterpret_cast<uint8_t*>(value2321 + 0x573) = static_cast<uint8_t>(0);
        const uint64_t value2431 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        *reinterpret_cast<uint8_t*>(value2431 + 0x58b) = static_cast<uint8_t>(0);
        const uint64_t value2541 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        *reinterpret_cast<uint8_t*>(value2541 + 0x588) = static_cast<uint8_t>(0);
    }
}
}   // namespace ns_AIProcess_SetupNewPackage

// @f4 0x140e3a0f0  game/ai/AIProcess_High.cpp:4078
namespace ns_AIProcess_GetSubtitleItem {
extern "C" void BSFixedStringCS_ctor_char(void* self, void* name);
extern "C" void atexit_atonexit(void* self);
extern "C" uint32_t BSFixedStringCS_QEmptyString_local_static_guard;
extern "C" char BSFixedStringCS_QEmptyString_empty;
extern "C" char str_empty;
extern "C" char atexit_BSFixedStringCS_QEmptyString_empty_address;

struct AIProcess {
    uint8_t unk00[0x10];
    uint8_t* pHigh;
};

extern "C" void* AIProcess_GetSubtitleItem(const AIProcess* self)
{
    uint8_t* p = self->pHigh;
    if (p != nullptr) {
        return p + 0x2E0;
    }
    if ((BSFixedStringCS_QEmptyString_local_static_guard & 1U) == 0) {
        BSFixedStringCS_QEmptyString_local_static_guard |= 1U;
        BSFixedStringCS_ctor_char(&BSFixedStringCS_QEmptyString_empty, &str_empty);
        atexit_atonexit(&atexit_BSFixedStringCS_QEmptyString_empty_address);
    }
    return &BSFixedStringCS_QEmptyString_empty;
}
}   // namespace ns_AIProcess_GetSubtitleItem

// @f4 0x140e3a170  game/ai/AIProcess_High.cpp:4091
namespace ns_AIProcess_ClearSubtitleItem {
struct AIProcess;
struct HighProcessData;

struct AIProcess
{
    uint8_t pad0[0x10];
    HighProcessData* pHigh; // +0x10
    void ClearSubtitleItem();
};

struct HighProcessData
{
    uint8_t pad0[0x2e0];
    unsigned char m2e0; // +0x2e0
};

extern int BSFixedStringCS_QEmptyString_local_static_guard;
extern unsigned char str_empty[];
extern unsigned char BSFixedStringCS_QEmptyString_empty[];
void* BSFixedStringCS_ctor_char(void*, void*);
void BSFixedStringCS_operator_assign(void*, void*);
void* atexit_atonexit(void (*)());
void atexit_BSFixedStringCS_QEmptyString_empty();

void AIProcess::ClearSubtitleItem()
{
    if (pHigh != 0)
    {
        if ((BSFixedStringCS_QEmptyString_local_static_guard & 1) == 0)
        {
            BSFixedStringCS_QEmptyString_local_static_guard = BSFixedStringCS_QEmptyString_local_static_guard | 1;
            BSFixedStringCS_ctor_char(BSFixedStringCS_QEmptyString_empty, str_empty);
            atexit_atonexit(atexit_BSFixedStringCS_QEmptyString_empty);
        }
        BSFixedStringCS_operator_assign(&pHigh->m2e0, BSFixedStringCS_QEmptyString_empty);
        return;
    }
}
}   // namespace ns_AIProcess_ClearSubtitleItem

// @f4 0x140e3a380  game/ai/AIProcess_High.cpp:4138
namespace ns_AIProcess_SetAvoidWaitTimer {
// AIProcess_SetAvoidWaitTimer: sets the float at +0x2D8 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    float    value;  // 2D8
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetAvoidWaitTimer(float a_value);
};

void AIProcess::AIProcess_SetAvoidWaitTimer(float aftime)
{
    if (pHigh) {
        pHigh->value = aftime;
    }
}
}   // namespace ns_AIProcess_SetAvoidWaitTimer

// @f4 0x140e3a3a0  game/ai/AIProcess_High.cpp:4145
namespace ns_AIProcess_RemoveAvoidPathingNode {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);
extern void MemoryManager_UpdateInitState(uint64_t, uint64_t);

void AIProcess_RemoveAvoidPathingNode(int64_t self,int64_t apRef)
{
  int64_t pHigh2;
  int64_t value2;

  pHigh2 = *(int64_t *)&((fields::AIProcess *)self)->pHigh;
  if ((pHigh2 == 0) || (value2 = *(int64_t *)(pHigh2 + 0x2d0), value2 == 0)) {
    return;
  }
  do {
  } while (*(int64_t *)(value2 + 0x28) != apRef);
  *(uint64_t *)(pHigh2 + 0x2d0) = *(uint64_t *)(value2 + 0x30);
  if (MemoryManager_Instance_uiinitFence != 2) {
    MemoryManager_UpdateInitState((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(&MemoryManager_Instance_uiinitFence));
  }
  MemoryManager_Deallocate((uint64_t)(MemoryManager_Instance_cbuffer), (uint64_t)(value2), (uint64_t)(0));
  return;
}
}   // namespace ns_AIProcess_RemoveAvoidPathingNode

// @f4 0x140e3a420  game/ai/AIProcess_High.cpp:4166
namespace ns_AIProcess_GetHeadTrackChangeTimer {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x254.  src: reasoned name
struct HighProcessData {
    char unknown000[0x254];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    float AIProcess_GetHeadTrackChangeTimer() const;
};

// The part's value, or the default when there is no part.
float AIProcess::AIProcess_GetHeadTrackChangeTimer() const
{
    return part ? part->value : 1.0f;
}
}   // namespace ns_AIProcess_GetHeadTrackChangeTimer

// @f4 0x140e3a450  game/ai/AIProcess_High.cpp:4172
// The object whose field is written; the written float lives at offset 0x254.
struct TargetObject {
    char pad00[0x254];
    float value;
};

// The receiver: holds the target pointer at offset 0x10.
struct Container {
    char pad00[0x10];
    TargetObject* target;
};

void AIProcess_SetHeadTrackChangeTimer(Container* self, float value) {
    TargetObject* target = self->target;
    if (target)
        target->value = value;
}

// @f4 0x140e3a470  game/ai/AIProcess_High.cpp:4178
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset17C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[95];
    }
    return 0.0f;
}

// @f4 0x140e3a490  game/ai/AIProcess_High.cpp:4184
namespace ns_AIProcess_SetActivationHeight {
// AIProcess_SetActivationHeight: sets the float at +0x17C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint32_t hLastExtDoorActivated;  // 178
    float    value;  // 17C
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetActivationHeight(float a_value);
};

void AIProcess::AIProcess_SetActivationHeight(float afHeight)
{
    if (pHigh) {
        pHigh->value = afHeight;
    }
}
}   // namespace ns_AIProcess_SetActivationHeight

// @f4 0x140e3a4b0  game/ai/AIProcess_High.cpp:4190
extern "C" {
    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
}

struct AIProcess_ClearLastHeadTrackTarget_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void AIProcess_ClearLastHeadTrackTarget(AIProcess_ClearLastHeadTrackTarget_Struct* self)
{
    uint64_t rdx = self->unk10;

    if (rdx != 0)
    {
        uint32_t val = BSUntypedPointerHandle_21_5_hNull;
        uint32_t* target = (uint32_t*)rdx;
        target[0x270 / 4] = val;
    }
}

// @f4 0x140e3a690  game/ai/AIProcess_High.cpp:5317
namespace ns_AIProcess_CleanUpGreetingInfo {
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint32_t MemoryManager_Instance_uiinitFence;
void DialogueItem_dtor(uint64_t);
void MemoryManager_UpdateInitState(uint64_t, uint64_t);
void MemoryManager_Deallocate(uint64_t, uint64_t, uint64_t);

void AIProcess_CleanUpGreetingInfo(int64_t self)

{
  int64_t value1;

  if (*(int64_t *)&((fields::AIProcess *)self)->pHigh != 0) {
    value1 = *(int64_t *)(*(int64_t *)&((fields::AIProcess *)self)->pHigh + 0x438);
    if (value1 != 0) {
      DialogueItem_dtor((uint64_t)(value1));
      if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(reinterpret_cast<uintptr_t>(&MemoryManager_Instance_uiinitFence)));
      }
      MemoryManager_Deallocate((uint64_t)(reinterpret_cast<uintptr_t>(MemoryManager_Instance_cbuffer)),(uint64_t)(value1),(uint64_t)(0));
    }
    *(uint64_t *)(*(int64_t *)&((fields::AIProcess *)self)->pHigh + 0x438) = 0;
    *(uint32_t *)(*(int64_t *)&((fields::AIProcess *)self)->pHigh + 0x440) = 0;
    *(uint8_t *)(*(int64_t *)&((fields::AIProcess *)self)->pHigh + 0x579) = 0;
    *(uint8_t *)(*(int64_t *)&((fields::AIProcess *)self)->pHigh + 0x570) = 0;
    *(uint32_t *)(*(int64_t *)&((fields::AIProcess *)self)->pHigh + 0x548) = 0xbf800000;
    *(uint16_t *)(*(int64_t *)&((fields::AIProcess *)self)->pHigh + 0x54c) = 0;
  }
  return;
}
}   // namespace ns_AIProcess_CleanUpGreetingInfo

// @f4 0x140e3a750  game/ai/AIProcess_High.cpp:5334
namespace ns_AIProcess_QueueDeathDialogue {
class Actor;
extern "C" void* pPlayer_2;
extern "C" void AIProcess_QueueDialogueToSay(void* self, void* a, uint32_t b, uint32_t c, void* d, void* e);

struct AIProcess {
    uint8_t unk00[0x10];
    uint8_t* pHigh;
};

extern "C" void AIProcess_QueueDeathDialogue(AIProcess* self, Actor* apActor)
{
    uint8_t* p = self->pHigh;
    if (p != nullptr && apActor != nullptr && p[0x58a] == 0) {
        void* v = pPlayer_2;
        AIProcess_QueueDialogueToSay(self, apActor, DT_COMBAT, DST_COMBAT_DEATH, nullptr, v);
        self->pHigh[0x58a] = 1;
    }
}
}   // namespace ns_AIProcess_QueueDeathDialogue

// @f4 0x140e3a7b0  game/ai/AIProcess_High.cpp:5345
namespace ns_AIProcess_ClearDeathDialogue {
// The part's setting at +0x58a.  src: reasoned name
struct HighProcessData {
    char unknown000[0x58a];
    uint8_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_ClearDeathDialogue();
};

// Sets the part's setting to 0, if there is a part.
void AIProcess::AIProcess_ClearDeathDialogue()
{
    if (pHigh)
        pHigh->setting = 0;
}
}   // namespace ns_AIProcess_ClearDeathDialogue

// @f4 0x140e3a9c0  game/ai/AIProcess_High.cpp:5390
namespace ns_AIProcess_PlayQueuedGreeting {
struct AIProcess;
struct Actor;
struct HighProcessData;
struct Object4;
struct Object5;
struct Object6;

struct AIProcess
{
    uint8_t pad0[0x10];
    HighProcessData* pHigh;
    void PlayQueuedGreeting(Actor* apArg2);
};

struct Actor
{
    virtual void vf0();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void vf5();
    virtual void vf6();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void vf50();
    virtual void vf51();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void vf76();
    virtual void vf77();
    virtual unsigned char IsTalking();
};

struct HighProcessData
{
    uint8_t pad0[0x308];
    unsigned char m308;
    uint8_t pad309[0xf];
    unsigned int QueueofGreetingsArray_iSize;
};

struct Object4
{
    Object5* m0;
};

struct Object5
{
    Object6* m0;
};

struct Object6
{
    int m0;
    int m4;
    void* m8;
    void* m10;
};

extern void* pPlayer_2;
void operator_delete_BGSAIWorldLocation(void*);
void* AIProcess_ProcessGreet_TESTopic(AIProcess*, void*, void*, void*, unsigned char, unsigned char, unsigned char, unsigned char);
void* AIProcess_ProcessGreet_DIALOGUE_TYPE(AIProcess*, void*, int, int, void*, __int64, unsigned char, unsigned char, unsigned char, unsigned char);
void* BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_Remove(Object4*, int, int);

void AIProcess::PlayQueuedGreeting(Actor* apActor)
{
    if (pHigh != 0)
    {
        unsigned char result = apActor->IsTalking();
        if (result == 0 && pHigh->QueueofGreetingsArray_iSize > 0)
        {
            Object4* sub = (Object4*)&pHigh->m308;
            Object6* value3 = sub->m0->m0;
            BSTArray_QueuedDialogueType_BSTArrayHeapAllocator_Remove(sub, 0, 0 + 1);
            if (value3 != 0)
            {
                if (value3->m8 != 0)
                {
                    AIProcess_ProcessGreet_TESTopic(this, apActor, value3->m8, value3->m10, 0, 0, 0, 0);
                }
                else
                {
                    AIProcess_ProcessGreet_DIALOGUE_TYPE(this, apActor, value3->m0, value3->m4, pPlayer_2, 0, 0, 0, 0, 0);
                }
            }
            operator_delete_BGSAIWorldLocation(value3);
            return;
        }
        AIProcess_ProcessGreet_TESTopic(this, apActor, 0, 0, 0, 0, 0, 0);
    }
}
}   // namespace ns_AIProcess_PlayQueuedGreeting

// @f4 0x140e3aaf0  game/ai/AIProcess_High.cpp:5415
extern "C" {
    extern void ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(void* rcx, uint8_t dl);
}

struct AIProcess_ClearQueueofGreetings_Object
{
    uint8_t unk00[0x10];
    void* unk10;
};

extern "C" void AIProcess_ClearQueueofGreetings(AIProcess_ClearQueueofGreetings_Object* rcx)
{
    void* ptr = rcx->unk10;

    if (ptr != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)ptr + 0x308;
        ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(adjusted_ptr, 1);
    }
}

// @f4 0x140e3ab10  game/ai/AIProcess_High.cpp:5423
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalDwordAt10Offset318(const uint32_t* const* fields) {
    const uint32_t* values = fields[2];
    if (values && values[198]) {
        return true;
    }
    return false;
}

// @f4 0x140e3ab30  game/ai/AIProcess_High.cpp:5429
namespace ns_AIProcess_GetGreetingInfo {
extern "C" void AIProcess_CleanUpGreetingInfo(void* self);

// src: reasoned name
class TESTopic;
struct DialogueItem
{
    uint8_t m_auGap000[0x20];
    TESTopic*   pTopic;   // 0x20
};

// src: reasoned name
struct HighProcessData
{
    uint8_t m_auGap000[0x438];
    DialogueItem* pGreetTopic;  // 0x438
};

// src: reasoned name
struct AIProcess
{
    uint8_t m_auGap00[0x10];
    HighProcessData*   pHigh;   // 0x10
    DialogueItem* GetGreetingInfo();
};

// src: reasoned name
DialogueItem* AIProcess::GetGreetingInfo()
{
    HighProcessData* node = pHigh;
    if (!node)
        return NULL;

    DialogueItem* object = node->pGreetTopic;
    if (!object || object->pTopic)
        return object;

    AIProcess_CleanUpGreetingInfo(this);
    return NULL;
}
}   // namespace ns_AIProcess_GetGreetingInfo

// @f4 0x140e3ab70  game/ai/AIProcess_High.cpp:5442
struct AIProcess_SkipRestofGreeting_Input
{
    uint8_t unk00[0x10];
    void* ptr_rax;
};

struct AIProcess_SkipRestofGreeting_SubTarget
{
    uint8_t unk00[0x438];
    void* ptr_rax_final;
};

extern "C" void AIProcess_SkipRestofGreeting(AIProcess_SkipRestofGreeting_Input* self)
{
    void* rax_val = self->ptr_rax;
    if (rax_val != nullptr)
    {
        AIProcess_SkipRestofGreeting_SubTarget* sub_target = (AIProcess_SkipRestofGreeting_SubTarget*)rax_val;
        void* rax_final = sub_target->ptr_rax_final;
        if (rax_final != nullptr)
        {
            uint8_t* target = (uint8_t*)rax_final;
            target[0x3c] = 1;
        }
    }
}

// @f4 0x140e3aba0  game/ai/AIProcess_High.cpp:5451
namespace ns_AIProcess_GetSkippingRestofGreeting {
struct DialogueItem
{
    uint8_t unk00[0x3c];
    uint8_t bEndResponse;
};

struct HighProcessData
{
    uint8_t unk00[0x438];
    DialogueItem* pGreetTopic;
};

struct AIProcess
{
    uint8_t unk00[0x10];
    HighProcessData* pHigh;
};

extern "C" uint8_t AIProcess_GetSkippingRestofGreeting(const AIProcess* self)
{
    if (self->pHigh != nullptr)
    {
        if (self->pHigh->pGreetTopic != nullptr)
        {
            return self->pHigh->pGreetTopic->bEndResponse;
        }
    }

    return 0;
}
}   // namespace ns_AIProcess_GetSkippingRestofGreeting

// @f4 0x140e3abd0  game/ai/AIProcess_High.cpp:5461
namespace ns_AIProcess_ProcessObserveCombat {
struct PathingRefCounted {
  virtual ~PathingRefCounted() throw();
  long uiRefCount;
  void Inc() throw() { _InterlockedIncrement(&uiRefCount); }
  void Dec() throw() {
    if (_InterlockedDecrement(&uiRefCount) == 0)
      delete this;
  }
};
template <class T> struct BSTSmartPointer {
  T *ptr;
  BSTSmartPointer(T *p = 0) throw() : ptr(p) {
    if (p)
      p->Inc();
  }
  ~BSTSmartPointer() throw() {
    T *old = ptr;
    if (old)
      old->Dec();
  }
  __forceinline void Set(T *p) throw() {
    T *old = ptr;
    if (old != p) {
      if (p)
        p->Inc();
      ptr = p;
      if (old)
        old->Dec();
    }
  }
  __forceinline void Assign(const BSTSmartPointer &other) throw() {
    T *old = ptr;
    T *p = other.ptr;
    if (p != old) {
      if (p)
        p->Inc();
      ptr = p;
      if (old)
        old->Dec();
    }
  }
  T *operator->() const { return ptr; }
};
struct IMovementParameters : PathingRefCounted {};
class BSPathingAvoidNodeArray;
extern void BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(BSPathingAvoidNodeArray *) throw();
class BSPathingAvoidNodeArray {
public:
  char nodes[24];
  long uiRefCount;
  void Inc() throw() { _InterlockedIncrement(&uiRefCount); }
  void Dec() throw() { BSTArrayRefCounted_BSPathingAvoidNode_BSTArrayHeapAllocator_DecRefCount(this); }
};
class BSPathingLocation {
public:
  NiPoint3 Location;
  void *pNavMesh, *pNavMeshes, *spCell;
  unsigned short usTriangle;
  unsigned char uiFlags, uiClientData;
  void ClearAlternateTangent() { uiClientData &= ~2; }
  void MarkStartTangent() { uiClientData |= 1; }
  BSPathingLocation &operator=(const BSPathingLocation &) throw();
  ~BSPathingLocation() throw();
};
struct BSPathingStart {
  BSPathingLocation Location;
  float fHeading;
  void SetLocation(const BSPathingLocation &loc) {
    unsigned char data = Location.uiClientData;
    Location = loc;
    Location.uiClientData = data;
  }
  void SetHeading(float angle) {
    fHeading = angle;
    Location.ClearAlternateTangent();
    Location.MarkStartTangent();
  }
};
class BSPathingGoal {
public:
  NiPoint3 TargetPoint;
  float fTargetAngleTolerance;
  BSPathingLocation Location;
  float fZDelta, fGoalRadius, fNormalizedSpeedAtGoal;
  void SetPointToFace(const NiPoint3 &, float) throw();
};
struct BSPathingRequest : PathingRefCounted {
  BSPathingStart Start;
  BSPathingGoal Goal;
  BSTSmartPointer<BSPathingAvoidNodeArray> spAvoidNodes;
  char restrictionsAndSearch[0xd8 - 0xa0];
  unsigned actorFlags;
  unsigned char traversalFlags;
  char actorAvoidance[0x100 - 0xdd];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char meanderAndIdle[0x140 - 0x108];
};
extern void *operator_new(size_t) throw();
class PathingRequestFlee : public BSPathingRequest {
public:
  static void *operator new(size_t n) throw() { return operator_new(n); }
  PathingRequestFlee() throw();
  float fFleeDistance;
};
class Actor;
class Pathing {
public:
  BSPathingLocation MakePathingLocation(const Actor *) throw();
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
extern unsigned __int64 appTimer_uiLastTime;
class TESPackage : public TESForm {
public:
  unsigned packFlags;
  unsigned char packageType;
  char packageData[0xc8 - 0x25];
};
class SpectatorPackage : public TESPackage {
public:
  unsigned __int64 iLastPathRequestTime;
  bool IsComplete() const throw();
  void Update(Actor *) throw();
  bool IsActorWithinThreatArea(Actor &) const throw();
  void LookAtCombatants(Actor *, bool) throw();
  void MakeCombatComment(Actor *, bool) throw();
  float GetEventRadius() const throw();
  BSPathingAvoidNodeArray *CreateAvoidNodeArray() const throw();
  NiPoint3 GetEventCenter() const throw();
};
struct TESRace : TESForm {
  char raceData[0x1a0 - 0x20];
  unsigned dataFlags;
  bool HasFlag(unsigned bit) const { return (dataFlags >> bit) & 1; }
};
struct ActorDispatch {
  void *referenceMethods[199];
  float (*GetHeading)(Actor *) throw();
};
class Actor {
public:
  ActorDispatch *dispatch;
  char referenceState[0x128 - 8];
  ActorState movement;
  char actorData[0x418 - 0x138];
  TESRace *pRace;
  void EndInterruptPackage(bool) throw();
  unsigned char GetTraversalFlags() const throw();
};
class AIProcess {
public:
  void *pMiddleLow, *pMiddleHigh, *pHigh;
  void ProcessObserveCombat(Actor *apActor) throw();
};
extern TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *) throw();
extern bool Actor_IsPathing(const Actor *) throw();
extern bool ActorState_DoSetMoveMode(ActorState *, unsigned short) throw();
extern void Actor_MakeMovementParametersRun(Actor *,
                          BSTSmartPointer<IMovementParameters> &) throw();
extern void BSPathingRequest_SetActorAvoidanceParametersAllActors(BSPathingRequest *) throw();
extern bool Actor_SetPathfindingFlee(Actor *,
                          const BSTSmartPointer<PathingRequestFlee> &) throw();

// src: PC_PDB_2019 0x140e3abd0
void AIProcess::ProcessObserveCombat(Actor *apActor) throw() {
  if (!pHigh)
    return;
  SpectatorPackage *package =
      static_cast<SpectatorPackage *>(AIProcess_GetPackageThatIsRunning_2(this));
  if (!package || package->packageType != 24)
    return;
  if (package->IsComplete()) {
    apActor->EndInterruptPackage(false);
    return;
  }
  package->Update(apActor);
  bool threatened = package->IsActorWithinThreatArea(*apActor);
  if (!Actor_IsPathing(apActor)) {
    package->LookAtCombatants(apActor, true);
    package->MakeCombatComment(apActor, true);
    if (appTimer_uiLastTime > package->iLastPathRequestTime + 1500) {
      package->iLastPathRequestTime = appTimer_uiLastTime;
      float radius = package->GetEventRadius();
      ActorState_DoSetMoveMode(&apActor->movement, 128);
      if (threatened) {
        BSTSmartPointer<PathingRequestFlee> spfleeRequest(
            new PathingRequestFlee);
        spfleeRequest->traversalFlags = apActor->GetTraversalFlags();
        spfleeRequest->Start.SetLocation(
            BSTSingletonSDMBase_pinstanceS_Pathing->MakePathingLocation(apActor));
        spfleeRequest->actorFlags =
            (spfleeRequest->actorFlags & ~4u) |
            ((unsigned(!apActor->pRace->HasFlag(20)) | 2u) << 2);
        spfleeRequest->Goal.fGoalRadius = 64.0f;
        {
          BSTSmartPointer<BSPathingAvoidNodeArray> avoid(
              package->CreateAvoidNodeArray());
          spfleeRequest->spAvoidNodes.Set(avoid.ptr);
        }
        spfleeRequest->fFleeDistance = radius + 128.0f;
        spfleeRequest->Start.SetHeading(apActor->dispatch->GetHeading(apActor));
        spfleeRequest->Goal.SetPointToFace(package->GetEventCenter(), FLT_MIN);
        spfleeRequest->Goal.Location.uiFlags |= 2;
        BSTSmartPointer<IMovementParameters> spparameters;
        Actor_MakeMovementParametersRun(apActor, spparameters);
        spfleeRequest->spDefaultParameters.Assign(spparameters);
        BSPathingRequest_SetActorAvoidanceParametersAllActors(spfleeRequest.ptr);
        Actor_SetPathfindingFlee(apActor, spfleeRequest);
      }
    }
  } else {
    package->LookAtCombatants(apActor, true);
    package->MakeCombatComment(apActor, true);
  }
  if (!threatened)
    apActor->EndInterruptPackage(false);
}
}   // namespace ns_AIProcess_ProcessObserveCombat

// @f4 0x140e3af60  game/ai/AIProcess_High.cpp:5540
namespace ns_AIProcess_SetCommandState {
class Actor;
struct HighProcessData {
    uint8_t unk0[0x430];
    uint64_t pCommandPackage;
    uint8_t unk438[0x55c - 0x438];
    uint32_t eCommandType;
    uint8_t unk560[0x575 - 0x560];
    uint8_t bInCommandState;
    uint8_t bInWorkShopCommandState;
    uint8_t unk577[0x595 - 0x577];
    uint8_t bDoingCommand;
};

struct AIProcess {
    uint64_t unk0[2];
    HighProcessData* pHigh;
    void SetCommandState(bool dl, bool r8b, Actor* r9);
};

void Actor_EvaluatePackage(void* r9, bool a2, uint32_t a3);

void AIProcess::SetCommandState(bool abFlag, bool abWorkshopMode, Actor* apActor) {
    if (!pHigh) {
        return;
    }
    pHigh->bInCommandState = abFlag;
    if (!abFlag) {
        abWorkshopMode = 0;
        if (pHigh->bInWorkShopCommandState != 0) {
            if (pHigh) {
                pHigh->pCommandPackage = 0;
                if (pHigh) {
                    pHigh->bDoingCommand = 0;
                }
            }
            if (pHigh) {
                pHigh->eCommandType = COMMAND_NONE;
            }
            if (pHigh) {
                pHigh->pCommandPackage = 0;
                if (pHigh) {
                    pHigh->bDoingCommand = 0;
                }
            }
            Actor_EvaluatePackage(apActor, true, 0);
        }
    }
    pHigh->bInWorkShopCommandState = abWorkshopMode;
}
}   // namespace ns_AIProcess_SetCommandState

// @f4 0x140e3b010  game/ai/AIProcess_High.cpp:5562
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset575(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1397]) {
        return true;
    }
    return false;
}

// @f4 0x140e3b030  game/ai/AIProcess_High.cpp:5569
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset576(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1398]) {
        return true;
    }
    return false;
}

// @f4 0x140e3b050  game/ai/AIProcess_High.cpp:5576
namespace ns_AIProcess_GetCommandPackage {
// The object referenced through the owner's state pointer. Its layout is only
// known as far as the slot this accessor reads.  src: reasoned name
class TESPackage;
struct HighProcessData
{
    uint64_t NonMorphChannelsInstance;
    uint64_t GunState_CollisionRequest;
    uint64_t GunState_UpdateTimer;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t pCurrentShout;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t pSandBoxLocation;
    uint64_t LastSpokenToArray_pBuffer;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0A0;
    uint64_t unk0A8;
    uint64_t AnimSequencer_ActionsM_pTerminator;
    uint64_t unk0B8;
    uint64_t AnimSequencer_ActionsM_pTable;
    uint64_t unk0C8;
    uint64_t unk0D0;
    uint64_t unk0D8;
    uint64_t unk0E0;
    uint64_t unk0E8;
    uint64_t unk0F0;
    uint64_t unk0F8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t PathingIdleSelectionEnums_FromState;
    uint64_t PathingIdleSelectionEnums_ToState;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t MyReanimateData_pReanimateSpell;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t CurrentMovementType_TypeName;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t pTeleportFadeRef;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t CachedPathingLocation_pNavMesh;
    uint64_t CachedPathingLocation_pNavMeshes;
    uint64_t CachedPathingLocation_spCell;
    uint64_t unk2A0;
    uint64_t pCachedPathingLocationNavmesh;
    uint64_t CachedPathingLocationLock;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t pAvoidAreas;
    uint64_t unk2D8;
    uint64_t strVoiceSubtitle;
    uint64_t KnowledgeArray_pBuffer;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t KnowledgeLock;
    uint64_t QueueofGreetingsArray_pBuffer;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t spAttackData;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t pOutputModel;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t pNode;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t pLastGreeting;
    uint64_t pNextGreeting;
    uint64_t pIdleToPlay;
    uint64_t pTalkIdle;
    uint64_t LoadingDynamicIdleFilename;
    uint64_t unk428;
    TESPackage* pCommandPackage;                 // +0x430
};

// The owner of the state pointer.  src: reasoned name
struct AIProcess
{
    uint64_t pMiddleLow;                 // +0x00
    uint64_t pMiddleHigh;                 // +0x08
    HighProcessData* pHigh;                  // +0x10
    TESPackage* GetCommandPackage();
};

// Returns the state slot of the target, or null when no target is set.
TESPackage* AIProcess::GetCommandPackage()
{
    HighProcessData* target = pHigh;
    return target ? target->pCommandPackage : nullptr;
}
}   // namespace ns_AIProcess_GetCommandPackage

// @f4 0x140e3b070  game/ai/AIProcess_High.cpp:5582
namespace ns_AIProcess_SetCommandPackage {
class TESPackage;
class HighProcessData;
struct AIProcess
{
    uint64_t pMiddleLow;
    uint64_t pMiddleHigh;
    HighProcessData* pHigh;
    void SetCommandPackage(TESPackage* value);
};

struct ActorProcess
{
    char pad00[0x430];
    void* unk430;
    char pad438[0x595 - 0x438];
    bool unk595;
};

void AIProcess::SetCommandPackage(TESPackage* apPack)
{
    ActorProcess* process = (ActorProcess*)pHigh;
    if (process == NULL)
        return;

    process->unk430 = apPack;

    process = (ActorProcess*)pHigh;
    if (apPack == NULL)
    {
        if (process != NULL)
            process->unk595 = false;
    }
    else
    {
        if (process != NULL)
            process->unk595 = true;
    }
}
}   // namespace ns_AIProcess_SetCommandPackage

// @f4 0x140e3b0b0  game/ai/AIProcess_High.cpp:5596
namespace ns_AIProcess_QCommandType {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    int QCommandType();
};

int AIProcess::QCommandType() { return pHigh ? *(int*)(pHigh + 0x55c) : 0; }
}   // namespace ns_AIProcess_QCommandType

// @f4 0x140e3b0d0  game/ai/AIProcess_High.cpp:5603
namespace ns_AIProcess_SetCommandType {
// The part's setting at +0x55c.  src: reasoned name
struct HighProcessData {
    char unknown000[0x55c];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_SetCommandType(uint32_t value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetCommandType(uint32_t aeType)
{
    if (pHigh)
        pHigh->setting = aeType;
}
}   // namespace ns_AIProcess_SetCommandType

// @f4 0x140e3b0f0  game/ai/AIProcess_High.cpp:5611
unsigned char AIProcess_IsPackageDone(__int64, __int64, int);

unsigned char AIProcess_QBlockPackageEvalForCompanionCommand(__int64 obj, __int64 value)
{
    __int64 ptr;
    unsigned int value2;
    ptr = *(__int64 *)&((fields::AIProcess *)obj)->pHigh;
    if (ptr != 0) {
        value2 = *(int*)(ptr + 0x55c);
        if ((int)value2 > 0) {
            if ((int)value2 > 9) {
                if (value2 != 10) {
                    if (value2 == 11) goto done;
                    if (value2 != 12) goto done2;
                }
                return AIProcess_IsPackageDone(obj, value, value2) == 0;
            }
            done:
            return 1;
        }
    }
    done2:
    return 0;
}

// @f4 0x140e3b150  game/ai/AIProcess_High.cpp:5646
namespace ns_AIProcess_GetCurrentRetrieveTarget {
// The part's value at +0x560.  src: reasoned name
class TESForm;
struct HighProcessData {
    char unknown000[0x560];
    TESForm* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    TESForm* AIProcess_GetCurrentRetrieveTarget() const;
};

// The part's value, or null when there is no part.
TESForm* AIProcess::AIProcess_GetCurrentRetrieveTarget() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetCurrentRetrieveTarget

// @f4 0x140e3b170  game/ai/AIProcess_High.cpp:5654
struct VObject {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __int64 Unk_33();
};
struct VObject2 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __int64 Unk_33();
};
struct VObject3 {
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void Unk_04();
    virtual void Unk_05();
    virtual void Unk_06();
    virtual void Unk_07();
    virtual void Unk_08();
    virtual void Unk_09();
    virtual void Unk_0A();
    virtual void Unk_0B();
    virtual void Unk_0C();
    virtual void Unk_0D();
    virtual void Unk_0E();
    virtual void Unk_0F();
    virtual void Unk_10();
    virtual void Unk_11();
    virtual void Unk_12();
    virtual void Unk_13();
    virtual void Unk_14();
    virtual void Unk_15();
    virtual void Unk_16();
    virtual void Unk_17();
    virtual void Unk_18();
    virtual void Unk_19();
    virtual void Unk_1A();
    virtual void Unk_1B();
    virtual void Unk_1C();
    virtual void Unk_1D();
    virtual void Unk_1E();
    virtual void Unk_1F();
    virtual void Unk_20();
    virtual void Unk_21();
    virtual void Unk_22();
    virtual void Unk_23();
    virtual void Unk_24();
    virtual void Unk_25();
    virtual void Unk_26();
    virtual void Unk_27();
    virtual void Unk_28();
    virtual void Unk_29();
    virtual void Unk_2A();
    virtual void Unk_2B();
    virtual void Unk_2C();
    virtual void Unk_2D();
    virtual void Unk_2E();
    virtual void Unk_2F();
    virtual void Unk_30();
    virtual void Unk_31();
    virtual void Unk_32();
    virtual __int64 Unk_33();
};

extern unsigned char BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager[];
void ExtraDataList_SetExtraFlag(__int64, int, int);
void BGSDynamicPersistenceManager_PromoteReference(__int64, __int64, __int64);
void BGSDynamicPersistenceManager_DemoteReference(__int64, __int64, __int64, int);

void AIProcess_SetCurrentRetrieveTarget(__int64 obj, __int64 value, __int64 value2)
{
    __int64 ptr2;
    __int64 ptr3;
    __int64 ptr4;
    __int64 ptr5;
    __int64 value3;
    __int64 ptr6;
    __int64 ptr = *(__int64 *)&((fields::AIProcess *)obj)->pHigh;
    if (ptr != 0) {
        ptr2 = *(__int64*)(ptr + 0x560);
        if (ptr2 != 0) {
            ptr3 = ((VObject*)ptr2)->Unk_33();
            if (ptr3 != 0) {
                ExtraDataList_SetExtraFlag(*(__int64*)(ptr3 + 0x100), (unsigned int)(0 + 2), 0);
                BGSDynamicPersistenceManager_DemoteReference(*(__int64*)BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager, ptr3, value2, 0);
            }
        }
        *(__int64*)((char*)*(__int64 *)&((fields::AIProcess *)obj)->pHigh + 0x560) = value;
        ptr4 = *(__int64*)((char*)*(__int64 *)&((fields::AIProcess *)obj)->pHigh + 0x560);
        if (ptr4 != 0) {
            if (((VObject2*)ptr4)->Unk_33() != 0) {
                ptr5 = *(__int64 *)&((fields::AIProcess *)obj)->pHigh;
                value3 = *(__int64*)BSTSingletonExplicit_pInstanceS_BGSDynamicPersistenceManager;
                ptr6 = *(__int64*)(ptr5 + 0x560);
                BGSDynamicPersistenceManager_PromoteReference(value3, ((VObject3*)ptr6)->Unk_33(), value2);
            }
        }
    }
}

// @f4 0x140e3b250  game/ai/AIProcess_High.cpp:5679
namespace ns_AIProcess_SetQueuedDialogueTarget {
// src: RTTI (class key)

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x568];
    BSPointerHandle<Actor> queuedDialogueTarget;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetQueuedDialogueTarget(BSPointerHandle<Actor> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetQueuedDialogueTarget(BSPointerHandle<Actor> ahActor)
{
    if (middleHigh) {
        middleHigh->queuedDialogueTarget = ahActor;
    }
}
}   // namespace ns_AIProcess_SetQueuedDialogueTarget

// @f4 0x140e3b270  game/ai/AIProcess_High.cpp:6494
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset574(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1396]) {
        return true;
    }
    return false;
}

// @f4 0x140e3b290  game/ai/AIProcess_High.cpp:6500
namespace ns_AIProcess_SetTalkingtoPC {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetTalkingtoPC(bool v);
};

void AIProcess::SetTalkingtoPC(bool abTalking) { if (pHigh) pHigh[0x574] = abTalking; }
}   // namespace ns_AIProcess_SetTalkingtoPC

// @f4 0x140e3b2b0  game/ai/AIProcess_High.cpp:6507
namespace ns_AIProcess_SetBreathTimer {
// AIProcess_SetBreathTimer: sets the float at +0x3EC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint32_t fDetectGreetTimer;  // 3E8
    float    value;  // 3EC
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetBreathTimer(float a_value);
};

void AIProcess::AIProcess_SetBreathTimer(float afTimer)
{
    if (pHigh) {
        pHigh->value = afTimer;
    }
}
}   // namespace ns_AIProcess_SetBreathTimer

// @f4 0x140e3b2d0  game/ai/AIProcess_High.cpp:6513
namespace ns_AIProcess_GetBreathTimer {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x3ec.  src: reasoned name
struct HighProcessData {
    char unknown000[0x3ec];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    float AIProcess_GetBreathTimer() const;
};

// The part's value, or the default when there is no part.
float AIProcess::AIProcess_GetBreathTimer() const
{
    return part ? part->value : 20.0f;
}
}   // namespace ns_AIProcess_GetBreathTimer

// @f4 0x140e3b300  game/ai/AIProcess_High.cpp:6519
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset570(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1392]) {
        return true;
    }
    return false;
}

// @f4 0x140e3b320  game/ai/AIProcess_High.cpp:6525
namespace ns_AIProcess_SetGreetingFlag {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetGreetingFlag(bool v);
};

void AIProcess::SetGreetingFlag(bool abFlag) { if (pHigh) pHigh[0x570] = abFlag; }
}   // namespace ns_AIProcess_SetGreetingFlag

// @f4 0x140e3b340  game/ai/AIProcess_High.cpp:6531
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3C8(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[242];
    }
    return 0.0f;
}

// @f4 0x140e3b360  game/ai/AIProcess_High.cpp:6537
namespace ns_AIProcess_SetSoundDelay {
// AIProcess_SetSoundDelay: sets the float at +0x3C8 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    float    value;  // 3C8
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetSoundDelay(float a_value);
};

void AIProcess::AIProcess_SetSoundDelay(float afDelay)
{
    if (pHigh) {
        pHigh->value = afDelay;
    }
}
}   // namespace ns_AIProcess_SetSoundDelay

// @f4 0x140e3b380  game/ai/AIProcess_High.cpp:5290
struct SomeData
{
    char pad00[0x190];
    uint32_t field190;
    uint32_t field194;
    uint32_t field198;
};

struct SomeOwner
{
    char pad00[0x10];
    SomeData* data;
};

void AIProcess_AddDynamicIdleCRCImpl(SomeOwner* owner, uint32_t value)
{
    SomeData* data = owner->data;
    if (data != 0)
    {
        data->field198 = data->field194;
        data = owner->data;
        data->field194 = data->field190;
        owner->data->field190 = value;
    }
}

// @f4 0x140e3b3c0  game/ai/AIProcess_High.cpp:5303
namespace ns_AIProcess_GetPreviousDynamicIdleCRCSImpl {
struct HighProcessData { char unk00[0x190]; unsigned int uiPreviousDynamicIdleCRCs[3]; };
class AIProcess
{
public:
    char unk00[0x10];
    HighProcessData* pHigh;
    void GetPreviousDynamicIdleCRCSImpl(unsigned int* CRCA, unsigned int auiRequestSize) const;
};
// src: PC_PDB_2019 0x140e3b3c0
void AIProcess::GetPreviousDynamicIdleCRCSImpl(unsigned int* CRCA, unsigned int auiRequestSize) const
{
    if (pHigh && CRCA)
    {
        unsigned int n = auiRequestSize < 3 ? auiRequestSize : 3;
        for (unsigned int i = 0; i < n; ++i)
            CRCA[i] = pHigh->uiPreviousDynamicIdleCRCs[i];
    }
}
}   // namespace ns_AIProcess_GetPreviousDynamicIdleCRCSImpl

// @f4 0x140e3b410  game/ai/AIProcess_High.cpp:6698
namespace ns_AIProcess_SetIdleTimer {
// AIProcess_SetIdleTimer: sets the float at +0x3E4 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint32_t fExclusiveTimer;  // 3E0
    float    value;  // 3E4
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* inner;  // 10

    void AIProcess_SetIdleTimer(float a_value);
};

void AIProcess::AIProcess_SetIdleTimer(float aftime)
{
    if (inner) {
        inner->value = aftime;
    }
}
}   // namespace ns_AIProcess_SetIdleTimer

// @f4 0x140e3b720  game/ai/AIProcess_High.cpp:6778
namespace ns_AIProcess_StartCombatFleePackage {
// Engine types reached by this function. Layouts follow the 1.10.155 symbols.
// src: PDB 1.10.155

class Actor;
class TESNPC;
class TESPackage;
class FleePackage;
struct TESObjectCELL;
struct MiddleHighProcessData;
struct HighProcessData;

// A reference handle is a 32-bit index into the reference table.
struct BSPointerHandle
{
	unsigned int uiHandle;
};


// The virtual functions of Actor this code reaches.
struct ActorVtbl
{
	void* pUnk000[140];                                            // 0x000
	NiAVObject* (__fastcall* Get3D)(Actor* apThis);                // 0x460
	void* pUnk468[107];                                            // 0x468
	void (__fastcall* InitiateFlee)(Actor* apThis, Actor* apTarget, bool abCheckLineOfSight, bool abRunOnce, bool abFleeToReference,
		TESObjectCELL* apCell, Actor* apFleeTo, float afRadius, float afDelay);  // 0x7C0
};

class Actor
{
public:
	ActorVtbl* pVtbl;  // 0x000
};

// A package keeps its type byte at 0x24; 22 is the flee package.
class TESPackage
{
public:
	char pad00[0x24];          // 0x000
	unsigned char ucPackType;  // 0x024
};

class AIProcess
{
public:
	MiddleHighProcessData* pMiddleLow;    // 0x000
	MiddleHighProcessData* pMiddleHigh;   // 0x008
	HighProcessData* pHigh;               // 0x010

	void StartCombatFleePackage(Actor* apActor, Actor* apTarget);
};

// Data the unit reads, by address.
extern "C" const float real_bf800000;          // -1.0f
extern "C" const char str_s_s[];         // "%s%s"
extern "C" const char str_AnimFaceArchetypeAfraid[];         // "AnimFaceArchetypeAfraid"
extern "C" unsigned __int64 sexName_1;     // the female entry of the sex-name table

// Functions the unit calls, by address.
TESNPC* Actor_GetActorBase(Actor* apActor);                                          // Actor::GetActorBase
TESPackage* TESNPC_ComputeEnterCombatOverrideInteruptPackage(TESNPC* apActorBase, Actor* apActor);                 // TESNPC::ComputeEnterCombatOverrideInteruptPackage
void AIProcess_InitiateCombatInterruptOverridePackage_MiddleHigh(AIProcess* apThis, Actor* apActor, TESPackage* apPackage,
	Actor* apTarget);                                                           // AIProcess::InitiateCombatInterruptOverridePackage_MiddleHigh
TESPackage* AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(AIProcess* apThis);                                   // AIProcess::GetRunOncePackage
BSPointerHandle* TESObjectREFR_GetHandle(Actor* apReference, BSPointerHandle* pResult);   // TESObjectREFR::GetHandle
void FleePackage_AddAvoidedRef(FleePackage* apPackage, BSPointerHandle* pHandle);           // FleePackage::AddAvoidedRef
unsigned int Actor_GetSex(Actor* apActor);                                     // Actor::GetSex
BSFixedString* BSFixedString_ctor_char(BSFixedString* pString, const char* pText);                  // BSFixedString::BSFixedString
void BSFixedString_dtor(BSFixedString* pString);                                     // BSFixedString::~BSFixedString
const char* BSFixedString_QString(BSFixedString* pString);                              // BSFixedString::QString
bool AIProcess_TransitionToExpression(AIProcess* apThis, Actor* apActor,
	const BSFixedString& arExpression);                                         // AIProcess::TransitionToExpression
int BSsprintf_char_uint64(char* pBuffer, size_t uiSize, const char* pFormat, ...);      // BSsprintf

// AIProcess::StartCombatFleePackage
// src: PC_PDB_2019 0x140e3b720
void AIProcess::StartCombatFleePackage(Actor* apActor, Actor* apTarget)
{
	char buffer[0x100];
	BSFixedString sAfraid;

	if (this->pMiddleHigh == nullptr)
		return;

	TESPackage* pOverridePackage = TESNPC_ComputeEnterCombatOverrideInteruptPackage(Actor_GetActorBase(apActor), apActor);
	if (pOverridePackage != nullptr)
	{
		if (this->pHigh == nullptr || apActor->pVtbl->Get3D(apActor) != nullptr)
			AIProcess_InitiateCombatInterruptOverridePackage_MiddleHigh(this, apActor, pOverridePackage, apTarget);
		return;
	}

	TESPackage* pRunOncePackage = AIProcess_GetRunOncePackage_AIProcess_MiddleHigh_2(this);
	if (pRunOncePackage != nullptr && pRunOncePackage->ucPackType == 22)
	{
		// The handle is written into the storage the face name reuses later.
		FleePackage_AddAvoidedRef((FleePackage*)pRunOncePackage, TESObjectREFR_GetHandle(apTarget, (BSPointerHandle*)&sAfraid));
		return;
	}

	apActor->pVtbl->InitiateFlee(apActor, apTarget, true, true, false, nullptr, nullptr,
		real_bf800000, real_bf800000);

	BSFixedString_ctor_char(&sAfraid, str_AnimFaceArchetypeAfraid);

	if (Actor_GetSex(apActor) == 1)
	{
		BSsprintf_char_uint64(buffer, 0x100, str_s_s, sexName_1,
			BSFixedString_QString(&sAfraid));
		BSFixedString sExpression;
		bool bTransitioned = AIProcess_TransitionToExpression(this, apActor, *BSFixedString_ctor_char(&sExpression, buffer));
		BSFixedString_dtor(&sExpression);
		if (bTransitioned)
			goto finished;
	}
	AIProcess_TransitionToExpression(this, apActor, sAfraid);

finished:
	BSFixedString_dtor(&sAfraid);
}
}   // namespace ns_AIProcess_StartCombatFleePackage

// @f4 0x140e3b8d0  game/ai/AIProcess_High.cpp:6965
extern void* TaskQueueInterface_pInstance;

void TaskQueueInterface_QueueCallForHelp(void*);

void AIProcess_CallforHelp(void*, void*, void* value3)
{
    if (value3 != 0) {
        TaskQueueInterface_QueueCallForHelp(TaskQueueInterface_pInstance);
    }
}

// @f4 0x140e3ba60  game/ai/AIProcess_High.cpp:6994
namespace ns_AIProcess_SetStaggerDirection {
// AIProcess_SetStaggerDirection: sets the float at +0x358 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    float    value;  // 358
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetStaggerDirection(float a_value);
};

void AIProcess::AIProcess_SetStaggerDirection(float afStaggerDirection)
{
    if (pHigh) {
        pHigh->value = afStaggerDirection;
    }
}
}   // namespace ns_AIProcess_SetStaggerDirection

// @f4 0x140e3ba80  game/ai/AIProcess_High.cpp:7000
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset358(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[214];
    }
    return 0.0f;
}

// @f4 0x140e3baa0  game/ai/AIProcess_High.cpp:7006
namespace ns_AIProcess_SetStaggerMagnitude {
// AIProcess_SetStaggerMagnitude: sets the float at +0x35C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint32_t fStaggerDirection;  // 358
    float    value;  // 35C
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetStaggerMagnitude(float a_value);
};

void AIProcess::AIProcess_SetStaggerMagnitude(float afStaggerMagnitude)
{
    if (pHigh) {
        pHigh->value = afStaggerMagnitude;
    }
}
}   // namespace ns_AIProcess_SetStaggerMagnitude

// @f4 0x140e3bac0  game/ai/AIProcess_High.cpp:7012
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset35C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[215];
    }
    return 0.0f;
}

// @f4 0x140e3bae0  game/ai/AIProcess_High.cpp:7021
namespace ns_AIProcess_CalculateMoveMode {
class AIProcess;

class ActorState
{
    friend class AIProcess;
public:
    virtual ~ActorState();

    uint16_t GetMoveModeForMaxSpeed(uint8_t aucMaxSpeed);

    // src: CommonLibF4
    uint32_t : 14;
    uint32_t flyState : 3;
    uint32_t lifeState : 4;
    uint32_t : 8;
    uint32_t forceRun : 1;

    uint32_t GetLifeState() const { return lifeState; }
    uint32_t GetFlyState() const { return flyState; }
    bool GetForceRun() const { return static_cast<bool>(forceRun); }
    uint16_t GetMoveMode() const { return DoGetMoveMode(); }

protected:
    uint16_t DoGetMoveMode() const;
};


class Actor : public TESObjectREFR, public MagicTarget, public ActorState
{
public:
    virtual void V72(); virtual void V73(); virtual void V74(); virtual void V75();
    virtual void V76(); virtual void V77(); virtual void V78(); virtual void V79();
    virtual void V80(); virtual void V81(); virtual void V82(); virtual void V83();
    virtual void V84(); virtual void V85(); virtual void V86(); virtual void V87();
    virtual void V88(); virtual void V89(); virtual void V90(); virtual void V91();
    virtual void V92(); virtual void V93(); virtual void V94(); virtual void V95();
    virtual void V96(); virtual void V97(); virtual void V98(); virtual void V99();
    virtual void V100(); virtual void V101(); virtual void V102(); virtual void V103();
    virtual void V104(); virtual void V105(); virtual void V106(); virtual void V107();
    virtual void V108(); virtual void V109(); virtual void V110(); virtual void V111();
    virtual void V112(); virtual void V113(); virtual void V114(); virtual void V115();
    virtual void V116(); virtual void V117(); virtual void V118(); virtual void V119();
    virtual void V120(); virtual void V121(); virtual void V122(); virtual void V123();
    virtual void V124(); virtual void V125(); virtual void V126(); virtual void V127();
    virtual void V128(); virtual void V129(); virtual void V130(); virtual void V131();
    virtual void V132(); virtual void V133(); virtual void V134(); virtual void V135();
    virtual void V136(); virtual void V137(); virtual void V138(); virtual void V139();
    virtual void V140(); virtual void V141(); virtual void V142(); virtual void V143();
    virtual void V144(); virtual void V145(); virtual void V146(); virtual void V147();
    virtual void V148(); virtual void V149(); virtual void V150(); virtual void V151();
    virtual void V152(); virtual void V153(); virtual void V154(); virtual void V155();
    virtual void V156(); virtual void V157(); virtual void V158(); virtual void V159();
    virtual void V160(); virtual void V161(); virtual void V162(); virtual void V163();
    virtual void V164(); virtual void V165(); virtual void V166(); virtual void V167();
    virtual void V168(); virtual void V169(); virtual void V170(); virtual void V171();
    virtual void V172(); virtual void V173(); virtual void V174(); virtual void V175();
    virtual void V176(); virtual void V177(); virtual void V178(); virtual void V179();
    virtual void V180(); virtual void V181(); virtual void V182(); virtual void V183();
    virtual void V184(); virtual void V185(); virtual void V186(); virtual void V187();
    virtual void V188(); virtual void V189(); virtual void V190(); virtual void V191();
    virtual void V192(); virtual void V193(); virtual void V194(); virtual void V195();
    virtual void V196(); virtual void V197(); virtual void V198(); virtual void V199();
    virtual void V200(); virtual void V201(); virtual void V202(); virtual void V203();
    virtual void V204(); virtual void V205(); virtual void V206(); virtual void V207();
    virtual void V208(); virtual void V209(); virtual void V210(); virtual void V211();
    virtual void V212(); virtual void V213(); virtual void V214(); virtual void V215();
    virtual void V216(); virtual void V217(); virtual void V218(); virtual void V219();
    virtual void V220(); virtual void V221(); virtual void V222(); virtual void V223();
    virtual void V224(); virtual void V225(); virtual void V226(); virtual void V227();
    virtual void V228(); virtual void V229(); virtual void V230(); virtual void V231();
    virtual void V232(); virtual void V233(); virtual void V234(); virtual void V235();
    virtual void V236(); virtual void V237(); virtual void V238(); virtual void V239();
    virtual void V240(); virtual void V241(); virtual void V242(); virtual void V243();
    virtual void V244(); virtual void V245(); virtual void V246(); virtual void V247();
    virtual void V248(); virtual void V249(); virtual void V250(); virtual void V251();
    virtual bool IsInCombat() const;

};

struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;

class ActorPackage
{
public:
    // src: CommonLibF4
    uint64_t pad000[3];
    uint32_t target;
    int currentProcedureIndex;
    float packageStartTime;
    uint32_t modifiedPackageFlag;
    uint16_t modifiedInterruptFlag;
    int8_t actorPackageFlags;
    uint8_t preferredSpeed;

    bool HasMaxSpeed() const { return static_cast<bool>((modifiedPackageFlag >> 13) & 1); }
};

class AIProcess
{
public:
    ActorPackage* GetActorPackageThatIsRunning();
    int CalculateMoveMode(Actor* apActor, float afDistanceSq, float afShortDistSq, float afLongDistSq, bool balarmcombat, bool abpuretravel);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e3bae0
int AIProcess::CalculateMoveMode(Actor* apActor, float afDistanceSq, float afShortDistSq, float afLongDistSq, bool balarmcombat, bool abpuretravel)
{
    int iMoveMode = 0x41;
    if (pHigh)
    {
        iMoveMode = apActor->GetMoveMode();
        ActorPackage* pPkg = GetActorPackageThatIsRunning();
        uint32_t uiLifeState = apActor->GetLifeState();
        if (uiLifeState == 6 || uiLifeState == 3)
            return 0;

        if (apActor->IsInCombat())
            return 0x81;

        if (pPkg && pPkg->HasMaxSpeed())
            return apActor->GetMoveModeForMaxSpeed(pPkg->preferredSpeed);

        if (apActor->GetForceRun())
            return 0x81;

        if (!iMoveMode)
            iMoveMode = 0x41;

        if (balarmcombat)
        {
            iMoveMode = 0x81;
        }
        else if (abpuretravel)
        {
            const ActorState& rState = *apActor;
            uint32_t uiFlyState = rState.GetFlyState();
            if (uiFlyState == 0 || uiFlyState == 5)
                iMoveMode = 0x41;
            else
                iMoveMode |= 0x800;
        }
        else
        {
            if (apActor->GetMoveMode() & 0x80)
                iMoveMode = (afDistanceSq < afShortDistSq) ? 0x41 : 0x81;
            else
                iMoveMode = (afDistanceSq > afLongDistSq) ? 0x81 : 0x41;
        }
    }
    return iMoveMode;
}
}   // namespace ns_AIProcess_CalculateMoveMode

// @f4 0x140e3bf50  game/ai/AIProcess_High.cpp:7136
struct ControlledObjectData
{
    char unk000[0x378];
    float value;
};

struct ControlledObjectOwner
{
    void* vtable;
    void* unk08;
    ControlledObjectData* data;
};

// src: reasoned name (forwards a float to the owned data when present)
void AIProcess_SetEvalTimer(ControlledObjectOwner* owner, float value)
{
    if (owner->data)
        owner->data->value = value;
}

// @f4 0x140e3bfc0  game/ai/AIProcess_High.cpp:7142
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset380(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[224];
    }
    return 0.0f;
}

// @f4 0x140e3bfe0  game/ai/AIProcess_High.cpp:7148
namespace ns_AIProcess_SetProcedureEvalTimer {
// AIProcess_SetProcedureEvalTimer: sets the float at +0x380 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    float    value;  // 380
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetProcedureEvalTimer(float a_value);
};

void AIProcess::AIProcess_SetProcedureEvalTimer(float afTime)
{
    if (pHigh) {
        pHigh->value = afTime;
    }
}
}   // namespace ns_AIProcess_SetProcedureEvalTimer

// @f4 0x140e3c000  game/ai/AIProcess_High.cpp:7167
namespace ns_AIProcess_FinishDying {
// src: PC_PDB_2019 0x140e3c000
class TESForm;
class TESObjectREFR;
class ExtraDataList;
class Actor;
class Calendar;
class bhkWorld;
extern "C" float Calendar_GetHour(void* p);
extern "C" Calendar* BSTSingletonSDMBase_pinstanceS_Calendar;
extern "C" const float real_3a03126f;
class TESObjectREFR { public: virtual NiAVObject* Get3D() const; };
class TESForm { public: void SetHavokDeath(bool b); };
class ExtraDataList { public: void SetRagDollData(TESObjectREFR* p); };
class Calendar { public: float GetTimeScale() const; };
class bhkWorld { public: static bool IsActive(NiAVObject* obj, bool a, bool b); };
class Actor {
public:
    char pad0[0x100];
    ExtraDataList* m_extraData;
    void DoDeathStuff();
};
class HighProcessData;
class AIProcess {
    char pad0[0x10];
    HighProcessData* pHigh;
    char pad1[0x30];
    float fHourLastProcessed;
public:
    void FinishDying(Actor* apActor);
};
void AIProcess::FinishDying(Actor* apActor)
{
    if (pHigh)
    {
        bool active = bhkWorld::IsActive(((TESObjectREFR*)apActor)->TESObjectREFR::Get3D(), true, false);
        if (active)
        {
            float last = fHourLastProcessed;
            float hour = Calendar_GetHour(BSTSingletonSDMBase_pinstanceS_Calendar);
            float elapsed;
            if (!(hour >= last))
                elapsed = last + 23.0f - hour;
            else
                elapsed = hour - last;
            float threshold = BSTSingletonSDMBase_pinstanceS_Calendar->GetTimeScale() * real_3a03126f;
            bool skip = threshold > elapsed;
            bool* pskip = &skip;
            if (*pskip)
                return;
        }
        apActor->DoDeathStuff();
        void** vtable = *(void***)apActor;
        ((void (*)(void*, int))vtable[0x420 / 8])(apActor, 0);
        ((TESForm*)apActor)->SetHavokDeath(true);
        apActor->m_extraData->SetRagDollData((TESObjectREFR*)apActor);
    }
}
}   // namespace ns_AIProcess_FinishDying

// @f4 0x140e3c0d0  game/ai/AIProcess_High.cpp:639
namespace ns_AIProcess_GetWaitingForVoice {
class AIProcess;
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" bool BSSoundHandle_IsReady(void* self);
extern "C" uint8_t BSSoundHandle_NullHandle;

extern "C" bool AIProcess_GetWaitingForVoice(void* self)
{
    uint8_t* obj = reinterpret_cast<uint8_t*>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x10));
    if (obj != nullptr) {
        obj += 0x3CC;
    } else {
        obj = &BSSoundHandle_NullHandle;
    }
    if (BSSoundHandle_IsValid(obj)) {
        if (!BSSoundHandle_IsReady(obj)) {
            return true;
        }
    }
    return false;
}
}   // namespace ns_AIProcess_GetWaitingForVoice

// @f4 0x140e3c120  game/ai/AIProcess_High.cpp:7197
namespace ns_AIProcess_GetWaitingforLipFile {
struct Inner {
    char pad00[0xc];
    uint32_t flags;         // 0x0c
};

struct HighProcessData {
    char pad00[0x4a0];
    Inner* inner; // 0x4a0
};

struct AIProcess {
    char pad00[0x10];
    HighProcessData* pHigh;   // 0x10

    bool AIProcess_GetWaitingforLipFile();
};

bool AIProcess::AIProcess_GetWaitingforLipFile()
{
    if (pHigh) {
        Inner* inner = pHigh->inner;
        if (inner) {
            uint32_t state = inner->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
                return true;
        }
    }
    return false;
}
}   // namespace ns_AIProcess_GetWaitingforLipFile

// @f4 0x140e3c160  game/ai/AIProcess_High.cpp:7203
namespace ns_AIProcess_GetLipQueued {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

namespace BSResource
{
    struct FileID { uint32_t file, ext; };
    struct ID : FileID { uint32_t dir; };
    struct EntryBase
    {
        ID id;
        volatile long control;
        uint32_t State() const { return control & 0x70000000; }
    };
    template <class Traits> class EntryDB;
    template <class Traits, class DB> struct EntryDBTraits { struct CArgs; };
    template <class T, class Args> class Entry : public EntryBase {};
}

namespace LipSynchAnimDB { struct DBTraits; }
class LipSynchAnim;
typedef BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, BSResource::EntryDB<LipSynchAnimDB::DBTraits> > LipTraits;
typedef BSResource::Entry<LipSynchAnim*, LipTraits::CArgs> LipAnimEntry;

struct HighProcessData
{
    const LipAnimEntry* LipAnim() const { return FieldAt<LipAnimEntry*>(this, 0x4a0); }
};

class AIProcess
{
public:
    bool GetWaitingforLipFile() const
    {
        const HighProcessData* high = FieldAt<HighProcessData*>(this, 0x10);
        if (!high || !high->LipAnim())
            return false;
        const uint32_t state = high->LipAnim()->State();
        return state == 0x10000000 || state == 0x20000000;
    }

    bool GetLipFileFailed() const
    {
        const HighProcessData* high = FieldAt<HighProcessData*>(this, 0x10);
        if (!high || !high->LipAnim())
            return false;
        const uint32_t state = high->LipAnim()->State();
        return state == 0x50000000 || state == 0;
    }

    bool GetLipQueued() const;
};

// src: PC_PDB_2019 0x140e3c160
bool AIProcess::GetLipQueued() const
{
    return GetWaitingforLipFile() && !GetLipFileFailed();
}
}   // namespace ns_AIProcess_GetLipQueued

// @f4 0x140e3c1c0  game/ai/AIProcess_High.cpp:7209
// The wrapper reached through the owner: the pointer at +0x4a0.  src: reasoned name
struct KindHolder {
    char pad00[0x0c];
    uint32_t m_uiKind;   // +0x0c
};

// The object reached first; it holds the kind holder.  src: reasoned name
struct KindSource {
    char pad00[0x4a0];
    KindHolder* m_pHolder;   // +0x4a0
};

// The queried object: the source at +0x10.  src: reasoned name
struct KindOwner {
    char pad00[0x10];
    KindSource* m_pSource;   // +0x10
};

// Reports whether the owner's kind field is one of the two accepted values.
// src: reasoned name
bool AIProcess_GetLipFileFailed(KindOwner* pOwner)
{
    if (pOwner->m_pSource && pOwner->m_pSource->m_pHolder)
    {
        uint32_t uiKind = pOwner->m_pSource->m_pHolder->m_uiKind;
        if ((uiKind & 0x70000000) == 0x50000000 ||
            (uiKind & 0x70000000) == 0)
            return true;
    }
    return false;
}

// @f4 0x140e3c200  game/ai/AIProcess_High.cpp:7215
namespace ns_AIProcess_GetLipAnim {
// A form whose type sits in bits 28-30 of its flags.
struct Form
{
    uint8_t  unk00[0xc];
    volatile uint32_t flags; // 0x0c
    uint8_t  unk10[0x10];
    void*    data;  // 0x20
};

struct Actor
{
    uint8_t         unk000[0x4a0];
    Form* form; // 0x4a0

    // The form when it is of type 3 or 4.
    Form* GetTypedForm() const
    {
        if (form)
        {
            uint32_t type = form->flags & 0x70000000;
            if (type == 0x30000000 || type == 0x40000000)
            {
                return form;
            }
        }
        return NULL;
    }
};

struct AIProcess
{
    void* AIProcess_GetLipAnim() const;

    uint8_t          unk00[0x10];
    Actor* actor; // 0x10
};

void* AIProcess::AIProcess_GetLipAnim() const
{
    if (actor)
    {
        Form* form = actor->GetTypedForm();
        if (form)
        {
            return form->data;
        }
    }
    return NULL;
}
}   // namespace ns_AIProcess_GetLipAnim

// @f4 0x140e3c250  game/ai/AIProcess_High.cpp:7221
namespace ns_AIProcess_GetLipAnimHandle {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member hNullLipHandleC;

// The part's member at +0x4a0.  src: reasoned name
struct HighProcessData {
    char unknown000[0x4a0];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    Member* AIProcess_GetLipAnimHandle() const;
};

// The part's member, or the default when there is no part.
Member* AIProcess::AIProcess_GetLipAnimHandle() const
{
    return part ? &part->member : &hNullLipHandleC;
}
}   // namespace ns_AIProcess_GetLipAnimHandle

// @f4 0x140e3c270  game/ai/AIProcess_High.cpp:7228
extern "C" void BSResource_RHandleType_operator_assign_TESObjectREFR(void* self);

extern "C" void AIProcess_SetLipAnim(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    void* obj = *reinterpret_cast<void**>(p + 0x10);
    if (obj != nullptr) {
        BSResource_RHandleType_operator_assign_TESObjectREFR(reinterpret_cast<uint8_t*>(obj) + 0x4A0);
        uint8_t* q = *reinterpret_cast<uint8_t**>(p + 0x10);
        *reinterpret_cast<uint32_t*>(q + 0x4A8) = 0;
    }
}

// @f4 0x140e3c2b0  game/ai/AIProcess_High.cpp:7239
namespace ns_AIProcess_ClearLipAnim {
class Actor;
class BSFaceGenNiNode;
class LipSynchAnim;
struct MiddleLowProcessData;
struct MiddleHighProcessData;

namespace LipSynchAnimDB
{
    struct DBTraits;
}

namespace BSResource
{
    struct EntryBase;

    template <class Traits>
    class EntryDB;

    template <class Traits, class DB>
    struct EntryDBTraits
    {
        struct CArgs;
    };

    template <class Resource, class Args>
    class Entry;

    // src: PC_PDB_2019 0x140011ed0
    template <class T>
    class EntryQueue
    {
    public:
        void Push(T* entry);

    private:
        std::aligned_storage<24, 8>::type queueState;
    };

    // src: PC_PDB_2019 0x1400dabd0
    template <class T, unsigned int BucketCount>
    struct EntryBucketQueue
    {
        EntryQueue<T> buckets[BucketCount];
        unsigned int currentBucket;
    };

    // src: PC_PDB_2019 0x1401d9120
    template <class T, class DB>
    class RHandleType
    {
    public:
        RHandleType() : entry(nullptr) {}

        RHandleType& operator=(T* entry);
        operator bool() const { return entry != nullptr; }
        T* GetEntry() const { return entry; }

    private:
        T* entry;
    };

    // src: PC_PDB_2019 0x141b6e100
    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* entry);
    };
}

// src: PC_PDB_2019 0x140011ed0
typedef BSResource::EntryDB<LipSynchAnimDB::DBTraits> LipAnimDB;
typedef BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits, LipAnimDB> LipAnimDBTraits;
typedef BSResource::Entry<LipSynchAnim*, LipAnimDBTraits::CArgs> LipAnimEntry;
typedef BSResource::RHandleType<LipAnimEntry, LipAnimDB> LipAnimHandle;
typedef BSResource::EntryBucketQueue<LipAnimEntry, 2> LipAnimReleaseQueue;

// src: PC_PDB_2019 0x1401d8790
struct LipAnimDatabaseLayout
{
    std::aligned_storage<0x2700, 8>::type entryDBState;
    LipAnimReleaseQueue releaseQueue;
};

extern LipAnimDatabaseLayout* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;

// src: PC_PDB_2019 0x1409c45e0
class BSSoundHandle
{
public:
    BSSoundHandle() : soundID(0xffffffff), assumeSuccess(false), state(0) {}

private:
    unsigned int soundID;
    bool assumeSuccess;
    unsigned char state;
};

namespace NonMorphFaceManagement
{
    // src: PC_PDB_2019 0x1409c45e0
    struct InstanceData
    {
        void* activeInstance; // src: reasoned name for the active face instance.
    };

    void SpeakSound(InstanceData& data, const LipAnimHandle& handle, BSSoundHandle sound);
}

// src: PC_PDB_2019 0x140e690c0
struct HighProcessData
{
    NonMorphFaceManagement::InstanceData faceInstance;
    std::aligned_storage<0x498, 8>::type processState;
    LipAnimHandle lipAnim;
};

// src: PC_PDB_2019 0x140668e70
class BSFaceGenAnimationData
{
public:
    void SetLipSynchAnimResource(LipAnimHandle& handle);
};

// src: reasoned dispatch layout for the face node accessor.
struct ActorFaceDispatch
{
    std::aligned_storage<0x460, 8>::type earlierMethods;
    BSFaceGenNiNode* (*GetFaceNodeSkinned)(Actor* actor); // src: PC_PDB_2019 0x140da21d0
};

// src: PC_PDB_2019 0x140e3c2b0
class Actor
{
public:
    const ActorFaceDispatch* faceDispatch;
};

// src: PC_PDB_2019 0x140e3c2b0
class AIProcess
{
public:
    void ClearLipAnim(Actor* apActor);
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& actor); // src: PC_PDB_2019 0x140e703c0

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e3c2b0
void AIProcess::ClearLipAnim(Actor* apActor)
{
    if (!pHigh)
        return;

    if (pHigh->lipAnim && pHigh->faceInstance.activeInstance)
    {
        LipAnimHandle&& emptyHandle = LipAnimHandle();
        NonMorphFaceManagement::SpeakSound(pHigh->faceInstance, emptyHandle, BSSoundHandle());
        if (LipAnimEntry* entry = emptyHandle.GetEntry())
        {
            LipAnimDatabaseLayout* database = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
            if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(entry)))
            {
                LipAnimReleaseQueue& releaseQueue = database->releaseQueue;
                const unsigned int nextBucket = releaseQueue.currentBucket + 1;
                const unsigned int completedBuckets = nextBucket & ~1u;
                releaseQueue.buckets[nextBucket ^ completedBuckets].Push(entry);
            }
        }
    }

    pHigh->lipAnim = nullptr;

    if (apActor && apActor->faceDispatch->GetFaceNodeSkinned(apActor))
    {
        BSFaceGenAnimationData* faceData = GetFaceAnimationData(*apActor);
        if (faceData)
        {
            LipAnimHandle hanim;
            faceData->SetLipSynchAnimResource(hanim);
            if (LipAnimEntry* entry = hanim.GetEntry())
            {
                LipAnimDatabaseLayout* database = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(reinterpret_cast<BSResource::EntryBase*>(entry)))
                {
                    LipAnimReleaseQueue& releaseQueue = database->releaseQueue;
                    const unsigned int nextBucket = releaseQueue.currentBucket + 1;
                    const unsigned int completedBuckets = nextBucket & ~1u;
                    releaseQueue.buckets[nextBucket ^ completedBuckets].Push(entry);
                }
            }
        }
    }
}
}   // namespace ns_AIProcess_ClearLipAnim

// @f4 0x140e3c400  game/ai/AIProcess_High.cpp:7277
namespace ns_AIProcess_SetPlantedExplosive {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetPlantedExplosive(bool v);
};

void AIProcess::SetPlantedExplosive(bool abFlag) { if (pHigh) pHigh[0x57e] = abFlag; }
}   // namespace ns_AIProcess_SetPlantedExplosive

// @f4 0x140e3c420  game/ai/AIProcess_High.cpp:7283
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57E(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1406]) {
        return true;
    }
    return false;
}

// @f4 0x140e3c440  game/ai/AIProcess_High.cpp:11238
namespace ns_AIProcess_QAggroRadiusStarted {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x592.  src: reasoned name
struct HighProcessData {
    char unknown000[0x592];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    bool AIProcess_QAggroRadiusStarted() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_QAggroRadiusStarted() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_QAggroRadiusStarted

// @f4 0x140e3c460  game/ai/AIProcess_High.cpp:11247
namespace ns_AIProcess_SetAggroRadiusStarted {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetAggroRadiusStarted(bool v);
};

void AIProcess::SetAggroRadiusStarted(bool abFlag) { if (pHigh) pHigh[0x592] = abFlag; }
}   // namespace ns_AIProcess_SetAggroRadiusStarted

// @f4 0x140e3c480  game/ai/AIProcess_High.cpp:7322
namespace ns_AIProcess_GetSoundOutPutModel {
// The part's value at +0x338.  src: reasoned name
class BGSSoundOutput;
struct HighProcessData {
    char unknown000[0x338];
    BGSSoundOutput* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    BGSSoundOutput* AIProcess_GetSoundOutPutModel() const;
};

// The part's value, or null when there is no part.
BGSSoundOutput* AIProcess::AIProcess_GetSoundOutPutModel() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetSoundOutPutModel

// @f4 0x140e3c4a0  game/ai/AIProcess_High.cpp:7314
namespace ns_AIProcess_SetSoundOutPutModel {
// The part's setting at +0x338.  src: reasoned name
class BGSSoundOutput;
struct HighProcessData {
    char unknown000[0x338];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_SetSoundOutPutModel(BGSSoundOutput* value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetSoundOutPutModel(BGSSoundOutput* apModel)
{
    if (pHigh)
        pHigh->setting = apModel;
}
}   // namespace ns_AIProcess_SetSoundOutPutModel

// @f4 0x140e3c4c0  game/ai/AIProcess_High.cpp:7289
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57D(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1405]) {
        return true;
    }
    return false;
}

// @f4 0x140e3c4e0  game/ai/AIProcess_High.cpp:7295
namespace ns_AIProcess_SetDualCasting {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetDualCasting(bool v);
};

void AIProcess::SetDualCasting(bool abVal) { if (pHigh) pHigh[0x57d] = abVal; }
}   // namespace ns_AIProcess_SetDualCasting

// @f4 0x140e3c500  game/ai/AIProcess_High.cpp:7303
namespace ns_AIProcess_GetLocationOffsetByWaterLevel {
extern "C" void Actor_OffsetLocationByWaterLevel(void* self, void* other);

struct AIProcess {
    uint8_t unk00[0x10];
    uint8_t* pHigh;
};

extern "C" void* AIProcess_GetLocationOffsetByWaterLevel(AIProcess* self, void* arActor)
{
    uint8_t* p = self->pHigh;
    if (p != nullptr) {
        Actor_OffsetLocationByWaterLevel(arActor, p + 0x328);
        return self->pHigh + 0x328;
    }
    return static_cast<uint8_t*>(arActor) + 0xD0;
}
}   // namespace ns_AIProcess_GetLocationOffsetByWaterLevel

// @f4 0x140e3c550  game/ai/AIProcess_High.cpp:8779
namespace ns_AIProcess_SetLookAt {
class Actor;
extern "C" bool PendingHeadTrackQueue_CheckPendingAndUpdateTarget(void* self, void* arg);
extern "C" void PendingHeadTrackQueue_DoLookAt(void* self, void* a, void* b);

struct AIProcess {
    uint8_t unk00[8];
    uint8_t* pMiddleHigh;
};

struct Cls_target {
    uint8_t unk00[0x4aa];
    uint8_t flag4aa;
};

extern "C" void AIProcess_SetLookAt(AIProcess* self, Actor* apActor, void* arTarget)
{
    uint8_t* p = self->pMiddleHigh;
    if (p != nullptr) {
        if (!PendingHeadTrackQueue_CheckPendingAndUpdateTarget(p, arTarget)) {
            reinterpret_cast<Cls_target*>(self->pMiddleHigh)->flag4aa = 1;
            PendingHeadTrackQueue_DoLookAt(self->pMiddleHigh, apActor, arTarget);
        }
    }
}
}   // namespace ns_AIProcess_SetLookAt

// @f4 0x140e3c5b0  game/ai/AIProcess_High.cpp:8791
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4AA(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1194]) {
        return true;
    }
    return false;
}

// @f4 0x140e3c5d0  game/ai/AIProcess_High.cpp:8800
namespace ns_AIProcess_GetLookAtLocation {
// src: reasoned name
struct NiPoint3 {
    char unknown000[1];
};
extern NiPoint3 NiPoint3_ZERO;

// The part's member at +0x408.  src: reasoned name
struct MiddleHighProcessData {
    char unknown000[0x408];
    NiPoint3 member;
};

// An object with an optional part at +0x8.  src: reasoned name
struct AIProcess {
    char unknown000[0x8];
    MiddleHighProcessData* part;

    NiPoint3* AIProcess_GetLookAtLocation() const;
};

// The part's member, or the default when there is no part.
NiPoint3* AIProcess::AIProcess_GetLookAtLocation() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace ns_AIProcess_GetLookAtLocation

// @f4 0x140e3c5f0  game/ai/AIProcess_High.cpp:8806
namespace ns_AIProcess_DisableLookAt {
struct MiddleHighProcessData;
struct Actor;

// Actor's virtual table: only the slot this unit calls is named.  src: PDB 1.10.155
struct ActorVirtualTable
{
    unsigned char unknown[0x7F0];
    bool (*IsInCombat)(Actor *arActor);
};

struct Actor
{
    ActorVirtualTable *vtable;
};

// Middle-high process flags touched here.  src: PDB 1.10.155
struct __declspec(align(8)) MiddleHighProcessData
{
    unsigned char unknown[0x4AA];
    bool bLookAt;
    bool bEating;
    bool bCalcLight;
    bool bPreventCombat;
    bool bDyingFromBleedout;
    bool bFleeing;
    bool bInstantGetOut;
    bool bHostileGuard;
    bool bStopIdleFailed;
    bool bKillQueued;
    bool bRagdollInstant;
    bool bScriptDeferredKill;
    bool bFurnitureEntryLeftFootFirst;
    bool bFurnitureAnimationPlayed;
    bool bQueuedInstantInteractionAnimation;
    bool bQueuedModifyInitialAnimationPose;
    bool bAvoidPlayer;
    bool bUsingPathingFaceTargetWhileTrackingOutOfRange;
};

class MiddleLowProcessData;
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData *pMiddleHigh;

    void DisableLookAt(Actor& arActor);  // src: PDB 1.10.155
};

void PendingHeadTrackQueue_RemovePending(MiddleHighProcessData *apData);
void Actor_ClearLookAtTarget(Actor *arActor);

// AIProcess::DisableLookAt  src: PDB 1.10.155
void AIProcess::DisableLookAt(Actor& arActor)
{
    if (pMiddleHigh != nullptr)
    {
        pMiddleHigh->bLookAt = false;
        PendingHeadTrackQueue_RemovePending(pMiddleHigh);
        if (pMiddleHigh != nullptr)
        {
            if (pMiddleHigh->bUsingPathingFaceTargetWhileTrackingOutOfRange &&
                !arActor.vtable->IsInCombat(&arActor))
            {
                Actor_ClearLookAtTarget(&arActor);
            }
            pMiddleHigh->bUsingPathingFaceTargetWhileTrackingOutOfRange = false;
        }
    }
}
}   // namespace ns_AIProcess_DisableLookAt

// @f4 0x140e3c660  game/ai/AIProcess_High.cpp:8817
namespace ns_AIProcess_SetHeadTrackPathingFaceTarget {
uint64_t Actor_SetLookAtTarget_NiPoint3(uint64_t, uint64_t, float, float, float);

extern float real_3f800000;
extern float real_00800000;

uint64_t AIProcess_SetHeadTrackPathingFaceTarget(uint64_t self, uint64_t arActor, uint64_t arTarget)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value1 == 0) {
        return arActor;
    }
    const float value2 = real_3f800000;
    const float value3 = real_00800000;
    Actor_SetLookAtTarget_NiPoint3(arActor, arTarget, value3, value2, value2);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint8_t*>(value5 + 0x4bb) = 1;
    return value5;
}
}   // namespace ns_AIProcess_SetHeadTrackPathingFaceTarget

// @f4 0x140e3c6b0  game/ai/AIProcess_High.cpp:8826
namespace ns_AIProcess_ClearHeadTrackFaceTarget {
extern "C" void Actor_ClearLookAtTarget(void* self);

struct AIProcess {
    uint8_t unk00[8];
    uint8_t* pMiddleHigh;
};

struct Actor {
    void** vtable;
};

extern "C" void AIProcess_ClearHeadTrackFaceTarget(AIProcess* self, Actor& arActor)
{
    uint8_t* p = self->pMiddleHigh;
    if (p != nullptr) {
        if (p[0x4bb] != 0) {
            void** vtbl = arActor.vtable;
            typedef bool (*Fn)(void*);
            bool r = reinterpret_cast<Fn>(vtbl[0x7f0 / 8])(&arActor);
            if (!r) {
                Actor_ClearLookAtTarget(&arActor);
            }
        }
        self->pMiddleHigh[0x4bb] = 0;
    }
}
}   // namespace ns_AIProcess_ClearHeadTrackFaceTarget

// @f4 0x140e3c710  game/ai/AIProcess_High.cpp:8836
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt8Offset4BB(const uint8_t* const* fields) {
    const uint8_t* values = fields[1];
    if (values && values[1211]) {
        return true;
    }
    return false;
}

// @f4 0x140e3c730  game/ai/AIProcess_High.cpp:7330
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset56F(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1391]) {
        return true;
    }
    return false;
}

// @f4 0x140e3c750  game/ai/AIProcess_High.cpp:7336
namespace ns_AIProcess_SetAutomaticFireAtLeastOnce {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetAutomaticFireAtLeastOnce(bool v);
};

void AIProcess::SetAutomaticFireAtLeastOnce(bool abVal) { if (pHigh) pHigh[0x56f] = abVal; }
}   // namespace ns_AIProcess_SetAutomaticFireAtLeastOnce

// @f4 0x140e3c770  game/ai/AIProcess_High.cpp:7344
namespace ns_AIProcess_CanForceGreet {
// AIProcess::CanForceGreet // src: PDB 1.10.155

struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct TESObjectCELL;
struct TESBoundObject;
struct AIProcess;
struct Actor;

enum SIT_SLEEP_STATE // src: PDB 1.10.155
{
    SIT_SLEEP_NORMAL = 0,
    SIT_SLEEP_IS_SITTING = 3,
    SIT_SLEEP_IS_SLEEPING = 7
};

struct VATS // src: PDB 1.10.155
{
    char m_pad0[0x40];
    int eMode; // 0x40 // src: PDB 1.10.155
};

struct TESPackage // src: PDB 1.10.155
{
    char m_pad0[0x24];
    struct
    {
        unsigned char cPackType; // 0x24 // src: PDB 1.10.155
    } PackData;
};

struct BSHandleRefObject // src: PDB 1.10.155
{
    virtual void slot0();
    virtual void DeleteThis(); // src: PDB 1.10.155
    unsigned int m_uiRefCount; // src: PDB 1.10.155
};

struct OBJ_REFR // src: PDB 1.10.155
{
    NiPoint3 angle;
    float m_padAngle;
    NiPoint3 location;
    float m_padLoc;
    TESBoundObject* pObjectReference;
};

struct TESObjectREFR // src: PDB 1.10.155
{
    char m_pad0[0x20];
    BSHandleRefObject BSHandleRefObject; // 0x20
    char m_pad1[0x90];
    OBJ_REFR data; // 0xC0
};

struct ActorState // src: PDB 1.10.155
{
    virtual void unk00();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual void DoGetMovementSpeed();
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void DoGetRotationSpeed();
    virtual void DoGetMovementRotation();
    virtual void DoGetCurrentMaxSpeeds();
    virtual void DoGetMovementRadius();
    virtual void DoGetMovementWidth();
    virtual void DoGetMovementLength();
    virtual void DoGetMovementHeight();
    virtual void DoGetMovementPitch();
    virtual void DoGetLookingHeight();
    virtual void DoGetPathingRadius();
    virtual void DoMakeDefaultMovementParameters();
    virtual void DoGetDefaultMovementParameters();
    virtual void DoGetFlightAngleGain();
    virtual void DoGetCharacterState();
    virtual void DoGetUseVelocityObstacles();
    virtual void DoGetCollisionFilter();
    virtual void DoCanRotate();
    virtual void DoUpdatePathingRequest();
    virtual void DoGetFaceTargetSource();
    virtual void DoGetFaceTargetAllowRoll();
    virtual void DoShouldDecelerateToStop();
    virtual void DoGetMaxAngles();
    virtual void DoGetLookingLocation();
    virtual void DoGetSprinting();
    virtual void DoIsHovering();
    virtual void SetWeaponMagicDrawn();
    virtual void SetWeaponState();
    virtual void DoSetSitSleepState();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const; // 0x24 (offset 0x120)
};

struct Actor // src: PDB 1.10.155
{
    char m_pad0[0xB8];
    TESObjectCELL* pParentCell; // 0xB8
    OBJ_REFR data;              // 0xC0 -> location at 0xD0
    char m_pad1[0x40];          // 0x128
    ActorState ActorState;      // 0x128
    char m_pad2[0x1D0];         // 0x300
    AIProcess* pCurrentProcess; // 0x300
};

struct BSPointerHandle // src: PDB 1.10.155
{
    unsigned int m_handle;
};

template <typename T>
struct BSPointerHandleSmartPointer // src: PDB 1.10.155
{
    T* m_pObject;
};

struct AIProcess // src: PDB 1.10.155
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh; // 0x10

    bool CanForceGreet(Actor* apActor); // src: PDB 1.10.155 - AIProcess::CanForceGreet
};

extern const float real_3f600000;
extern VATS* BSTSingletonSDMBase_pinstanceS_VATS;
extern Actor* pPlayer_2;

bool Actor_Request360LOS(Actor* apActor, Actor* apTarget, int aPriority);
TESPackage* Actor_GetCurrentPackage(Actor* apActor);
float Actor_IsPointDeepUnderWater(Actor* apActor, const NiPoint3* apLocation, TESObjectCELL* apCell, void* apReserved);
const BSPointerHandle* AIProcess_GetCurrentFurniture(AIProcess* apProcess, BSPointerHandle* apHandle);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const BSPointerHandle* apHandle, BSPointerHandleSmartPointer<TESObjectREFR>* apSmartPtr);
bool TESFurniture_IsWorkbench(TESBoundObject* apBoundObject, TESObjectREFR* apRefr);

bool AIProcess::CanForceGreet(Actor* apActor)
{
    if (this->pHigh)
    {
        if (BSTSingletonSDMBase_pinstanceS_VATS->eMode != 0)
            return false;
    }
    else
    {
        return false;
    }

    if (!Actor_Request360LOS(apActor, pPlayer_2, DETECTION_PRIORITY_NORMAL))
        return false;

    SIT_SLEEP_STATE v4 = pPlayer_2->ActorState.DoGetSitSleepState();
    if (Actor_GetCurrentPackage(pPlayer_2) != nullptr && Actor_GetCurrentPackage(pPlayer_2)->PackData.cPackType == 6)
        return false;

    if (v4 != SIT_SLEEP_NORMAL && v4 != SIT_SLEEP_IS_SITTING)
        return false;

    if (Actor_IsPointDeepUnderWater(pPlayer_2, &pPlayer_2->data.location, pPlayer_2->pParentCell, nullptr) >= real_3f600000)
        return false;

    SIT_SLEEP_STATE v5 = apActor->ActorState.DoGetSitSleepState();
    switch (v5)
    {
    case SIT_SLEEP_NORMAL:
    case SIT_SLEEP_IS_SITTING:
    case SIT_SLEEP_IS_SLEEPING:
        break;
    default:
        return false;
    }

    AIProcess* pCurrentProcess = pPlayer_2->pCurrentProcess;
    if (pCurrentProcess != nullptr)
    {
        BSPointerHandle handle;
        const BSPointerHandle* pHandle = AIProcess_GetCurrentFurniture(pCurrentProcess, &handle);
        BSPointerHandleSmartPointer<TESObjectREFR> spfurn;
        spfurn.m_pObject = nullptr;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(pHandle, &spfurn);
        TESObjectREFR* m_pObject = spfurn.m_pObject;
        if (m_pObject != nullptr)
        {
            if (TESFurniture_IsWorkbench(m_pObject->data.pObjectReference, m_pObject))
            {
                BSHandleRefObject* refObj = &m_pObject->BSHandleRefObject;
                if ((_InterlockedDecrement(reinterpret_cast<long*>(&refObj->m_uiRefCount)) & 0x3FF) == 0)
                    refObj->DeleteThis();
                return false;
            }
            BSHandleRefObject* refObj = &m_pObject->BSHandleRefObject;
            if ((_InterlockedDecrement(reinterpret_cast<long*>(&refObj->m_uiRefCount)) & 0x3FF) == 0)
                refObj->DeleteThis();
        }
    }

    return true;
}
}   // namespace ns_AIProcess_CanForceGreet

// @f4 0x140e3c8f0  game/ai/AIProcess_High.cpp:17474
namespace ns_AIProcess_GetTracerCounter {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x55a.  src: reasoned name
struct HighProcessData {
    char unknown000[0x55a];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    bool AIProcess_GetTracerCounter() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_GetTracerCounter() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_GetTracerCounter

// @f4 0x140e3c910  game/ai/AIProcess_High.cpp:17480
namespace ns_AIProcess_SetTracerCounter {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetTracerCounter(unsigned char v);
};

void AIProcess::SetTracerCounter(unsigned char aucCounter) { if (pHigh) pHigh[0x55a] = aucCounter; }
}   // namespace ns_AIProcess_SetTracerCounter

// @f4 0x140e3c930  game/ai/AIProcess_High.cpp:7397
namespace ns_AIProcess_SaveWeaponLastPos {
struct AIProcess {
    uint8_t unk00[0x10];
    uint8_t* pHigh;
};

struct NiPoint3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

extern "C" void AIProcess_SaveWeaponLastPos(AIProcess* self, uint32_t aEquipIndex, const NiPoint3& aPos)
{
    uint8_t* p = self->pHigh;
    if (p == nullptr) {
        return;
    }
    uint32_t x = aPos.x;
    if (aEquipIndex != 0) {
        *reinterpret_cast<uint32_t*>(p + 0x3ac) = x;
        *reinterpret_cast<uint32_t*>(p + 0x3b0) = aPos.y;
        *reinterpret_cast<uint32_t*>(p + 0x3b4) = aPos.z;
    } else {
        *reinterpret_cast<uint32_t*>(p + 0x3b8) = x;
        *reinterpret_cast<uint32_t*>(p + 0x3bc) = aPos.y;
        *reinterpret_cast<uint32_t*>(p + 0x3c0) = aPos.z;
    }
}
}   // namespace ns_AIProcess_SaveWeaponLastPos

// @f4 0x140e3c990  game/ai/AIProcess_High.cpp:7411
namespace ns_AIProcess_GetWeaponLastPos {
extern unsigned char NiPoint3_ZERO[];

uint64_t AIProcess_GetWeaponLastPos(uint64_t self, uint64_t aEquipIndex)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value1 == 0)) {
        if (!(static_cast<uint32_t>(aEquipIndex) == 0)) {
            return (value1 + 0x3ac);
        }
        return (value1 + 0x3b8);
    }
    return reinterpret_cast<uintptr_t>(NiPoint3_ZERO);
}
}   // namespace ns_AIProcess_GetWeaponLastPos

// @f4 0x140e3caf0  game/ai/AIProcess_High.cpp:7779
namespace ns_AIProcess_SetLastGreeted {
// src: RTTI (class key)

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x3C4];
    BSPointerHandle<TESObjectREFR> lastGreeted;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetLastGreeted(BSPointerHandle<TESObjectREFR> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetLastGreeted(BSPointerHandle<TESObjectREFR> ahRef)
{
    if (middleHigh) {
        middleHigh->lastGreeted = ahRef;
    }
}
}   // namespace ns_AIProcess_SetLastGreeted

// @f4 0x140e3cb10  game/ai/AIProcess_High.cpp:7785
namespace ns_AIProcess_GetSoundHandle {
struct BSSoundHandle
{
    uint8_t data[8];
};

struct HighProcessData
{
    uint8_t             unk00[0x3cc];
    BSSoundHandle entries[1]; // 0x3cc
};

extern BSSoundHandle BSSoundHandle_NullHandle;

// Reasoned: the indexed entry of the data (0x10), or the shared default.
struct AIProcess
{
    BSSoundHandle* AIProcess_GetSoundHandle(int32_t index) const;

    uint8_t             unk00[0x10];
    HighProcessData* data; // 0x10
};

BSSoundHandle* AIProcess::AIProcess_GetSoundHandle(int32_t aeType) const
{
    if (data)
        return &data->entries[aeType];
    return &BSSoundHandle_NullHandle;
}
}   // namespace ns_AIProcess_GetSoundHandle

// @f4 0x140e3cb40  game/ai/AIProcess_High.cpp:7791
extern "C" {
    void AIProcess_SetSoundHandle(void* rcx_ptr, int32_t edx_val, void* r8_ptr);
}

struct AIProcess_SetSoundHandle_RCX
{
    uint8_t unk00[0x10];
    void* r9_ptr;
};

extern "C" void AIProcess_SetSoundHandle(void* rcx_ptr, int32_t edx_val, void* r8_ptr)
{
    AIProcess_SetSoundHandle_RCX* self = (AIProcess_SetSoundHandle_RCX*)rcx_ptr;
    void* r9_val = self->r9_ptr;
    if (r9_val != nullptr)
    {
        uint64_t rax_val = *(uint64_t*)r8_ptr;
        int64_t offset = (int64_t)edx_val * 8 + 0x3cc;
        uint64_t* target = (uint64_t*)((uint8_t*)r9_val + offset);
        target[0] = rax_val;
    }
}

// @f4 0x140e3cb60  game/ai/AIProcess_High.cpp:7798
namespace ns_AIProcess_StopSoundHandle {
struct AIProcess;
struct HighProcessData;

struct AIProcess
{
    uint8_t pad0[0x10];
    HighProcessData* pHigh; // +0x10
    void StopSoundHandle(int apArg2);
};

struct HighProcessData
{
    uint8_t pad0[0x3cc];
    unsigned char m3cc; // +0x3cc
};

extern void* BSSoundHandle_NullHandle;
void BSSoundHandle_Stop(void*);
unsigned char BSSoundHandle_IsPlaying(void*);
unsigned char BSSoundHandle_IsValid(void*, int);
void BSSoundHandle_Release(void*, unsigned char);

void AIProcess::StopSoundHandle(int aeType)
{
    if (pHigh != 0)
    {
        if ((BSSoundHandle_IsValid((uint8_t*)&pHigh->m3cc + ((__int64)aeType * 8), aeType)) != 0)
        {
            if ((BSSoundHandle_IsPlaying((uint8_t*)&pHigh->m3cc + ((__int64)aeType * 8))) != 0)
            {
                BSSoundHandle_Stop((uint8_t*)&pHigh->m3cc + ((__int64)aeType * 8));
            }
            BSSoundHandle_Release((uint8_t*)&pHigh->m3cc + ((__int64)aeType * 8), 1);
            (*(void**)((uint8_t*)pHigh + ((__int64)aeType * 8) + 0x3cc)) = BSSoundHandle_NullHandle;
        }
    }
}
}   // namespace ns_AIProcess_StopSoundHandle

// @f4 0x140e3cc00  game/ai/AIProcess_High.cpp:7815
namespace ns_AIProcess_StartTorchSound {
class Actor;
extern "C" bool BSSoundHandle_IsValid(void* self);
extern "C" void AIProcess_ForEachEquippedItem_lambda_c5a9f73b(void* self, uint8_t flag, void* args);

class HighProcessData;
struct AIProcess {
    uint8_t unk00[0x10];
    HighProcessData* pHigh;
};

extern "C" void AIProcess_StartTorchSound(AIProcess* self, Actor* apActor)
{
    void* p = self->pHigh;
    if (p != nullptr) {
        if (!BSSoundHandle_IsValid(static_cast<uint8_t*>(p) + 0x3D4)) {
            struct {
                void* a;
                void* b;
            } args;
            args.a = self;
            args.b = &apActor;
            AIProcess_ForEachEquippedItem_lambda_c5a9f73b(self, 0x22, &args);
        }
    }
}
}   // namespace ns_AIProcess_StartTorchSound

// @f4 0x140e3cc50  game/ai/AIProcess_High.cpp:7839
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset579(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1401]) {
        return true;
    }
    return false;
}

// @f4 0x140e3cc70  game/ai/AIProcess_High.cpp:7845
namespace ns_AIProcess_ClearMovementStopped {
// The part's setting at +0x579.  src: reasoned name
struct HighProcessData {
    char unknown000[0x579];
    uint8_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_ClearMovementStopped();
};

// Sets the part's setting to 0, if there is a part.
void AIProcess::AIProcess_ClearMovementStopped()
{
    if (pHigh)
        pHigh->setting = 0;
}
}   // namespace ns_AIProcess_ClearMovementStopped

// @f4 0x140e3cc90  game/ai/AIProcess_High.cpp:7851
namespace ns_AIProcess_GetDoorActivated {
// name: ref handle with null-handle default

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (reads a 32-bit value from a member object, or a global default when the member is null)
uint32_t* AIProcess_GetHighRefHandle(void* self, uint32_t* out)
{
    char* member = *(char**)((char*)self + 0x10);
    uint32_t* value;
    if (member) {
        value = (uint32_t*)(member + 0x178);
    } else {
        value = &BSUntypedPointerHandle_21_5_hNull;
    }
    *out = *value;
    return out;
}
}   // namespace ns_AIProcess_GetDoorActivated

// @f4 0x140e3ccc0  game/ai/AIProcess_High.cpp:7857
extern float fActivateDoorFailedTimer_uValue_str;

void AIProcess_SetDoorActivated(uint64_t self, uint64_t ahDoor, uint64_t abWithoutAnimation)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value1 == 0)) {
        const float value2 = fActivateDoorFailedTimer_uValue_str;
        *reinterpret_cast<float*>(value1 + 0x4ac) = value2;
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(ahDoor);
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        *reinterpret_cast<uint32_t*>(value5 + 0x178) = value4;
        const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        *reinterpret_cast<uint8_t*>(value7 + 0x590) = static_cast<uint8_t>(abWithoutAnimation);
    }
}

// @f4 0x140e3ce00  game/ai/AIProcess_High.cpp:7889
extern float fDetectionActionTimer_uValue_str;

void AIProcess_SetDetectionModifier(uint64_t self, float afvalue)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value1 == 0)) {
        const float value2 = fDetectionActionTimer_uValue_str;
        *reinterpret_cast<float*>(value1 + 0x48c) = value2;
        const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        *reinterpret_cast<float*>(value4 + 0x488) = afvalue;
    }
}

// @f4 0x140e3ce30  game/ai/AIProcess_High.cpp:7898
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset488(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[290];
    }
    return 0.0f;
}

// @f4 0x140e3ce50  game/ai/AIProcess_High.cpp:7904
namespace ns_AIProcess_ForceDetectionUpdate {
// The part's setting at +0x4cc.  src: reasoned name
struct HighProcessData {
    char unknown000[0x4cc];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_ForceDetectionUpdate();
};

// Sets the part's setting to 3212836864, if there is a part.
void AIProcess::AIProcess_ForceDetectionUpdate()
{
    if (pHigh)
        pHigh->setting = 3212836864;
}
}   // namespace ns_AIProcess_ForceDetectionUpdate

// @f4 0x140e3ce70  game/ai/AIProcess_High.cpp:7910
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3DC(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[247];
    }
    return 0.0f;
}

// @f4 0x140e3ce90  game/ai/AIProcess_High.cpp:7916
namespace ns_AIProcess_SetGreetingTimer {
// AIProcess_SetGreetingTimer: sets the float at +0x3DC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint32_t unk3D8;  // 3D8
    float    value;  // 3DC
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetGreetingTimer(float a_value);
};

void AIProcess::AIProcess_SetGreetingTimer(float afTimer)
{
    if (pHigh) {
        pHigh->value = afTimer;
    }
}
}   // namespace ns_AIProcess_SetGreetingTimer

// @f4 0x140e3ceb0  game/ai/AIProcess_High.cpp:7935
namespace ns_AIProcess_GetLastGreeting {
// The part's value at +0x400.  src: reasoned name
class TESTopicInfo;
struct HighProcessData {
    char unknown000[0x400];
    TESTopicInfo* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    TESTopicInfo* AIProcess_GetLastGreeting() const;
};

// The part's value, or null when there is no part.
TESTopicInfo* AIProcess::AIProcess_GetLastGreeting() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetLastGreeting

// @f4 0x140e3ced0  game/ai/AIProcess_High.cpp:7942
namespace ns_AIProcess_SetLastGreeting {
// The part's setting at +0x400.  src: reasoned name
class TESTopicInfo;
struct HighProcessData {
    char unknown000[0x400];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_SetLastGreeting(TESTopicInfo* value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetLastGreeting(TESTopicInfo* apInfo)
{
    if (pHigh)
        pHigh->setting = apInfo;
}
}   // namespace ns_AIProcess_SetLastGreeting

// @f4 0x140e3cef0  game/ai/AIProcess_High.cpp:7949
namespace ns_AIProcess_GetNextGreeting {
// The part's value at +0x408.  src: reasoned name
class TESTopicInfo;
struct HighProcessData {
    char unknown000[0x408];
    TESTopicInfo* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    TESTopicInfo* AIProcess_GetNextGreeting() const;
};

// The part's value, or null when there is no part.
TESTopicInfo* AIProcess::AIProcess_GetNextGreeting() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetNextGreeting

// @f4 0x140e3cf10  game/ai/AIProcess_High.cpp:7956
namespace ns_AIProcess_SetNextGreeting {
// The part's setting at +0x408.  src: reasoned name
class TESTopicInfo;
struct HighProcessData {
    char unknown000[0x408];
    void* setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_SetNextGreeting(TESTopicInfo* value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetNextGreeting(TESTopicInfo* apInfo)
{
    if (pHigh)
        pHigh->setting = apInfo;
}
}   // namespace ns_AIProcess_SetNextGreeting

// @f4 0x140e3cf30  game/ai/AIProcess_High.cpp:7962
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3E0(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[248];
    }
    return 0.0f;
}

// @f4 0x140e3cf50  game/ai/AIProcess_High.cpp:7968
namespace ns_AIProcess_SetExclusiveTimer {
// AIProcess_SetExclusiveTimer: sets the float at +0x3E0 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    float    value;  // 3E0
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetExclusiveTimer(float a_value);
};

void AIProcess::AIProcess_SetExclusiveTimer(float afTimer)
{
    if (pHigh) {
        pHigh->value = afTimer;
    }
}
}   // namespace ns_AIProcess_SetExclusiveTimer

// @f4 0x140e3cf70  game/ai/AIProcess_High.cpp:7922
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3F4(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[253];
    }
    return 0.0f;
}

// @f4 0x140e3cf90  game/ai/AIProcess_High.cpp:7928
namespace ns_AIProcess_SetDyingTimer {
// AIProcess_SetDyingTimer: sets the float at +0x3F4 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint32_t fVoiceTimer;  // 3F0
    float    value;  // 3F4
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetDyingTimer(float a_value);
};

void AIProcess::AIProcess_SetDyingTimer(float afTimer)
{
    if (pHigh) {
        pHigh->value = afTimer;
    }
}
}   // namespace ns_AIProcess_SetDyingTimer

// @f4 0x140e3d0a0  game/ai/AIProcess_High.cpp:8000
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset577(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1399]) {
        return true;
    }
    return false;
}

// @f4 0x140e3d0c0  game/ai/AIProcess_High.cpp:8005
namespace ns_AIProcess_SetContinuingPackage {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetContinuingPackage(bool v);
};

void AIProcess::SetContinuingPackage(bool abContinuing) { if (pHigh) pHigh[0x577] = abContinuing; }
}   // namespace ns_AIProcess_SetContinuingPackage

// @f4 0x140e3d0e0  game/ai/AIProcess_High.cpp:8010
namespace ns_AIProcess_GetLightLevelTimeStamp {
// src: PC_PDB_2019 0x140e3d0e0
class AITimeStamp {
    float fTimeStamp;
public:
    AITimeStamp() : fTimeStamp(0.0f) {}
};
struct HighProcessData {
    char padding[0x49c];
    AITimeStamp fLightLevelTimeStamp;
};
class AIProcess {
    char padding[0x10];
    HighProcessData* pHigh;
public:
    AITimeStamp GetLightLevelTimeStamp() const;
};
AITimeStamp AIProcess::GetLightLevelTimeStamp() const {
    return pHigh ? pHigh->fLightLevelTimeStamp : AITimeStamp();
}
}   // namespace ns_AIProcess_GetLightLevelTimeStamp

// @f4 0x140e3d120  game/ai/AIProcess_High.cpp:8016
namespace ns_AIProcess_SetLightLevelTimeStamp {
// The part's setting at +0x49c.  src: reasoned name
struct HighProcessData {
    char unknown000[0x49c];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_SetLightLevelTimeStamp(uint32_t value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetLightLevelTimeStamp(uint32_t aTime)
{
    if (pHigh)
        pHigh->setting = aTime;
}
}   // namespace ns_AIProcess_SetLightLevelTimeStamp

// @f4 0x140e3d140  game/ai/AIProcess_High.cpp:8022
namespace ns_AIProcess_SetPackageEndTimerValue {
// AIProcess_SetPackageEndTimerValue: sets the float at +0x450 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t pLastGreeting;  // 400
    uint64_t pNextGreeting;  // 408
    uint64_t pIdleToPlay;  // 410
    uint64_t pTalkIdle;  // 418
    uint64_t LoadingDynamicIdleFilename;  // 420
    uint64_t unk428;  // 428
    uint64_t pCommandPackage;  // 430
    uint64_t pGreetTopic;  // 438
    uint64_t unk440;  // 440
    uint64_t hFaceGenGeomHandle;  // 448
    float    value;  // 450
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetPackageEndTimerValue(float a_value);
};

void AIProcess::AIProcess_SetPackageEndTimerValue(float afTime)
{
    if (pHigh) {
        pHigh->value = afTime;
    }
}
}   // namespace ns_AIProcess_SetPackageEndTimerValue

// @f4 0x140e3d160  game/ai/AIProcess_High.cpp:8028
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset450(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[276];
    }
    return 0.0f;
}

// @f4 0x140e3d180  game/ai/AIProcess_High.cpp:8035
namespace ns_AIProcess_GetStartedConversation {
// The linked object; only its flag byte at +0x591 is read here (its layout is not known yet).
struct LinkedData;

class MiddleLowProcessData;
class MiddleHighProcessData;
struct AIProcess {
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    LinkedData* linked;

    bool AIProcess_GetStartedConversation() const;
};

// Returns the linked object's flag byte at +0x591, or false when nothing is linked.
bool AIProcess::AIProcess_GetStartedConversation() const {
    if (linked) {
        return *reinterpret_cast<bool*>((uint8_t*)linked + 0x591);
    }
    return false;
}
}   // namespace ns_AIProcess_GetStartedConversation

// @f4 0x140e3d1a0  game/ai/AIProcess_High.cpp:8041
namespace ns_AIProcess_SetStartedConversation {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetStartedConversation(bool v);
};

void AIProcess::SetStartedConversation(bool abStart) { if (pHigh) pHigh[0x591] = abStart; }
}   // namespace ns_AIProcess_SetStartedConversation

// @f4 0x140e3d1c0  game/ai/AIProcess_High.cpp:17486
namespace ns_AIProcess_SaveGame {
struct AIProcess;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct BGSSaveFormBuffer;
struct NiPoint3 {
    float x, y, z;
    NiPoint3(const NiPoint3& point) : x(point.x), y(point.y), z(point.z) {}
    NiPoint3& operator=(const NiPoint3& point) {
        x = point.x;
        y = point.y;
        z = point.z;
        return *this;
    }
};
struct __declspec(align(16)) NiPoint3A { float x, y, z, w; };
struct ActorMovementData {
    NiPoint3A movementRotation, rotationSpeed;
    float HandlerData_fMovementSpeed;
    float alignment[3];
    NiPoint3 velocity, angularVelocity;
};
struct AITimer { float start, target; };
struct GunStateData { uintptr_t collisionRequest; AITimer updateTimer; float changedTime; };
struct AttackData { uintptr_t referenceState[2]; FixedString event; };
struct EquippedItem { void* object; void* instance; void* slot; uint32_t index; void* data; };
struct KnowledgeEntry { uint32_t formID; void* knowledge; };
struct AvoidAreaStruct { NiPoint3 avoidanceBounds[3]; float expiration; void* reference; AvoidAreaStruct* next; };
struct ReferenceList { void* value; ReferenceList* next; };
template<class T> struct ProcessArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* Items() const { return static_cast<T*>(data); }
    static uint32_t Count(const ProcessArray* array) { return array ? array->size : 0; }
};
template<size_t Size> struct ProcessComponent { unsigned char storage[Size]; };
struct OwnedReference {
    const void* formDispatch;
    uint64_t formHeader[3];
    struct HandleReference {
        virtual void Destroy();
        virtual void DeleteThis();
        volatile long refCount;
    } handle;
};

void BGSSaveGameBuffer_ExpandBuffer(BGSSaveFormBuffer*, uint32_t);
void BGSSaveGameBuffer_SaveData_NiPoint3A(BGSSaveFormBuffer*, const void*, uint32_t, bool);
struct BGSSaveFormBuffer {
    virtual void Reserved0();
    virtual void GetForm();
    virtual void GetReference();
    virtual void* GetActor();
    unsigned char* Buffer;
    uint32_t iBufferSize;
    uint32_t iBufferPosition;
    uintptr_t formContext;
    uint8_t Header_cVersion;

    static bool SwapsBytes() { return false; }
    template<class T> void Write(T value) {
        if (!SwapsBytes()) {
            const uint32_t end = iBufferPosition + sizeof(T);
            if (end > iBufferSize)
                BGSSaveGameBuffer_ExpandBuffer(this, end);
            *reinterpret_cast<T*>(Buffer + iBufferPosition) = value;
            iBufferPosition = end;
        }
    }
    template<class T> void SaveData(const T& value) {
        if (sizeof(T) > 12) {
            BGSSaveGameBuffer_SaveData_NiPoint3A(this, &value, sizeof(T), false);
            return;
        }
        if (!SwapsBytes()) {
            const T copy = value;
            const uint32_t end = iBufferPosition + sizeof(T);
            if (end > iBufferSize)
                BGSSaveGameBuffer_ExpandBuffer(this, end);
            *reinterpret_cast<T*>(Buffer + iBufferPosition) = copy;
            iBufferPosition = end;
        }
    }
};
void BGSSaveGameBuffer_SaveFormID(BGSSaveFormBuffer*, uint32_t, bool);
void BGSSaveGameBuffer_SaveFormID_TESForm(BGSSaveFormBuffer*, const void*, bool);
void BGSSaveGameBuffer_SaveString(BGSSaveFormBuffer*, const char*, bool);
uint32_t BGSSaveGameBuffer_StartVariableSizedValue(BGSSaveFormBuffer*);
void BGSSaveGameBuffer_SaveVariableSizedValue(BGSSaveFormBuffer*, uint32_t);
void BGSSaveGameBuffer_SaveVariableSizedValue_2(BGSSaveFormBuffer*, uint32_t, uint32_t);
void BGSSaveGameBuffer_SaveDataEndian(BGSSaveFormBuffer*, const void*, uint32_t, uint32_t, uint32_t);
void BGSSaveGameBuffer_SaveData_NiPoint3A(BGSSaveFormBuffer*, const void*, uint32_t, bool);
void BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(BGSSaveFormBuffer*, const uint32_t*, bool);
void BGSSaveGameBuffer_SaveFormID_Actor_BSUntypedPointerHandle_21_5(BGSSaveFormBuffer*, const uint32_t*, bool);
void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(const uint32_t*, OwnedReference**);
void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const uint32_t*, OwnedReference**);
uint32_t MiddleHighUtil_SaveQueuedItems(void*, BGSSaveFormBuffer*);
bool Actor_ShouldSaveAnimationData(void*);
void AIProcess_SaveCharController(AIProcess*, BGSSaveFormBuffer*);
void BSFixedString_ctor_char(FixedString*, const char*);
const char* BSFixedString_QString(FixedString*);
extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern void atexit_BSFixedString_QEmptyString_empty();
void atexit_atonexit(void (*)());

void CachedValues_SaveGame(void*, BGSSaveFormBuffer*);
void ActorPackage_SaveGame(void*, BGSSaveFormBuffer*);
void AITimer_SaveGame(void*, BGSSaveFormBuffer*);
void ActiveEffectList_Save(void*, BGSSaveFormBuffer*);
void EquippedItem_SaveGame(void*, BGSSaveFormBuffer*);
void AITimeStamp_SaveGame(void*, BGSSaveFormBuffer*);
void DialogueItem_SaveGame(void*, BGSSaveFormBuffer*);
void SaveGame_AvoidArea(void*, BGSSaveFormBuffer*);
void SaveGame_DetectionEvent(void*, BGSSaveFormBuffer*);
void SaveGame_QueuedDialogType(void*, BGSSaveFormBuffer*);
void ActorKnowledge_SaveGame(void*, BGSSaveFormBuffer*);
void BGSAnimationSystemUtils_SaveActiveDynamicIdlesForActor(void*, BGSSaveFormBuffer*);
void BGSAnimationSystemUtils_SaveUnrecoverableSubgraphsForActor(void*, BGSSaveFormBuffer*);
void SaveGame_ReanimateData(void*, BGSSaveFormBuffer*);

struct MiddleLowProcessData {
    int32_t hourPackageEvaluated;
};

class bhkNPCollisionObject;
class NiNode;
class NiAVObject;
class BSFaceGenNiNode;
class BSLightingShaderProperty;
class QueuedItem;
class HitData;
class DeferredHideLimb;
class BSAnimationGraphManager;
class BSAnimationGraphVariableCache;
class IAnimationStanceData;
class TESIdleForm;
class BSFaceGenAnimationData;
class MagicItem;
class TESObjectWEAP;
class bhkCharacterController;
class bhkRagdollPenetrationUtil;
class QueuedFile;
class AIPerkData;
struct MiddleHighProcessData {
    ProcessComponent<0x58> inventoryEventSource;
    bhkNPCollisionObject* poseBound;
    ProcessComponent<0x30> runOncePackage;
    ProcessArray<uint32_t> deadDetectList;
    ReferenceList refListChairBed;
    NiPoint3 rotation;
    NiPoint3 rotationSpeed;
    NiPoint3 actorMountPosition;
    NiPoint3 furniturePathPoint;
    NiPoint3 lastSeenPosition;
    uint32_t bleedoutAttacker;
    uint32_t wardState;
    void* animResponse;
    ProcessComponent<0x18> commandedActors;
    void* damageRootNode[26];
    NiNode* weaponBone;
    NiAVObject* headNode;
    NiAVObject* torsoNode;
    NiAVObject* faceTargetSourceNode;
    BSFaceGenNiNode* faceNodeSkinned;
    BSLightingShaderProperty* lightingProperty;
    QueuedItem* listItemstoEquipUnequip;
    HitData* lastHitData;
    DeferredHideLimb* headDeferredHideLimb;
    ProcessComponent<0x20> activeEffects;
    BSAnimationGraphManager* animationGraphManager;
    BSAnimationGraphVariableCache* animationVariableCache;
    ProcessComponent<0x18> subGraphIdleManagerRoots;
    ProcessComponent<0x8> equippedItemsLock;
    ProcessArray<EquippedItem> equippedItems;
    ProcessComponent<0x18> clothExtraDataCache;
    ProcessComponent<0x18> subGraphHandles;
    ProcessComponent<0x20> currentDefaultSubGraphID;
    ProcessComponent<0x20> requestedDefaultSubGraphID;
    ProcessComponent<0x20> currentWeaponSubGraphID;
    ProcessComponent<0x20> requestedWeaponSubGraphID;
    IAnimationStanceData* stanceData;
    ProcessComponent<0x18> nodeLocationArray;
    float stanceHeightArray[6][2];
    float headHeightOffset;
    uint32_t currentFurniture;
    uint32_t occupiedFurniture;
    TESIdleForm* currentIdle;
    uint32_t commandingActor;
    TESIdleForm* furnitureIdle;
    BSFaceGenAnimationData* faceAnimationData;
    MagicItem* currentPackageSpell;
    TESObjectWEAP* lastBoundWeapon;
    bhkCharacterController* charController;
    bhkRagdollPenetrationUtil* penetrationDetectUtil;
    QueuedFile* bodyPartPreload;
    TESIdleForm* lastIdlePlayed;
    AIPerkData* perkData;
    NiPoint3 lookAtLocation;
    float pursueTimer;
    float furnitureAngle;
    float furnitureEntryFootstepDeltaTarget;
    float packageIdleTimer;
    float equippedWeight;
    float desiredSpeed;
    float animationSpeed;
    float bleedoutTimer;
    float bleedoutRate;
    float bleedoutMaxHealth;
    float maxWardPower;
    float animGraphEventTimeout;
    float torchEvalTimer;
    float alphaMult;
    float scriptRefractPower;
    float sleepingTimer;
    float deferredKillTimer;
    float killMoveTimer;
    float staggerTimer;
    float mountDismountSafetyTimer;
    float rangeWaypointIdleTimer;
    int32_t packageIdleNumber;
    int32_t reservationSlot;
    ProcessComponent<0x8> currentFurnitureSubgraphID;
    uint32_t currentFurnitureMarkerID;
    uint32_t occupiedFurnitureMarkerID;
    uint64_t nextExtraArrow3DUpdate;
    uint32_t deferredKill;
    uint32_t flareFlags;
    uint32_t useItem;
    int16_t animActionSuccess;
    uint16_t update3DModel;
    int8_t weaponCullCounter;
    int8_t archetypeChangeType;
    bool animWeaponCull;
    bool aimingTarget;
    bool doneClothesChange;
    bool pickPackIdle;
    bool doneOnce;
    bool refreshFlareFlags;
    bool pickPocketed;
    bool summonedCreature;
    bool forceNextUpdate;
    bool playedBeginIdles;
    bool playedEndIdles;
    bool quickPlacement;
    bool beenAttacked;
    bool alwaysHit;
    bool doNoDamage;
    bool soulTrapped;
    bool lookAt;
    bool eating;
    bool calcLight;
    bool preventCombat;
    bool dyingFromBleedout;
    bool fleeing;
    bool instantGetOut;
    bool hostileGuard;
    bool stopIdleFailed;
    bool killQueued;
    bool ragdollInstant;
    bool scriptDeferredKill;
    bool furnitureEntryLeftFootFirst;
    bool furnitureAnimationPlayed;
    bool queuedInstantInteractionAnimation;
    bool queuedModifyInitialAnimationPose;
    bool avoidPlayer;
    bool usingPathingFaceTargetWhileTrackingOutOfRange;
};

class TESShout;
class IAIWorldLocation;
class TESObjectREFR;
class BSNavmesh;
class BGSSoundOutput;
class TESTopicInfo;
class TESPackage;
class DialogueItem;
class ActorValueInfo;
class NiBillboardNode;
class DetectionEvent;
class PathingRequest;
class Crime;
class TESForm;
struct HighProcessData {
    ProcessComponent<0x8> nonMorphChannelsInstance;
    GunStateData gunState;
    ProcessComponent<0x20> replayDelay;
    uint32_t voiceState;
    TESShout* currentShout;
    uint32_t currentShoutVariation;
    float voiceTimeElapsed;
    float voiceRecoveryTime;
    float healthRegenDelay;
    float conditionRegenDelay;
    float staminaRegenDelay;
    float apRegenDelay;
    float radsRegenDelay;
    IAIWorldLocation* sandBoxLocation;
    ProcessComponent<0x18> lastSpokenToArray;
    ProcessComponent<0x38> animSequencer;
    NiPoint3 pathingCurrentMovementSpeed;
    NiPoint3 pathingCurrentRotationSpeed;
    NiPoint3 pathingDesiredPosition;
    NiPoint3 pathingDesiredOrientation;
    NiPoint3 pathingDesiredMovementSpeed;
    NiPoint3 pathingDesiredRotationSpeed;
    ProcessComponent<0x10> pathingIdleSelectionEnums;
    ActorMovementData movementOutput;
    float motionFeedbackTimer;
    float lastBumpDirection;
    uint32_t lastExtDoorActivated;
    float activationHeight;
    ProcessComponent<0x10> myReanimateData;
    uint32_t CRCA[3];
    uint8_t currentMovementTypeAlignment[4];
    ProcessComponent<0x80> currentMovementType;
    uint32_t fadeState;
    float fadeAlpha;
    TESObjectREFR* teleportFadeRef;
    float elevatorFadeTimer;
    uint32_t headTrackingTargets[6];
    bool headTrackingTargetFlags[6];
    float headTrackTargetTimer;
    NiPoint3 headTrackTargetOffset;
    float headTrackHoldOffsetHoldTimer;
    float headTrackTargetOffsetTimer;
    uint32_t eyeTrackHandle;
    uint32_t lastTarget;
    uint32_t pathLookAtTarget;
    ProcessComponent<0x30> cachedPathingLocation;
    BSNavmesh* cachedPathingLocationNavmesh;
    ProcessComponent<0x8> cachedPathingLocationLock;
    float prevTailPitchChange;
    float cachedActorHeight;
    float bumpTimer;
    float bumpReactionTimer;
    uint32_t bumped;
    float takeBackTimer;
    AvoidAreaStruct* avoidAreas;
    float avoidWaitTimer;
    uint32_t playerActionReactionType;
    FixedString strVoiceSubtitle;
    ProcessArray<KnowledgeEntry> knowledgeArray;
    ProcessComponent<0x8> knowledgeLock;
    ProcessArray<void*> queueofGreetingsArray;
    AttackData* attackData;
    NiPoint3 locationOffsetByWaterPoint;
    BGSSoundOutput* outputModel;
    uint32_t activateTopicID;
    float distanceSqFromPlayer;
    NiPoint3 deathForceDirection;
    float deathForce;
    float staggerDirection;
    float staggerMagnitude;
    float lastAngleToCamera;
    float talkTimer;
    float detectListTimer;
    float idleChatterTimer;
    float clearTalkToListTimer;
    float maxAlpha;
    float packageEvalTimer;
    float useItemTimer;
    float procedureEvalTimer;
    float checkToTalkTimer;
    uint32_t randomEventID;
    NiNode* node;
    float delayTimer;
    float distanceMoved;
    float turnTime;
    float evaluateAcquireTimer;
    int16_t lastDetection;
    NiPoint3 leftWeaponLastPos;
    NiPoint3 rightWeaponLastPos;
    uint32_t greetActor;
    float soundDelay;
    ProcessComponent<0x8> soundHandle[2];
    float greetingTimer;
    float exclusiveTimer;
    float idleTimer;
    float detectGreetTimer;
    float breathTimer;
    float voiceTimer;
    float dyingTimer;
    float awarePlayerTimer;
    float helloTimer;
    TESTopicInfo* lastGreeting;
    TESTopicInfo* nextGreeting;
    TESIdleForm* idleToPlay;
    TESIdleForm* talkIdle;
    FixedString loadingDynamicIdleFilename;
    uint32_t idleTarget;
    TESPackage* commandPackage;
    DialogueItem* greetTopic;
    uint32_t dialogTarget;
    void* faceGenGeomHandle;
    float scriptPackageEndTime;
    ActorValueInfo* lastCrippleValue;
    float healthBarAlphaValue;
    NiBillboardNode* healthBarNode;
    float actorHealthPercentage;
    float healthBarEmittanceValue;
    int32_t numberGuardsPursuing;
    float reEquipArmorTimer;
    void* leveledSpellList;
    float detectionModifier;
    float detectionModifierTimer;
    float lightLevel;
    float sceneHeadTrackTimer;
    float pCapVoiceFailsafeTimer;
    float lightLevelTimeStamp;
    void* lipSynchAnim;
    float lipTime;
    float activateDoorFailedTimer;
    uint32_t detectionCounter;
    DetectionEvent* actorsGeneratedDetectionEvent;
    void* detectionListener;
    AITimer updateDetectionTimer;
    PathingRequest* pathingRequest;
    ProcessComponent<0x18> queuedActions;
    ProcessComponent<0x18> queuedAdjustments;
    ProcessComponent<0x18> lastQueuedAdjustments;
    NiPoint3 animationDelta;
    NiPoint3 animationAngleMod;
    float animationUpdateDeltaTime;
    float absorbVisualTimer;
    float hitReactionTimer;
    float holdFaceTimer;
    float tryTalkIdleTimer;
    uint16_t tryTalk;
    Crime* crimeToReactTo;
    uint8_t lastTurnDir;
    uint8_t lastTurn;
    uint8_t tracerCounter;
    uint32_t commandType;
    TESForm* retrieveTarget;
    uint32_t queuedDialogueTarget;
    bool processGreetSayTo;
    bool checkDeadTalk;
    bool skippedUpdate;
    bool automaticFireAtLeastOne;
    bool greetingFlag;
    bool pickNewIdle;
    bool skipVoiceEndIdleStop;
    bool weaponAlertDrawn;
    bool dialoguewithPlayer;
    bool inCommandState;
    bool inWorkShopCommandState;
    bool continuingPackageforPC;
    bool activateAnim;
    bool stop;
    bool unequippedArmorToSwim;
    bool allowForceReadyWeapon;
    bool activateReady;
    bool dualCasting;
    bool plantedExplosive;
    bool approachingAutoTeleportDoor;
    bool allowDeathForce;
    bool arrested;
    bool forceGreeting;
    bool queuedActivation;
    bool isDoingSayTo;
    bool hiding;
    bool stopShoutAudioManually;
    bool farGeometry;
    bool procedureDoesEquip;
    bool forceRotate;
    bool speakingDeathLine;
    bool fistsDrawn;
    bool freezeGraphLocomotionChannels;
    bool freezeGraphLocomotionEvents;
    bool lastGraphAllowRotation;
    bool lastGraphDriven;
    bool activateDoor;
    bool startedDialogue;
    bool startingAggroRadius;
    bool playerActivated;
    bool itemEquipQueued;
    bool doingCommand;
    bool pCapLineFired;
    bool updateMovmentTypeCacheQueued;
    bool hasGreetingIdleChatterTicket;
    bool processingForceEquip;
    bool pCapLinePlaying;
    bool faceGenLoadPending;
    bool donotInterruptAnimation;
    bool dialogueInterruptQueued;
    bool pCapLineFailed;
    bool pathingRequestQuickTurn;
};

class CachedValues;
class ObjectstoAcquire;
class TESBoundObject;
class BGSListForm;
struct AIProcess {
    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
    HighProcessData* high;
    ProcessComponent<0x30> currentPackage;
    float hourLastProcessed;
    float timeAdjustmentsMade;
    uint32_t dateLastProcessed;
    CachedValues* cachedValues;
    int32_t numberItemsActivate;
    ReferenceList objectList;
    ReferenceList genericLocationsList;
    ObjectstoAcquire* acquireObject;
    ObjectstoAcquire* savedAcquireObject;
    float essentialDownTimer;
    float deathTime;
    float trackedDamage;
    TESBoundObject* itemBeingUsed;
    AITimer combatDelayTimer;
    uint32_t followTarget;
    uint32_t target;
    uint32_t genericLocation;
    uint32_t genericSecondLocation;
    BGSListForm* targetFormList;
    uint32_t currentSpeakingTopicID;
    uint32_t patrolLocation;
    uint32_t idleTarget;
    int16_t formListNumb;
    char lowProcessFlags;
    char processLevel;
    bool skippedTimeStampForPathing;
    bool ignoringCombat;
    bool endAlarmOnActor;
    bool escortingPlayer;
    bool updateEditorDeadModel;
    bool editorDeadActive;
    bool initializingPosition;
    void SaveGame(BGSSaveFormBuffer* writer);
};

static_assert(sizeof(AIProcess) == 0xe8, "Process record layout");
static_assert(offsetof(MiddleHighProcessData, scriptDeferredKill) == 0x4b5, "Middle-high process layout");
static_assert(offsetof(HighProcessData, pathingRequestQuickTurn) == 0x59f, "High process layout");
static_assert(sizeof(EquippedItem) == 0x28, "Equipped item layout");

static inline OwnedReference* ResolveActor(const uint32_t& arHandle)
{
    OwnedReference* reference = 0;
    const uint32_t handle = arHandle;
    BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(&handle, &reference);
    return reference;
}

void AIProcess::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(hourLastProcessed);
    apSaveGameBuffer->Write(dateLastProcessed);
    bool bcachedValuesExist = cachedValues != 0;
    apSaveGameBuffer->SaveData(bcachedValuesExist);
    if (cachedValues)
        CachedValues_SaveGame(cachedValues, apSaveGameBuffer);
    ActorPackage_SaveGame(&currentPackage, apSaveGameBuffer);
    apSaveGameBuffer->Write(lowProcessFlags);
    apSaveGameBuffer->Write(essentialDownTimer);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, itemBeingUsed, false);
    apSaveGameBuffer->Write(numberItemsActivate);
    apSaveGameBuffer->Write(deathTime);
    apSaveGameBuffer->Write(trackedDamage);
    apSaveGameBuffer->Write(skippedTimeStampForPathing);
    apSaveGameBuffer->Write(formListNumb);
    AITimer_SaveGame(&combatDelayTimer, apSaveGameBuffer);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, targetFormList, false);
    uint32_t locationCount = 0;
    const uint32_t locationOffset = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
    for (ReferenceList* item = &genericLocationsList; item; item = item->next) {
        if (item->value) {
            BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, item->value, false);
            ++locationCount;
        }
    }
    BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, locationCount, locationOffset);
    apSaveGameBuffer->Write(ignoringCombat);
    BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, currentSpeakingTopicID, false);
    apSaveGameBuffer->Write(initializingPosition);
    if (!middleLow)
        return;
    apSaveGameBuffer->Write(middleLow->hourPackageEvaluated);
    if (!middleHigh)
        return;

    apSaveGameBuffer->Write(middleHigh->alphaMult);
    apSaveGameBuffer->Write(middleHigh->scriptRefractPower);
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &middleHigh->useItem, 4, 4, false);
    apSaveGameBuffer->Write(middleHigh->beenAttacked);
    apSaveGameBuffer->Write(middleHigh->lastSeenPosition);
    apSaveGameBuffer->Write(middleHigh->equippedWeight);
    apSaveGameBuffer->Write(middleHigh->currentFurnitureMarkerID);
    apSaveGameBuffer->Write(middleHigh->doneOnce);
    apSaveGameBuffer->Write(middleHigh->pickPocketed);
    apSaveGameBuffer->Write(middleHigh->doneClothesChange);
    apSaveGameBuffer->Write(middleHigh->pursueTimer);
    apSaveGameBuffer->Write(middleHigh->summonedCreature);
    apSaveGameBuffer->Write(middleHigh->animActionSuccess);
    apSaveGameBuffer->Write(middleHigh->reservationSlot);
    apSaveGameBuffer->Write(middleHigh->aimingTarget);
    apSaveGameBuffer->Write(middleHigh->packageIdleNumber);
    apSaveGameBuffer->Write(middleHigh->packageIdleTimer);
    apSaveGameBuffer->Write(middleHigh->playedBeginIdles);
    apSaveGameBuffer->Write(middleHigh->playedEndIdles);
    apSaveGameBuffer->Write(middleHigh->pickPackIdle);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, middleHigh->lastIdlePlayed, false);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, middleHigh->currentIdle, false);
    const uint32_t commandingActorHandle = middleHigh->commandingActor;
    BGSSaveGameBuffer_SaveFormID_Actor_BSUntypedPointerHandle_21_5(apSaveGameBuffer, &commandingActorHandle, false);
    const uint32_t currentFurnitureHandle = middleHigh->currentFurniture;
    BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apSaveGameBuffer, &currentFurnitureHandle, false);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, middleHigh->furnitureIdle, false);
    apSaveGameBuffer->Write(middleHigh->actorMountPosition);
    apSaveGameBuffer->Write(middleHigh->furniturePathPoint);
    apSaveGameBuffer->Write(middleHigh->furnitureAngle);
    apSaveGameBuffer->Write(middleHigh->furnitureEntryFootstepDeltaTarget);
    apSaveGameBuffer->Write(middleHigh->furnitureEntryLeftFootFirst);
    apSaveGameBuffer->Write(middleHigh->queuedInstantInteractionAnimation);
    apSaveGameBuffer->Write(middleHigh->quickPlacement);
    apSaveGameBuffer->Write(middleHigh->animGraphEventTimeout);
    const uint32_t deadCount = (&middleHigh->deadDetectList) ? middleHigh->deadDetectList.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, deadCount);
    for (uint32_t i = 0; i < deadCount; ++i) {
        OwnedReference* resolved = ResolveActor(middleHigh->deadDetectList.Items()[i]);
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, resolved, false);
        if (resolved) {
            OwnedReference::HandleReference& handleRef = resolved->handle;
            if (((_InterlockedExchangeAdd(&handleRef.refCount,-1) - 1) & 0x3ff) == 0)
                handleRef.DeleteThis();
        }
    }
    ActorPackage_SaveGame(&middleHigh->runOncePackage, apSaveGameBuffer);
    ActiveEffectList_Save(&middleHigh->activeEffects, apSaveGameBuffer);
    BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, middleHigh->currentPackageSpell, false);
    const uint32_t queueOffset = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
    const uint32_t queued = MiddleHighUtil_SaveQueuedItems(middleHigh->listItemstoEquipUnequip, apSaveGameBuffer);
    BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, queued, queueOffset);
    apSaveGameBuffer->Write(middleHigh->bleedoutRate);
    apSaveGameBuffer->Write(middleHigh->bleedoutTimer);
    apSaveGameBuffer->Write(middleHigh->bleedoutMaxHealth);
    {
        OwnedReference* resolved = ResolveActor(middleHigh->bleedoutAttacker);
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, resolved, false);
        if (resolved) {
            OwnedReference::HandleReference& handleRef = resolved->handle;
            if (((_InterlockedExchangeAdd(&handleRef.refCount,-1) - 1) & 0x3ff) == 0)
                handleRef.DeleteThis();
        }
    }
    BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &middleHigh->wardState, 4, 4, false);
    apSaveGameBuffer->Write(middleHigh->maxWardPower);
    apSaveGameBuffer->Write(middleHigh->soulTrapped);
    apSaveGameBuffer->Write(middleHigh->deferredKill);
    apSaveGameBuffer->Write(middleHigh->doNoDamage);
    apSaveGameBuffer->Write(middleHigh->preventCombat);
    apSaveGameBuffer->Write(middleHigh->dyingFromBleedout);
    apSaveGameBuffer->Write(middleHigh->eating);
    apSaveGameBuffer->Write(middleHigh->fleeing);
    apSaveGameBuffer->Write(middleHigh->hostileGuard);
    apSaveGameBuffer->Write(middleHigh->furnitureAnimationPlayed);
    apSaveGameBuffer->Write(middleHigh->occupiedFurnitureMarkerID);
    {
        const uint32_t handle = middleHigh->occupiedFurniture;
        OwnedReference* reference = 0;
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&handle, &reference);
        OwnedReference* resolved = reference;
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, resolved, false);
        if (resolved) {
            OwnedReference::HandleReference& handleRef = resolved->handle;
            if (((_InterlockedExchangeAdd(&handleRef.refCount,-1) - 1) & 0x3ff) == 0)
                handleRef.DeleteThis();
        }
    }
    apSaveGameBuffer->Write(middleHigh->weaponCullCounter);
    apSaveGameBuffer->Write(middleHigh->animWeaponCull);
    int8_t archetypeChangeType = middleHigh->archetypeChangeType;
    apSaveGameBuffer->SaveData(archetypeChangeType);
    apSaveGameBuffer->Write(middleHigh->avoidPlayer);
    const uint32_t equipped = (&middleHigh->equippedItems) ? middleHigh->equippedItems.size : 0;
    BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, equipped);
    for (uint32_t i = 0; i < equipped; ++i)
        EquippedItem_SaveGame(&middleHigh->equippedItems.Items()[i], apSaveGameBuffer);
    apSaveGameBuffer->Write(middleHigh->rotation);
    apSaveGameBuffer->Write(middleHigh->rotationSpeed);
    apSaveGameBuffer->Write(middleHigh->desiredSpeed);
    apSaveGameBuffer->Write(middleHigh->animationSpeed);
    apSaveGameBuffer->Write(middleHigh->usingPathingFaceTargetWhileTrackingOutOfRange);
    AITimeStamp_SaveGame(&middleHigh->rangeWaypointIdleTimer, apSaveGameBuffer);
    if (high) {
        apSaveGameBuffer->Write(high->greetingFlag);
        apSaveGameBuffer->Write(high->continuingPackageforPC);
        apSaveGameBuffer->Write(high->activateAnim);
        apSaveGameBuffer->Write(high->lastDetection);
        apSaveGameBuffer->Write(high->packageEvalTimer);
        apSaveGameBuffer->Write(high->soundDelay);
        apSaveGameBuffer->Write(high->greetingTimer);
        apSaveGameBuffer->Write(high->idleTimer);
        apSaveGameBuffer->Write(high->detectGreetTimer);
        apSaveGameBuffer->Write(high->awarePlayerTimer);
        apSaveGameBuffer->Write(high->detectListTimer);
        apSaveGameBuffer->Write(high->useItemTimer);
        apSaveGameBuffer->Write(high->idleChatterTimer);
        apSaveGameBuffer->Write(high->weaponAlertDrawn);
        apSaveGameBuffer->Write(high->rightWeaponLastPos);
        apSaveGameBuffer->Write(high->leftWeaponLastPos);
        BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &high->fadeState, 4, 4, false);
        apSaveGameBuffer->Write(high->fadeAlpha);
        apSaveGameBuffer->Write(high->breathTimer);
        apSaveGameBuffer->Write(high->talkTimer);
        apSaveGameBuffer->Write(high->scriptPackageEndTime);
        apSaveGameBuffer->Write(high->stop);
        apSaveGameBuffer->Write(high->numberGuardsPursuing);
        apSaveGameBuffer->Write(high->unequippedArmorToSwim);
        apSaveGameBuffer->Write(high->reEquipArmorTimer);
        apSaveGameBuffer->Write(high->forceRotate);
        apSaveGameBuffer->Write(high->detectionModifier);
        apSaveGameBuffer->Write(high->detectionModifierTimer);
        apSaveGameBuffer->Write(high->checkDeadTalk);
        apSaveGameBuffer->Write(high->lipTime);
        apSaveGameBuffer->Write(high->delayTimer);
        apSaveGameBuffer->Write(high->distanceMoved);
        apSaveGameBuffer->Write(high->turnTime);
        apSaveGameBuffer->Write(high->lastTurn);
        apSaveGameBuffer->Write(high->lastTurnDir);
        apSaveGameBuffer->Write(high->evaluateAcquireTimer);
        apSaveGameBuffer->Write(high->voiceTimer);
        apSaveGameBuffer->Write(high->lastTurnDir);
        apSaveGameBuffer->Write(high->lastTurnDir);
        apSaveGameBuffer->Write(high->detectionCounter);
        apSaveGameBuffer->Write(high->takeBackTimer);
        apSaveGameBuffer->Write(high->processGreetSayTo);
        apSaveGameBuffer->Write(high->maxAlpha);
        apSaveGameBuffer->Write(high->checkToTalkTimer);
        apSaveGameBuffer->Write(high->headTrackTargetTimer);
        apSaveGameBuffer->Write(high->prevTailPitchChange);
        apSaveGameBuffer->Write(high->plantedExplosive);
        apSaveGameBuffer->Write(high->approachingAutoTeleportDoor);
        apSaveGameBuffer->Write(high->arrested);
        apSaveGameBuffer->Write(high->avoidWaitTimer);
        apSaveGameBuffer->Write(high->hiding);
        apSaveGameBuffer->Write(high->isDoingSayTo);
        apSaveGameBuffer->Write(high->clearTalkToListTimer);
        bool blipqueued = false;
        apSaveGameBuffer->SaveData(blipqueued);
        bool bhasLipSyncAnim = high->lipSynchAnim != 0;
        apSaveGameBuffer->SaveData(bhasLipSyncAnim);
        const uint32_t greetActorHandle = high->greetActor;
        BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apSaveGameBuffer, &greetActorHandle, false);
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, high->teleportFadeRef, false);
        const uint32_t lastTargetHandle = high->lastTarget;
        BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apSaveGameBuffer, &lastTargetHandle, false);
        const uint32_t dialogTargetHandle = high->dialogTarget;
        BGSSaveGameBuffer_SaveFormID_Actor_BSUntypedPointerHandle_21_5(apSaveGameBuffer, &dialogTargetHandle, false);
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, high->idleToPlay, false);
        const uint32_t idleTargetHandle = high->idleTarget;
        BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apSaveGameBuffer, &idleTargetHandle, false);
        const uint32_t pathLookAtTargetHandle = high->pathLookAtTarget;
        BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apSaveGameBuffer, &pathLookAtTargetHandle, false);
        for (unsigned i = 0; i < 6; ++i) {
            const uint32_t handle = high->headTrackingTargets[i];
            BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apSaveGameBuffer, &handle, false);
            apSaveGameBuffer->Write(high->headTrackingTargetFlags[i]);
        }
        bool bhasGreetTopic = high->greetTopic != 0;
        apSaveGameBuffer->SaveData(bhasGreetTopic);
        if (bhasGreetTopic)
            DialogueItem_SaveGame(high->greetTopic, apSaveGameBuffer);
        const uint32_t areaOffset = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
        for (AvoidAreaStruct* area = high->avoidAreas; area; area = area->next)
            SaveGame_AvoidArea(area, apSaveGameBuffer);
        BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, 0, areaOffset);
        bool bhasDetectionEvent = high->actorsGeneratedDetectionEvent != 0;
        apSaveGameBuffer->SaveData(bhasDetectionEvent);
        if (bhasDetectionEvent)
            SaveGame_DetectionEvent(high->actorsGeneratedDetectionEvent, apSaveGameBuffer);
        uint8_t ucversion = apSaveGameBuffer->Header_cVersion;
        apSaveGameBuffer->SaveData(ucversion);
        const uint32_t dataOffset = BGSSaveGameBuffer_StartVariableSizedValue(apSaveGameBuffer);
        const uint32_t dataStart = apSaveGameBuffer->iBufferPosition;
        AIProcess_SaveCharController(this, apSaveGameBuffer);
        BGSSaveGameBuffer_SaveVariableSizedValue_2(apSaveGameBuffer, apSaveGameBuffer->iBufferPosition - dataStart, dataOffset);
        apSaveGameBuffer->Write(high->dualCasting);
        const uint32_t greetings = (&high->queueofGreetingsArray) ? high->queueofGreetingsArray.size : 0;
        BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, greetings);
        for (uint32_t i = 0; i < greetings; ++i)
            SaveGame_QueuedDialogType(high->queueofGreetingsArray.Items()[i], apSaveGameBuffer);
        const uint32_t known = (&high->knowledgeArray) ? high->knowledgeArray.size : 0;
        BGSSaveGameBuffer_SaveVariableSizedValue(apSaveGameBuffer, known);
        for (uint32_t i = 0; i < known; ++i) {
            const KnowledgeEntry& entry = high->knowledgeArray.Items()[i];
            BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, entry.formID, false);
            ActorKnowledge_SaveGame(entry.knowledge, apSaveGameBuffer);
        }
        BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &high->voiceState, 4, 4, false);
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, high->currentShout, false);
        BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &high->currentShoutVariation, 4, 4, false);
        apSaveGameBuffer->Write(high->voiceTimeElapsed);
        apSaveGameBuffer->Write(high->voiceRecoveryTime);
        apSaveGameBuffer->Write(high->healthRegenDelay);
        apSaveGameBuffer->Write(high->conditionRegenDelay);
        apSaveGameBuffer->Write(high->staminaRegenDelay);
        apSaveGameBuffer->Write(high->apRegenDelay);
        apSaveGameBuffer->Write(high->radsRegenDelay);
        apSaveGameBuffer->Write(high->stopShoutAudioManually);
        apSaveGameBuffer->Write(high->exclusiveTimer);
        BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &high->bumped, 4, 4, false);
        AITimeStamp_SaveGame(&high->bumpTimer, apSaveGameBuffer);
        AITimeStamp_SaveGame(&high->bumpReactionTimer, apSaveGameBuffer);
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, high->commandPackage, false);
        const uint32_t lastExtDoorActivatedHandle = high->lastExtDoorActivated;
        BGSSaveGameBuffer_SaveFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apSaveGameBuffer, &lastExtDoorActivatedHandle, false);
        FixedString* attackEvent;
        if (high->attackData) {
            attackEvent = &high->attackData->event;
        } else {
            if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
                BSFixedString_QEmptyString_local_static_guard |= 1;
                BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
                atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
            }
            attackEvent = &BSFixedString_QEmptyString_empty;
        }
        BGSSaveGameBuffer_SaveString(apSaveGameBuffer, BSFixedString_QString(attackEvent), false);
        void* actor = apSaveGameBuffer->GetActor();
        if (actor && Actor_ShouldSaveAnimationData(actor)) {
            apSaveGameBuffer->Write(true);
            apSaveGameBuffer->Write(high->pickNewIdle);
            BGSAnimationSystemUtils_SaveActiveDynamicIdlesForActor(actor, apSaveGameBuffer);
            BGSAnimationSystemUtils_SaveUnrecoverableSubgraphsForActor(actor, apSaveGameBuffer);
        } else {
            apSaveGameBuffer->Write(false);
        }
        apSaveGameBuffer->Write(high->speakingDeathLine);
        apSaveGameBuffer->Write(high->fistsDrawn);
        apSaveGameBuffer->Write(high->freezeGraphLocomotionChannels);
        apSaveGameBuffer->Write(high->freezeGraphLocomotionEvents);
        apSaveGameBuffer->Write(high->lastGraphAllowRotation);
        apSaveGameBuffer->Write(high->lastGraphDriven);
        apSaveGameBuffer->Write(high->dyingTimer);
        apSaveGameBuffer->Write(high->activateDoor);
        apSaveGameBuffer->Write(high->inCommandState);
        apSaveGameBuffer->Write(high->randomEventID);
        SaveGame_ReanimateData(&high->myReanimateData, apSaveGameBuffer);
        AITimer_SaveGame(&high->updateDetectionTimer, apSaveGameBuffer);
        apSaveGameBuffer->Write(high->startedDialogue);
        apSaveGameBuffer->Write(middleHigh->stopIdleFailed);
        BGSSaveGameBuffer_SaveFormID(apSaveGameBuffer, high->activateTopicID, false);
        apSaveGameBuffer->Write(high->forceGreeting);
        apSaveGameBuffer->Write(high->queuedActivation);
        apSaveGameBuffer->Write(high->lightLevel);
        AITimeStamp_SaveGame(&high->lightLevelTimeStamp, apSaveGameBuffer);
        apSaveGameBuffer->Write(high->startingAggroRadius);
        apSaveGameBuffer->Write(high->procedureDoesEquip);
        AITimer_SaveGame(&high->gunState.updateTimer, apSaveGameBuffer);
        AITimeStamp_SaveGame(&high->gunState.changedTime, apSaveGameBuffer);
        apSaveGameBuffer->Write(high->tracerCounter);
        apSaveGameBuffer->Write(high->movementOutput.HandlerData_fMovementSpeed);
        BGSSaveGameBuffer_SaveData_NiPoint3A(apSaveGameBuffer, &high->movementOutput.movementRotation, 16, false);
        BGSSaveGameBuffer_SaveData_NiPoint3A(apSaveGameBuffer, &high->movementOutput.rotationSpeed, 16, false);
        apSaveGameBuffer->Write(high->movementOutput.velocity);
        apSaveGameBuffer->Write(high->movementOutput.angularVelocity);
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, high->lastCrippleValue, false);
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, high->outputModel, false);
        apSaveGameBuffer->Write(high->doingCommand);
        BGSSaveGameBuffer_SaveFormID_TESForm(apSaveGameBuffer, high->retrieveTarget, false);
        BGSSaveGameBuffer_SaveDataEndian(apSaveGameBuffer, &high->commandType, 4, 4, false);
        apSaveGameBuffer->Write(high->pCapLineFired);
        apSaveGameBuffer->Write(high->pCapVoiceFailsafeTimer);
        apSaveGameBuffer->Write(high->inWorkShopCommandState);
        apSaveGameBuffer->Write(high->tryTalkIdleTimer);
        apSaveGameBuffer->Write(high->tryTalk);
        apSaveGameBuffer->Write(high->processingForceEquip);
        apSaveGameBuffer->Write(high->pCapLinePlaying);
        const uint32_t queuedDialogueTargetHandle = high->queuedDialogueTarget;
        BGSSaveGameBuffer_SaveFormID_Actor_BSUntypedPointerHandle_21_5(apSaveGameBuffer, &queuedDialogueTargetHandle, false);
        apSaveGameBuffer->Write(high->donotInterruptAnimation);
        apSaveGameBuffer->Write(high->dialogueInterruptQueued);
        apSaveGameBuffer->Write(high->pCapLineFailed);
        apSaveGameBuffer->Write(high->itemEquipQueued);
    }

    apSaveGameBuffer->Write(middleHigh->scriptDeferredKill);
    apSaveGameBuffer->Write(middleHigh->lookAt);
    apSaveGameBuffer->Write(middleHigh->lookAtLocation);
}
}   // namespace ns_AIProcess_SaveGame

// @f4 0x140e3f8b0  game/ai/AIProcess_High.cpp:17835
namespace ns_AIProcess_LoadGame {
class AIProcess;
class Actor;
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct HighProcessData;
struct ReaderFormContext { uint32_t formID; uintptr_t reserved; void* form; };
class BGSLoadFormBuffer {
public:
    virtual void Reserved();
    virtual uint8_t GetVersion();
    uintptr_t bufferState[4];
    ReaderFormContext formContext;
};
typedef BGSLoadFormBuffer SaveReader;
struct __declspec(align(16)) NiPoint3A { float x, y, z, w; };
struct ActorMovementData {
    NiPoint3A movementRotation, rotationSpeed;
    float HandlerData_fMovementSpeed;
    float alignment[3];
    Point3 velocity, angularVelocity;
};
struct AITimer { float start, target; };
struct GunStateData { uintptr_t collisionRequest; AITimer updateTimer; float changedTime; };
struct RefObject {
    virtual ~RefObject();
    virtual void DeleteThis();
    long count;
    void DecRefCount() {
        if (!(_InterlockedDecrement(&count) & 0x3ff))
            DeleteThis();
    }
};
struct PointerHandle {
    uint32_t handle;
    PointerHandle() : handle(0) {}
    PointerHandle(uint32_t v) : handle(v) {}
    PointerHandle& operator=(uint32_t v) { handle = v; return *this; }
    operator uint32_t() const { return handle; }
};
struct AITimeStamp {
    float value;
    AITimeStamp() : value(-FLT_MAX) {}
    AITimeStamp& operator=(float v) { value = v; return *this; }
};
extern uint32_t BSUntypedPointerHandle_21_5_hNull;
extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
struct DetectionEvent {
    uint32_t level;
    Point3 position;
    AITimeStamp time;
    PointerHandle actor;
    DetectionEvent() {
        level = 0;
        position.x = NiPoint3_ZERO;
        position.y = NiPoint3_ZERO_y;
        position.z = NiPoint3_ZERO_z;
        time = -FLT_MAX;
        actor = BSUntypedPointerHandle_21_5_hNull;
    }
};
struct ReanimateData { uint32_t actor; void* spell; };
struct AttackData { uintptr_t referenceState[2]; FixedString event; };
struct EquippedItem { void* object; void* instance; void* slot; uint32_t index; void* data; };
struct KnowledgeEntry { uint32_t formID; void* knowledge; };
struct AvoidAreaStruct {
    Point3 avoidanceBounds[3];
    float expiration;
    void* reference;
    AvoidAreaStruct* next;
    AvoidAreaStruct() : expiration(FLT_MAX), reference(nullptr), next(nullptr) {}
};
struct ReferenceList { void* value; ReferenceList* next; explicit ReferenceList(void* item) : value(item), next(0) {} };
template<class T> struct ProcessArray : BSTArrayHeapAllocator, BSTArrayBase {
    T* Items() const { return static_cast<T*>(data); }
    T& operator[](uint32_t i) const { return static_cast<T*>(data)[i]; }
    static uint32_t Count(const ProcessArray* array) { return array ? array->size : 0; }
};
template<size_t Size> struct ProcessComponent { unsigned char storage[Size]; };
struct MiddleLowProcessData {
    int32_t hourPackageEvaluated;
};

struct MiddleHighProcessData {
    ProcessComponent<0x58> inventoryEventSource;
    void* poseBound;
    ProcessComponent<0x30> runOncePackage;
    ProcessArray<uint32_t> deadDetectList;
    ReferenceList refListChairBed;
    Point3 rotation;
    Point3 rotationSpeed;
    Point3 actorMountPosition;
    Point3 furniturePathPoint;
    Point3 lastSeenPosition;
    uint32_t bleedoutAttacker;
    uint32_t wardState;
    void* animResponse;
    ProcessComponent<0x18> commandedActors;
    void* damageRootNode[26];
    void* weaponBone;
    void* headNode;
    void* torsoNode;
    void* faceTargetSourceNode;
    void* faceNodeSkinned;
    void* lightingProperty;
    void* listItemstoEquipUnequip;
    void* lastHitData;
    void* headDeferredHideLimb;
    ProcessComponent<0x20> activeEffects;
    void* animationGraphManager;
    void* animationVariableCache;
    ProcessComponent<0x18> subGraphIdleManagerRoots;
    ProcessComponent<0x8> equippedItemsLock;
    ProcessArray<EquippedItem> equippedItems;
    ProcessComponent<0x18> clothExtraDataCache;
    ProcessComponent<0x18> subGraphHandles;
    ProcessComponent<0x20> currentDefaultSubGraphID;
    ProcessComponent<0x20> requestedDefaultSubGraphID;
    ProcessComponent<0x20> currentWeaponSubGraphID;
    ProcessComponent<0x20> requestedWeaponSubGraphID;
    void* stanceData;
    ProcessComponent<0x18> nodeLocationArray;
    float stanceHeightArray[6][2];
    float headHeightOffset;
    uint32_t currentFurniture;
    uint32_t occupiedFurniture;
    void* currentIdle;
    uint32_t commandingActor;
    void* furnitureIdle;
    void* faceAnimationData;
    void* currentPackageSpell;
    void* lastBoundWeapon;
    void* charController;
    void* penetrationDetectUtil;
    void* bodyPartPreload;
    void* lastIdlePlayed;
    void* perkData;
    Point3 lookAtLocation;
    float pursueTimer;
    float furnitureAngle;
    float furnitureEntryFootstepDeltaTarget;
    float packageIdleTimer;
    float equippedWeight;
    float desiredSpeed;
    float animationSpeed;
    float bleedoutTimer;
    float bleedoutRate;
    float bleedoutMaxHealth;
    float maxWardPower;
    float animGraphEventTimeout;
    float torchEvalTimer;
    float alphaMult;
    float scriptRefractPower;
    float sleepingTimer;
    float deferredKillTimer;
    float killMoveTimer;
    float staggerTimer;
    float mountDismountSafetyTimer;
    float rangeWaypointIdleTimer;
    int32_t packageIdleNumber;
    int32_t reservationSlot;
    ProcessComponent<0x8> currentFurnitureSubgraphID;
    uint32_t currentFurnitureMarkerID;
    uint32_t occupiedFurnitureMarkerID;
    uint64_t nextExtraArrow3DUpdate;
    uint32_t deferredKill;
    uint32_t flareFlags;
    uint32_t useItem;
    int16_t animActionSuccess;
    uint16_t update3DModel;
    int8_t weaponCullCounter;
    int8_t archetypeChangeType;
    bool animWeaponCull;
    bool aimingTarget;
    bool doneClothesChange;
    bool pickPackIdle;
    bool doneOnce;
    bool refreshFlareFlags;
    bool pickPocketed;
    bool summonedCreature;
    bool forceNextUpdate;
    bool playedBeginIdles;
    bool playedEndIdles;
    bool quickPlacement;
    bool beenAttacked;
    bool alwaysHit;
    bool doNoDamage;
    bool soulTrapped;
    bool lookAt;
    bool eating;
    bool calcLight;
    bool preventCombat;
    bool dyingFromBleedout;
    bool fleeing;
    bool instantGetOut;
    bool hostileGuard;
    bool stopIdleFailed;
    bool killQueued;
    bool ragdollInstant;
    bool scriptDeferredKill;
    bool furnitureEntryLeftFootFirst;
    bool furnitureAnimationPlayed;
    bool queuedInstantInteractionAnimation;
    bool queuedModifyInitialAnimationPose;
    bool avoidPlayer;
    bool usingPathingFaceTargetWhileTrackingOutOfRange;
};

struct HighProcessData {
    void* nonMorphChannelsInstance;
    GunStateData gunState;
    ProcessComponent<0x20> replayDelay;
    uint32_t voiceState;
    void* currentShout;
    uint32_t currentShoutVariation;
    float voiceTimeElapsed;
    float voiceRecoveryTime;
    float healthRegenDelay;
    float conditionRegenDelay;
    float staminaRegenDelay;
    float apRegenDelay;
    float radsRegenDelay;
    void* sandBoxLocation;
    ProcessComponent<0x18> lastSpokenToArray;
    ProcessComponent<0x38> animSequencer;
    Point3 pathingCurrentMovementSpeed;
    Point3 pathingCurrentRotationSpeed;
    Point3 pathingDesiredPosition;
    Point3 pathingDesiredOrientation;
    Point3 pathingDesiredMovementSpeed;
    Point3 pathingDesiredRotationSpeed;
    ProcessComponent<0x10> pathingIdleSelectionEnums;
    ActorMovementData movementOutput;
    float motionFeedbackTimer;
    float lastBumpDirection;
    uint32_t lastExtDoorActivated;
    float activationHeight;
    ReanimateData myReanimateData;
    uint32_t CRCA[3];
    uint8_t currentMovementTypeAlignment[4];
    ProcessComponent<0x80> currentMovementType;
    uint32_t fadeState;
    float fadeAlpha;
    void* teleportFadeRef;
    float elevatorFadeTimer;
    uint32_t headTrackingTargets[6];
    bool headTrackingTargetFlags[6];
    float headTrackTargetTimer;
    Point3 headTrackTargetOffset;
    float headTrackHoldOffsetHoldTimer;
    float headTrackTargetOffsetTimer;
    uint32_t eyeTrackHandle;
    uint32_t lastTarget;
    uint32_t pathLookAtTarget;
    ProcessComponent<0x30> cachedPathingLocation;
    void* cachedPathingLocationNavmesh;
    ProcessComponent<0x8> cachedPathingLocationLock;
    float prevTailPitchChange;
    float cachedActorHeight;
    float bumpTimer;
    float bumpReactionTimer;
    uint32_t bumped;
    float takeBackTimer;
    AvoidAreaStruct* avoidAreas;
    float avoidWaitTimer;
    uint32_t playerActionReactionType;
    FixedString strVoiceSubtitle;
    ProcessArray<KnowledgeEntry> knowledgeArray;
    ProcessComponent<0x8> knowledgeLock;
    ProcessArray<void*> queueofGreetingsArray;
    AttackData* attackData;
    Point3 locationOffsetByWaterPoint;
    void* outputModel;
    uint32_t activateTopicID;
    float distanceSqFromPlayer;
    Point3 deathForceDirection;
    float deathForce;
    float staggerDirection;
    float staggerMagnitude;
    float lastAngleToCamera;
    float talkTimer;
    float detectListTimer;
    float idleChatterTimer;
    float clearTalkToListTimer;
    float maxAlpha;
    float packageEvalTimer;
    float useItemTimer;
    float procedureEvalTimer;
    float checkToTalkTimer;
    uint32_t randomEventID;
    void* node;
    float delayTimer;
    float distanceMoved;
    float turnTime;
    float evaluateAcquireTimer;
    int16_t lastDetection;
    Point3 leftWeaponLastPos;
    Point3 rightWeaponLastPos;
    uint32_t greetActor;
    float soundDelay;
    ProcessComponent<0x8> soundHandle[2];
    float greetingTimer;
    float exclusiveTimer;
    float idleTimer;
    float detectGreetTimer;
    float breathTimer;
    float voiceTimer;
    float dyingTimer;
    float awarePlayerTimer;
    float helloTimer;
    void* lastGreeting;
    void* nextGreeting;
    void* idleToPlay;
    void* talkIdle;
    FixedString loadingDynamicIdleFilename;
    uint32_t idleTarget;
    void* commandPackage;
    void* greetTopic;
    uint32_t dialogTarget;
    void* faceGenGeomHandle;
    float scriptPackageEndTime;
    void* lastCrippleValue;
    float healthBarAlphaValue;
    void* healthBarNode;
    float actorHealthPercentage;
    float healthBarEmittanceValue;
    int32_t numberGuardsPursuing;
    float reEquipArmorTimer;
    void* leveledSpellList;
    float detectionModifier;
    float detectionModifierTimer;
    float lightLevel;
    float sceneHeadTrackTimer;
    float pCapVoiceFailsafeTimer;
    float lightLevelTimeStamp;
    void* lipSynchAnim;
    float lipTime;
    float activateDoorFailedTimer;
    uint32_t detectionCounter;
    DetectionEvent* actorsGeneratedDetectionEvent;
    void* detectionListener;
    AITimer updateDetectionTimer;
    void* pathingRequest;
    ProcessComponent<0x18> queuedActions;
    ProcessComponent<0x18> queuedAdjustments;
    ProcessComponent<0x18> lastQueuedAdjustments;
    Point3 animationDelta;
    Point3 animationAngleMod;
    float animationUpdateDeltaTime;
    float absorbVisualTimer;
    float hitReactionTimer;
    float holdFaceTimer;
    float tryTalkIdleTimer;
    uint16_t tryTalk;
    void* crimeToReactTo;
    uint8_t lastTurnDir;
    uint8_t lastTurn;
    uint8_t tracerCounter;
    uint32_t commandType;
    void* retrieveTarget;
    uint32_t queuedDialogueTarget;
    bool processGreetSayTo;
    bool checkDeadTalk;
    bool skippedUpdate;
    bool automaticFireAtLeastOne;
    bool greetingFlag;
    bool pickNewIdle;
    bool skipVoiceEndIdleStop;
    bool weaponAlertDrawn;
    bool dialoguewithPlayer;
    bool inCommandState;
    bool inWorkShopCommandState;
    bool continuingPackageforPC;
    bool activateAnim;
    bool stop;
    bool unequippedArmorToSwim;
    bool allowForceReadyWeapon;
    bool activateReady;
    bool dualCasting;
    bool plantedExplosive;
    bool approachingAutoTeleportDoor;
    bool allowDeathForce;
    bool arrested;
    bool forceGreeting;
    bool queuedActivation;
    bool isDoingSayTo;
    bool hiding;
    bool stopShoutAudioManually;
    bool farGeometry;
    bool procedureDoesEquip;
    bool forceRotate;
    bool speakingDeathLine;
    bool fistsDrawn;
    bool freezeGraphLocomotionChannels;
    bool freezeGraphLocomotionEvents;
    bool lastGraphAllowRotation;
    bool lastGraphDriven;
    bool activateDoor;
    bool startedDialogue;
    bool startingAggroRadius;
    bool playerActivated;
    bool itemEquipQueued;
    bool doingCommand;
    bool pCapLineFired;
    bool updateMovmentTypeCacheQueued;
    bool hasGreetingIdleChatterTicket;
    bool processingForceEquip;
    bool pCapLinePlaying;
    bool faceGenLoadPending;
    bool donotInterruptAnimation;
    bool dialogueInterruptQueued;
    bool pCapLineFailed;
    bool pathingRequestQuickTurn;
};

class AIProcess {
public:
    void LoadGame(Actor& arActor, BGSLoadFormBuffer* apLoadGameBuffer);
    PointerHandle GetIdleTarget() const {
        const uint32_t& ref = high ? high->idleTarget : BSUntypedPointerHandle_21_5_hNull;
        return PointerHandle(ref);
    }
    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
    HighProcessData* high;
    ProcessComponent<0x30> currentPackage;
    float hourLastProcessed;
    float timeAdjustmentsMade;
    uint32_t dateLastProcessed;
    void* cachedValues;
    int32_t numberItemsActivate;
    ReferenceList objectList;
    ReferenceList genericLocationsList;
    void* acquireObject;
    void* savedAcquireObject;
    float essentialDownTimer;
    float deathTime;
    float trackedDamage;
    void* itemBeingUsed;
    AITimer combatDelayTimer;
    uint32_t followTarget;
    uint32_t target;
    uint32_t genericLocation;
    uint32_t genericSecondLocation;
    void* targetFormList;
    uint32_t currentSpeakingTopicID;
    uint32_t patrolLocation;
    uint32_t idleTarget;
    int16_t formListNumb;
    char lowProcessFlags;
    char processLevel;
    bool skippedTimeStampForPathing;
    bool ignoringCombat;
    bool endAlarmOnActor;
    bool escortingPlayer;
    bool updateEditorDeadModel;
    bool editorDeadActive;
    bool initializingPosition;
};

static_assert(sizeof(AIProcess) == 0xe8, "Process record layout");
static_assert(offsetof(MiddleHighProcessData, scriptDeferredKill) == 0x4b5, "Middle-high process layout");
static_assert(offsetof(HighProcessData, pathingRequestQuickTurn) == 0x59f, "High process layout");
static_assert(sizeof(EquippedItem) == 0x28, "Equipped item layout");

extern void BGSLoadGameBuffer_LoadFormID(SaveReader*, void*);
struct PackageState;
extern __declspec(thread) int32_t etMemContextS;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern void MemoryManager_UpdateInitState(MemoryManager*, int32_t*);
extern void* MemoryManager_Allocate(MemoryManager*, size_t, size_t, bool);
extern PackageState* CachedValues_ctor(void*);
extern void CachedValues_LoadGame(PackageState*, SaveReader*);
extern void ActorPackage_LoadGame(void*, SaveReader*);
extern void BGSLoadGameBuffer_LoadDataEndian(SaveReader*, void*, uint32_t, uint32_t);
extern float fEssentialDeathTime_uValue_str;

class TESBoundObject : public TESForm {};
class BGSListForm : public TESForm {};
class TESObjectREFR : public TESForm, public RefObject {};
class Actor : public TESObjectREFR {};
class MagicItem : public TESForm {};
class TESIdleForm : public TESForm {};
class TESShout : public TESForm {};
class TESPackage : public TESForm {};
class ActorValueInfo : public TESForm {};
class BGSSoundOutput : public TESForm {};
extern TESForm* TESForm_GetFormByNumericID(uint32_t);
extern uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(SaveReader*);
extern void AITimer_LoadGame(void*, SaveReader*);

template<class T> inline T* ReadForm(SaveReader* reader) {
    uint32_t id = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &id);
    return dynamic_cast<T*>(TESForm_GetFormByNumericID(id));
}

extern uint32_t BSUntypedPointerHandle_21_5_hNull;
void BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(uint32_t*, Actor*);
void BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(uint32_t*, TESObjectREFR*);
inline uint32_t GetHandle(TESObjectREFR* object) {
    uint32_t result;
    if (object && !(object->count & 0x3ff))
        result = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_CreateHandle(&result, object);
    return result;
}
inline uint32_t GetHandle(Actor* actor) {
    uint32_t result;
    if (actor && !(actor->count & 0x3ff))
        result = BSUntypedPointerHandle_21_5_hNull;
    else
        BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&result, actor);
    return result;
}
template<class T> inline void ReadFormInto(SaveReader* reader, void*& destination) {
    destination = ReadForm<T>(reader);
}
template<class T> inline void ReadFormInto(SaveReader* reader, void*& destination, uint32_t& id) {
    id = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &id);
    destination = dynamic_cast<T*>(TESForm_GetFormByNumericID(id));
}
template<class T> inline void ReadHandleInto(SaveReader* reader, uint32_t& destination) {
    destination = GetHandle(ReadForm<T>(reader));
}
template<class T> inline void ReadHandleInto(SaveReader* reader, uint32_t& destination, uint32_t& id) {
    id = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &id);
    destination = GetHandle(dynamic_cast<T*>(TESForm_GetFormByNumericID(id)));
}
inline void* Allocate(size_t size) {
    if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, size, 0, false);
}
void BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(SaveReader*, uint32_t*);
void BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(SaveReader*, uint32_t*);
void BSTArray_SetSize_Actor(ProcessArray<uint32_t>*, uint32_t);
void AIProcess_Set3DUpdateFlag(AIProcess*, uint32_t);
void ActiveEffectList_Load(void*, SaveReader*);
void MiddleHighUtil_LoadQueuedItems(void*, uint32_t, SaveReader*);
void BSTArray_EquippedItem_BSTArrayHeapAllocator_SetSize(ProcessArray<EquippedItem>*, uint32_t);
void EquippedItem_LoadGame(EquippedItem*, SaveReader*);
void BSTArray_EquippedItem_BSTArrayHeapAllocator_Remove(ProcessArray<EquippedItem>*, uint32_t, uint32_t);
void AITimeStamp_LoadGame(void*, SaveReader*);
void* BGSLoadFormData_GetActor(void*);
struct LipAnimation { virtual ~LipAnimation(); long refCount; volatile uint32_t flags; };
void BSResource_EntryQueue_Push_LipSynchAnim(void*, void*);
template <uint32_t N>
struct EntryBucketQueue {
    ProcessArray<void*> buckets[N];
    uint32_t currentBucket;
    void Push(void* entry, bool defer = true) {
        uint32_t index = currentBucket;
        if (defer)
            index += N - 1;
        BSResource_EntryQueue_Push_LipSynchAnim(&buckets[index & (N - 1)], entry);
    }
};
struct AnimationManager {
    char prefix[0x2700];
    EntryBucketQueue<2> releaseQueue;
};
extern AnimationManager* BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);
struct BSSoundHandle {
    union { uint32_t soundID; struct { uint16_t lo; uint16_t hi; }; };
    bool assumeSuccess;
    uint8_t state;
    BSSoundHandle() : lo(0xffff), hi(0xffff), assumeSuccess(false), state(0) {}
};
void NonMorphFaceManagement_SpeakSound(HighProcessData*, void**, BSSoundHandle);
inline void ReleaseAnimation(void* object) {
    if (object) {
        auto manager = BSTSingletonSDMBase_pinstanceS_LipSynchAnimDB;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(object))
            manager->releaseQueue.Push(object);
    }
}
class DialogueItem {
public:
    DialogueItem() throw();
    char pad[0x40];
    static void* operator new(size_t size) { return Allocate(size); }
};
void DialogueItem_LoadGame(void*, SaveReader*);
struct PathingStreamLoadGame { void* dispatch; SaveReader* reader; };
void PathingStreamLoadGame_ctor(PathingStreamLoadGame*, SaveReader*);
void BSPathingAvoidNode_Read(AvoidAreaStruct*, PathingStreamLoadGame*);
void PathingStreamLoadGame_dtor(PathingStreamLoadGame*);
extern float NiPoint3_ZERO, NiPoint3_ZERO_y, NiPoint3_ZERO_z;
extern void* pSaveLoadGame;
void BGSSaveLoadGame_QueueSubBuffer(void*, unsigned, SaveReader*, bool);
bool BSTArrayHeapAllocator_Allocate(void*, uint32_t, unsigned);
bool BSTArrayHeapAllocator_Reallocate(void*, uint32_t, uint32_t, unsigned, unsigned, unsigned);
inline void ResizeGreetings(ProcessArray<void*>& queue, uint32_t greetings) {
    if (greetings == 0) {
        if (queue.data) queue.size = 0;
    } else if (greetings != queue.size) {
        if (greetings > queue.capacity) {
            bool ok = !queue.capacity
                ? BSTArrayHeapAllocator_Allocate(&queue, greetings, 8)
                : BSTArrayHeapAllocator_Reallocate(&queue, greetings, queue.size, 0, 0, 8);
            if (!ok) return;
        }
    }
    queue.size = greetings;
}
void LoadGame_QueuedDialogType(void*, SaveReader*);
void BSTArray_SetSize_ActorKnowledge(ProcessArray<KnowledgeEntry>*, uint32_t);
RefObject* ActorKnowledge_ctor(void*);
void ActorKnowledge_LoadGame(void*, SaveReader*);
void BSTArrayInternal_SwapElements(void*, void*, void*, unsigned);
void ArrayQuickSortRecursive_ActorKnowledge(ProcessArray<KnowledgeEntry>*, void*, unsigned, unsigned);
void BSFixedString_ctor(FixedString*);
void BSFixedString_ctor_char(FixedString*, const char*);
void BSFixedString_dtor(FixedString*);
void BGSLoadGameBuffer_LoadStringA_BSFixedString(SaveReader*, FixedString*);
extern FixedString BSFixedString_QEmptyString_empty;
extern uint32_t BSFixedString_QEmptyString_local_static_guard;
extern void atexit_BSFixedString_QEmptyString_empty();
void atexit_atonexit(void(*)());
void** Actor_GetAttackDataMap(void*);
void BGSAttackDataMap_FindAttackData(void*, FixedString*, AttackData**);
void MiddleHighUtil_ClearAnimationInfo(MiddleHighProcessData*);
void BGSAnimationSystemUtils_LoadActiveDynamicIdlesForActor(void*, SaveReader*);
void BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor(void*, SaveReader*);
struct MemoryContext {
    int32_t previous;
    void Enter(int32_t next) { previous = etMemContextS; etMemContextS = next; }
    void Leave() { etMemContextS = previous; }
};

template<class T> struct NiPointer {
    T* ptr;
    NiPointer() : ptr(nullptr) {}
    void Assign(T* p) {
        if (ptr != p) {
            if (p) _InterlockedIncrement(&p->count);
            T* old = ptr;
            ptr = p;
            if (old) old->DecRefCount();
        }
    }
    void Release() { if (ptr) ptr->DecRefCount(); }
};
struct HandleEntry { uint32_t flags; RefObject* object; };
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
inline bool GetSmartPointer(const PointerHandle& arHandle, NiPointer<TESObjectREFR>& arTarget) {
    const uint32_t handle = arHandle.handle;
    if (handle) {
        uint32_t index = handle & 0x1fffff;
        uint32_t age = handle & 0x3e00000;
        HandleEntry& slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
        if (slot.object) {
            arTarget.Assign(static_cast<TESObjectREFR*>(slot.object));
        }
        if (!(slot.flags & 0x4000000) || (slot.flags & 0x3e00000) != age ||
            (uint32_t(arTarget.ptr->count) >> 11) != index) {
            arTarget.Assign(nullptr);
        }
    } else {
        arTarget.Assign(nullptr);
    }
    return arTarget.ptr != nullptr;
}
void AIProcess_SetupSpecialIdle(AIProcess*, void*, uint32_t, void*, bool, void*);
void BGSLoadGameBuffer_LoadData_NiPoint3A(SaveReader*, void*, uint32_t);

// src: PC_PDB_2019 0x140e3f8b0
void AIProcess::LoadGame(Actor& arActor, BGSLoadFormBuffer* apLoadGameBuffer)
{
    AIProcess* process = this;
    void* owner = &arActor;
    {
        MemoryContext previousContext;
        previousContext.Enter(111);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->hourLastProcessed, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->dateLastProcessed, 4, 4);
        bool bcachedValuesExist = false;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bcachedValuesExist, 1, 1);
        if (bcachedValuesExist) {
            void*& package = process->cachedValues;
            if (!package) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, 0x60, 0, false);
                package = storage ? CachedValues_ctor(storage) : 0;
            }
            CachedValues_LoadGame(static_cast<PackageState*>(package), apLoadGameBuffer);
        }
        ActorPackage_LoadGame(&process->currentPackage, apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->lowProcessFlags, 1, 1);
        float& timer = process->essentialDownTimer;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &timer, 4, 4);
        if (!(fEssentialDeathTime_uValue_str >= timer))
            timer = 0.0f;

        process->itemBeingUsed = ReadForm<TESBoundObject>(apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->numberItemsActivate, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->deathTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->trackedDamage, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->skippedTimeStampForPathing, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->formListNumb, 2, 2);
        AITimer_LoadGame(&process->combatDelayTimer, apLoadGameBuffer);
        process->targetFormList = ReadForm<BGSListForm>(apLoadGameBuffer);

        ReferenceList& head = process->genericLocationsList;
        uint32_t locCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        for (uint32_t i = 0; i < locCount; ++i) {
            TESObjectREFR* reference = ReadForm<TESObjectREFR>(apLoadGameBuffer);
            if (!reference)
                continue;
            if (head.value) {
                if (MemoryManager_Instance_uiinitFence != 2)
                    MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
                void* storage = MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, sizeof(ReferenceList), 0, false);
                ReferenceList* prior = storage ? new (storage) ReferenceList(head.value) : 0;
                prior->next = head.next;
                head.next = prior;
                head.value = reference;
            } else {
                head.value = reference;
            }
        }
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->ignoringCombat, 1, 1);
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &process->currentSpeakingTopicID);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->initializingPosition, 1, 1);
        previousContext.Leave();
    }

    if (!process->middleLow)
        return;
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleLow->hourPackageEvaluated, 4, 4);
    if (!process->middleHigh)
        return;
    MemoryContext middleContext;
    middleContext.Enter(110);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->alphaMult, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->scriptRefractPower, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->useItem, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->beenAttacked, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->lastSeenPosition, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->equippedWeight, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->currentFurnitureMarkerID, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->doneOnce, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->pickPocketed, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->doneClothesChange, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->pursueTimer, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->summonedCreature, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->animActionSuccess, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->reservationSlot, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->aimingTarget, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->packageIdleNumber, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->packageIdleTimer, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->playedBeginIdles, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->playedEndIdles, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->pickPackIdle, 1, 1);
    ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->middleHigh->lastIdlePlayed);
    ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->middleHigh->currentIdle);
    BGSLoadGameBuffer_LoadFormID_Actor_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &process->middleHigh->commandingActor);
    BGSLoadGameBuffer_LoadFormID_TESObjectREFR_BSUntypedPointerHandle_21_5(apLoadGameBuffer, &process->middleHigh->currentFurniture);
    ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->middleHigh->furnitureIdle);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->actorMountPosition, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furniturePathPoint, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furnitureAngle, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furnitureEntryFootstepDeltaTarget, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furnitureEntryLeftFootFirst, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->queuedInstantInteractionAnimation, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->quickPlacement, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->animGraphEventTimeout, 4, 4);
    const uint32_t deadCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_SetSize_Actor(&process->middleHigh->deadDetectList, deadCount);
    for (uint32_t i = 0; i < deadCount; ++i)
        ReadHandleInto<Actor>(apLoadGameBuffer, process->middleHigh->deadDetectList[i]);
    ActorPackage_LoadGame(&process->middleHigh->runOncePackage, apLoadGameBuffer);
    AIProcess_Set3DUpdateFlag(process, RESET_MODEL);
    ActiveEffectList_Load(&process->middleHigh->activeEffects, apLoadGameBuffer);
    ReadFormInto<MagicItem>(apLoadGameBuffer, process->middleHigh->currentPackageSpell);
    uint32_t equipCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    MiddleHighUtil_LoadQueuedItems(&process->middleHigh->listItemstoEquipUnequip, equipCount, apLoadGameBuffer);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->bleedoutRate, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->bleedoutTimer, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->bleedoutMaxHealth, 4, 4);
    ReadHandleInto<Actor>(apLoadGameBuffer, process->middleHigh->bleedoutAttacker);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->wardState, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->maxWardPower, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->soulTrapped, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->deferredKill, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->doNoDamage, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->preventCombat, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->dyingFromBleedout, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->eating, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->fleeing, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->hostileGuard, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->furnitureAnimationPlayed, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->occupiedFurnitureMarkerID, 4, 4);
    ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->middleHigh->occupiedFurniture);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->weaponCullCounter, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->animWeaponCull, 1, 1);
    if (apLoadGameBuffer->GetVersion() >= 0x21) {
        uint8_t archtypeChangeType;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &archtypeChangeType, 1, 1);
        process->middleHigh->archetypeChangeType = archtypeChangeType;
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->avoidPlayer, 1, 1);
    auto& equipped = process->middleHigh->equippedItems;
    if (EquippedItem* items = equipped.Items()) {
        uint32_t count = equipped.size;
        for (uint32_t i = 0; i < count; ++i) {
            RefObject* data = static_cast<RefObject*>(items[i].data);
            if (data && !_InterlockedDecrement(&data->count)) data->DeleteThis();
            RefObject* instance = static_cast<RefObject*>(items[i].instance);
            if (instance && !_InterlockedDecrement(&instance->count)) delete instance;
        }
        equipped.Deallocate();
        equipped.size = 0;
    }
    uint32_t equippedCount = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
    BSTArray_EquippedItem_BSTArrayHeapAllocator_SetSize(&process->middleHigh->equippedItems, equippedCount);
    for (uint32_t i = 0; i < equippedCount; ++i) {
        EquippedItem& item = process->middleHigh->equippedItems.Items()[i];
        EquippedItem_LoadGame(&item, apLoadGameBuffer);
        if (!item.object) {
            BSTArray_EquippedItem_BSTArrayHeapAllocator_Remove(&process->middleHigh->equippedItems, i, 1);
            --equippedCount;
            --i;
        }
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->rotation, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->rotationSpeed, 12, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->desiredSpeed, 4, 4);
    if (apLoadGameBuffer->GetVersion() >= 0x11)
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->animationSpeed, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->usingPathingFaceTargetWhileTrackingOutOfRange, 1, 1);
    if (apLoadGameBuffer->GetVersion() >= 0xe)
        AITimeStamp_LoadGame(&process->middleHigh->rangeWaypointIdleTimer, apLoadGameBuffer);
    if (process->high) {
        MemoryContext highContext;
        highContext.Enter(109);
        void* savedActor = BGSLoadFormData_GetActor(&apLoadGameBuffer->formContext);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->greetingFlag, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->continuingPackageforPC, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->activateAnim, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastDetection, 2, 2);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->packageEvalTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->soundDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->greetingTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->idleTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectGreetTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->awarePlayerTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectListTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->useItemTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->idleChatterTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->weaponAlertDrawn, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->rightWeaponLastPos, 12, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->leftWeaponLastPos, 12, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->fadeState, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->fadeAlpha, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->breathTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->talkTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->scriptPackageEndTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->stop, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->numberGuardsPursuing, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->unequippedArmorToSwim, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->reEquipArmorTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->forceRotate, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectionModifier, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectionModifierTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->checkDeadTalk, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lipTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->delayTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->distanceMoved, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->turnTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastTurn, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastTurnDir, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->evaluateAcquireTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->voiceTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastTurnDir, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastTurnDir, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->detectionCounter, 4, 4);
        process->high->detectionCounter %= 12;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->takeBackTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->processGreetSayTo, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->maxAlpha, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->checkToTalkTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->headTrackTargetTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->prevTailPitchChange, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->plantedExplosive, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->approachingAutoTeleportDoor, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->arrested, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->avoidWaitTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->hiding, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->isDoingSayTo, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->clearTalkToListTimer, 4, 4);
        uint8_t blipQueuedAway;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &blipQueuedAway, 1, 1);
        bool bhasLipSyncAnim = false;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bhasLipSyncAnim, 1, 1);
        bool lipQueuedAway = false;
        if (process->high && process->high->lipSynchAnim) {
            uint32_t state = static_cast<LipAnimation*>(process->high->lipSynchAnim)->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
                lipQueuedAway = true;
        }
        if (lipQueuedAway || bhasLipSyncAnim) {
            if (HighProcessData* h = process->high) {
                if (h->lipSynchAnim && h->nonMorphChannelsInstance) {
                    void* old = nullptr;
                    NonMorphFaceManagement_SpeakSound(h, &old, BSSoundHandle());
                    ReleaseAnimation(old);
                }
                h = process->high;
                void* current = h->lipSynchAnim;
                if (current) {
                    h->lipSynchAnim = nullptr;
                    ReleaseAnimation(current);
                }
            }
        }
        uint32_t greetActorID, teleportFadeID, lastTargetID, dialogTargetID;
        uint32_t idleToPlayID, idleTargetID, pathLookAtID, headTrackID;
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->greetActor, greetActorID);
        ReadFormInto<TESObjectREFR>(apLoadGameBuffer, process->high->teleportFadeRef, teleportFadeID);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->lastTarget, lastTargetID);
        ReadHandleInto<Actor>(apLoadGameBuffer, process->high->dialogTarget, dialogTargetID);
        ReadFormInto<TESIdleForm>(apLoadGameBuffer, process->high->idleToPlay, idleToPlayID);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->idleTarget, idleTargetID);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->pathLookAtTarget, pathLookAtID);
        for (uint32_t i = 0; i < 6; ++i) {
            ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->headTrackingTargets[i], headTrackID);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->headTrackingTargetFlags[i], 1, 1);
        }

        bool bhasGreetTopic = false;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bhasGreetTopic, 1, 1);
        if (bhasGreetTopic) {
            process->high->greetTopic = new DialogueItem();
            DialogueItem_LoadGame(process->high->greetTopic, apLoadGameBuffer);
        }
        uint32_t areas = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        process->high->avoidAreas = nullptr;
        while (areas > 0) {
            void* storage = Allocate(sizeof(AvoidAreaStruct));
            AvoidAreaStruct* area = storage ? new (storage) AvoidAreaStruct() : nullptr;
            PathingStreamLoadGame bounds;
            PathingStreamLoadGame_ctor(&bounds, apLoadGameBuffer);
            BSPathingAvoidNode_Read(area, &bounds);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &area->expiration, 4, 4);
            area->reference = ReadForm<TESObjectREFR>(apLoadGameBuffer);
            PathingStreamLoadGame_dtor(&bounds);
            area->next = process->high->avoidAreas;
            process->high->avoidAreas = area;
            --areas;
        }
        bool bhasDetectionEvent = false;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bhasDetectionEvent, 1, 1);
        if (bhasDetectionEvent) {
            if (!process->high->actorsGeneratedDetectionEvent) {
                void* storage = Allocate(sizeof(DetectionEvent));
                DetectionEvent* event = storage ? new (storage) DetectionEvent() : nullptr;
                process->high->actorsGeneratedDetectionEvent = event;
            }
            auto event = process->high->actorsGeneratedDetectionEvent;
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &event->level, 4, 4);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &event->position, 12, 4);
            AITimeStamp_LoadGame(&event->time, apLoadGameBuffer);
            event->actor = GetHandle(ReadForm<TESObjectREFR>(apLoadGameBuffer));
        }
        BGSSaveLoadGame_QueueSubBuffer(pSaveLoadGame, QUEUED_SUB_BUFFER_CHAR_CONTROLLER, apLoadGameBuffer, false);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->dualCasting, 1, 1);
        const uint32_t greetings = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        auto& queue = process->high->queueofGreetingsArray;
        ResizeGreetings(queue, greetings);
        for (uint32_t i = 0; i < greetings; ++i) {
            auto& slot = process->high->queueofGreetingsArray.Items()[i];
            void* greeting = Allocate(0x20);
            if (greeting)
                memset(greeting, 0, 0x20);
            slot = greeting;
            LoadGame_QueuedDialogType(greeting, apLoadGameBuffer);
        }
        uint32_t known = BGSLoadGameBuffer_LoadVariableSizedValue(apLoadGameBuffer);
        BSTArray_SetSize_ActorKnowledge(&process->high->knowledgeArray, known);
        for (uint32_t i = 0; i < known; ++i) {
            auto& entry = process->high->knowledgeArray.Items()[i];
            BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &entry.formID);
            void* storage = Allocate(0x58);
            RefObject* knowledge = storage ? ActorKnowledge_ctor(storage) : nullptr;
            auto old = static_cast<RefObject*>(entry.knowledge);
            if (old != knowledge) {
                if (knowledge) _InterlockedIncrement(&knowledge->count);
                entry.knowledge = knowledge;
                if (old && !_InterlockedDecrement(&old->count)) old->DeleteThis();
            }
            ActorKnowledge_LoadGame(entry.knowledge, apLoadGameBuffer);
        }
        auto& knowledge = process->high->knowledgeArray;
        if (knowledge.size > 1) {
            const uint32_t last = knowledge.size - 1;
            if (last > 0) {
                uint32_t left = 0, right = last;
                auto first = knowledge.Items();
                for (;;) {
                    auto items = knowledge.Items();
                    const auto pivot = first->formID;
                    do {
                        if (items[right].formID <= pivot)
                            break;
                        --right;
                    } while (left < right);
                    while (left < right && knowledge.Items()[left].formID <= pivot) ++left;
                    if (left >= right) break;
                    KnowledgeEntry tmp;
                    BSTArrayInternal_SwapElements(&knowledge.Items()[left], &knowledge.Items()[right], &tmp, sizeof(tmp));
                }
                KnowledgeEntry tmp;
                BSTArrayInternal_SwapElements(knowledge.Items(), &knowledge.Items()[right], &tmp, sizeof(tmp));
                char comparator;
                if (right > 0) ArrayQuickSortRecursive_ActorKnowledge(&knowledge, &comparator, 0, right - 1);
                if (right < knowledge.size - 1) ArrayQuickSortRecursive_ActorKnowledge(&knowledge, &comparator, right + 1, last);
            }
        }
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->voiceState, 4, 4);
        ReadFormInto<TESShout>(apLoadGameBuffer, process->high->currentShout);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->currentShoutVariation, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->voiceTimeElapsed, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->voiceRecoveryTime, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->healthRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->conditionRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->staminaRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->apRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->radsRegenDelay, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->stopShoutAudioManually, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->exclusiveTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->bumped, 4, 4);
        AITimeStamp_LoadGame(&process->high->bumpTimer, apLoadGameBuffer);
        AITimeStamp_LoadGame(&process->high->bumpReactionTimer, apLoadGameBuffer);
        ReadFormInto<TESPackage>(apLoadGameBuffer, process->high->commandPackage);
        ReadHandleInto<TESObjectREFR>(apLoadGameBuffer, process->high->lastExtDoorActivated);
        FixedString attackDataEvent;
        BSFixedString_ctor(&attackDataEvent);
        BGSLoadGameBuffer_LoadStringA_BSFixedString(apLoadGameBuffer, &attackDataEvent);
        if (!(BSFixedString_QEmptyString_local_static_guard & 1)) {
            BSFixedString_QEmptyString_local_static_guard |= 1;
            BSFixedString_ctor_char(&BSFixedString_QEmptyString_empty, "");
            atexit_atonexit(&atexit_BSFixedString_QEmptyString_empty);
        }
        if (attackDataEvent.data != BSFixedString_QEmptyString_empty.data)
            BGSAttackDataMap_FindAttackData(*Actor_GetAttackDataMap(savedActor), &attackDataEvent, &process->high->attackData);
        bool bloadData = true;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &bloadData, 1, 1);
        uint32_t diagK = process->high->idleTarget;
        if (bloadData) {
            MiddleHighUtil_ClearAnimationInfo(process->middleHigh);
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pickNewIdle, 1, 1);
            BGSAnimationSystemUtils_LoadActiveDynamicIdlesForActor(owner, apLoadGameBuffer);
            BGSAnimationSystemUtils_LoadUnrecoverableSubgraphsForActor(owner, apLoadGameBuffer);
            if (process->high->idleToPlay) {
                const uint32_t& handleRef = process->high ? process->high->idleTarget : BSUntypedPointerHandle_21_5_hNull;
                const uint32_t handle = handleRef;
                NiPointer<TESObjectREFR> target;
                if (handle) {
                    uint32_t index = handle & 0x1fffff;
                    uint32_t age = handle & 0x3e00000;
                    HandleEntry& slot = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
                    if (slot.object) {
                        target.Assign(static_cast<TESObjectREFR*>(slot.object));
                    }
                    if (!(slot.flags & 0x4000000) || (slot.flags & 0x3e00000) != age ||
                        (uint32_t(target.ptr->count) >> 11) != index) {
                        target.Assign(nullptr);
                    }
                }
                AIProcess_SetupSpecialIdle(process, owner, 0x35, process->high->idleToPlay, true, target.ptr);
                target.Release();
            }
        }
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->speakingDeathLine, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->fistsDrawn, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->freezeGraphLocomotionChannels, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->freezeGraphLocomotionEvents, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastGraphAllowRotation, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lastGraphDriven, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->dyingTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->activateDoor, 1, 1);
        process->high->procedureEvalTimer = 0;
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->inCommandState, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->randomEventID, 4, 4);
        auto& reanimate = process->high->myReanimateData;
        uint32_t reanimID;
        if (diagK != 0) reanimID = 0; else reanimID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &reanimID);
        reanimate.actor = GetHandle(dynamic_cast<Actor*>(TESForm_GetFormByNumericID(reanimID)));
        reanimate.spell = ReadForm<MagicItem>(apLoadGameBuffer);
        AITimer_LoadGame(&process->high->updateDetectionTimer, apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->startedDialogue, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->stopIdleFailed, 1, 1);
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &process->high->activateTopicID);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->forceGreeting, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->queuedActivation, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->lightLevel, 4, 4);
        AITimeStamp_LoadGame(&process->high->lightLevelTimeStamp, apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->startingAggroRadius, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->procedureDoesEquip, 1, 1);
        AITimer_LoadGame(&process->high->gunState.updateTimer, apLoadGameBuffer);
        AITimeStamp_LoadGame(&process->high->gunState.changedTime, apLoadGameBuffer);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->tracerCounter, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->movementOutput.HandlerData_fMovementSpeed, 4, 4);
        BGSLoadGameBuffer_LoadData_NiPoint3A(apLoadGameBuffer, &process->high->movementOutput.movementRotation, 16);
        BGSLoadGameBuffer_LoadData_NiPoint3A(apLoadGameBuffer, &process->high->movementOutput.rotationSpeed, 16);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->movementOutput.velocity, 12, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->movementOutput.angularVelocity, 12, 4);
        ReadFormInto<ActorValueInfo>(apLoadGameBuffer, process->high->lastCrippleValue);
        ReadFormInto<BGSSoundOutput>(apLoadGameBuffer, process->high->outputModel);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->doingCommand, 1, 1);
        void*& retrieveTarget = process->high->retrieveTarget;
        uint32_t retrieveID = 0;
        BGSLoadGameBuffer_LoadFormID(apLoadGameBuffer, &retrieveID);
        retrieveTarget = TESForm_GetFormByNumericID(retrieveID);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->commandType, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pCapLineFired, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pCapVoiceFailsafeTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->inWorkShopCommandState, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->tryTalkIdleTimer, 4, 4);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->tryTalk, 2, 2);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->processingForceEquip, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pCapLinePlaying, 1, 1);
        ReadHandleInto<Actor>(apLoadGameBuffer, process->high->queuedDialogueTarget);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->donotInterruptAnimation, 1, 1);
        BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->dialogueInterruptQueued, 1, 1);
        if (apLoadGameBuffer->GetVersion() >= 3)
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->pCapLineFailed, 1, 1);
        if (apLoadGameBuffer->GetVersion() >= 0x30)
            BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->high->itemEquipQueued, 1, 1);
        BSFixedString_dtor(&attackDataEvent);
        highContext.Leave();
    }
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->scriptDeferredKill, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->lookAt, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(apLoadGameBuffer, &process->middleHigh->lookAtLocation, 12, 4);
    middleContext.Leave();
}
}   // namespace ns_AIProcess_LoadGame

// @f4 0x140e438f0  game/ai/AIProcess_High.cpp:8078
namespace ns_AIProcess_StartNewPackage {
// src: PC_PDB_2019 0x140e438f0

class TESPackage;
class TESTopicInfo;
class TESIdleForm;
class AIProcess;

struct SmartPtr {
    TESObjectREFR* ptr;
};

struct MiddleHighProcessData {
    char reserved[0x49d];
    bool bIdleFlag;
};

struct NiRefObject {
    long m_uiRefCount;
    virtual void first();
    virtual void release();
};

class MiddleLowProcessData;
class HighProcessData;
class AIProcess {
public:
    void StartNewPackage(Actor* apActor, TESPackage* apPack);

private:
    MiddleLowProcessData* pMiddleLow;              // +0x00
    MiddleHighProcessData* pMiddleHigh; // +0x08
    HighProcessData* pHigh;                   // +0x10
};

extern "C" {
uint64_t TESObjectREFR_GetHandle(Actor* actor, void* outHandle);
bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint64_t handle, SmartPtr& outPtr);
void TESObjectREFR_Events_SendPackage(unsigned int value, SmartPtr& ptr, int eventType);
TESTopicInfo* TESPackage_GetOnBeginTopicInfo(TESPackage* pack, Actor* actor);
bool AIProcess_SetupSpecialIdle(AIProcess* process, Actor& actor, int defaultObject, TESIdleForm* idle, bool arg4, void* arg5);
void AIProcess_SetBeginIdlesPlayed(AIProcess* process, bool value);
void AIProcess_CalculateIgnoreCombatState(AIProcess* process, Actor* actor, TESPackage* pack);
bool AIProcess_ProcessGreet_TESTopic(AIProcess* process, Actor* actor, void* topic, TESTopicInfo* info, bool a, bool b, bool c, bool d);
}

void AIProcess::StartNewPackage(Actor* apActor, TESPackage* apPack)
{
    if (!apPack)
        return;

    unsigned int handleSlot;
    uint64_t handle = TESObjectREFR_GetHandle(apActor, &handleSlot);

    SmartPtr smartPtr;
    smartPtr.ptr = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(handle, smartPtr);

    TESObjectREFR_Events_SendPackage(((fields::Actor *)apPack)->iFormID, smartPtr, 0);

    TESObjectREFR* refr = smartPtr.ptr;
    if (refr) {
        NiRefObject* block = (NiRefObject*)((char*)refr + 0x20);
        long oldValue = _InterlockedExchangeAdd(&block->m_uiRefCount, -1) - 1;
        if ((oldValue & 0x3ff) == 0)
            block->release();
    }

    bool bHigh = false;
    if (pHigh) {
        bHigh = true;
        TESIdleForm* idle = *(TESIdleForm**)((char*)apPack + 0x78);
        if (idle) {
            AIProcess_SetupSpecialIdle(this, *apActor, DO_ACTION_IDLE, idle, bHigh, nullptr);
            AIProcess_SetBeginIdlesPlayed(this, bHigh);
        } else {
            pMiddleHigh->bIdleFlag = true;
        }
    }

    TESTopicInfo* info = TESPackage_GetOnBeginTopicInfo(apPack, apActor);
    if (info) {
        void* topic = *(void**)((char*)info + 0x20);
        AIProcess_ProcessGreet_TESTopic(this, apActor, topic, info, false, true, bHigh, false);
    }

    AIProcess_CalculateIgnoreCombatState(this, apActor, apPack);
}
}   // namespace ns_AIProcess_StartNewPackage

// @f4 0x140e43a10  game/ai/AIProcess_High.cpp:8111
namespace ns_AIProcess_ChangePackage {
// addr: 0x140e43a10
// src: public symbol name, PC_PDB_2019 0x140e43a10

class Actor;
class TESTopic;
class TESTopicInfo;
class TESIdleForm;
class TESObjectREFR;

struct Handle
{
    Handle() : m_uiHandle(0) {}
    Handle(const Handle& arRhs) : m_uiHandle(arRhs.m_uiHandle) {}
    uint32_t m_uiHandle;
};

class NiRefObject
{
public:
    virtual void Unk_00();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }

    volatile long m_uiRefCount;
    long m_uiPad;
};

class Form
{
public:
    virtual void Unk_00();

    uint8_t pad_08[0x0c];
    uint32_t formID;
    uint64_t pad_18;
};

struct Handle;
class TESObjectREFR : public Form, public NiRefObject
{
public:
    Handle TESObjectREFR_GetHandle();
};

class Actor : public TESObjectREFR
{
};

template <class T>
class Pointer;

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(const Handle& arHandle,
                              Pointer<TESObjectREFR>& arOut);

template <class T>
class Pointer
{
public:
    Pointer() : m_pObject(0) {}
    template <class H>
    Pointer(const H& h) : m_pObject(0)
    {
        BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(h, *this);
    }

    T* m_pObject;
};

struct PackageEventAction
{
    TESIdleForm*  pIdle;
    TESTopic*     pTopic;
    TESTopicInfo* pTopicInfo;
};

class TESPackage : public Form
{
public:
    uint8_t pad_20[0x88];
    PackageEventAction OnChange;
};

class TESTopicInfo
{
public:
    uint8_t pad_00[0x20];
    TESTopic* pTopic;
};

extern "C" void TESObjectREFR_Events_SendPackage(unsigned int auiFormID,
                              const Pointer<TESObjectREFR>& arRef,
                              int aeType);
extern "C" TESTopicInfo* TESPackage_GetOnChangeTopicInfo(TESPackage* apPack,
                                                 Actor* apActor);

class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
class AIProcess
{
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;

    void AIProcess_ChangePackage(Actor* apActor, TESPackage* apPack);
};

extern "C" bool AIProcess_SetupSpecialIdle(AIProcess* apThis, Actor& arActor, int aeObject,
                              TESIdleForm* apIdle, bool abUnk,
                              TESObjectREFR* apTarget);
extern "C" bool AIProcess_ProcessGreet_TESTopic(AIProcess* apThis, Actor* apActor,
                              TESTopic* apTopic, TESTopicInfo* apInfo,
                              bool abUnk1, bool abUnk2, bool abUnk3, bool abUnk4);

void AIProcess::AIProcess_ChangePackage(Actor* apActor, TESPackage* apPack)
{
    if (!apPack)
        return;

    Pointer<TESObjectREFR> spActor(apActor->TESObjectREFR_GetHandle());
    TESObjectREFR_Events_SendPackage(apPack->formID, spActor, 2);
    if (spActor.m_pObject)
        spActor.m_pObject->DecRefCount();

    bool bHighProcess = false;
    if (pHigh)
    {
        TESIdleForm* pIdle = apPack->OnChange.pIdle;
        bHighProcess = true;
        if (pIdle)
            AIProcess_SetupSpecialIdle(this, *apActor, DO_ACTION_IDLE, pIdle, true, 0);
    }

    TESTopicInfo* pInfo = TESPackage_GetOnChangeTopicInfo(apPack, apActor);
    if (pInfo)
        AIProcess_ProcessGreet_TESTopic(this, apActor, pInfo->pTopic, pInfo, false, true, bHighProcess, false);
}
}   // namespace ns_AIProcess_ChangePackage

// @f4 0x140e43eb0  game/ai/AIProcess_High.cpp:8048
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset494(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[293];
    }
    return 0.0f;
}

// @f4 0x140e43ed0  game/ai/AIProcess_High.cpp:8054
void AIProcess_SetSceneHeadTrackTimer(uint64_t self, float afTime)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value1 == 0)) {
        *reinterpret_cast<float*>(value1 + 0x494) = afTime;
    }
}

// @f4 0x140e43ef0  game/ai/AIProcess_High.cpp:8061
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset498(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[294];
    }
    return 0.0f;
}

// @f4 0x140e43f10  game/ai/AIProcess_High.cpp:8067
namespace ns_AIProcess_SetPCapVoiceFailsafeTimer {
// AIProcess_SetPCapVoiceFailsafeTimer: sets the float at +0x498 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t pLastGreeting;  // 400
    uint64_t pNextGreeting;  // 408
    uint64_t pIdleToPlay;  // 410
    uint64_t pTalkIdle;  // 418
    uint64_t LoadingDynamicIdleFilename;  // 420
    uint64_t unk428;  // 428
    uint64_t pCommandPackage;  // 430
    uint64_t pGreetTopic;  // 438
    uint64_t unk440;  // 440
    uint64_t hFaceGenGeomHandle;  // 448
    uint64_t unk450;  // 450
    uint64_t pLastCrippleValue;  // 458
    uint64_t unk460;  // 460
    uint64_t spHealthBarNode;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t pLeveledSpellList;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    float    value;  // 498
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetPCapVoiceFailsafeTimer(float a_value);
};

void AIProcess::AIProcess_SetPCapVoiceFailsafeTimer(float afTime)
{
    if (pHigh) {
        pHigh->value = afTime;
    }
}
}   // namespace ns_AIProcess_SetPCapVoiceFailsafeTimer

// @f4 0x140e43f30  game/ai/AIProcess_High.cpp:8209
namespace ns_AIProcess_GetNumberGuardsArresting {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    int GetNumberGuardsArresting();
};

int AIProcess::GetNumberGuardsArresting() { return pHigh ? *(int*)(pHigh + 0x478) : 0; }
}   // namespace ns_AIProcess_GetNumberGuardsArresting

// @f4 0x140e43f50  game/ai/AIProcess_High.cpp:8215
struct AIProcess_ModNumberGuardsArresting_Data
{
    uint8_t unk000[0x478];
    int32_t total; // 0x478
};

// Reasoned: adds to the total of the optional data at 0x10.
struct AIProcess_ModNumberGuardsArresting_Owner
{
    void AIProcess_ModNumberGuardsArresting(int32_t amount);

    uint8_t             unk00[0x10];
    AIProcess_ModNumberGuardsArresting_Data* data; // 0x10
};

void AIProcess_ModNumberGuardsArresting_Owner::AIProcess_ModNumberGuardsArresting(int32_t amount)
{
    if (data)
        data->total += amount;
}

// @f4 0x140e43f70  game/ai/AIProcess_High.cpp:8221
namespace ns_AIProcess_SetNumberGuardsArresting {
// The part's setting at +0x478.  src: reasoned name
struct HighProcessData {
    char unknown000[0x478];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_SetNumberGuardsArresting(int value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetNumberGuardsArresting(int ivalue)
{
    if (pHigh)
        pHigh->setting = ivalue;
}
}   // namespace ns_AIProcess_SetNumberGuardsArresting

// @f4 0x140e447d0  game/ai/AIProcess_High.cpp:8270
namespace ns_AIProcess_SetArrested {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetArrested(bool v);
};

void AIProcess::SetArrested(bool abFlag) { if (pHigh) pHigh[0x581] = abFlag; }
}   // namespace ns_AIProcess_SetArrested

// @f4 0x140e447f0  game/ai/AIProcess_High.cpp:8276
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset581(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1409]) {
        return true;
    }
    return false;
}

// @f4 0x140e44890  game/ai/AIProcess_High.cpp:8313
namespace ns_AIProcess_SetBumped {
// The part's setting at +0x2c8.  src: reasoned name
struct HighProcessData {
    char unknown000[0x2c8];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_SetBumped(uint32_t value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetBumped(uint32_t aeFlag)
{
    if (pHigh)
        pHigh->setting = aeFlag;
}
}   // namespace ns_AIProcess_SetBumped

// @f4 0x140e448b0  game/ai/AIProcess_High.cpp:8319
namespace ns_AIProcess_GetBumped {
class HighProcessData;
struct AIProcess
{
    uint8_t unk00[0x10];
    HighProcessData* pHigh;
};

struct DataStruct
{
    uint8_t unk00[0x2c8];
    uint32_t unk2c8;
};

extern "C" uint32_t AIProcess_GetBumped(const AIProcess* self)
{
    void* data_ptr = self->pHigh;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk2c8;
    }
    else
    {
        return BUMP_TYPE_NONE;
    }
}
}   // namespace ns_AIProcess_GetBumped

// @f4 0x140e448d0  game/ai/AIProcess_High.cpp:8325
namespace ns_AIProcess_FillBumpTimer {
extern float fBumpReactionSmallWaitTimer_uValue_str;
extern float AITimer_fTimer;

struct HighProcessData
{
    uint8_t unk00[0x2c4];
    float   value; // 0x2c4
};

// Reasoned: sets the target's value to the base value plus the global offset.
struct AIProcess
{
    void AIProcess_FillBumpTimer();

    uint8_t           unk00[0x10];
    HighProcessData*    pHigh; // 0x10
};

void AIProcess::AIProcess_FillBumpTimer()
{
    if (pHigh)
        pHigh->value = AITimer_fTimer + fBumpReactionSmallWaitTimer_uValue_str;
}
}   // namespace ns_AIProcess_FillBumpTimer

// @f4 0x140e44900  game/ai/AIProcess_High.cpp:8332
extern "C" {
    extern float real_ff7fffff;
}

struct AIProcess_ClearBumpTimer_Object {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void AIProcess_ClearBumpTimer(AIProcess_ClearBumpTimer_Object* self) {
    uint64_t rdx_val = self->unk10;

    if (rdx_val != 0) {
        float val = real_ff7fffff;
        uint32_t* target = reinterpret_cast<uint32_t*>(rdx_val);
        target[0x2c4 / 4] = *reinterpret_cast<uint32_t*>(&val);
    }
}

// @f4 0x140e44ad0  game/ai/AIProcess_High.cpp:8380
namespace ns_AIProcess_GetFadeState {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    int GetFadeState();
};

int AIProcess::GetFadeState() { return pHigh ? *(int*)(pHigh + 0x220) : 0; }
}   // namespace ns_AIProcess_GetFadeState

// @f4 0x140e44af0  game/ai/AIProcess_High.cpp:8400
namespace ns_AIProcess_DoesFadeProhibitAction {
// The middle-high AI data.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct MiddleHighProcessData {
    uint8_t pad000[0x220];
    int32_t fadeState;  // src: reasoned
};

// An actor's AI state.  src: modding community (Buffout 4 PDB)
class AIProcess {
public:
    bool DoesFadeProhibitAction();

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;  // src: modding community
};

// True while the actor is fading (states 3 to 6).  src: modding community (Buffout 4 PDB, name); body src: reasoned
bool AIProcess::DoesFadeProhibitAction()
{
    bool prohibited = false;
    if (middleHigh) {
        switch (middleHigh->fadeState) {
        case 3:
        case 4:
        case 5:
        case 6:
            prohibited = true;
            break;
        }
    }
    return prohibited;
}
}   // namespace ns_AIProcess_DoesFadeProhibitAction

// @f4 0x140e44b20  game/ai/AIProcess_High.cpp:8424
namespace ns_AIProcess_FadeIn {
extern float real_3f800000;

void AIProcess_FadeIn(uint64_t self, uint64_t arg2, uint64_t abTeleport)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(value1 + 0x220);
    if ((value2 - 5) <= 1) {
        return;
    }
    const float value3 = real_3f800000;
    *reinterpret_cast<uint32_t*>(value1 + 0x220) = (static_cast<uint8_t>(abTeleport) != 0) ? 3 : 1;
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    *reinterpret_cast<uint64_t*>(value5 + 0x228) = static_cast<uint64_t>(0);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const float value8 = *reinterpret_cast<const float*>(value7 + 0x224);
    if (value3 > value8) {
        return;
    }
    *reinterpret_cast<uint32_t*>(value7 + 0x224) = 0;
    return;
}
}   // namespace ns_AIProcess_FadeIn

// @f4 0x140e450f0  game/ai/AIProcess_High.cpp:8417
namespace ns_AIProcess_GetFadeAlpha {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x224.  src: reasoned name
struct HighProcessData {
    char unknown000[0x224];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    float AIProcess_GetFadeAlpha() const;
};

// The part's value, or the default when there is no part.
float AIProcess::AIProcess_GetFadeAlpha() const
{
    return part ? part->value : 1.0f;
}
}   // namespace ns_AIProcess_GetFadeAlpha

// @f4 0x140e45120  game/ai/AIProcess_High.cpp:8639
struct AIProcess_SkipFadeIn_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" void AIProcess_SkipFadeIn(AIProcess_SkipFadeIn_Struct* self, void* obj)
{
    uint8_t* p = self->unk10;
    if (p == nullptr) {
        return;
    }
    uint32_t v = *reinterpret_cast<uint32_t*>(p + 0x220);
    v = v - 1;
    if ((v & 0xFFFFFFFD) != 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(p + 0x224) = 0x3F800000;
    uint8_t* q = self->unk10;
    *reinterpret_cast<uint32_t*>(q + 0x220) = 0;
    void** vtable = *reinterpret_cast<void***>(obj);
    typedef void (*Func)(void*);
    Func f = reinterpret_cast<Func>(vtable[0x7D8 / 8]);
    f(obj);
}

// @f4 0x140e45170  game/ai/AIProcess_High.cpp:8650
namespace ns_AIProcess_ForceFadeToNormal {
struct HighProcessData
{
    uint8_t unknown000[0x220];
    uint32_t eFadeState;
    uint32_t fFadeAlpha;
};

struct AIProcess
{
    uint8_t unknown000[0x10];
    HighProcessData* pHigh;
};

struct Actor
{
    virtual void unknown000();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void unknown028();
    virtual void unknown030();
    virtual void InitializeData();
    virtual void ClearData();
    virtual void Load();
    virtual void LoadPartial();
    virtual void LoadEdit();
    virtual void CreateDuplicateForm();
    virtual void AddChange();
    virtual void RemoveChange();
    virtual void FindInFileFast();
    virtual void CheckSaveGame();
    virtual void SaveGame();
    virtual void LoadGame();
    virtual void InitLoadGame();
    virtual void FinishLoadGame();
    virtual void Revert();
    virtual void InitItemImpl();
    virtual void GetRevertFile();
    virtual void GetDescriptionOwnerFile();
    virtual void GetSavedFormType();
    virtual void GetFormDetailedString();
    virtual void GetKnown();
    virtual void GetRandomAnim();
    virtual void GetPlayable();
    virtual void IsHeadingMarker();
    virtual void IsHeadtrackMarker();
    virtual void GetDangerous();
    virtual void QHasCurrents();
    virtual void GetObstacle();
    virtual void QIsLODLandObject();
    virtual void GetOnLocalMap();
    virtual void GetMustUpdate();
    virtual void SetOnLocalMap();
    virtual void GetIgnoredBySandbox();
    virtual void SetDelete();
    virtual void SetAltered();
    virtual void SaveObjectBound();
    virtual void LoadObjectBound();
    virtual void SavePreviewTransform();
    virtual void LoadPreviewTransform();
    virtual void IsBoundObject();
    virtual void IsObject();
    virtual void IsMagicItem();
    virtual void IsWater();
    virtual void unknown190();
    virtual void unknown198();
    virtual void GetRefCount();
    virtual void GetTextForParsedSubTag();
    virtual void Copy();
    virtual void BelongsInGroup();
    virtual void CreateGroupData();
    virtual void GetFormEditorIDLength();
    virtual void GetFormEditorID();
    virtual void SetFormEditorID();
    virtual void IsParentForm();
    virtual void IsParentFormTree();
    virtual void IsFormTypeChild();
    virtual void LoopingActivate();
    virtual void Activate();
    virtual void SetFormID();
    virtual void GetObjectTypeName();
    virtual void QAvailableInGame();
    virtual void GetObjectTemplate();
    virtual void GetPreviewTransform();
    virtual void GetSoundTagComponent();
    virtual void GetFilledSlots();
    virtual void GetFilledSlotsImpl();
    virtual void GetDesirability();
    virtual void Predestroy();
    virtual void PreModelLoaderQueueing();
    virtual void unknown260();
    virtual void unknown268();
    virtual void IsTalking();
    virtual void ForceEditorLocation();
    virtual void Update3DPosition();
    virtual void UpdateSoundCallBack();
    virtual void SetDialoguewithPlayer();
    virtual void AddDynamicIdleCRC();
    virtual void GetPreviousDynamicIdleCRCS();
    virtual void GetFullLODRef();
    virtual void SetFullLODRef();
    virtual void GetSequencer();
    virtual void QCanUpdateSync();
    virtual void GetAllowPromoteToPersistent();
    virtual void DoesFloat();
    virtual void CheckForCurrentAliasPackage();
    virtual void GetCurrentScene();
    virtual void SetCurrentScene();
    virtual void UpdateInDialogue();
    virtual void GetExclusiveBranch();
    virtual void SetExclusiveBranch();
    virtual void StopCurrentDialogue();
    virtual void FadeCurrentDialogue();
    virtual void PauseCurrentDialogue();
    virtual void ResumeCurrentDialogue();
    virtual void SetActorCause();
    virtual void GetActorCause();
    virtual void GetActorWidthOrRefDiameter();
    virtual void GetActorHeightOrRefBound();
    virtual void GetStartingAngle();
    virtual void GetStartingLocation();
    virtual void SetStartingPosition();
    virtual void UpdateRefLight();
    virtual void RemoveItem();
    virtual void AddWornOutfitImpl();
    virtual void AddWornItem();
    virtual void unknown380();
    virtual void unknown388();
    virtual void SetEquipStateLocked();
    virtual void SendContainerChangedEvent();
    virtual void UnequipArmorFromSlot();
    virtual void RemoveAllObjectsWorn();
    virtual void PostRemoveWornObject();
    virtual void Set3DUpdateFlag();
    virtual void ClearAll3DUpdateFlags();
    virtual void AdjustItemWeight();
    virtual void AddObjecttoContainer();
    virtual void GetLookingAtLocation();
    virtual void GetMagicCaster();
    virtual void GetMagicTarget();
    virtual void IsChild();
    virtual void GetTemplateActorBase();
    virtual void SetTemplateActorBase();
    virtual void GetFaceNodeSkinned();
    virtual void GetFaceNode();
    virtual void ClampToGround();
    virtual void DetachHavok();
    virtual void InitHavok();
    virtual void Load3D();
    virtual void Release3DRelatedData();
    virtual void Set3D();
    virtual void ShouldBackgroundClone();
    virtual void IsReadyForAttach();
    virtual void unknown458();
    virtual void unknown460();
    virtual void GetFullyLoaded3D();
    virtual void Is3rdPersonVisible();
    virtual void PopulateGraphProjectsToLoad();
    virtual void GetTESModel();
    virtual void GetVisualsRace();
    virtual void GetPhysicsTransform();
    virtual void GetBoundMin();
    virtual void GetBoundMax();
    virtual void GetBehaviorRootNameOverrides();
    virtual void GetBehaviorRootNameReplacement();
    virtual void GetBehaviorRootData();
    virtual void OnHeadInitialized();
    virtual void InitNonNPCAnimation();
    virtual void CheckAndFixSkinAndBoneOrder();
    virtual void ModifyAnimationUpdateData();
    virtual void ShouldSaveAnimationOnUnloading();
    virtual void ShouldSaveAnimationOnSaving();
    virtual void ShouldPerformRevert();
    virtual void UpdateAnimation();
    virtual void CollectPickNodes();
    virtual void unknown508();
    virtual void unknown510();
    virtual void GetCurrentBiped();
    virtual void SetBiped();
    virtual void AttachWeapon();
    virtual void RemoveWeapon();
    virtual void CreateInventoryList();
    virtual void DestroyInventoryList();
    virtual void SetRunsInLow();
    virtual void SetObjectReference();
    virtual void MoveHavok();
    virtual void GetLinearVelocity();
    virtual void ApplyMovementDelta();
    virtual void SetActionComplete();
    virtual void SetMovementComplete();
    virtual void Disable();
    virtual void ResetInventory();
    virtual void GetCurrent3D();
    virtual void unknown598();
    virtual void unknown5a0();
    virtual void unknown5a8();
    virtual void unknown5b0();
    virtual void OnAddCellPerformQueueReference();
    virtual void DoMoveToHigh();
    virtual void TryMoveToMiddleLow();
    virtual void TryChangeSkyCellActorsProcessLevel();
    virtual void SetDisplayGeometry();
    virtual void TryUpdateActorLastSeenTime();
    virtual void SaveGameTest();
    virtual void GetSaveParentCell();
    virtual void SetParentCell();
    virtual void IsDead();
    virtual void ProcessInWater();
    virtual void ApplyCurrent();
    virtual void GetDecalGroup();
    virtual void InitDefaultWornImpl();
    virtual void HasKeywordHelper();
    virtual void PlayPickUpSound();
    virtual void GetHeading();
    virtual void SetAvoidanceDisabled();
    virtual void DrawWeaponMagicHands();
    virtual void SetPosition();
    virtual void KillDying();
    virtual void Resurrect();
    virtual void PutActorInChairBedQuick();
    virtual void PutActorOnMountQuick();
    virtual void Update();
    virtual void UpdateNoAI();
    virtual void UpdateMotionDrivenState();
    virtual void UpdateCharacterControllerSimulationSettings();
    virtual void PotentiallyFixRagdollState();
    virtual void UpdateNonRenderSafe();
    virtual void ShouldHandleEquipNow();
    virtual void SetCrimeGoldValue();
    virtual void ModCrimeGoldValue();
    virtual void RemoveCrimeGoldValue();
    virtual void GetCrimeGoldValue();
    virtual void GoToPrison();
    virtual void ServePrisonTime();
    virtual void PayFine();
    virtual void GetCurrentEyeLevel();
    virtual void SetInDialoguewithPlayer();
    virtual void GetCannibal();
    virtual void SetCannibal();
    virtual void GetVampireFeed();
    virtual void SetVampireFeed();
    virtual void InitiateVampireFeedPackage();
    virtual void InitiateCannibalPackage();
    virtual void GetEyeHeading();
    virtual void GetEyeAngles();
    virtual void GetEyeVector();
    virtual void SetRefraction();
    virtual void GetAcrobatics();
    virtual void Get3DUpdateFlag();
    virtual void DropObject();
    virtual void PickUpObject();
    virtual void AttachArrow();
    virtual void DetachArrow();
    virtual void ReloadWeapon();
    virtual void UseAmmo();
    virtual void CalculateCachedOwnerIsInCombatantFaction();
    virtual void GetCombatGroup();
    virtual void SetCombatGroup();
    virtual void CheckValidTarget();
    virtual void InitiateDialogue();
    virtual void EndDialogue();
    virtual void SetUpTalkingActivatorActor();
    virtual void InitiateFlee();
    virtual void InitiateGetUpPackage();
    virtual void PutCreatedPackage();
    virtual void UpdateAlpha();
};

void AIProcess_ForceFadeToNormal(AIProcess* object, Actor* apActor)
{
    if (object->pHigh != NULL)
    {
        object->pHigh->fFadeAlpha = 0x3f800000;
        object->pHigh->eFadeState = 0;
        apActor->UpdateAlpha();
    }
}
}   // namespace ns_AIProcess_ForceFadeToNormal

// @f4 0x140e451b0  game/ai/AIProcess_High.cpp:8386
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset230(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[140];
    }
    return 0.0f;
}

// @f4 0x140e451d0  game/ai/AIProcess_High.cpp:8392
namespace ns_AIProcess_SetElevatorFadeTimer {
// AIProcess_SetElevatorFadeTimer: sets the float at +0x230 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    float    value;  // 230
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetElevatorFadeTimer(float a_value);
};

void AIProcess::AIProcess_SetElevatorFadeTimer(float afTime)
{
    if (pHigh) {
        pHigh->value = afTime;
    }
}
}   // namespace ns_AIProcess_SetElevatorFadeTimer

// @f4 0x140e451f0  game/ai/AIProcess_High.cpp:8843
namespace ns_AIProcess_SetDefaultHeadTrackTarget {
void SetHeadTrackTargetUtil(uint64_t, uint64_t, uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t AIProcess_GetFaceAnimationData(uint64_t, uint64_t);

void AIProcess_SetDefaultHeadTrackTarget(int64_t self,uint64_t apForActor,uint64_t apRef)
{
  uint64_t faceAnimationData;

  if (*(int64_t *)&((fields::AIProcess *)self)->pHigh != 0) {
    faceAnimationData = AIProcess_GetFaceAnimationData((uint64_t)(self), (uint64_t)(apForActor));
    SetHeadTrackTargetUtil((uint64_t)(*(uint64_t *)&((fields::AIProcess *)self)->pHigh), (uint64_t)(*(uint64_t *)&((fields::AIProcess *)self)->pMiddleHigh), (uint64_t)(apForActor), (uint64_t)(0), (uint64_t)(apRef), (uint64_t)(faceAnimationData));
  }
  return;
}
}   // namespace ns_AIProcess_SetDefaultHeadTrackTarget

// @f4 0x140e45250  game/ai/AIProcess_High.cpp:8849
namespace ns_AIProcess_SetActionHeadTrackTarget {
class HighProcessData;
class MiddleHighProcessData;

void SetHeadTrackTargetActorsOnly(HighProcessData* apHigh, MiddleHighProcessData* apMiddleHigh, Actor* apActor, uint32_t auiFlag, TESObjectREFR* apRef, BSFaceGenAnimationData* apFaceData);

class MiddleLowProcessData;
class AIProcess
{
public:
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& akActor);
    void SetActionHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e45250
void AIProcess::SetActionHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef)
{
    if (pHigh)
    {
        BSFaceGenAnimationData* pFaceData = GetFaceAnimationData(*apForActor);
        SetHeadTrackTargetActorsOnly(pHigh, pMiddleHigh, apForActor, 1, apRef, pFaceData);
    }
}
}   // namespace ns_AIProcess_SetActionHeadTrackTarget

// @f4 0x140e452b0  game/ai/AIProcess_High.cpp:8855
namespace ns_AIProcess_SetScriptHeadTrackTarget {
uint64_t AIProcess_ClearAllHeadTrackTargets();
uint64_t AIProcess_GetFaceAnimationData(uint64_t, uint64_t);
uint64_t SetHeadTrackTargetUtil(uint64_t, uint64_t, uint64_t, uint32_t, uint64_t, uint64_t);

void AIProcess_SetScriptHeadTrackTarget(uint64_t self, uint64_t apForActor, uint64_t apRef)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (value1 == 0) {
        return;
    }
    if (apForActor == apRef) {
        return;
    }
    AIProcess_ClearAllHeadTrackTargets();
    const uint64_t callResult2 = AIProcess_GetFaceAnimationData(self, apForActor);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    SetHeadTrackTargetUtil(value5, value4, apForActor, 4, apRef, callResult2);
    return;
}
}   // namespace ns_AIProcess_SetScriptHeadTrackTarget

// @f4 0x140e45320  game/ai/AIProcess_High.cpp:8866
namespace ns_AIProcess_SetCombatHeadTrackTarget {
class Actor;
class TESObjectREFR;
struct Target;

class MiddleHighProcessData;
struct AIProcess
{
    void AIProcess_SetCombatHeadTrackTarget(Actor* a, TESObjectREFR* b);

    char pad00[8];
    MiddleHighProcessData* pMiddleHigh;                // 0x08
    Target* pHigh;   // 0x10
};

void* AIProcess_GetFaceAnimationData(AIProcess* owner, void* a);
void SetHeadTrackTargetUtil(Target* target, void* first, void* a, uint32_t mode, void* b, void* extra);

void AIProcess::AIProcess_SetCombatHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef)
{
    if (pHigh)
    {
        void* extra = AIProcess_GetFaceAnimationData(this, apForActor);
        SetHeadTrackTargetUtil(pHigh, pMiddleHigh, apForActor, 2, apRef, extra);
    }
}
}   // namespace ns_AIProcess_SetCombatHeadTrackTarget

// @f4 0x140e45380  game/ai/AIProcess_High.cpp:8872
namespace ns_AIProcess_SetDialogHeadTrackTarget {
class Actor;
class TESObjectREFR;
struct AIProcess;

struct AIProcess
{
    void SetDialogHeadTrackTarget(Actor*, TESObjectREFR*);

    uint8_t unknown000[0x8];
    uint64_t pMiddleHigh;
    int64_t pHigh;
};

void SetHeadTrackTargetUtil(uint64_t, uint64_t, void*, int, void*, void*);
void* AIProcess_GetFaceAnimationData(AIProcess*, void*);  // AIProcess::GetFaceAnimationData (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void AIProcess::SetDialogHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef)
{
    void* object;

    if (this->pHigh != 0)
    {
        object = AIProcess_GetFaceAnimationData(this, apForActor);
        SetHeadTrackTargetUtil((uint64_t)this->pHigh, this->pMiddleHigh, apForActor, 3, apRef, object);
    }
}
}   // namespace ns_AIProcess_SetDialogHeadTrackTarget

// @f4 0x140e453e0  game/ai/AIProcess_High.cpp:8877
namespace ns_AIProcess_SetProcedureHeadTrackTarget {
class Actor;
class TESObjectREFR;
struct AIProcess;

struct AIProcess
{
    void SetProcedureHeadTrackTarget(Actor*, TESObjectREFR*);

    uint8_t unknown000[0x8];
    uint64_t pMiddleHigh;
    int64_t pHigh;
};

void SetHeadTrackTargetUtil(uint64_t, uint64_t, void*, int, void*, void*);
void* AIProcess_GetFaceAnimationData(AIProcess*, void*);  // AIProcess::GetFaceAnimationData (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void AIProcess::SetProcedureHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef)
{
    void* object;

    if (this->pHigh != 0)
    {
        object = AIProcess_GetFaceAnimationData(this, apForActor);
        SetHeadTrackTargetUtil((uint64_t)this->pHigh, this->pMiddleHigh, apForActor, 5, apRef, object);
    }
}
}   // namespace ns_AIProcess_SetProcedureHeadTrackTarget

// @f4 0x140e45440  game/ai/AIProcess_High.cpp:8883
namespace ns_AIProcess_ClearDefaultHeadTrackTarget {
class Actor;
extern "C" void* AIProcess_GetFaceAnimationData(void* self);
extern "C" void OnNewHeadTrackTarget(void* a, void* b, void* c, void* d);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;

class MiddleHighProcessData;
class HighProcessData;
struct AIProcess {
    uint8_t unk00[8];
    MiddleHighProcessData* pMiddleHigh;
    void* pHigh;
};

extern "C" void AIProcess_ClearDefaultHeadTrackTarget(AIProcess* self, Actor* apForActor)
{
    if (self->pHigh != nullptr) {
        void* rax = AIProcess_GetFaceAnimationData(self);
        uint32_t r8d = BSUntypedPointerHandle_21_5_hNull;
        uint8_t* rcx = static_cast<uint8_t*>(self->pHigh);
        void* rdx = self->pMiddleHigh;
        *reinterpret_cast<uint32_t*>(rcx + 0x234) = r8d;
        rcx[0x24c] = 0;
        OnNewHeadTrackTarget(rcx, rdx, apForActor, rax);
    }
}
}   // namespace ns_AIProcess_ClearDefaultHeadTrackTarget

// @f4 0x140e454a0  game/ai/AIProcess_High.cpp:8888
namespace ns_AIProcess_ClearActionHeadTrackTarget {
class Actor;
struct AIProcess;

struct AIProcess
{
    void ClearActionHeadTrackTarget(Actor*, bool);

    uint8_t unknown000[0x8];
    uint64_t pMiddleHigh;
    int64_t pHigh;
};

void ClearHeadTrackTarget_OptionalDefaultHold(uint64_t, uint64_t, void*, int, bool, void*);
void* AIProcess_GetFaceAnimationData(AIProcess*, void*);  // AIProcess::GetFaceAnimationData (src: PDB 1.10.155)

// src: PDB 1.10.155 (function name, parameter names, class names)
void AIProcess::ClearActionHeadTrackTarget(Actor* apForActor, bool abHoldDefault)
{
    void* object;

    if (this->pHigh != 0)
    {
        object = AIProcess_GetFaceAnimationData(this, apForActor);
        ClearHeadTrackTarget_OptionalDefaultHold((uint64_t)this->pHigh, this->pMiddleHigh, apForActor, 1, abHoldDefault, object);
    }
}
}   // namespace ns_AIProcess_ClearActionHeadTrackTarget

// @f4 0x140e45500  game/ai/AIProcess_High.cpp:8894
namespace ns_AIProcess_ClearScriptHeadTrackTarget {
uint64_t AIProcess_GetFaceAnimationData();
uint64_t OnNewHeadTrackTarget(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void AIProcess_ClearScriptHeadTrackTarget(uint64_t self, uint64_t apForActor)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = AIProcess_GetFaceAnimationData();
    const uint32_t value3 = BSUntypedPointerHandle_21_5_hNull;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint32_t*>(value4 + 0x244) = value3;
    *reinterpret_cast<uint8_t*>(value4 + 0x250) = 0;
    OnNewHeadTrackTarget(value4, value5, apForActor, callResult1);
    const uint64_t value9 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    *reinterpret_cast<uint32_t*>(value9 + 0x254) = 0;
    if (apForActor == 0) {
        return;
    }
    *reinterpret_cast<uint32_t*>(apForActor + 0x2d4) = 0;
    return;
}
}   // namespace ns_AIProcess_ClearScriptHeadTrackTarget

// @f4 0x140e45570  game/ai/AIProcess_High.cpp:8906
namespace ns_AIProcess_ClearCombatHeadTrackTarget {
uint64_t AIProcess_GetFaceAnimationData();
uint64_t OnNewHeadTrackTarget(uint64_t, uint64_t, uint64_t, uint64_t);

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void AIProcess_ClearCombatHeadTrackTarget(uint64_t self, uint64_t apForActor)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint64_t callResult1 = AIProcess_GetFaceAnimationData();
    const uint32_t value3 = BSUntypedPointerHandle_21_5_hNull;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    *reinterpret_cast<uint32_t*>(value4 + 0x23c) = value3;
    *reinterpret_cast<uint8_t*>(value4 + 0x24e) = 0;
    OnNewHeadTrackTarget(value4, value5, apForActor, callResult1);
    return;
}
}   // namespace ns_AIProcess_ClearCombatHeadTrackTarget

// @f4 0x140e455d0  game/ai/AIProcess_High.cpp:8912
namespace ns_AIProcess_ClearDialogHeadTrackTarget {
 // src: PDB 1.10.155

struct HighProcessData { // src: PDB 1.10.155
    char pad[0x254];
    float fHeadTrackTargetTimer; // src: PDB 1.10.155
};

struct MiddleHighProcessData {}; // src: PDB 1.10.155

struct AIProcess { // src: PDB 1.10.155
    char pad[8];
    MiddleHighProcessData *pMiddleHigh; // src: PDB 1.10.155
    HighProcessData *pHigh; // src: PDB 1.10.155
    void ClearDialogHeadTrackTarget(Actor *apForActor, bool abHoldDefault);
};

// src: PDB 1.10.155

// Declarations
extern BSFaceGenAnimationData *AIProcess_GetFaceAnimationData(AIProcess *thisptr, Actor *apForActor); // src: PDB 1.10.155
extern void ClearHeadTrackTarget_OptionalDefaultHold(HighProcessData *pHigh, MiddleHighProcessData *pMiddleHigh, Actor *apForActor, unsigned int type, bool abHoldDefault, BSFaceGenAnimationData *apFaceAnimData); // src: PDB 1.10.155
extern float fAIHoldDefaultHeadTrackTimer_uValue_str;

void AIProcess::ClearDialogHeadTrackTarget(Actor *apForActor, bool abHoldDefault) // AIProcess::ClearDialogHeadTrackTarget // src: PDB 1.10.155
{
    if (this->pHigh != nullptr) {
        BSFaceGenAnimationData *apFaceAnimData = AIProcess_GetFaceAnimationData(this, apForActor);
        ClearHeadTrackTarget_OptionalDefaultHold(this->pHigh, pMiddleHigh, apForActor, 3, abHoldDefault, apFaceAnimData);
        if (abHoldDefault) {
            HighProcessData *pHigh = this->pHigh;
            if (pHigh != nullptr) {
                pHigh->fHeadTrackTargetTimer = fAIHoldDefaultHeadTrackTimer_uValue_str;
            }
        }
    }
}
}   // namespace ns_AIProcess_ClearDialogHeadTrackTarget

// @f4 0x140e45650  game/ai/AIProcess_High.cpp:8920
namespace ns_AIProcess_ClearProcedureHeadTrackTarget {
class Actor;
extern "C" void* AIProcess_GetFaceAnimationData(void* self);
extern "C" void ClearHeadTrackTarget_OptionalDefaultHold(void* a, void* b, void* c, uint32_t d, uint8_t e, void* f);
extern "C" uint32_t BSUntypedPointerHandle_21_5_hNull;
extern "C" float fAIHoldDefaultHeadTrackTimer_uValue_str;

class MiddleHighProcessData;
class HighProcessData;
struct AIProcess {
    uint8_t unk00[8];
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

extern "C" void AIProcess_ClearProcedureHeadTrackTarget(AIProcess* self, Actor* apForActor, bool abHoldDefault)
{
    if (self->pHigh != nullptr) {
        void* rax = AIProcess_GetFaceAnimationData(self);
        ClearHeadTrackTarget_OptionalDefaultHold(self->pHigh, self->pMiddleHigh, apForActor, 5, abHoldDefault, rax);
        if (abHoldDefault != 0) {
            void* p = self->pHigh;
            uint32_t* rcx;
            if (p != nullptr) {
                rcx = reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0x234);
            } else {
                rcx = &BSUntypedPointerHandle_21_5_hNull;
            }
            if (*rcx != 0 && p != nullptr) {
                *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(p) + 0x254) = fAIHoldDefaultHeadTrackTimer_uValue_str;
            }
        }
    }
}
}   // namespace ns_AIProcess_ClearProcedureHeadTrackTarget

// @f4 0x140e456f0  game/ai/AIProcess_High.cpp:8765
namespace ns_AIProcess_ResetEyeTracking {
class Actor;
extern uint32_t EyeTrackingService_uiInvalidEyeHandleC;

struct HighProcessData
{
	char pad[0x26c];
	uint32_t id;    // 0x26c
};

struct AIProcess
{
	char pad[0x10];
	HighProcessData* pHigh;   // 0x10
	void AIProcess_ResetEyeTracking(Actor* arg);
};

void EyeTrackingService_RemoveEyeTarget(uint32_t* id, uint32_t value);
void* AIProcess_GetFaceAnimationData(AIProcess* self, void* arg);
void SetupEyeTrackingTarget(HighProcessData* target, void* arg, void* b, void* c);

void AIProcess::AIProcess_ResetEyeTracking(Actor* apForActor)
{
	if (pHigh) {
		uint32_t* id = &pHigh->id;
		if (*id != EyeTrackingService_uiInvalidEyeHandleC)
			EyeTrackingService_RemoveEyeTarget(id, 0);
		void* result = AIProcess_GetFaceAnimationData(this, apForActor);
		SetupEyeTrackingTarget(pHigh, apForActor, 0, result);
	}
}
}   // namespace ns_AIProcess_ResetEyeTracking

// @f4 0x140e45750  game/ai/AIProcess_High.cpp:10783
namespace ns_AIProcess_SetHeadTrackOffsetTimer {
// AIProcess_SetHeadTrackOffsetTimer: sets the float at +0x268 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    float    value;  // 268
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetHeadTrackOffsetTimer(float a_value);
};

void AIProcess::AIProcess_SetHeadTrackOffsetTimer(float afTime)
{
    if (pHigh) {
        pHigh->value = afTime;
    }
}
}   // namespace ns_AIProcess_SetHeadTrackOffsetTimer

// @f4 0x140e45770  game/ai/AIProcess_High.cpp:10795
namespace ns_AIProcess_ModDetectionModifierTimer {
extern float appTimer_fDelta;

void AIProcess_ModDetectionModifierTimer(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value1 == 0)) {
        const float value2 = *reinterpret_cast<const float*>(value1 + 0x48c);
        const float value3 = appTimer_fDelta;
        *reinterpret_cast<float*>(value1 + 0x48c) = (value2 - value3);
    }
}
}   // namespace ns_AIProcess_ModDetectionModifierTimer

// @f4 0x140e457a0  game/ai/AIProcess_High.cpp:10790
namespace ns_AIProcess_GetDetectionModifierTimer {
struct HighProcessData
{
    char pad0[0x48c];
    float fDetectionModifierTimer; // 0x48c  // src: PDB 1.10.155
};

class MiddleLowProcessData;
class MiddleHighProcessData;
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;       // 0x0   // src: PDB 1.10.155
    MiddleHighProcessData* pMiddleHigh;      // 0x8   // src: PDB 1.10.155
    HighProcessData* pHigh; // 0x10  // src: PDB 1.10.155

    float GetDetectionModifierTimer(); // src: PDB 1.10.155
};

float AIProcess::GetDetectionModifierTimer() // src: PDB 1.10.155
{
    HighProcessData* pHigh = this->pHigh;
    if (pHigh != nullptr)
        return pHigh->fDetectionModifierTimer;
    return 0.0f;
}
}   // namespace ns_AIProcess_GetDetectionModifierTimer

// @f4 0x140e45b70  game/ai/AIProcess_High.cpp:8945
namespace ns_AIProcess_RemoveHeadTrackTarget {
class TESObjectREFR;
struct MiddleLowProcessData;

class BSHandleRefObject {
public:
    void* vtable;
    uint32_t refCount;
};

template <unsigned int IndexBits, unsigned int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t value;
};

template <class T, class Handle>
class BSPointerHandle {
public:
    BSPointerHandle(const BSPointerHandle& rhs) : handle(rhs.handle) {}
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> ObjectRefHandle;

extern "C" ObjectRefHandle BSUntypedPointerHandle_21_5_hNull;

template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static ObjectRefHandle CreateHandle(T* object);
};

class TESObjectREFR {
public:
    ObjectRefHandle GetHandle()
    {
        if (this && !(handleRefObject.refCount & 0x3ff))
            return BSUntypedPointerHandle_21_5_hNull;
        return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(this);
    }

    unsigned char baseData[0x20];
    BSHandleRefObject handleRefObject;
};

struct MiddleHighProcessData {
    unsigned char processData[0x234];
    ObjectRefHandle headTrackTargets[6];
    bool headTrackTargetSet[6];
};

extern "C" void OnNewHeadTrackTarget(MiddleHighProcessData* middleHigh, MiddleLowProcessData* middleLow, Actor* actor,
                             BSFaceGenAnimationData* faceAnimationData);

class AIProcess {
public:
    void RemoveHeadTrackTarget(Actor* actor, TESObjectREFR* target);
    BSFaceGenAnimationData* GetFaceAnimationData(Actor& actor);

private:
    MiddleLowProcessData* processData;
    MiddleLowProcessData* middleLow;
    MiddleHighProcessData* middleHigh;
};

// src: symbol map
void AIProcess::RemoveHeadTrackTarget(Actor* apForActor, TESObjectREFR* apRef)
{
    if (middleHigh) {
        const uint32_t targetHandle = apRef->GetHandle().handle.value;
        for (int i = 0; i < 6; ++i) {
            if (middleHigh->headTrackTargets[i].handle.value == targetHandle) {
                middleHigh->headTrackTargets[i] = BSUntypedPointerHandle_21_5_hNull;
                middleHigh->headTrackTargetSet[i] = false;
            }
        }
        OnNewHeadTrackTarget(middleHigh, middleLow, apForActor, GetFaceAnimationData(*apForActor));
    }
}
}   // namespace ns_AIProcess_RemoveHeadTrackTarget

// @f4 0x140e45cc0  game/ai/AIProcess_High.cpp:8959
// State block: per-slot flags (slot 0 unused) and a signed level.
struct SlotState
{
    char pad00[0x24c];
    bool slotFlags[8];
    float level;
};

struct SlotOwner
{
    char pad00[0x10];
    SlotState* state;
};

// True when no slot from 1 to 5 is flagged and the level is negative.
bool AIProcess_CanSetDefaultHeadTrackTarget(SlotOwner* owner)
{
    SlotState* state = owner->state;
    if (state == NULL)
        return false;
    bool flagged = false;
    for (uint32_t slot = 5; slot != 0 && !flagged; --slot)
        flagged = state->slotFlags[slot];
    if (!flagged && state->level < 0.0f)
        return true;
    return false;
}

// @f4 0x140e45d00  game/ai/AIProcess_High.cpp:8974
namespace ns_AIProcess_CanSetActionHeadTrackTarget {
template <class T>
inline const T& FieldAt(const void* object, size_t offset)
{
    return *reinterpret_cast<const T*>(static_cast<const char*>(object) + offset);
}

struct MiddleLowProcessData;
struct MiddleHighProcessData;

struct HighProcessData
{
    typedef bool TargetFlags[6];
    const TargetFlags& HeadTrackTargetsActive() const { return FieldAt<TargetFlags>(this, 0x24c); }
    bool HasHeadTrackTarget(int type) const { return HeadTrackTargetsActive()[type]; }
};

class AIProcess
{
public:
    enum HEAD_TRACK_TYPE { kDefault, kAction, kCombat, kDialog, kScript, kProcedure };
    bool CanSetActionHeadTrackTarget() const;
private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e45d00
bool AIProcess::CanSetActionHeadTrackTarget() const
{
    bool canSet = false;
    if (pHigh) {
        bool active = false;
        for (int type = kProcedure; type >= kAction && !active; --type)
            active = pHigh->HasHeadTrackTarget(type);
        canSet = !active;
    }
    return canSet;
}
}   // namespace ns_AIProcess_CanSetActionHeadTrackTarget

// @f4 0x140e45d40  game/ai/AIProcess_High.cpp:8988
namespace ns_AIProcess_CanSetCombatHeadTrackTarget {
class HighProcessData;
struct AIProcess
{
    uint8_t unk00[0x10];
    HighProcessData* pHigh;
};

struct DataStruct
{
    uint8_t unk00[0x24f];
    uint8_t flag;
};

extern "C" bool AIProcess_CanSetCombatHeadTrackTarget(const AIProcess* self)
{
    DataStruct* data = (DataStruct*)self->pHigh;
    if (data != nullptr)
    {
        if (data->flag == 0)
        {
            return true;
        }
    }

    return false;
}
}   // namespace ns_AIProcess_CanSetCombatHeadTrackTarget

// @f4 0x140e45d60  game/ai/AIProcess_High.cpp:8993
namespace ns_AIProcess_GetCurrentHeadTrackTarget_AIProcess_High {
extern unsigned int BSUntypedPointerHandle_21_5_hNull;


template <unsigned int FreeListBits, unsigned int AgeShift>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : handle(BSUntypedPointerHandle_21_5_hNull) {}
    bool operator==(const BSUntypedPointerHandle& other) const { return handle == other.handle; }

private:
    unsigned int handle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle {
public:
    bool operator==(const BSPointerHandle& other) const { return handle == other.handle; }

private:
    Handle handle;
};

typedef BSPointerHandle<TESObjectREFR> ObjectRefHandle;
class MiddleLowProcessData;
class MiddleHighProcessData;

class HighProcessData {
public:
    struct HeadTrackingData {
        ObjectRefHandle headTrackingTargets[6];
        bool headTrackingTargetFlags[6];
    };

    const HeadTrackingData& GetHeadTrackingData() const
    {
        return *reinterpret_cast<const HeadTrackingData*>(reinterpret_cast<const char*>(this) + 0x234);
    }
};

class AIProcess {
public:
    ObjectRefHandle GetCurrentHeadTrackTarget() const;

private:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e45d60
ObjectRefHandle AIProcess::GetCurrentHeadTrackTarget() const
{
    const HighProcessData* high = pHigh;
    const ObjectRefHandle nullHandle;
    ObjectRefHandle target = nullHandle;
    if (high) {
        const HighProcessData::HeadTrackingData& tracking = high->GetHeadTrackingData();
        const ObjectRefHandle* entry = tracking.headTrackingTargets + 6;
        for (int i = 5; i >= 0 && target == nullHandle; --i, --entry) {
            if (tracking.headTrackingTargetFlags[i])
                target = entry[-1];
        }
    }
    return target;
}
}   // namespace ns_AIProcess_GetCurrentHeadTrackTarget_AIProcess_High

// @f4 0x140e45db0  game/ai/AIProcess_High.cpp:9008
namespace ns_AIProcess_GetCurrentHeadTrackTarget_HEAD_TRACK_TYPE {
template<int IndexBits, int AgeBits> class BSUntypedPointerHandle {
public:
    unsigned int value;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectHandle;
class MiddleLowProcessData;
class MiddleHighProcessData;
class HighProcessData;
extern ObjectHandle BSUntypedPointerHandle_21_5_hNull;
class AIProcess {
public:
    enum HEAD_TRACK_TYPE { HEAD_TRACK_DEFAULT };
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ObjectHandle GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE aType) const;
};
// src: PC_PDB_2019 0x140e45db0
ObjectHandle AIProcess::GetCurrentHeadTrackTarget(HEAD_TRACK_TYPE aType) const
{
    const ObjectHandle& selected = pHigh ? reinterpret_cast<ObjectHandle*>(pHigh)[static_cast<long long>(aType) + 141] : BSUntypedPointerHandle_21_5_hNull;
    return selected;
}
}   // namespace ns_AIProcess_GetCurrentHeadTrackTarget_HEAD_TRACK_TYPE

// @f4 0x140e45df0  game/ai/AIProcess_High.cpp:9020
namespace ns_AIProcess_GetCurrentHeadTrackType {
struct HighProcessData {
	char pad[0x24d];
	uint8_t flags[5];
};

struct AIProcess {
	char pad[0x10];
	HighProcessData* data;

	int AIProcess_GetCurrentHeadTrackType();
};

int AIProcess::AIProcess_GetCurrentHeadTrackType()
{
	int result = 0;
	if (data) {
		for (int i = 5; i > 0; --i) {
			if (data->flags[i - 1]) {
				result = i;
				break;
			}
		}
	}
	return result;
}
}   // namespace ns_AIProcess_GetCurrentHeadTrackType

// @f4 0x140e45e30  game/ai/AIProcess_High.cpp:9036
struct ProcessData {
    uint8_t unk000[0x24c];
    uint8_t priorities[6];
};

struct ProcessHolder {
    const char* AIProcess_GetCurrentHeadTrackTypeString() const;

    uint8_t unk00[0x10];
    ProcessData* process;
};

// The name of the highest active priority level.
const char* ProcessHolder::AIProcess_GetCurrentHeadTrackTypeString() const {
    int32_t level = 0;
    if (process) {
        for (int32_t i = 5; i > 0; --i) {
            if (process->priorities[i]) {
                level = i;
                break;
            }
        }
    }
    switch (level) {
    case 0:
        return "DEFAULT";
    case 1:
        return "ACTION";
    case 2:
        return "COMBAT";
    case 3:
        return "DIALOG";
    case 4:
        return "SCRIPT";
    default:
        return "NONE";
    }
}

// @f4 0x140e45ec0  game/ai/AIProcess_High.cpp:9070
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset589(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1417]) {
        return true;
    }
    return false;
}

// @f4 0x140e45ee0  game/ai/AIProcess_High.cpp:9076
namespace ns_AIProcess_GetLastHeadTrackTarget {
// name: ref handle with null-handle default

extern uint32_t BSUntypedPointerHandle_21_5_hNull;

// src: reasoned name (reads a 32-bit value from a member at +0x270 of the object at +0x10, or a global default, into an out-parameter)
uint32_t* AIProcess_GetHighRefHandle(void* self, uint32_t* out)
{
    void* owner = *(void**)((char*)self + 0x10);
    uint32_t* source;
    if (owner) {
        source = (uint32_t*)((char*)owner + 0x270);
    } else {
        source = &BSUntypedPointerHandle_21_5_hNull;
    }
    *out = *source;
    return out;
}
}   // namespace ns_AIProcess_GetLastHeadTrackTarget

// @f4 0x140e45f10  game/ai/AIProcess_High.cpp:9083
namespace ns_AIProcess_GetDeathForce {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x354.  src: reasoned name
struct HighProcessData {
    char unknown000[0x354];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    float AIProcess_GetDeathForce() const;
};

// The part's value, or the default when there is no part.
float AIProcess::AIProcess_GetDeathForce() const
{
    return part ? part->value : 1.0f;
}
}   // namespace ns_AIProcess_GetDeathForce

// @f4 0x140e45f40  game/ai/AIProcess_High.cpp:9090
namespace ns_AIProcess_SetDeathForce {
// AIProcess_SetDeathForce: sets the float at +0x354 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint32_t DeathForceDirection_z;  // 350
    float    value;  // 354
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetDeathForce(float a_value);
};

void AIProcess::AIProcess_SetDeathForce(float afDeathForce)
{
    if (pHigh) {
        pHigh->value = afDeathForce;
    }
}
}   // namespace ns_AIProcess_SetDeathForce

// @f4 0x140e45f60  game/ai/AIProcess_High.cpp:9096
extern "C" {
    extern float fDeathForceCleared_uValue_str;
}

struct AIProcess_ClearDeathForce_Object {
    uint8_t unk00[0x10];
    void* ptr;
};

extern "C" void AIProcess_ClearDeathForce(AIProcess_ClearDeathForce_Object* self) {
    void* target = self->ptr;

    if (target != nullptr) {
        float val = fDeathForceCleared_uValue_str;
        *reinterpret_cast<float*>(static_cast<uint8_t*>(target) + 0x354) = val;
    }
}

// @f4 0x140e45f90  game/ai/AIProcess_High.cpp:9104
namespace ns_AIProcess_GetDeathForceDirection {
// src: reasoned name
struct NiPoint3 {
    char unknown000[1];
};
extern NiPoint3 NiPoint3_ZERO;

// The part's member at +0x348.  src: reasoned name
struct HighProcessData {
    char unknown000[0x348];
    NiPoint3 member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    NiPoint3* AIProcess_GetDeathForceDirection() const;
};

// The part's member, or the default when there is no part.
NiPoint3* AIProcess::AIProcess_GetDeathForceDirection() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace ns_AIProcess_GetDeathForceDirection

// @f4 0x140e45fb0  game/ai/AIProcess_High.cpp:9112
namespace ns_AIProcess_SetDeathForceDirection {
extern "C" void NiPoint3_Unitize(void* self);

struct NiPoint3 {
    uint32_t x;
    uint32_t y;
    uint32_t z;
};

struct AIProcess {
    uint64_t pMiddleLow;
    uint64_t pMiddleHigh;
    uint8_t* pHigh;
};

extern "C" void AIProcess_SetDeathForceDirection(AIProcess* self, const NiPoint3& arDirection)
{
    uint8_t* target = self->pHigh;
    if (target != nullptr) {
        *reinterpret_cast<uint32_t*>(target + 0x348) = arDirection.x;
        *reinterpret_cast<uint32_t*>(target + 0x34C) = arDirection.y;
        *reinterpret_cast<uint32_t*>(target + 0x350) = arDirection.z;
        NiPoint3_Unitize(self->pHigh + 0x348);
    }
}
}   // namespace ns_AIProcess_SetDeathForceDirection

// @f4 0x140e45ff0  game/ai/AIProcess_High.cpp:9122
namespace ns_AIProcess_GetAllowDeathForce {
class HighProcessData;
struct AIProcess
{
    uint8_t unk00[0x10];
    HighProcessData* pHigh;
};

struct DataStruct
{
    uint8_t unk00[0x580];
    uint8_t unk580;
};

extern "C" uint8_t AIProcess_GetAllowDeathForce(const AIProcess* self)
{
    void* data_ptr = self->pHigh;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk580;
    }

    return 1;
}
}   // namespace ns_AIProcess_GetAllowDeathForce

// @f4 0x140e46010  game/ai/AIProcess_High.cpp:9129
namespace ns_AIProcess_SetAllowDeathForce {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetAllowDeathForce(bool v);
};

void AIProcess::SetAllowDeathForce(bool abAllowDeathForce) { if (pHigh) pHigh[0x580] = abAllowDeathForce; }
}   // namespace ns_AIProcess_SetAllowDeathForce

// @f4 0x140e46030  game/ai/AIProcess_High.cpp:9135
namespace ns_AIProcess_GetCurrentProcessIdle {
// The part's value at +0x410.  src: reasoned name
class TESIdleForm;
struct HighProcessData {
    char unknown000[0x410];
    TESIdleForm* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    TESIdleForm* AIProcess_GetCurrentProcessIdle() const;
};

// The part's value, or null when there is no part.
TESIdleForm* AIProcess::AIProcess_GetCurrentProcessIdle() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetCurrentProcessIdle

// @f4 0x140e46050  game/ai/AIProcess_High.cpp:9141
struct HandlerTarget
{
    char pad000[0x410];
    void* handler;
};

struct HandlerOwner
{
    char pad00[0x10];
    HandlerTarget* target;
};

// src: reasoned name (stores the handler on the target when one is attached)
void SetTargetHandler(HandlerOwner* owner, void* handler)
{
    if (owner->target)
        owner->target->handler = handler;
}

// @f4 0x140e46070  game/ai/AIProcess_High.cpp:9147
namespace ns_AIProcess_GetCurrentProcessIdleTarget {
// A 32-bit handle with a copy constructor.
struct Handle {
    uint32_t value;

    Handle(const Handle& other) : value(other.value) {}
};

extern const Handle BSUntypedPointerHandle_21_5_hNull;  // the empty handle

struct AIProcess {
    uint64_t pMiddleLow;
    uint64_t pMiddleHigh;
    char* pHigh;

    Handle AIProcess_GetCurrentProcessIdleTarget() const;
};

// AIProcess_GetCurrentProcessIdleTarget: the handle at +0x428 of the linked object, or the empty handle when nothing is linked.  src: reasoned name (placeholder kept)
Handle AIProcess::AIProcess_GetCurrentProcessIdleTarget() const
{
    const Handle* source = pHigh ? (const Handle*)(pHigh + 0x428) : &BSUntypedPointerHandle_21_5_hNull;
    return *source;
}
}   // namespace ns_AIProcess_GetCurrentProcessIdleTarget

// @f4 0x140e460a0  game/ai/AIProcess_High.cpp:9153
struct AIProcess_SetCurrentProcessIdleTarget_Target
{
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
    uint64_t unk18;
};

extern "C" void AIProcess_SetCurrentProcessIdleTarget(AIProcess_SetCurrentProcessIdleTarget_Target* self, uint32_t* val_rdx)
{
    void* r8_val = self->unk10;
    if (r8_val != nullptr)
    {
        uint32_t rdx_val = *val_rdx;
        int32_t* target = (int32_t*)r8_val;
        target[0x428 / 4] = rdx_val;
    }
}

// @f4 0x140e460c0  game/ai/AIProcess_High.cpp:9159
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset490(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[292];
    }
    return 0.0f;
}

// @f4 0x140e460e0  game/ai/AIProcess_High.cpp:9165
namespace ns_AIProcess_SetActorLightLevel {
// AIProcess_SetActorLightLevel: sets the float at +0x490 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t pLastGreeting;  // 400
    uint64_t pNextGreeting;  // 408
    uint64_t pIdleToPlay;  // 410
    uint64_t pTalkIdle;  // 418
    uint64_t LoadingDynamicIdleFilename;  // 420
    uint64_t unk428;  // 428
    uint64_t pCommandPackage;  // 430
    uint64_t pGreetTopic;  // 438
    uint64_t unk440;  // 440
    uint64_t hFaceGenGeomHandle;  // 448
    uint64_t unk450;  // 450
    uint64_t pLastCrippleValue;  // 458
    uint64_t unk460;  // 460
    uint64_t spHealthBarNode;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t pLeveledSpellList;  // 480
    uint64_t unk488;  // 488
    float    value;  // 490
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetActorLightLevel(float a_value);
};

void AIProcess::AIProcess_SetActorLightLevel(float aflight)
{
    if (pHigh) {
        pHigh->value = aflight;
    }
}
}   // namespace ns_AIProcess_SetActorLightLevel

// @f4 0x140e461d0  game/ai/AIProcess_High.cpp:7528
namespace ns_AIProcess_QFaceGenLoadPending {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x59b.  src: reasoned name
struct HighProcessData {
    char unknown000[0x59b];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    bool AIProcess_QFaceGenLoadPending() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_QFaceGenLoadPending() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_QFaceGenLoadPending

// @f4 0x140e46270  game/ai/AIProcess_High.cpp:7550
namespace ns_AIProcess_ClearFaceGenLoadPending {
// addr: 0x140e46270
// src: RTTI (BSHandleRefObject); PC_PDB_2019 0x140e46270 (AIProcess::ClearFaceGenLoadPending); Gamebryo (NiPointer<T>)

struct NiRefObject
{
	virtual void V00();
	virtual void DeleteThis();  // 08

	uint32_t m_uiRefCount;  // 08
};

struct MiddleHighProcessData
{
	uint8_t unk000[0x59B];
	bool bFaceGenLoadPending;  // 59B
};

struct LocalAIProcess
{
	uint8_t unk00[0x10];
	MiddleHighProcessData* middleHigh;  // 10
};

struct LocalTESObjectREFR
{
	uint8_t unk00[0x1A];
	uint8_t formType;                       // 1A
	uint8_t unk1B[5];
	NiRefObject handleRef;  // 20
	uint8_t unk30[0x2D0];
	LocalAIProcess* currentProcess;    // 300
};

struct Actor : public LocalTESObjectREFR
{
};

template <class T>
struct LocalNiPointer
{
	~LocalNiPointer()
	{
		if (m_pObject) {
			NiRefObject* pRef = &m_pObject->handleRef;
			if (((_InterlockedExchangeAdd(reinterpret_cast<long*>(&pRef->m_uiRefCount), -1) - 1) & 0x3FF) == 0)
				pRef->DeleteThis();
		}
	}
	T* m_pObject;
};

struct BSPointerHandle
{
	uint32_t uiHandle;
};

// BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer
__declspec(noalias) bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(BSPointerHandle& arHandle, LocalNiPointer<LocalTESObjectREFR>& arSmartPointer) throw();

// AIProcess::ClearFaceGenLoadPending
void AIProcess_ClearFaceGenLoadPending(void* apData)
{
	BSPointerHandle href;
	href.uiHandle = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(apData));
	LocalNiPointer<LocalTESObjectREFR> spref;
	spref.m_pObject = 0;
	BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(href, spref);
	if (spref.m_pObject) {
		Actor* pActor = spref.m_pObject->formType == 0x41 ? static_cast<Actor*>(spref.m_pObject) : 0;
		if (pActor && pActor->currentProcess && pActor->currentProcess->middleHigh)
			pActor->currentProcess->middleHigh->bFaceGenLoadPending = false;
	}
}
}   // namespace ns_AIProcess_ClearFaceGenLoadPending

// @f4 0x140e462f0  game/ai/AIProcess_High.cpp:9183
namespace ns_AIProcess_GetPathLookAtTarget {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

struct Inner
{
    char pad[0x274];
    uint32_t value;
};

struct Holder
{
    char pad[0x10];
    Inner* inner;
};

uint32_t* AIProcess_GetPathLookAtTarget(Holder* self, uint32_t* out)
{
    const uint32_t* p;
    if (self->inner)
        p = &self->inner->value;
    else
        p = &BSUntypedPointerHandle_21_5_hNull;
    *out = *p;
    return out;
}
}   // namespace ns_AIProcess_GetPathLookAtTarget

// @f4 0x140e46320  game/ai/AIProcess_High.cpp:9171
namespace ns_AIProcess_SetPathLookAtTarget {
// src: RTTI (class key)

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x274];
    BSPointerHandle<TESObjectREFR> pathLookAtTarget;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetPathLookAtTarget(BSPointerHandle<TESObjectREFR> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetPathLookAtTarget(BSPointerHandle<TESObjectREFR> ahRef)
{
    if (middleHigh) {
        middleHigh->pathLookAtTarget = ahRef;
    }
}
}   // namespace ns_AIProcess_SetPathLookAtTarget

// @f4 0x140e46340  game/ai/AIProcess_High.cpp:9176
namespace ns_AIProcess_ClearPathLookTarget {
extern uint32_t BSUntypedPointerHandle_21_5_hNull;

void AIProcess_ClearPathLookTarget(uint64_t self, uint64_t ahRef)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (value1 == 0) {
        return;
    }
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(ahRef);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(value1 + 0x274);
    if (value3 != value2) {
        return;
    }
    const uint32_t value4 = BSUntypedPointerHandle_21_5_hNull;
    *reinterpret_cast<uint32_t*>(value1 + 0x274) = value4;
    return;
}
}   // namespace ns_AIProcess_ClearPathLookTarget

// @f4 0x140e46370  game/ai/AIProcess_High.cpp:9532
namespace ns_AIProcess_GetActorKnowledge {
struct Part;
#ifdef __clang__
void* GetActorKnowledge_Util(Part* part, void* target)
    __asm__("?GetActorKnowledge_Util@ns_AIProcess_GetActorKnowledge@@YAHPEAUPart@1@@Z");
#else
int GetActorKnowledge_Util(Part* part);
#endif

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    Part* pHigh;

#ifdef __clang__
    void* AIProcess_GetActorKnowledge(void* target)
        __asm__("?AIProcess_GetActorKnowledge@AIProcess@ns_AIProcess_GetActorKnowledge@@QEAAHXZ");
#else
    int AIProcess_GetActorKnowledge();
#endif
};

// Hands the part on when there is one.
#ifdef __clang__
void* AIProcess::AIProcess_GetActorKnowledge(void* target)
{
    return pHigh ? GetActorKnowledge_Util(pHigh, target) : nullptr;
}
#else
int AIProcess::AIProcess_GetActorKnowledge()
{
    if (pHigh)
        return GetActorKnowledge_Util(pHigh);
    return 0;
}
#endif
}   // namespace ns_AIProcess_GetActorKnowledge

// @f4 0x140e46930  game/ai/AIProcess_High.cpp:9686
namespace ns_AIProcess_UpdateDetection_AIProcess_High_2 {
class Actor;
class DetectionListener;
class HighProcessData;
class ActorKnowledge;
class AIProcess;

enum DETECTION_PRIORITY
{
    DETECTION_PRIORITY_0,
    DETECTION_PRIORITY_1,
    DETECTION_PRIORITY_2,
    DETECTION_PRIORITY_3
};

class ProcessLists
{
public:
    char pad[0x30];
    bool bDetectionEnabled;
};

extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;

class BGSAIOperationsMeter
{
public:
    void LogUpdateDetection();
};
extern BGSAIOperationsMeter* BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter;

class HighProcessData
{
public:
    char pad[0x4c0];
    DetectionListener* pDetectionListener;
};

class ActorKnowledge
{
public:
    void AddDetectionListener(DetectionListener* apListener, DETECTION_PRIORITY aePriority);
    void RemoveDetectionListener(DetectionListener* apListener);

    char pad[0x48];
    uint32_t uiFlags;

    bool IsListening() const { return (uiFlags >> 1) & 1; }
};

class AIProcess
{
public:
    ActorKnowledge* CreateActorKnowledge(Actor* apOwner, Actor* apTarget);
    void UpdateDetection(Actor* apOwner, Actor* apTarget);

    char pad00[0x10];
    HighProcessData* pHigh;
};

class Actor
{
public:
    char pad[0x300];
    AIProcess* pCurrentProcess;
};

ActorKnowledge* GetActorKnowledge_Util(HighProcessData* pHigh, Actor* apTarget);
bool CheckShouldListen(Actor* apOwner, Actor* apTarget);

// src: PC_PDB_2019 0x140e46930
void AIProcess::UpdateDetection(Actor* apOwner, Actor* apTarget)
{
    if (pHigh && apTarget->pCurrentProcess && apTarget->pCurrentProcess->pHigh && BSTSingletonSDMBase_pinstanceS_ProcessLists->bDetectionEnabled)
    {
        ActorKnowledge* pKnowledge = GetActorKnowledge_Util(pHigh, apTarget);
        if (CheckShouldListen(apOwner, apTarget))
        {
            if (!pKnowledge)
            {
                pKnowledge = CreateActorKnowledge(apOwner, apTarget);
                pKnowledge->AddDetectionListener(pHigh->pDetectionListener, DETECTION_PRIORITY_3);
            }
            else if (!pKnowledge->IsListening())
            {
                pKnowledge->AddDetectionListener(pHigh->pDetectionListener, DETECTION_PRIORITY_3);
            }
        }
        else if (pKnowledge)
        {
            pKnowledge->RemoveDetectionListener(pHigh->pDetectionListener);
        }
        BSTSingletonSDMBase_pinstanceS_BGSAIOperationsMeter->LogUpdateDetection();
    }
}
}   // namespace ns_AIProcess_UpdateDetection_AIProcess_High_2

// @f4 0x140e46a30  game/ai/AIProcess_High.cpp:9716
namespace ns_AIProcess_ClearDetection {
struct Item { void* key; void* value; };

struct List
{
    Item* data;
    uint32_t cap; uint32_t pad; uint32_t size;
    Item* begin() { return size == 0 ? 0 : data; }
    Item* end() { return size == 0 ? 0 : data + size; }
};

struct HighProcessData
{
    char pad[0x2e8];
    List KnowledgeArray;        // 0x2e8
};

void ActorKnowledge_ClearDetectionState(void* value);

struct AIProcess
{
    char pad[0x10];
    HighProcessData* pHigh;     // 0x10

    void AIProcess_ClearDetection();
};

void AIProcess::AIProcess_ClearDetection()
{
    HighProcessData* p = pHigh;
    if (p)
    {
        Item* it = p->KnowledgeArray.begin();
        Item* last = p->KnowledgeArray.end();
        for (; it != last; ++it)
            ActorKnowledge_ClearDetectionState(it->value);
    }
}
}   // namespace ns_AIProcess_ClearDetection

// @f4 0x140e46d90  game/ai/AIProcess_High.cpp:9799
namespace ns_AIProcess_FinishCurrentShout {
struct BSSoundHandle {
    uint8_t unk00;
};

struct Effect {
    uint8_t unk00;
};

struct HighProcessData {
    uint32_t unk00[0x10];
    uint32_t eVoiceState;              // 0x40
    uint8_t unk44[4];
    uint64_t pCurrentShout;            // 0x48
    int32_t eCurrentShoutVariation;                // 0x50
    uint32_t fVoiceTimeElapsed;               // 0x54
    uint8_t unk58[0x2b0];
    Effect QueueofGreetingsArray;   // 0x308
    uint8_t unk309[0xc3];
    BSSoundHandle timer3cc;     // 0x3cc
    uint8_t unk3cd[0x1b9];
    uint8_t bStopShoutAudioManually;            // 0x586
};

struct AIProcess {
    uint8_t unk00[0x10];
    HighProcessData* pHigh;       // 0x10
    void FinishCurrentShout(bool reset);
};

void BSSoundHandle_Stop(BSSoundHandle* timer);
void ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(Effect* effect, bool flag);

void AIProcess::FinishCurrentShout(bool abSuccess)
{
    HighProcessData* state = pHigh;
    if (!state)
        return;
    if (abSuccess) {
        state->pCurrentShout = 0;
        pHigh->eCurrentShoutVariation = TESShout::SHOUT_VARIATION_NONE;
        pHigh->fVoiceTimeElapsed = 0;
        pHigh->eVoiceState = VOICE_NONE;
        if (!pHigh->bStopShoutAudioManually)
            return;
        BSSoundHandle_Stop(&pHigh->timer3cc);
        if (pHigh)
            ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(&pHigh->QueueofGreetingsArray, true);
        pHigh->bStopShoutAudioManually = 0;
    } else {
        state->eVoiceState = state->pCurrentShout ? 6 : 0;
        BSSoundHandle_Stop(&pHigh->timer3cc);
        if (pHigh)
            ClearArray_QueuedDialogueType_BSTArrayHeapAllocator(&pHigh->QueueofGreetingsArray, true);
    }
}
}   // namespace ns_AIProcess_FinishCurrentShout

// @f4 0x140e46e60  game/ai/AIProcess_High.cpp:9833
namespace ns_AIProcess_GetCurrentVoiceState {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    int GetCurrentVoiceState();
};

int AIProcess::GetCurrentVoiceState() { return pHigh ? *(int*)(pHigh + 0x40) : 0; }
}   // namespace ns_AIProcess_GetCurrentVoiceState

// @f4 0x140e46e80  game/ai/AIProcess_High.cpp:9839
namespace ns_AIProcess_SetCurrentVoiceState {
// The part's setting at +0x40.  src: reasoned name
struct HighProcessData {
    char unknown000[0x40];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_SetCurrentVoiceState(uint32_t value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetCurrentVoiceState(uint32_t aeState)
{
    if (pHigh)
        pHigh->setting = aeState;
}
}   // namespace ns_AIProcess_SetCurrentVoiceState

// @f4 0x140e46ea0  game/ai/AIProcess_High.cpp:9845
namespace ns_AIProcess_GetCurrentShout {
class TESShout;
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void* GetCurrentShout();
};

void* AIProcess::GetCurrentShout() { return pHigh ? *(void**)(pHigh + 0x48) : 0; }
}   // namespace ns_AIProcess_GetCurrentShout

// @f4 0x140e46ec0  game/ai/AIProcess_High.cpp:9851
namespace ns_AIProcess_GetCurrentShoutVariation {
class HighProcessData;
struct AIProcess
{
    uint8_t unk00[0x10];
    HighProcessData* pHigh;
};

struct DataStruct
{
    uint8_t unk00[0x50];
    uint32_t unk50;
};

extern "C" uint32_t AIProcess_GetCurrentShoutVariation(const AIProcess* self)
{
    void* data_ptr = self->pHigh;

    if (data_ptr != nullptr)
    {
        DataStruct* data = (DataStruct*)data_ptr;
        return data->unk50;
    }
    else
    {
        return TESShout::SHOUT_VARIATION_NONE;
    }
}
}   // namespace ns_AIProcess_GetCurrentShoutVariation

// @f4 0x140e46ee0  game/ai/AIProcess_High.cpp:9857
namespace ns_AIProcess_SetCurrentShoutVariation {
// The part's setting at +0x50.  src: reasoned name
struct HighProcessData {
    char unknown000[0x50];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_SetCurrentShoutVariation(uint32_t value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetCurrentShoutVariation(uint32_t aeVariation)
{
    if (pHigh)
        pHigh->setting = aeVariation;
}
}   // namespace ns_AIProcess_SetCurrentShoutVariation

// @f4 0x140e46f00  game/ai/AIProcess_High.cpp:9863
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset54(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[21];
    }
    return 0.0f;
}

// @f4 0x140e46f20  game/ai/AIProcess_High.cpp:9869
namespace ns_AIProcess_SetVoiceTimeElapsed {
// AIProcess_SetVoiceTimeElapsed: sets the float at +0x54 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint32_t eCurrentShoutVariation;  // 50
    float    value;  // 54
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetVoiceTimeElapsed(float a_value);
};

void AIProcess::AIProcess_SetVoiceTimeElapsed(float afTime)
{
    if (pHigh) {
        pHigh->value = afTime;
    }
}
}   // namespace ns_AIProcess_SetVoiceTimeElapsed

// @f4 0x140e46f40  game/ai/AIProcess_High.cpp:9875
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset58(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[22];
    }
    return 0.0f;
}

// @f4 0x140e46f60  game/ai/AIProcess_High.cpp:9881
namespace ns_AIProcess_SetVoiceRecoveryTime {
struct HighProcessData
{
    uint8_t unk00[0x58];
    float   value; // 0x58
};

struct AIProcess
{
    void AIProcess_SetVoiceRecoveryTime(float value);

    uint8_t           unk00[0x10];
    HighProcessData* pHigh; // 0x10
};

// Passes the value on to the target, when there is one.
void AIProcess::AIProcess_SetVoiceRecoveryTime(float afDelay)
{
    if (pHigh)
    {
        pHigh->value = afDelay;
    }
}
}   // namespace ns_AIProcess_SetVoiceRecoveryTime

// @f4 0x140e46f80  game/ai/AIProcess_High.cpp:9887
namespace ns_AIProcess_GetRegenDelay {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();

struct AIProcess {
    uint8_t unk00[0x10];
    uint8_t* pHigh;
};

struct ActorValueInfo {
    uint8_t unk00[0x170];
    uint32_t eAVType;
};

extern "C" float AIProcess_GetRegenDelay(const AIProcess* self, ActorValueInfo* arInfo)
{
    uint8_t* p = self->pHigh;
    if (p == nullptr) {
        return 0.0f;
    }
    if (arInfo->eAVType == 5U) {
        return *reinterpret_cast<float*>(p + 0x60);
    }
    void* r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arInfo == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0xd8)) {
        return *reinterpret_cast<float*>(self->pHigh + 0x5c);
    }
    r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arInfo == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x240)) {
        return *reinterpret_cast<float*>(self->pHigh + 0x64);
    }
    r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arInfo == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 8)) {
        return *reinterpret_cast<float*>(self->pHigh + 0x68);
    }
    r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arInfo == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x1d0)) {
        return *reinterpret_cast<float*>(self->pHigh + 0x6c);
    }
    return 0.0f;
}
}   // namespace ns_AIProcess_GetRegenDelay

// @f4 0x140e47050  game/ai/AIProcess_High.cpp:9966
namespace ns_AIProcess_UpdateRegenDelay {
extern "C" void* BSTSingletonImplicit_ActorValue_QInstance();

struct AIProcess {
    uint8_t unk00[0x10];
    uint8_t* pHigh;
};

struct ActorValueInfo {
    uint8_t unk00[0x170];
    uint32_t eAVType;
};

extern "C" void AIProcess_UpdateRegenDelay(AIProcess* self, ActorValueInfo* arInfo, float afValue)
{
    uint8_t* p = self->pHigh;
    if (p == nullptr) {
        return;
    }
    if (arInfo->eAVType == 5U) {
        *reinterpret_cast<float*>(p + 0x60) = afValue;
        return;
    }
    void* r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arInfo == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0xd8)) {
        *reinterpret_cast<float*>(self->pHigh + 0x5c) = afValue;
        return;
    }
    r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arInfo == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x240)) {
        *reinterpret_cast<float*>(self->pHigh + 0x64) = afValue;
        return;
    }
    r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arInfo == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 8)) {
        *reinterpret_cast<float*>(self->pHigh + 0x68) = afValue;
        return;
    }
    r = BSTSingletonImplicit_ActorValue_QInstance();
    if (arInfo == *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r) + 0x1d0)) {
        *reinterpret_cast<float*>(self->pHigh + 0x6c) = afValue;
    }
}
}   // namespace ns_AIProcess_UpdateRegenDelay

// @f4 0x140e47320  game/ai/AIProcess_High.cpp:10005
namespace ns_AIProcess_GetAttackData {
// src: reasoned name
struct Member {
    char unknown000[1];
};
extern Member BGSAttackData_spNull;

// The part's member at +0x320.  src: reasoned name
struct HighProcessData {
    char unknown000[0x320];
    Member member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    Member* AIProcess_GetAttackData() const;
};

// The part's member, or the default when there is no part.
Member* AIProcess::AIProcess_GetAttackData() const
{
    return part ? &part->member : &BGSAttackData_spNull;
}
}   // namespace ns_AIProcess_GetAttackData

// @f4 0x140e47340  game/ai/AIProcess_High.cpp:10015
namespace ns_AIProcess_FindAttackData {
// addr: 0x140e47340
// src: public symbol PC_PDB_2019 0x140e47340
// AIProcess::FindAttackData(Actor*, const BSFixedString&, NiPointer<BGSAttackData>&)


template <class T>
class LocalNiPointer {
public:
    LocalNiPointer& operator=(const LocalNiPointer& arPointer)
    {
        T* pOld = m_pObject;
        T* pNew = arPointer.m_pObject;
        if (pOld != pNew) {
            if (pNew)
                pNew->IncRefCount();
            m_pObject = pNew;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }

    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

struct BSFixedString {
    const char* pData;
};

class LocalBGSAttackData : public NiRefObject {
};

class LocalBGSAttackDataMap : public NiRefObject {
public:
    // BGSAttackDataMap::FindAttackData
    bool BGSAttackDataMap_FindAttackData(const BSFixedString& arAttackEvent, LocalNiPointer<LocalBGSAttackData>& arspAttackData) const;
};

struct Actor {
    // Actor::GetAttackDataMap
    const LocalNiPointer<LocalBGSAttackDataMap>& Actor_GetAttackDataMap() const;
};

struct HighProcessData {
    char pad000[0x320];
    LocalNiPointer<LocalBGSAttackData> spAttackData;
};

class MiddleLowProcessData;
class MiddleHighProcessData;
struct AIProcess {
    bool AIProcess_FindAttackData(Actor* apActor, const BSFixedString& arAttackEvent, LocalNiPointer<LocalBGSAttackData>& arspAttackData);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

bool AIProcess::AIProcess_FindAttackData(Actor* apActor, const BSFixedString& arAttackEvent, LocalNiPointer<LocalBGSAttackData>& arspAttackData)
{
    bool bResult = false;
    if (pHigh) {
        bResult = apActor->Actor_GetAttackDataMap()->BGSAttackDataMap_FindAttackData(arAttackEvent, pHigh->spAttackData);
        arspAttackData = pHigh->spAttackData;
    }
    return bResult;
}
}   // namespace ns_AIProcess_FindAttackData

// @f4 0x140e473f0  game/ai/AIProcess_High.cpp:10030
namespace ns_AIProcess_ClearAttackData {
class BGSAttackData
{
public:
    virtual void v0();
    virtual void DeleteThis();      // 0x08
    volatile long refCount;         // 0x08
};

struct HighProcessData
{
    char pad000[0x320];
    BGSAttackData* spAttackData;      // 0x320
};

struct AIProcess
{
    char pad00[0x10];
    HighProcessData* pHigh;       // 0x10
    void ClearAttackData();
};

void AIProcess::ClearAttackData()
{
    HighProcessData* target = pHigh;
    if (target)
    {
        BGSAttackData* object = target->spAttackData;
        if (object)
        {
            target->spAttackData = 0;
            if (_InterlockedDecrement(&object->refCount) == 0)
                object->DeleteThis();
        }
    }
}
}   // namespace ns_AIProcess_ClearAttackData

// @f4 0x140e47430  game/ai/AIProcess_High.cpp:10036
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57B(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1403]) {
        return true;
    }
    return false;
}

// @f4 0x140e47450  game/ai/AIProcess_High.cpp:10042
namespace ns_AIProcess_SetAllowForceReadyWeapon {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetAllowForceReadyWeapon(bool v);
};

void AIProcess::SetAllowForceReadyWeapon(bool abFlag) { if (pHigh) pHigh[0x57b] = abFlag; }
}   // namespace ns_AIProcess_SetAllowForceReadyWeapon

// @f4 0x140e47470  game/ai/AIProcess_High.cpp:10061
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset588(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1416]) {
        return true;
    }
    return false;
}

// @f4 0x140e47490  game/ai/AIProcess_High.cpp:10067
namespace ns_AIProcess_SetProcedureDoesEquip {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetProcedureDoesEquip(bool v);
};

void AIProcess::SetProcedureDoesEquip(bool abFlag) { if (pHigh) pHigh[0x588] = abFlag; }
}   // namespace ns_AIProcess_SetProcedureDoesEquip

// @f4 0x140e474b0  game/ai/AIProcess_High.cpp:10073
struct AIProcess_GetDialogueQueueEmpty_Data
{
    uint8_t  unk000[0x318];
    uint32_t count; // 0x318
};

// Reasoned: whether there is no data (0x10) or its count is 0.
struct AIProcess_GetDialogueQueueEmpty_Owner
{
    bool AIProcess_GetDialogueQueueEmpty() const;

    uint8_t             unk00[0x10];
    AIProcess_GetDialogueQueueEmpty_Data* data; // 0x10
};

bool AIProcess_GetDialogueQueueEmpty_Owner::AIProcess_GetDialogueQueueEmpty() const
{
    if (!data || data->count == 0)
        return true;
    return false;
}

// @f4 0x140e474d0  game/ai/AIProcess_High.cpp:10080
extern void IMovementState_GetDirectionVector(void *component, NiPoint3 *point, bool alternate);
extern void IAnimationGraphManagerHolder_SetGraphVariable_NiPoint3(void *component, const void *key, const NiPoint3 *point);
extern uint8_t FixedStrings_strMovementDirection;

// src: reasoned update of a reference property from its active motion state.
void UpdateReferenceMotionPoint(const void *capture, void *reference) {
  if (*reinterpret_cast<void *const *>(
          static_cast<const uint8_t *>(capture) + 0x10)) {
    uint8_t *data = static_cast<uint8_t *>(reference);
    void *motion = data + 0x128;
    uint32_t mode = (*reinterpret_cast<const uint32_t *>(
                         static_cast<const uint8_t *>(motion) + 8) >>
                     14) &
                    7;
    if (mode != 0 && mode != 5) {
      NiPoint3 point;
      IMovementState_GetDirectionVector(motion, &point, false);
      IAnimationGraphManagerHolder_SetGraphVariable_NiPoint3(data + 0x48, &FixedStrings_strMovementDirection, &point);
    }
  }
}

// @f4 0x140e47530  game/ai/AIProcess_High.cpp:10094
namespace ns_AIProcess_GetPlayerActionReactionType {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    int GetPlayerActionReactionType();
};

int AIProcess::GetPlayerActionReactionType() { return pHigh ? *(int*)(pHigh + 0x2dc) : 0; }
}   // namespace ns_AIProcess_GetPlayerActionReactionType

// @f4 0x140e47550  game/ai/AIProcess_High.cpp:10100
namespace ns_AIProcess_SetPlayerActionReactionType {
// The part's setting at +0x2dc.  src: reasoned name
struct HighProcessData {
    char unknown000[0x2dc];
    uint32_t setting;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* pHigh;

    void AIProcess_SetPlayerActionReactionType(uint32_t value);
};

// Sets the part's setting, if there is a part.
void AIProcess::AIProcess_SetPlayerActionReactionType(uint32_t aeAction)
{
    if (pHigh)
        pHigh->setting = aeAction;
}
}   // namespace ns_AIProcess_SetPlayerActionReactionType

// @f4 0x140e47900  game/ai/AIProcess_High.cpp:10183
namespace ns_AIProcess_SetLastBumpDirection {
// AIProcess_SetLastBumpDirection: sets the float at +0x174 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint32_t fMotionFeedbackTimer;  // 170
    float    value;  // 174
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetLastBumpDirection(float a_value);
};

void AIProcess::AIProcess_SetLastBumpDirection(float afDirection)
{
    if (pHigh) {
        pHigh->value = afDirection;
    }
}
}   // namespace ns_AIProcess_SetLastBumpDirection

// @f4 0x140e47920  game/ai/AIProcess_High.cpp:10189
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset174(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[93];
    }
    return 0.0f;
}

// @f4 0x140e47940  game/ai/AIProcess_High.cpp:10195
namespace ns_AIProcess_QueueUpdateMovmentTypeCache {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void QueueUpdateMovmentTypeCache(bool v);
};

void AIProcess::QueueUpdateMovmentTypeCache(bool abShouldQueue) { if (pHigh) pHigh[0x597] = abShouldQueue; }
}   // namespace ns_AIProcess_QueueUpdateMovmentTypeCache

// @f4 0x140e47960  game/ai/AIProcess_High.cpp:10202
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset597(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1431]) {
        return true;
    }
    return false;
}

// @f4 0x140e47980  game/ai/AIProcess_High.cpp:10210
namespace ns_AIProcess_GetCachedMovementType {
extern "C" int BSFixedString_QLength(void* self);
extern "C" void Movement_TypeData_operator_assign(void* self, void* other);

class HighProcessData;
struct AIProcess {
    uint8_t unk00[0x10];
    void* pHigh;
};

extern "C" bool AIProcess_GetCachedMovementType(const AIProcess* self, void* arOutMovementType)
{
    void* p = self->pHigh;
    if (p != nullptr) {
        if (BSFixedString_QLength(static_cast<uint8_t*>(p) + 0x1A0) != 0) {
            Movement_TypeData_operator_assign(arOutMovementType, static_cast<uint8_t*>(self->pHigh) + 0x1A0);
            return true;
        }
    }
    return false;
}
}   // namespace ns_AIProcess_GetCachedMovementType

// @f4 0x140e479e0  game/ai/AIProcess_High.cpp:10220
namespace ns_AIProcess_GetCachedMovementSpeeds {
namespace Movement {
struct MaxSpeeds {
    MaxSpeeds& operator=(const MaxSpeeds& arSpeeds) {
        for (int i = 0; i < 7; ++i) {
            for (int j = 0; j < 4; ++j) {
                Speeds[i][j] = arSpeeds.Speeds[i][j];
            }
        }
        return *this;
    }

    float Speeds[7][4];
};
}  // namespace Movement

// The high-detail process data; only the cached movement type name (+0x1A0) and speeds (+0x1A8) are read here.
class TESShout;
class IAIWorldLocation;
class MagicItem;
class HighProcessData {
public:
    void* pUnknown000;
    void* pUnknown008;
    void* pUnknown010;
    void* pUnknown018;
    void* pUnknown020;
    void* pUnknown028;
    void* pUnknown030;
    void* pUnknown038;
    void* pUnknown040;
    TESShout* pUnknown048;
    void* pUnknown050;
    void* pUnknown058;
    void* pUnknown060;
    void* pUnknown068;
    IAIWorldLocation* pUnknown070;
    void* pUnknown078;
    void* pUnknown080;
    void* pUnknown088;
    void* pUnknown090;
    void* pUnknown098;
    void* pUnknown0A0;
    void* pUnknown0A8;
    void* pUnknown0B0;
    void* pUnknown0B8;
    void* pUnknown0C0;
    void* pUnknown0C8;
    void* pUnknown0D0;
    void* pUnknown0D8;
    void* pUnknown0E0;
    void* pUnknown0E8;
    void* pUnknown0F0;
    void* pUnknown0F8;
    void* pUnknown100;
    void* pUnknown108;
    void* pUnknown110;
    void* pUnknown118;
    void* pUnknown120;
    void* pUnknown128;
    void* pUnknown130;
    void* pUnknown138;
    void* pUnknown140;
    void* pUnknown148;
    void* pUnknown150;
    void* pUnknown158;
    void* pUnknown160;
    void* pUnknown168;
    void* pUnknown170;
    void* pUnknown178;
    void* pUnknown180;
    MagicItem* pUnknown188;
    void* pUnknown190;
    void* pUnknown198;
    BSFixedString CachedMovementTypeName;
    Movement::MaxSpeeds CachedMovementSpeeds;
};

class MiddleLowProcessData;
class MiddleHighProcessData;

class AIProcess {
public:
    bool GetCachedMovementSpeeds(Movement::MaxSpeeds& arOutSpeeds) const;

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
};

// src: PC_PDB_2019 0x140e479e0
bool AIProcess::GetCachedMovementSpeeds(Movement::MaxSpeeds& arOutSpeeds) const {
    bool bCached = pHigh && pHigh->CachedMovementTypeName.QLength();
    if (bCached) {
        arOutSpeeds = pHigh->CachedMovementSpeeds;
    }
    return bCached;
}
}   // namespace ns_AIProcess_GetCachedMovementSpeeds

// @f4 0x140e47a70  game/ai/AIProcess_High.cpp:10228
namespace ns_AIProcess_SetCrimeReaction {
struct MiddleLowProcessData;
struct MiddleHighProcessData;
struct Crime;

struct HighProcessData
{
    char m_unused[0x550];
    Crime* pCrimeToReactTo; // src: PDB 1.10.155
};

struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;  // src: PDB 1.10.155
    MiddleHighProcessData* pMiddleHigh; // src: PDB 1.10.155
    HighProcessData* pHigh;             // src: PDB 1.10.155

    void SetCrimeReaction(Crime* apCrime);
};

// src: PDB 1.10.155 - AIProcess::SetCrimeReaction
void AIProcess::SetCrimeReaction(Crime* apCrime)
{
    HighProcessData* pHigh = this->pHigh;
    if (pHigh != nullptr)
        pHigh->pCrimeToReactTo = apCrime;
}
}   // namespace ns_AIProcess_SetCrimeReaction

// @f4 0x140e47a90  game/ai/AIProcess_High.cpp:10233
namespace ns_AIProcess_GetCrimeReaction {
// The part's value at +0x550.  src: reasoned name
class Crime;
struct HighProcessData {
    char unknown000[0x550];
    Crime* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    Crime* AIProcess_GetCrimeReaction() const;
};

// The part's value, or null when there is no part.
Crime* AIProcess::AIProcess_GetCrimeReaction() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetCrimeReaction

// @f4 0x140e47ab0  game/ai/AIProcess_High.cpp:10238
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset58C(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1420]) {
        return true;
    }
    return false;
}

// @f4 0x140e47ad0  game/ai/AIProcess_High.cpp:10246
namespace ns_AIProcess_FreezeGraphLocomotionChannel {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void FreezeGraphLocomotionChannel(bool v);
};

void AIProcess::FreezeGraphLocomotionChannel(bool abFreeze) { if (pHigh) pHigh[0x58c] = abFreeze; }
}   // namespace ns_AIProcess_FreezeGraphLocomotionChannel

// @f4 0x140e47af0  game/ai/AIProcess_High.cpp:10253
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset58D(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1421]) {
        return true;
    }
    return false;
}

// @f4 0x140e47b10  game/ai/AIProcess_High.cpp:10260
namespace ns_AIProcess_FreezeGraphLocomotionEvents {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void FreezeGraphLocomotionEvents(bool v);
};

void AIProcess::FreezeGraphLocomotionEvents(bool abFreeze) { if (pHigh) pHigh[0x58d] = abFreeze; }
}   // namespace ns_AIProcess_FreezeGraphLocomotionEvents

// @f4 0x140e47b30  game/ai/AIProcess_High.cpp:10268
// Object probed by the two flags.  src: reasoned name
struct FlagObject {
    char pad000[0x58e];
    uint8_t firstFlag;      // +0x58e
    uint8_t secondFlag;     // +0x58f
};

// Holder of the object pointer.  src: reasoned name
struct FlagHolder {
    char pad000[0x10];
    FlagObject* object;     // +0x10
};

// Reports the two flags of the held object.  src: reasoned name
void AIProcess_GetLastGraphMotionVariables(FlagHolder* self, bool* first, bool* second)
{
    FlagObject* object = self->object;
    *first = object && object->firstFlag;

    FlagObject* object2 = self->object;
    if (object2 && object2->secondFlag)
        *second = true;
    else
        *second = false;
}

// @f4 0x140e47b70  game/ai/AIProcess_High.cpp:10277
struct AIProcess_SetLastGraphMotionVariables_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t* unk10;
};

extern "C" void AIProcess_SetLastGraphMotionVariables(AIProcess_SetLastGraphMotionVariables_Struct* self, uint8_t val_dl, uint8_t val_r8b)
{
    uint8_t* p = self->unk10;

    if (p != nullptr)
    {
        p[0x58e] = val_dl;
        p = self->unk10;
        p[0x58f] = val_r8b;
    }
}

// @f4 0x140e47ba0  game/ai/AIProcess_High.cpp:10288
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset53C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[335];
    }
    return 0.0f;
}

// @f4 0x140e47bc0  game/ai/AIProcess_High.cpp:10295
// name: clamp >= 0 store

// src: reasoned name (stores a clamped-to-nonnegative float into a node's field when the node exists)
void SetNonNegativeFloat(void* self, float value)
{
    void* node = *(void**)((char*)self + 0x10);
    if (node) {
        if (!(value > 0.0f))
            value = 0.0f;
        *(float*)((char*)node + 0x53c) = value;
    }
}

// @f4 0x140e47bf0  game/ai/AIProcess_High.cpp:10301
namespace ns_AIProcess_SetFaceGenGeomHandle {
// Forwards to the component at offset 0x448 of the owner object, when there is one.

struct OwnerComponent
{
	void BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager();

	uint64_t unk00;  // 00
};

struct HighProcessData
{
	uint64_t NonMorphChannelsInstance;  // 000
	uint64_t GunState_CollisionRequest;  // 008
	uint64_t GunState_UpdateTimer;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t pCurrentShout;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	uint64_t unk060;  // 060
	uint64_t unk068;  // 068
	uint64_t pSandBoxLocation;  // 070
	uint64_t LastSpokenToArray_pBuffer;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t AnimSequencer_ActionsM_pTerminator;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t AnimSequencer_ActionsM_pTable;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t PathingIdleSelectionEnums_FromState;  // 110
	uint64_t PathingIdleSelectionEnums_ToState;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t MyReanimateData_pReanimateSpell;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t CurrentMovementType_TypeName;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t pTeleportFadeRef;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t CachedPathingLocation_pNavMesh;  // 288
	uint64_t CachedPathingLocation_pNavMeshes;  // 290
	uint64_t CachedPathingLocation_spCell;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t pCachedPathingLocationNavmesh;  // 2A8
	uint64_t CachedPathingLocationLock;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t pAvoidAreas;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t strVoiceSubtitle;  // 2E0
	uint64_t KnowledgeArray_pBuffer;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t KnowledgeLock;  // 300
	uint64_t QueueofGreetingsArray_pBuffer;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t spAttackData;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t pOutputModel;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t pNode;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t pLastGreeting;  // 400
	uint64_t pNextGreeting;  // 408
	uint64_t pIdleToPlay;  // 410
	uint64_t pTalkIdle;  // 418
	uint64_t LoadingDynamicIdleFilename;  // 420
	uint64_t unk428;  // 428
	uint64_t pCommandPackage;  // 430
	uint64_t pGreetTopic;  // 438
	uint64_t unk440;  // 440
	OwnerComponent component;  // 448
};

struct AIProcess
{
	void AIProcess_SetFaceGenGeomHandle();

	uint64_t pMiddleLow;          // 00
	uint64_t pMiddleHigh;          // 08
	HighProcessData* pHigh;  // 10
};

void AIProcess::AIProcess_SetFaceGenGeomHandle()
{
	if (pHigh)
		pHigh->component.BSResource_RHandleType_operator_assign_NiPointer_NiNode_BSModelDB_BGSGrassManager();
}
}   // namespace ns_AIProcess_SetFaceGenGeomHandle

// @f4 0x140e47c10  game/ai/AIProcess_High.cpp:10306
namespace ns_AIProcess_QEventID {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    int QEventID();
};

int AIProcess::QEventID() { return pHigh ? *(int*)(pHigh + 0x388) : -1; }
}   // namespace ns_AIProcess_QEventID

// @f4 0x140e47c30  game/ai/AIProcess_High.cpp:10311
namespace ns_AIProcess_SetEventID {
// AIProcess::SetEventID  // src: PDB 1.10.155
struct HighProcessData
{
    char pad0[0x388];
    unsigned int uiRandomEventID; // src: PDB 1.10.155
};

class MiddleLowProcessData;
class MiddleHighProcessData;
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;        // src: PDB 1.10.155
    MiddleHighProcessData* pMiddleHigh;       // src: PDB 1.10.155
    HighProcessData* pHigh;  // src: PDB 1.10.155
    void SetEventID(unsigned int aiID);
};

void AIProcess::SetEventID(unsigned int aiID)
{
    HighProcessData* pHigh = this->pHigh;
    if (pHigh != nullptr)
        pHigh->uiRandomEventID = aiID;
}
}   // namespace ns_AIProcess_SetEventID

// @f4 0x140e47c50  game/ai/AIProcess_High.cpp:10316
namespace ns_AIProcess_SetDialogueTarget {
// src: RTTI (class key)

// A handle into the object handle table: index and age bits.  src: modding community (Buffout 4 PDB)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle {
public:
    uint32_t handle;
};

// A typed handle.  src: modding community (Buffout 4 PDB)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle(const BSPointerHandle& other) { this->handle = other.handle; }
};

// src: RTTI
class MiddleHighProcessData {
public:
    uint8_t pad000[0x440];
    BSPointerHandle<Actor> dialogueTarget;
};

// An actor's AI state, in parts that exist only while the actor is processed at that level.  src: RTTI
class AIProcess {
public:
    void SetDialogueTarget(BSPointerHandle<Actor> handle);

    uint8_t pad00[0x10];
    MiddleHighProcessData* middleHigh;
};

// Stores the handle when the process has its middleHigh part.  src: modding community (Buffout 4 PDB)
void AIProcess::SetDialogueTarget(BSPointerHandle<Actor> hActor)
{
    if (middleHigh) {
        middleHigh->dialogueTarget = hActor;
    }
}
}   // namespace ns_AIProcess_SetDialogueTarget

// @f4 0x140e47c70  game/ai/AIProcess_High.cpp:10321
extern "C" {
    extern uint32_t BSUntypedPointerHandle_21_5_hNull;
}

struct AIProcess_InvalidateReanimateData_Target
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

extern "C" void AIProcess_InvalidateReanimateData(AIProcess_InvalidateReanimateData_Target* self)
{
    uint64_t rdx_val = self->unk10;

    if (rdx_val != 0)
    {
        uint32_t val_eax = BSUntypedPointerHandle_21_5_hNull;
        uint32_t* target_u32 = (uint32_t*)rdx_val;
        target_u32[0x180 / 4] = val_eax;

        uint64_t* target_u64 = (uint64_t*)rdx_val;
        target_u64[0x188 / 8] = 0;
    }
}

// @f4 0x140e47ca0  game/ai/AIProcess_High.cpp:10327
namespace ns_AIProcess_GetReanimateCaster {

struct Actor
{
	char pad00[0x20];
	RefBase ref;      // 0x20
};

struct HighProcessData
{
	char pad00[0x180];
	char table[1];              // 0x180
};

struct AIProcess
{
	char pad00[0x10];
	HighProcessData* pHigh;   // 0x10
    Actor* GetReanimateCaster();
};

void BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(void* table, Actor** result) throw();

Actor* AIProcess::GetReanimateCaster()
{
	Actor* result = 0;
	HighProcessData* registry = pHigh;
	if (registry)
	{
		Actor* spcaster = 0;
		BSPointerHandleManagerInterface_Actor_HandleManager_GetSmartPointer_BGSProcedureRange(registry->table, &spcaster);
		result = spcaster;
		if (spcaster)
		{
			RefBase* ref = &spcaster->ref;
			if (((_InterlockedExchangeAdd(&ref->refCount, -1) - 1) & 0x3ff) == 0)
				ref->Destroy();
		}
	}
	return result;
}
}   // namespace ns_AIProcess_GetReanimateCaster

// @f4 0x140e47d10  game/ai/AIProcess_High.cpp:10334
namespace ns_AIProcess_GetReanimateSpell {
// The part's value at +0x188.  src: reasoned name
class MagicItem;
struct HighProcessData {
    char unknown000[0x188];
    MagicItem* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    MagicItem* AIProcess_GetReanimateSpell() const;
};

// The part's value, or null when there is no part.
MagicItem* AIProcess::AIProcess_GetReanimateSpell() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetReanimateSpell

// @f4 0x140e47d30  game/ai/AIProcess_High.cpp:10340
namespace ns_AIProcess_SetReanimateData {
class MagicItem;
struct HighProcessData {
    uint8_t unk00[0x180];
    uint32_t MyReanimateData_hCaster;
    uint32_t pad184;
    void* MyReanimateData_pReanimateSpell;
};

struct AIProcess {
    uint8_t unk00[0x10];
    HighProcessData* pHigh;
    void SetReanimateData(uint32_t* keyValue, MagicItem* ptr);
};

struct SettingsKey {
    uint32_t value;
};

SettingsKey* BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(SettingsKey** out, void* source);

void AIProcess::SetReanimateData(uint32_t* apCaster, MagicItem* apSpell)
{
    if (pHigh != 0) {
        SettingsKey* key;
        SettingsKey* result = BSPointerHandleManagerInterface_Actor_HandleManager_CreateHandle(&key, apCaster);
        pHigh->MyReanimateData_hCaster = result->value;
        pHigh->MyReanimateData_pReanimateSpell = apSpell;
    }
}
}   // namespace ns_AIProcess_SetReanimateData

// @f4 0x140e48310  game/ai/AIProcess_High.cpp:10508
namespace ns_AIProcess_SetFarGeometry {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetFarGeometry(bool v);
};

void AIProcess::SetFarGeometry(bool abFlags) { if (pHigh) pHigh[0x587] = abFlags; }
}   // namespace ns_AIProcess_SetFarGeometry

// @f4 0x140e48330  game/ai/AIProcess_High.cpp:10513
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset587(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1415]) {
        return true;
    }
    return false;
}

// @f4 0x140e48350  game/ai/AIProcess_High.cpp:10518
namespace ns_AIProcess_GetActorHeight {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x2bc.  src: reasoned name
struct HighProcessData {
    char unknown000[0x2bc];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    float AIProcess_GetActorHeight() const;
};

// The part's value, or the default when there is no part.
float AIProcess::AIProcess_GetActorHeight() const
{
    return part ? part->value : -1.0f;
}
}   // namespace ns_AIProcess_GetActorHeight

// @f4 0x140e48380  game/ai/AIProcess_High.cpp:10523
namespace ns_AIProcess_SetActorHeight {
// AIProcess_SetActorHeight: sets the float at +0x2BC of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint32_t fPrevTailPitchChange;  // 2B8
    float    value;  // 2BC
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetActorHeight(float a_value);
};

void AIProcess::AIProcess_SetActorHeight(float afHeight)
{
    if (pHigh) {
        pHigh->value = afHeight;
    }
}
}   // namespace ns_AIProcess_SetActorHeight

// @f4 0x140e483a0  game/ai/AIProcess_High.cpp:10531
namespace ns_AIProcess_GetAnimationGraphDelta {
struct HighProcessData
{
    uint8_t unknown000[0x520];
    uint32_t nipAnimationDelta_x;
    uint32_t nipAnimationDelta_y;
    uint32_t nipAnimationDelta_z;
    uint8_t unknown52c[0xc];
    uint32_t fAnimationUpdateDeltaTime;
};

struct AIProcess
{
    uint8_t unknown000[0x10];
    HighProcessData* pHigh;
    bool GetAnimationGraphDelta(uint32_t* valuesOut, uint32_t* extraOut);
};

bool AIProcess::GetAnimationGraphDelta(uint32_t* arAnimDelta, uint32_t* arfTimeDelta)
{
    if (pHigh != nullptr)
    {
        HighProcessData* target = pHigh;
        arAnimDelta[0] = target->nipAnimationDelta_x;
        arAnimDelta[1] = target->nipAnimationDelta_y;
        arAnimDelta[2] = target->nipAnimationDelta_z;
        *arfTimeDelta = pHigh->fAnimationUpdateDeltaTime;
    }
    return pHigh != nullptr;
}
}   // namespace ns_AIProcess_GetAnimationGraphDelta

// @f4 0x140e483f0  game/ai/AIProcess_High.cpp:10542
namespace ns_AIProcess_SetAnimationGraphDelta {
struct HighProcessData
{
    char pad00[0x520];
    Point3 position;
    char pad2c[0x538 - 0x52c];
    float fAnimationUpdateDeltaTime;
};

struct AIProcess
{
    char pad00[0x10];
    HighProcessData* pHigh;
    void SetAnimationGraphDelta(const Point3* point, float value);
};

void AIProcess::SetAnimationGraphDelta(const Point3* arAnimDelta, float afTimeDelta)
{
    HighProcessData* target = pHigh;
    if (target != 0)
    {
        target->position = *arAnimDelta;
        pHigh->fAnimationUpdateDeltaTime = afTimeDelta;
    }
}
}   // namespace ns_AIProcess_SetAnimationGraphDelta

// @f4 0x140e48430  game/ai/AIProcess_High.cpp:10560
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset534(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[333];
    }
    return 0.0f;
}

// @f4 0x140e48450  game/ai/AIProcess_High.cpp:10565
namespace ns_AIProcess_SetAnimationHeadingMod {
// AIProcess_SetAnimationHeadingMod: sets the float at +0x534 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t pLastGreeting;  // 400
    uint64_t pNextGreeting;  // 408
    uint64_t pIdleToPlay;  // 410
    uint64_t pTalkIdle;  // 418
    uint64_t LoadingDynamicIdleFilename;  // 420
    uint64_t unk428;  // 428
    uint64_t pCommandPackage;  // 430
    uint64_t pGreetTopic;  // 438
    uint64_t unk440;  // 440
    uint64_t hFaceGenGeomHandle;  // 448
    uint64_t unk450;  // 450
    uint64_t pLastCrippleValue;  // 458
    uint64_t unk460;  // 460
    uint64_t spHealthBarNode;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t pLeveledSpellList;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t hLipSynchAnim;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t pActorsGeneratedDetectionEvent;  // 4B8
    uint64_t spDetectionListener;  // 4C0
    uint64_t UpdateDetectionTimer;  // 4C8
    uint64_t spRequest;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t QueuedActionA_ExtendedBuffer_Core_Buffer;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t QueuedAdjustmentA_pBuffer;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t LastQueuedAdjustmentA_pBuffer;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint32_t AnimationAngleMod_y;  // 530
    float    value;  // 534
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetAnimationHeadingMod(float a_value);
};

void AIProcess::AIProcess_SetAnimationHeadingMod(float afAnimationHeadingMod)
{
    if (pHigh) {
        pHigh->value = afAnimationHeadingMod;
    }
}
}   // namespace ns_AIProcess_SetAnimationHeadingMod

// @f4 0x140e48470  game/ai/AIProcess_High.cpp:10570
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset52C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[331];
    }
    return 0.0f;
}

// @f4 0x140e48490  game/ai/AIProcess_High.cpp:10575
namespace ns_AIProcess_SetAnimationPitchMod {
// AIProcess_SetAnimationPitchMod: sets the float at +0x52C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t pLastGreeting;  // 400
    uint64_t pNextGreeting;  // 408
    uint64_t pIdleToPlay;  // 410
    uint64_t pTalkIdle;  // 418
    uint64_t LoadingDynamicIdleFilename;  // 420
    uint64_t unk428;  // 428
    uint64_t pCommandPackage;  // 430
    uint64_t pGreetTopic;  // 438
    uint64_t unk440;  // 440
    uint64_t hFaceGenGeomHandle;  // 448
    uint64_t unk450;  // 450
    uint64_t pLastCrippleValue;  // 458
    uint64_t unk460;  // 460
    uint64_t spHealthBarNode;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t pLeveledSpellList;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t hLipSynchAnim;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t pActorsGeneratedDetectionEvent;  // 4B8
    uint64_t spDetectionListener;  // 4C0
    uint64_t UpdateDetectionTimer;  // 4C8
    uint64_t spRequest;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t QueuedActionA_ExtendedBuffer_Core_Buffer;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t QueuedAdjustmentA_pBuffer;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t LastQueuedAdjustmentA_pBuffer;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint32_t nipAnimationDelta_z;  // 528
    float    value;  // 52C
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetAnimationPitchMod(float a_value);
};

void AIProcess::AIProcess_SetAnimationPitchMod(float afAnimationPitchMod)
{
    if (pHigh) {
        pHigh->value = afAnimationPitchMod;
    }
}
}   // namespace ns_AIProcess_SetAnimationPitchMod

// @f4 0x140e484b0  game/ai/AIProcess_High.cpp:10580
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset530(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[332];
    }
    return 0.0f;
}

// @f4 0x140e484d0  game/ai/AIProcess_High.cpp:10585
namespace ns_AIProcess_SetAnimationRollMod {
// AIProcess_SetAnimationRollMod: sets the float at +0x530 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t pLastGreeting;  // 400
    uint64_t pNextGreeting;  // 408
    uint64_t pIdleToPlay;  // 410
    uint64_t pTalkIdle;  // 418
    uint64_t LoadingDynamicIdleFilename;  // 420
    uint64_t unk428;  // 428
    uint64_t pCommandPackage;  // 430
    uint64_t pGreetTopic;  // 438
    uint64_t unk440;  // 440
    uint64_t hFaceGenGeomHandle;  // 448
    uint64_t unk450;  // 450
    uint64_t pLastCrippleValue;  // 458
    uint64_t unk460;  // 460
    uint64_t spHealthBarNode;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t pLeveledSpellList;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t hLipSynchAnim;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t pActorsGeneratedDetectionEvent;  // 4B8
    uint64_t spDetectionListener;  // 4C0
    uint64_t UpdateDetectionTimer;  // 4C8
    uint64_t spRequest;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t QueuedActionA_ExtendedBuffer_Core_Buffer;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t QueuedAdjustmentA_pBuffer;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t LastQueuedAdjustmentA_pBuffer;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    float    value;  // 530
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetAnimationRollMod(float a_value);
};

void AIProcess::AIProcess_SetAnimationRollMod(float afAnimationRollMod)
{
    if (pHigh) {
        pHigh->value = afAnimationRollMod;
    }
}
}   // namespace ns_AIProcess_SetAnimationRollMod

// @f4 0x140e484f0  game/ai/AIProcess_High.cpp:10550
namespace ns_AIProcess_QAnimationGraphAngleMod {
// src: reasoned name
struct NiPoint3 {
    char unknown000[1];
};
extern NiPoint3 NiPoint3_ZERO;

// The part's member at +0x52c.  src: reasoned name
struct HighProcessData {
    char unknown000[0x52c];
    NiPoint3 member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    NiPoint3* AIProcess_QAnimationGraphAngleMod() const;
};

// The part's member, or the default when there is no part.
NiPoint3* AIProcess::AIProcess_QAnimationGraphAngleMod() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace ns_AIProcess_QAnimationGraphAngleMod

// @f4 0x140e48510  game/ai/AIProcess_High.cpp:10555
namespace ns_AIProcess_SetAnimationGraphAngleMod {
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;
    uint64_t GunState_CollisionRequest;
    uint64_t GunState_UpdateTimer;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t pCurrentShout;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t pSandBoxLocation;
    uint64_t LastSpokenToArray_pBuffer;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t AnimSequencer_ActionsM_pTerminator;
    uint64_t unkB8;
    uint64_t AnimSequencer_ActionsM_pTable;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t PathingIdleSelectionEnums_FromState;
    uint64_t PathingIdleSelectionEnums_ToState;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t MyReanimateData_pReanimateSpell;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t CurrentMovementType_TypeName;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t pTeleportFadeRef;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t CachedPathingLocation_pNavMesh;
    uint64_t CachedPathingLocation_pNavMeshes;
    uint64_t CachedPathingLocation_spCell;
    uint64_t unk2A0;
    uint64_t pCachedPathingLocationNavmesh;
    uint64_t CachedPathingLocationLock;
    uint64_t unk2B8;
    uint64_t unk2C0;
    uint64_t unk2C8;
    uint64_t pAvoidAreas;
    uint64_t unk2D8;
    uint64_t strVoiceSubtitle;
    uint64_t KnowledgeArray_pBuffer;
    uint64_t unk2F0;
    uint64_t unk2F8;
    uint64_t KnowledgeLock;
    uint64_t QueueofGreetingsArray_pBuffer;
    uint64_t unk310;
    uint64_t unk318;
    uint64_t spAttackData;
    uint64_t unk328;
    uint64_t unk330;
    uint64_t pOutputModel;
    uint64_t unk340;
    uint64_t unk348;
    uint64_t unk350;
    uint64_t unk358;
    uint64_t unk360;
    uint64_t unk368;
    uint64_t unk370;
    uint64_t unk378;
    uint64_t unk380;
    uint64_t unk388;
    uint64_t pNode;
    uint64_t unk398;
    uint64_t unk3A0;
    uint64_t unk3A8;
    uint64_t unk3B0;
    uint64_t unk3B8;
    uint64_t unk3C0;
    uint64_t unk3C8;
    uint64_t unk3D0;
    uint64_t unk3D8;
    uint64_t unk3E0;
    uint64_t unk3E8;
    uint64_t unk3F0;
    uint64_t unk3F8;
    uint64_t pLastGreeting;
    uint64_t pNextGreeting;
    uint64_t pIdleToPlay;
    uint64_t pTalkIdle;
    uint64_t LoadingDynamicIdleFilename;
    uint64_t unk428;
    uint64_t pCommandPackage;
    uint64_t pGreetTopic;
    uint64_t unk440;
    uint64_t hFaceGenGeomHandle;
    uint64_t unk450;
    uint64_t pLastCrippleValue;
    uint64_t unk460;
    uint64_t spHealthBarNode;
    uint64_t unk470;
    uint64_t unk478;
    uint64_t pLeveledSpellList;
    uint64_t unk488;
    uint64_t unk490;
    uint64_t unk498;
    uint64_t hLipSynchAnim;
    uint64_t unk4A8;
    uint64_t unk4B0;
    uint64_t pActorsGeneratedDetectionEvent;
    uint64_t spDetectionListener;
    uint64_t UpdateDetectionTimer;
    uint64_t spRequest;
    uint64_t unk4D8;
    uint64_t QueuedActionA_ExtendedBuffer_Core_Buffer;
    uint64_t unk4E8;
    uint64_t QueuedAdjustmentA_pBuffer;
    uint64_t unk4F8;
    uint64_t unk500;
    uint64_t LastQueuedAdjustmentA_pBuffer;
    uint64_t unk510;
    uint64_t unk518;
    uint64_t unk520;
    uint32_t nipAnimationDelta_z;
    Point3 point;
};

struct AIProcess {
    void AIProcess_SetAnimationGraphAngleMod(const Point3& point);

    uint64_t pMiddleLow;
    uint64_t pMiddleHigh;
    HighProcessData* target;
};

// Copies the point into the target at 0x52C, when there is a target.
void AIProcess::AIProcess_SetAnimationGraphAngleMod(const Point3& arAnimAngleMod)
{
    if (target) {
        target->point = arAnimAngleMod;
    }
}
}   // namespace ns_AIProcess_SetAnimationGraphAngleMod

// @f4 0x140e48540  game/ai/AIProcess_High.cpp:8285
namespace ns_AIProcess_EndBumpTimer {
extern float real_ff7fffff;

struct HighProcessData
{
    uint8_t  unk00[0x2c0];
    uint32_t bits; // 0x2c0
};

// Reasoned: stores the default value's bits into the target (0x10).
struct AIProcess
{
    void AIProcess_EndBumpTimer();

    uint8_t               unk00[0x10];
    HighProcessData* pHigh; // 0x10
};

void AIProcess::AIProcess_EndBumpTimer()
{
    if (pHigh)
    {
        float value = real_ff7fffff;
        pHigh->bits = *(uint32_t*)&value;
    }
}
}   // namespace ns_AIProcess_EndBumpTimer

// @f4 0x140e48570  game/ai/AIProcess_High.cpp:8281
namespace ns_AIProcess_ResetBumpTimer {
extern "C" float AITimer_fTimer;

// The object the value is written through.  src: reasoned name
class HighProcessData;
struct AIProcess
{
    uint8_t m_auGap00[0x10];
    HighProcessData* pHigh;  // 0x10
    void ResetBumpTimer();
};

// The target whose 0x2c0 word receives the bit pattern.  src: reasoned name
struct ValueTarget
{
    uint8_t m_auGap00[0x2c0];
    uint32_t m_uiField2C0;  // 0x2c0
};

// src: reasoned name — copies the global float's bit pattern into the target word.
void AIProcess::ResetBumpTimer()
{
    ValueTarget* target = (ValueTarget*)pHigh;
    if (target != NULL)
    {
        union
        {
            float m_fValue;
            uint32_t m_uiBits;
        } value;
        value.m_fValue = AITimer_fTimer;
        target->m_uiField2C0 = value.m_uiBits;
    }
}
}   // namespace ns_AIProcess_ResetBumpTimer

// @f4 0x140e485a0  game/ai/AIProcess_High.cpp:10603
extern "C" {
    extern void Movement_TypeData_operator_assign(void* rcx);
}

extern "C" void AIProcess_SetCachedMovementType(void* rcx)
{
    void* unk10 = *(void* *)&((fields::AIProcess *)rcx)->pHigh;

    if (unk10 != nullptr)
    {
        void* adjusted_ptr = (uint8_t*)unk10 + 0x1a0;
        Movement_TypeData_operator_assign(adjusted_ptr);
    }
}

// @f4 0x140e485c0  game/ai/AIProcess_High.cpp:10590
namespace ns_AIProcess_SetVoiceTimer {
// AIProcess_SetVoiceTimer: sets the float at +0x3F0 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    float    value;  // 3F0
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetVoiceTimer(float a_value);
};

void AIProcess::AIProcess_SetVoiceTimer(float afTime)
{
    if (pHigh) {
        pHigh->value = afTime;
    }
}
}   // namespace ns_AIProcess_SetVoiceTimer

// @f4 0x140e485e0  game/ai/AIProcess_High.cpp:10595
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset3F0(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[252];
    }
    return 0.0f;
}

// @f4 0x140e48600  game/ai/AIProcess_High.cpp:1989
namespace ns_AIProcess_SetHitReactionTimer {
// AIProcess_SetHitReactionTimer: sets the float at +0x540 of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint64_t unk368;  // 368
    uint64_t unk370;  // 370
    uint64_t unk378;  // 378
    uint64_t unk380;  // 380
    uint64_t unk388;  // 388
    uint64_t pNode;  // 390
    uint64_t unk398;  // 398
    uint64_t unk3A0;  // 3A0
    uint64_t unk3A8;  // 3A8
    uint64_t unk3B0;  // 3B0
    uint64_t unk3B8;  // 3B8
    uint64_t unk3C0;  // 3C0
    uint64_t unk3C8;  // 3C8
    uint64_t unk3D0;  // 3D0
    uint64_t unk3D8;  // 3D8
    uint64_t unk3E0;  // 3E0
    uint64_t unk3E8;  // 3E8
    uint64_t unk3F0;  // 3F0
    uint64_t unk3F8;  // 3F8
    uint64_t pLastGreeting;  // 400
    uint64_t pNextGreeting;  // 408
    uint64_t pIdleToPlay;  // 410
    uint64_t pTalkIdle;  // 418
    uint64_t LoadingDynamicIdleFilename;  // 420
    uint64_t unk428;  // 428
    uint64_t pCommandPackage;  // 430
    uint64_t pGreetTopic;  // 438
    uint64_t unk440;  // 440
    uint64_t hFaceGenGeomHandle;  // 448
    uint64_t unk450;  // 450
    uint64_t pLastCrippleValue;  // 458
    uint64_t unk460;  // 460
    uint64_t spHealthBarNode;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t pLeveledSpellList;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t hLipSynchAnim;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t pActorsGeneratedDetectionEvent;  // 4B8
    uint64_t spDetectionListener;  // 4C0
    uint64_t UpdateDetectionTimer;  // 4C8
    uint64_t spRequest;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t QueuedActionA_ExtendedBuffer_Core_Buffer;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t QueuedAdjustmentA_pBuffer;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t LastQueuedAdjustmentA_pBuffer;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    float    value;  // 540
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetHitReactionTimer(float a_value);
};

void AIProcess::AIProcess_SetHitReactionTimer(float afTime)
{
    if (pHigh) {
        pHigh->value = afTime;
    }
}
}   // namespace ns_AIProcess_SetHitReactionTimer

// @f4 0x140e48620  game/ai/AIProcess_High.cpp:1983
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset540(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[336];
    }
    return 0.0f;
}

// @f4 0x140e48640  game/ai/AIProcess_High.cpp:10658
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset56E(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1390]) {
        return true;
    }
    return false;
}

// @f4 0x140e48660  game/ai/AIProcess_High.cpp:10663
namespace ns_AIProcess_SetSkippedLastUpdate {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetSkippedLastUpdate(bool v);
};

void AIProcess::SetSkippedLastUpdate(bool abVal) { if (pHigh) pHigh[0x56e] = abVal; }
}   // namespace ns_AIProcess_SetSkippedLastUpdate

// @f4 0x140e48680  game/ai/AIProcess_High.cpp:3999
// Sets a flag and optionally copies a dword value from a source structure.
// src: reasoned name
void SetFlagAndCopyValue(void* pThis, unsigned char flag, void* pSrc)
{
    void* pTarget = *(void**)((char*)pThis + 0x10);
    if (pTarget == 0)
    {
        return;
    }

    if (pSrc != 0)
    {
        *(uint32_t*)((char*)pTarget + 0x340) = *(uint32_t*)((char*)pSrc + 0x14);
    }

    *(unsigned char*)((char*)*(void**)((char*)pThis + 0x10) + 0x582) = flag;
    *(unsigned char*)((char*)*(void**)((char*)pThis + 0x10) + 0x583) = 1;
}

// @f4 0x140e486c0  game/ai/AIProcess_High.cpp:4011
namespace ns_AIProcess_QPlayerActivationQueued {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x583.  src: reasoned name
struct HighProcessData {
    char unknown000[0x583];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    bool AIProcess_QPlayerActivationQueued() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_QPlayerActivationQueued() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_QPlayerActivationQueued

// @f4 0x140e486e0  game/ai/AIProcess_High.cpp:10624
namespace ns_AIProcess_GetAnimationSequencer {
// src: reasoned name
struct BGSAnimationSequencer {
    char unknown000[1];
};

// The part's member at +0x90.  src: reasoned name
struct HighProcessData {
    char unknown000[0x90];
    BGSAnimationSequencer member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    BGSAnimationSequencer* AIProcess_GetAnimationSequencer() const;
};

// The part's member, or the default when there is no part.
BGSAnimationSequencer* AIProcess::AIProcess_GetAnimationSequencer() const
{
    return part ? &part->member : 0;
}
}   // namespace ns_AIProcess_GetAnimationSequencer

// @f4 0x140e488b0  game/ai/AIProcess_High.cpp:10648
namespace ns_AIProcess_SetMaxAlpha {
// src: PDB 1.10.155
struct MiddleLowProcessData;
// src: PDB 1.10.155
struct MiddleHighProcessData;

// src: PDB 1.10.155
struct HighProcessData
{
    char pad[0x374];
    float fMaxAlpha;
};

// src: PDB 1.10.155
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    void SetMaxAlpha(float afAlpha);
};

// AIProcess::SetMaxAlpha  // src: PDB 1.10.155
void AIProcess::SetMaxAlpha(float afAlpha)
{
    HighProcessData* pHigh = this->pHigh;
    if (pHigh != nullptr)
        pHigh->fMaxAlpha = afAlpha;
}
}   // namespace ns_AIProcess_SetMaxAlpha

// @f4 0x140e488d0  game/ai/AIProcess_High.cpp:10653
namespace ns_AIProcess_QMaxAlpha {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x374.  src: reasoned name
struct HighProcessData {
    char unknown000[0x374];
    float value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    float AIProcess_QMaxAlpha() const;
};

// The part's value, or the default when there is no part.
float AIProcess::AIProcess_QMaxAlpha() const
{
    return part ? part->value : 1.0f;
}
}   // namespace ns_AIProcess_QMaxAlpha

// @f4 0x140e48900  game/ai/AIProcess_High.cpp:2940
namespace ns_AIProcess_GetPlayerActivated {
// src: reasoned name
struct Member {
    char unknown000[1];
};

// The part's value at +0x593.  src: reasoned name
struct HighProcessData {
    char unknown000[0x593];
    bool flag;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    bool AIProcess_GetPlayerActivated() const;
};

// The part's value, or the default when there is no part.
bool AIProcess::AIProcess_GetPlayerActivated() const
{
    return part ? part->flag : false;
}
}   // namespace ns_AIProcess_GetPlayerActivated

// @f4 0x140e48920  game/ai/AIProcess_High.cpp:2951
namespace ns_AIProcess_SetPlayerActivated {
struct HighProcessData
{
    uint8_t& StatusFlag()
    {
        const size_t statusFlagOffset = 0x593;
        return reinterpret_cast<uint8_t*>(this)[statusFlagOffset];
    }
};

class MiddleLowProcessData;
class MiddleHighProcessData;
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;

    void AIProcess_SetPlayerActivated(bool status);
};

void AIProcess::AIProcess_SetPlayerActivated(bool abActivate)
{
    HighProcessData* process = pHigh;
    if (process)
        process->StatusFlag() = abActivate;
}
}   // namespace ns_AIProcess_SetPlayerActivated

// @f4 0x140e48940  game/ai/AIProcess_High.cpp:10670
namespace ns_AIProcess_SetDesiredPathingData {
struct IdleSelectionMovementData
{
    int32_t eType;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    Point3 p0;
    uint32_t pad0;
    Point3 p1;
    uint32_t pad1;
    Point3 p2;
    uint32_t pad2;
    Point3 p3;
    uint32_t pad3;
    Point3 p4;
    uint32_t pad4;
    Point3 p5;
    uint32_t unk6c;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t unk80;
    uint32_t unk84;
    uint32_t unk88;
    uint32_t unk8c;
    uint32_t unk90;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t unka4;
    uint32_t unka8;
    uint32_t unkac;
    uint32_t unkb0;
    uint32_t unkb4;
    uint32_t unkb8;
    uint32_t unkbc;
    uint32_t unkc0;
    uint32_t unkc4;
    uint32_t unkc8;
    uint32_t unkcc;
    uint32_t unkd0;
    uint32_t unkd4;
    uint32_t unkd8;
    uint32_t unkdc;
    uint8_t bRequestQuickTurn;
};

struct HighProcessData
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t GunState_UpdateTimer_fStartTime;
    uint32_t GunState_UpdateTimer_fTargetTime;
    uint32_t GunState_fGunStateChangedTimeStamp;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t replayDelayA_iSize;
    uint32_t unk3c;
    uint32_t eVoiceState;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t eCurrentShoutVariation;
    uint32_t fVoiceTimeElapsed;
    uint32_t fVoiceRecoveryTime;
    uint32_t fHealthRegenDelay;
    uint32_t fConditionRegenDelay;
    uint32_t fStaminaRegenDelay;
    uint32_t fAPRegenDelay;
    uint32_t fRadsRegenDelay;
    uint32_t unk70;
    uint32_t unk74;
    uint32_t unk78;
    uint32_t unk7c;
    uint32_t LastSpokenToArray_iAllocSize;
    uint32_t unk84;
    uint32_t LastSpokenToArray_iSize;
    uint32_t unk8c;
    uint32_t AnimSequencer_uiNumSequences;
    uint32_t unk94;
    uint32_t unk98;
    uint32_t unk9c;
    uint32_t unka0;
    uint32_t AnimSequencer_ActionsM_uiSize;
    uint32_t AnimSequencer_ActionsM_uiFree;
    uint32_t AnimSequencer_ActionsM_uiLastFree;
    uint32_t unkb0;
    uint32_t unkb4;
    uint32_t unkb8;
    uint32_t unkbc;
    uint32_t unkc0;
    uint32_t unkc4;
    Point3 p0;
    Point3 p1;
    Point3 p2;
    Point3 p3;
    Point3 p4;
    Point3 p5;
    uint32_t PathingIdleSelectionEnums_FromState_eFromSpeed;
    uint32_t PathingIdleSelectionEnums_FromState_eFromDirection;
    uint32_t PathingIdleSelectionEnums_ToState_eToSpeed;
    uint32_t PathingIdleSelectionEnums_ToState_eToDirection;
    uint32_t MovementOutput_HandlerData_MovementRotation_x;
    uint32_t MovementOutput_HandlerData_MovementRotation_y;
    uint32_t MovementOutput_HandlerData_MovementRotation_z;
    uint32_t unk12c;
    uint32_t MovementOutput_HandlerData_RotationSpeed_x;
    uint32_t MovementOutput_HandlerData_RotationSpeed_y;
    uint32_t MovementOutput_HandlerData_RotationSpeed_z;
    uint32_t unk13c;
    uint32_t MovementOutput_HandlerData_fMovementSpeed;
    uint32_t unk144;
    uint32_t unk148;
    uint32_t unk14c;
    uint32_t MovementOutput_TweenerData_Velocity_x;
    uint32_t MovementOutput_TweenerData_Velocity_y;
    uint32_t MovementOutput_TweenerData_Velocity_z;
    uint32_t MovementOutput_TweenerData_RotationSpeed_x;
    uint32_t MovementOutput_TweenerData_RotationSpeed_y;
    uint32_t MovementOutput_TweenerData_RotationSpeed_z;
    uint32_t unk168;
    uint32_t unk16c;
    uint32_t fMotionFeedbackTimer;
    uint32_t fLastBumpDirection;
    uint32_t hLastExtDoorActivated;
    uint32_t fActivationHeight;
    uint32_t MyReanimateData_hCaster;
    uint32_t unk184;
    uint32_t unk188;
    uint32_t unk18c;
    uint32_t unk190;
    uint32_t unk194;
    uint32_t unk198;
    uint32_t unk19c;
    uint32_t unk1a0;
    uint32_t unk1a4;
    uint32_t unk1a8;
    uint32_t unk1ac;
    uint32_t unk1b0;
    uint32_t unk1b4;
    uint32_t unk1b8;
    uint32_t unk1bc;
    uint32_t unk1c0;
    uint32_t unk1c4;
    uint32_t unk1c8;
    uint32_t unk1cc;
    uint32_t unk1d0;
    uint32_t unk1d4;
    uint32_t unk1d8;
    uint32_t unk1dc;
    uint32_t unk1e0;
    uint32_t unk1e4;
    uint32_t unk1e8;
    uint32_t unk1ec;
    uint32_t unk1f0;
    uint32_t unk1f4;
    uint32_t unk1f8;
    uint32_t unk1fc;
    uint32_t unk200;
    uint32_t unk204;
    uint32_t unk208;
    uint32_t unk20c;
    uint32_t unk210;
    uint32_t unk214;
    uint32_t CurrentMovementType_fFloatHeight;
    uint32_t CurrentMovementType_fFlightAngleGain;
    uint32_t eFadeState;
    uint32_t fFadeAlpha;
    uint32_t unk228;
    uint32_t unk22c;
    uint32_t fElevatorFadeTimer;
    uint32_t unk234;
    uint32_t unk238;
    uint32_t unk23c;
    uint32_t unk240;
    uint32_t unk244;
    uint32_t unk248;
    uint32_t unk24c;
    uint32_t unk250;
    uint32_t fHeadTrackTargetTimer;
    uint32_t HeadTrackTargetOffset_x;
    uint32_t HeadTrackTargetOffset_y;
    uint32_t HeadTrackTargetOffset_z;
    uint32_t fHeadTrackHoldOffsetHoldTimer;
    uint32_t fHeadTrackTargetOffsetTimer;
    uint32_t uiEyeTrackHandle;
    uint32_t hLastTarget;
    uint32_t hPathLookAtTarget;
    uint32_t CachedPathingLocation_Location_x;
    uint32_t CachedPathingLocation_Location_y;
    uint32_t CachedPathingLocation_Location_z;
    uint32_t unk284;
    uint32_t unk288;
    uint32_t unk28c;
    uint32_t unk290;
    uint32_t unk294;
    uint32_t unk298;
    uint32_t unk29c;
    uint32_t unk2a0;
    uint32_t unk2a4;
    uint32_t unk2a8;
    uint32_t unk2ac;
    uint32_t CachedPathingLocationLock_OwningThread;
    uint32_t CachedPathingLocationLock_uiLockCount;
    uint32_t fPrevTailPitchChange;
    uint32_t fCachedActorHeight;
    uint32_t fBumpTimer;
    uint32_t fBumpReactionTimer;
    uint32_t eBumped;
    uint32_t fTakeBackTimer;
    uint32_t unk2d0;
    uint32_t unk2d4;
    uint32_t fAvoidWaitTimer;
    uint32_t ePlayerActionReactionType;
    uint32_t unk2e0;
    uint32_t unk2e4;
    uint32_t unk2e8;
    uint32_t unk2ec;
    uint32_t KnowledgeArray_iAllocSize;
    uint32_t unk2f4;
    uint32_t KnowledgeArray_iSize;
    uint32_t unk2fc;
    uint32_t KnowledgeLock_uiWriterThread;
    uint32_t KnowledgeLock_uiLock;
    uint32_t unk308;
    uint32_t unk30c;
    uint32_t QueueofGreetingsArray_iAllocSize;
    uint32_t unk314;
    uint32_t QueueofGreetingsArray_iSize;
    uint32_t unk31c;
    uint32_t unk320;
    uint32_t unk324;
    uint32_t LocationOffsetByWaterPoint_x;
    uint32_t LocationOffsetByWaterPoint_y;
    uint32_t LocationOffsetByWaterPoint_z;
    uint32_t unk334;
    uint32_t unk338;
    uint32_t unk33c;
    uint32_t uiActivateTopicID;
    uint32_t fDistanceSqFromPlayer;
    uint32_t DeathForceDirection_x;
    uint32_t DeathForceDirection_y;
    uint32_t DeathForceDirection_z;
    uint32_t fDeathForce;
    uint32_t fStaggerDirection;
    uint32_t fStaggerMagnitude;
    uint32_t fLastAngleToCamera;
    uint32_t fTalkTimer;
    uint32_t fDetectListTimer;
    uint32_t fIdleChatterTimer;
    uint32_t fClearTalkToListTimer;
    uint32_t fMaxAlpha;
    uint32_t fPackageEvalTimer;
    uint32_t fUseItemTimer;
    uint32_t fProcedureEvalTimer;
    uint32_t fCheckToTalkTimer;
    uint32_t uiRandomEventID;
    uint32_t unk38c;
    uint32_t unk390;
    uint32_t unk394;
    uint32_t fDelayTimer;
    uint32_t fDistanceMoved;
    uint32_t fTurnTime;
    uint32_t fEvaluateAcquireTimer;
    uint32_t unk3a8;
    uint32_t LeftWeaponLastPos_x;
    uint32_t LeftWeaponLastPos_y;
    uint32_t LeftWeaponLastPos_z;
    uint32_t RightWeaponLastPos_x;
    uint32_t RightWeaponLastPos_y;
    uint32_t RightWeaponLastPos_z;
    uint32_t hGreetActor;
    uint32_t fSoundDelay;
    uint32_t unk3cc;
    uint32_t unk3d0;
    uint32_t unk3d4;
    uint32_t unk3d8;
    uint32_t fGreetingTimer;
    uint32_t fExclusiveTimer;
    uint32_t fIdleTimer;
    uint32_t fDetectGreetTimer;
    uint32_t fBreathTimer;
    uint32_t fVoiceTimer;
    uint32_t fDyingTimer;
    uint32_t fAwarePlayerTimer;
    uint32_t fHelloTimer;
    uint32_t unk400;
    uint32_t unk404;
    uint32_t unk408;
    uint32_t unk40c;
    uint32_t unk410;
    uint32_t unk414;
    uint32_t unk418;
    uint32_t unk41c;
    uint32_t unk420;
    uint32_t unk424;
    uint32_t hIdleTarget;
    uint32_t unk42c;
    uint32_t unk430;
    uint32_t unk434;
    uint32_t unk438;
    uint32_t unk43c;
    uint32_t hDialogTarget;
    uint32_t unk444;
    uint32_t unk448;
    uint32_t unk44c;
    uint32_t fScriptPackageEndTime;
    uint32_t unk454;
    uint32_t unk458;
    uint32_t unk45c;
    uint32_t fHealthBarAlphaValue;
    uint32_t unk464;
    uint32_t unk468;
    uint32_t unk46c;
    uint32_t fActorHealthPercentage;
    uint32_t fHealthBarEmittanceValue;
    uint32_t iNumberGuardsPursuing;
    uint32_t fReEquipArmorTimer;
    uint32_t unk480;
    uint32_t unk484;
    uint32_t fDetectionModifier;
    uint32_t fDetectionModifierTimer;
    uint32_t fLightLevel;
    uint32_t fSceneHeadTrackTimer;
    uint32_t fPCapVoiceFailsafeTimer;
    uint32_t fLightLevelTimeStamp;
    uint32_t unk4a0;
    uint32_t unk4a4;
    uint32_t fLipTime;
    uint32_t fActivateDoorFailedTimer;
    uint32_t iDetectionCounter;
    uint32_t unk4b4;
    uint32_t unk4b8;
    uint32_t unk4bc;
    uint32_t unk4c0;
    uint32_t unk4c4;
    uint32_t UpdateDetectionTimer_fStartTime;
    uint32_t UpdateDetectionTimer_fTargetTime;
    uint32_t unk4d0;
    uint32_t unk4d4;
    uint32_t unk4d8;
    uint32_t unk4dc;
    uint32_t unk4e0;
    uint32_t unk4e4;
    uint32_t QueuedActionA_iSize;
    uint32_t unk4ec;
    uint32_t unk4f0;
    uint32_t unk4f4;
    uint32_t QueuedAdjustmentA_iAllocSize;
    uint32_t unk4fc;
    uint32_t QueuedAdjustmentA_iSize;
    uint32_t unk504;
    uint32_t unk508;
    uint32_t unk50c;
    uint32_t LastQueuedAdjustmentA_iAllocSize;
    uint32_t unk514;
    uint32_t LastQueuedAdjustmentA_iSize;
    uint32_t unk51c;
    uint32_t nipAnimationDelta_x;
    uint32_t nipAnimationDelta_y;
    uint32_t nipAnimationDelta_z;
    uint32_t AnimationAngleMod_x;
    uint32_t AnimationAngleMod_y;
    uint32_t AnimationAngleMod_z;
    uint32_t fAnimationUpdateDeltaTime;
    uint32_t fAbsorbVisualTimer;
    uint32_t fHitReactionTimer;
    uint32_t fHoldFaceTimer;
    uint32_t fTryTalkIdleTimer;
    uint32_t unk54c;
    uint32_t unk550;
    uint32_t unk554;
    uint32_t unk558;
    uint32_t eCommandType;
    uint32_t unk560;
    uint32_t unk564;
    uint32_t hQueuedDialogueTarget;
    uint32_t unk56c;
    uint32_t unk570;
    uint32_t unk574;
    uint32_t unk578;
    uint32_t unk57c;
    uint32_t unk580;
    uint32_t unk584;
    uint32_t unk588;
    uint32_t unk58c;
    uint32_t unk590;
    uint32_t unk594;
    uint32_t unk598;
    uint8_t bDonotInterruptAnimation;
    uint8_t bDialogueInterruptQueued;
    uint8_t bpCapLineFailed;
    uint8_t bPathingRequestQuickTurn;
};

struct AIProcess
{
    uint64_t pMiddleLow;
    uint64_t pMiddleHigh;
    HighProcessData* target;
    void SetDesiredPathingData(IdleSelectionMovementData* source);
};

void MovementLargeDelta_GenerateIdleSelectionEnums(IdleSelectionMovementData*, void*);
void MovementLargeDelta_IdleSelectionData_Clear(void*);

void AIProcess::SetDesiredPathingData(IdleSelectionMovementData* arIdleSelectionData)
{
    HighProcessData* target = this->target;
    if (target != nullptr)
    {
        this->target->p0 = arIdleSelectionData->p0;
        this->target->p1 = arIdleSelectionData->p1;
        this->target->p2 = arIdleSelectionData->p2;
        this->target->p3 = arIdleSelectionData->p3;
        this->target->p4 = arIdleSelectionData->p4;
        this->target->p5 = arIdleSelectionData->p5;
        this->target->bPathingRequestQuickTurn = arIdleSelectionData->bRequestQuickTurn;
        if (arIdleSelectionData->eType != IMovementSelectIdle::MOVEMENT_IDLE_INVALID)
            MovementLargeDelta_GenerateIdleSelectionEnums(arIdleSelectionData, (uint8_t*)this->target + 0x110);
        else
            MovementLargeDelta_IdleSelectionData_Clear((uint8_t*)this->target + 0x110);
    }
}
}   // namespace ns_AIProcess_SetDesiredPathingData

// @f4 0x140e48a50  game/ai/AIProcess_High.cpp:10692
namespace ns_AIProcess_SetDesiredPathingDataFromMovementController {
class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3& operator*=(float f) { x *= f; y *= f; z *= f; return *this; }
};

extern NiPoint3 NiPoint3_ZERO;
extern char IMovementQueryDesiredDeltas_TypeString;

namespace MovementUtils {
    void ComputeDirectionFromEulerAngles(const NiPoint3& aAngles, NiPoint3& arOutDirection);
}

class IMovementQueryDesiredDeltas {
public:
    virtual ~IMovementQueryDesiredDeltas();
    virtual float GetSpeed() const;
    virtual void GetDesiredAngles(NiPoint3& arAngles) const;
    virtual void GetLocation(NiPoint3& arLocation) const;
};

struct BSTSmartPointerIntrusiveRefCount;

class MovementControllerNPC {
public:
    virtual ~MovementControllerNPC();
    virtual void RegisterInterface();
    virtual void v2();
    virtual void* QueryInterface(const void* apID) const;
};

template <class T, class RefManager>
class BSTSmartPointer {
public:
    T* pObject;
    operator bool() const { return pObject != 0; }
    T* operator->() const { return pObject; }
};

class IMovementState {
public:
    virtual ~IMovementState();
    virtual void DoGetNumericID();
    virtual void DoGetPathingLocation();
    virtual void DoGetLocation();
    virtual void DoGetEulerAngles();
    virtual float GetMovementSpeed() const;
    virtual void DoGetAnimationSpeed();
    virtual void DoGetCurrentSpeed();
    virtual void GetDesiredLocation(NiPoint3& arLocation) const;
    virtual void GetEulerAngles(NiPoint3& arAngles) const;
};

class ActorBase {
public:
    virtual ~ActorBase();
    char pad[0x120];
};

class Actor : public ActorBase, public IMovementState {
public:
    const BSTSmartPointer<MovementControllerNPC, BSTSmartPointerIntrusiveRefCount>& QMovementControllerNPC() const;
};

struct HighProcessData {
    char pad00[0xc8];
    NiPoint3 DesiredMovementDirection;
    NiPoint3 DesiredLocation;
    NiPoint3 PathingVelocity;
    NiPoint3 PathingLocation;
    NiPoint3 PathingDirection;
    NiPoint3 PathingDesiredLocation;
    char pad110[0x59f - 0x110];
    bool bPathingDataDirty;
};

class MiddleLowProcessData;
class MiddleHighProcessData;
class AIProcess {
public:
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    void SetDesiredPathingDataFromMovementController(const Actor& arActor);
};

// src: PC_PDB_2019 0x140e48a50
void AIProcess::SetDesiredPathingDataFromMovementController(const Actor& arActor)
{
    if (pHigh && arActor.QMovementControllerNPC()) {
        IMovementQueryDesiredDeltas* pPathing = static_cast<IMovementQueryDesiredDeltas*>(
            arActor.QMovementControllerNPC()->QueryInterface(&IMovementQueryDesiredDeltas_TypeString));
        if (pPathing) {
            NiPoint3 movementEuler;
            arActor.GetEulerAngles(movementEuler);
            MovementUtils::ComputeDirectionFromEulerAngles(movementEuler, pHigh->DesiredMovementDirection);
            pHigh->DesiredMovementDirection *= arActor.GetMovementSpeed();
            arActor.GetDesiredLocation(pHigh->DesiredLocation);
            pHigh->PathingVelocity = NiPoint3_ZERO;
            pPathing->GetLocation(pHigh->PathingLocation);
            NiPoint3 desiredMovementAngle;
            pPathing->GetDesiredAngles(desiredMovementAngle);
            MovementUtils::ComputeDirectionFromEulerAngles(desiredMovementAngle - pHigh->PathingLocation, pHigh->PathingDirection);
            pHigh->PathingDirection *= pPathing->GetSpeed();
            arActor.GetDesiredLocation(pHigh->PathingDesiredLocation);
            pHigh->bPathingDataDirty = false;
        }
    }
}
}   // namespace ns_AIProcess_SetDesiredPathingDataFromMovementController

// @f4 0x140e48c30  game/ai/AIProcess_High.cpp:10729
namespace ns_AIProcess_ClearDesiredPathingData {
struct NiPoint3 {
    float x;
    float y;
    float z;

    NiPoint3& operator=(const NiPoint3& rhs) {
        x = rhs.x;
        y = rhs.y;
        z = rhs.z;
        return *this;
    }
};

extern const NiPoint3 NiPoint3_ZERO;

struct MiddleHighProcessData {
    uint8_t unk00[0xC8];
    NiPoint3 unkC8;
    NiPoint3 unkD4;
    NiPoint3 unkE0;
    NiPoint3 unkEC;
    NiPoint3 unkF8;
    NiPoint3 unk104;
    uint8_t unk110[0x48F];
    uint8_t unk59F;
};

class AIProcess {
public:
    uint8_t unk00[0x10];
    MiddleHighProcessData* middleHigh;

    void ClearDesiredPathingData();
};

void AIProcess::ClearDesiredPathingData() {
    if (middleHigh) {
        middleHigh->unkC8 = NiPoint3_ZERO;
        middleHigh->unkD4 = NiPoint3_ZERO;
        middleHigh->unkE0 = NiPoint3_ZERO;
        middleHigh->unkEC = NiPoint3_ZERO;
        middleHigh->unkF8 = NiPoint3_ZERO;
        middleHigh->unk104 = NiPoint3_ZERO;
        middleHigh->unk59F = 0;
    }
}
}   // namespace ns_AIProcess_ClearDesiredPathingData

// @f4 0x140e48d90  game/ai/AIProcess_High.cpp:10744
namespace ns_AIProcess_QPathingCurrentMovementSpeed {
// AIProcess::QPathingCurrentMovementSpeed  // src: PDB 1.10.155

struct HighProcessData
{
    char pad[0xc8];
    NiPoint3 PathingCurrentMovementSpeed;
};

class MiddleLowProcessData;
class MiddleHighProcessData;
struct AIProcess
{
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    const NiPoint3* QPathingCurrentMovementSpeed();
};

extern unsigned char NiPoint3_ZERO[];

const NiPoint3* AIProcess::QPathingCurrentMovementSpeed()
{
    HighProcessData* pHigh = this->pHigh;
    if (pHigh != nullptr)
        return &pHigh->PathingCurrentMovementSpeed;
    return (const NiPoint3*)NiPoint3_ZERO;
}
}   // namespace ns_AIProcess_QPathingCurrentMovementSpeed

// @f4 0x140e48db0  game/ai/AIProcess_High.cpp:10748
namespace ns_AIProcess_QPathingCurrentRotationSpeed {
// src: reasoned name
struct NiPoint3 {
    char unknown000[1];
};
extern NiPoint3 NiPoint3_ZERO;

// The part's member at +0xd4.  src: reasoned name
struct HighProcessData {
    char unknown000[0xd4];
    NiPoint3 member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    NiPoint3* AIProcess_QPathingCurrentRotationSpeed() const;
};

// The part's member, or the default when there is no part.
NiPoint3* AIProcess::AIProcess_QPathingCurrentRotationSpeed() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace ns_AIProcess_QPathingCurrentRotationSpeed

// @f4 0x140e48dd0  game/ai/AIProcess_High.cpp:10752
namespace ns_AIProcess_QPathingDesiredPosition {
// src: reasoned name
struct NiPoint3 {
    char unknown000[1];
};
extern NiPoint3 NiPoint3_ZERO;

// The part's member at +0xe0.  src: reasoned name
struct HighProcessData {
    char unknown000[0xe0];
    NiPoint3 member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    NiPoint3* AIProcess_QPathingDesiredPosition() const;
};

// The part's member, or the default when there is no part.
NiPoint3* AIProcess::AIProcess_QPathingDesiredPosition() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace ns_AIProcess_QPathingDesiredPosition

// @f4 0x140e48df0  game/ai/AIProcess_High.cpp:10756
namespace ns_AIProcess_QPathingDesiredOrientation {
// src: reasoned name
struct NiPoint3 {
    char unknown000[1];
};
extern NiPoint3 NiPoint3_ZERO;

// The part's member at +0xec.  src: reasoned name
struct HighProcessData {
    char unknown000[0xec];
    NiPoint3 member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    NiPoint3* AIProcess_QPathingDesiredOrientation() const;
};

// The part's member, or the default when there is no part.
NiPoint3* AIProcess::AIProcess_QPathingDesiredOrientation() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace ns_AIProcess_QPathingDesiredOrientation

// @f4 0x140e48e10  game/ai/AIProcess_High.cpp:10760
namespace ns_AIProcess_QPathingDesiredMovementSpeed {
// src: reasoned name
struct NiPoint3 {
    char unknown000[1];
};
extern NiPoint3 NiPoint3_ZERO;

// The part's member at +0xf8.  src: reasoned name
struct HighProcessData {
    char unknown000[0xf8];
    NiPoint3 member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    NiPoint3* AIProcess_QPathingDesiredMovementSpeed() const;
};

// The part's member, or the default when there is no part.
NiPoint3* AIProcess::AIProcess_QPathingDesiredMovementSpeed() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace ns_AIProcess_QPathingDesiredMovementSpeed

// @f4 0x140e48e30  game/ai/AIProcess_High.cpp:10764
namespace ns_AIProcess_QPathingDesiredRotationSpeed {
// src: reasoned name
struct NiPoint3 {
    char unknown000[1];
};
extern NiPoint3 NiPoint3_ZERO;

// The part's member at +0x104.  src: reasoned name
struct HighProcessData {
    char unknown000[0x104];
    NiPoint3 member;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    NiPoint3* AIProcess_QPathingDesiredRotationSpeed() const;
};

// The part's member, or the default when there is no part.
NiPoint3* AIProcess::AIProcess_QPathingDesiredRotationSpeed() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace ns_AIProcess_QPathingDesiredRotationSpeed

// @f4 0x140e48e50  game/ai/AIProcess_High.cpp:10768
namespace ns_AIProcess_QPathingIdleSelectionEnums {
struct HighProcessData {
    uint8_t unk000[0x110];
    uint32_t PathingIdleSelectionEnums_FromState_eFromSpeed;
    uint32_t PathingIdleSelectionEnums_FromState_eFromDirection;
    uint32_t PathingIdleSelectionEnums_ToState_eToSpeed;
    uint32_t PathingIdleSelectionEnums_ToState_eToDirection;
};

struct AIProcess {
    uint64_t pMiddleLow;
    uint64_t pMiddleHigh;
    HighProcessData* pHigh;
};

extern "C" bool AIProcess_QPathingIdleSelectionEnums(const AIProcess* self, uint32_t* arOutIdleEnums)
{
    HighProcessData* sub = self->pHigh;
    bool result = sub != nullptr;
    if (sub != nullptr) {
        arOutIdleEnums[0] = sub->PathingIdleSelectionEnums_FromState_eFromSpeed;
        arOutIdleEnums[1] = sub->PathingIdleSelectionEnums_FromState_eFromDirection;
        arOutIdleEnums[2] = sub->PathingIdleSelectionEnums_ToState_eToSpeed;
        arOutIdleEnums[3] = sub->PathingIdleSelectionEnums_ToState_eToDirection;
    }
    return result;
}
}   // namespace ns_AIProcess_QPathingIdleSelectionEnums

// @f4 0x140e48e90  game/ai/AIProcess_High.cpp:10777
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset59F(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1439]) {
        return true;
    }
    return false;
}

// @f4 0x140e49230  game/ai/AIProcess_High.cpp:17334
// AIProcess_ClearCachedPathingLocation: 142 bytes.

struct UnkSettings278 {
    float unk00;
    float unk04;
    float unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    uint16_t unk28;
    uint8_t unk2A;
    uint8_t unk2B;
    uint32_t unk2C;
};

void* BSPathingLocation_ctor(UnkSettings278* self);
void* BSPathingLocation_operator_assign(UnkSettings278* self, const UnkSettings278* source);
void BSPathingLocation_dtor(UnkSettings278* self);

struct Outer {
    void* unk00;
    void* unk08;
    void* inner10;
};

void AIProcess_ClearCachedPathingLocation(Outer* self)
{
    char* lock = (char*)self->inner10;
    if (lock == 0) {
        return;
    }

    lock += 0x2B0;
    ((BSSpinLock*)lock)->Lock(0);

    UnkSettings278 temp;
    BSPathingLocation_operator_assign((UnkSettings278*)((char*)self->inner10 + 0x278),
                  (UnkSettings278*)BSPathingLocation_ctor(&temp));
    BSPathingLocation_dtor(&temp);

    *(void**)((char*)self->inner10 + 0x2A8) = 0;

    if (lock != 0) {
        ((BSSpinLock*)lock)->Unlock();
    }
}

// @f4 0x140e492d0  game/ai/AIProcess_High.cpp:18742
// src: REASONED checks for a nonzero member only if the outer pointer is present.
bool HasOptionalByteAt10Offset57F(const uint8_t* const* fields) {
    const uint8_t* values = fields[2];
    if (values && values[1407]) {
        return true;
    }
    return false;
}

// @f4 0x140e492f0  game/ai/AIProcess_High.cpp:18749
namespace ns_AIProcess_SetApproachingAutoTeleportDoor {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetApproachingAutoTeleportDoor(bool v);
};

void AIProcess::SetApproachingAutoTeleportDoor(bool abApproachingAutoTeleportDoor) { if (pHigh) pHigh[0x57f] = abApproachingAutoTeleportDoor; }
}   // namespace ns_AIProcess_SetApproachingAutoTeleportDoor

// @f4 0x140e49310  game/ai/AIProcess_High.cpp:18756
namespace ns_AIProcess_GetMovementOutputData {
class __declspec(align(16)) NiPoint3A:public NiPoint3 {public:NiPoint3A& operator=(const NiPoint3A& other){_mm_store_ps(&x,_mm_load_ps(&other.x));return *this;}};
struct MovementData {
    NiPoint3A MovementRotation;
    NiPoint3A RotationSpeed;
    float fMovementSpeed;
    MovementData& operator=(const MovementData& other){MovementRotation=other.MovementRotation;RotationSpeed=other.RotationSpeed;fMovementSpeed=other.fMovementSpeed;return *this;}
};
struct MovementTweenerOutputData {
    NiPoint3 Velocity;
    NiPoint3 RotationSpeed;
    MovementTweenerOutputData& operator=(const MovementTweenerOutputData& other){Velocity=other.Velocity;RotationSpeed=other.RotationSpeed;return *this;}
};
struct ActorMovementData {MovementData HandlerData;MovementTweenerOutputData TweenerData;};
class MiddleLowProcessData;class MiddleHighProcessData;
class HighProcessData {
public:const ActorMovementData& GetMovementOutput()const {return *reinterpret_cast<const ActorMovementData*>(reinterpret_cast<const char*>(this)+288);}
};
class AIProcess {
    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
public:bool GetMovementOutputData(ActorMovementData& arOutOutputData)const;
};
// src: PC_PDB_2019 0x140e49310
bool AIProcess::GetMovementOutputData(ActorMovementData& arOutOutputData)const {
    bool available=pHigh!=0;
    if(available)arOutOutputData=pHigh->GetMovementOutput();
    return available;
}
static_assert(sizeof(MovementData)==48,"Movement handler layout");
static_assert(sizeof(ActorMovementData)==80,"Actor movement layout");
}   // namespace ns_AIProcess_GetMovementOutputData

// @f4 0x140e49390  game/ai/AIProcess_High.cpp:18765
void AIProcess_SetMovementOutputData(uint64_t self, uint64_t arOutputData)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (value1 == 0) {
        return;
    }
    const __m128 value2 = _mm_load_ps(reinterpret_cast<const float*>(arOutputData));
    _mm_store_ps(reinterpret_cast<float*>(value1 + 0x120), value2);
    const __m128 value4 = _mm_load_ps(reinterpret_cast<const float*>(arOutputData + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(value1 + 0x130), value4);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(arOutputData + 0x20);
    *reinterpret_cast<uint32_t*>(value1 + 0x140) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(arOutputData + 0x30);
    *reinterpret_cast<uint32_t*>(value1 + 0x150) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(arOutputData + 0x34);
    *reinterpret_cast<uint32_t*>(value1 + 0x154) = value10;
    const uint32_t value12 = *reinterpret_cast<const uint32_t*>(arOutputData + 0x38);
    *reinterpret_cast<uint32_t*>(value1 + 0x158) = value12;
    const uint32_t value14 = *reinterpret_cast<const uint32_t*>(arOutputData + 0x3c);
    *reinterpret_cast<uint32_t*>(value1 + 0x15c) = value14;
    const uint32_t value16 = *reinterpret_cast<const uint32_t*>(arOutputData + 0x40);
    *reinterpret_cast<uint32_t*>(value1 + 0x160) = value16;
    const uint32_t value18 = *reinterpret_cast<const uint32_t*>(arOutputData + 0x44);
    *reinterpret_cast<uint32_t*>(value1 + 0x164) = value18;
    return;
}

// @f4 0x140e49400  game/ai/AIProcess_High.cpp:17467
namespace ns_AIProcess_NotifyGunStateChanged {
struct AIProcess
{
    uint64_t pMiddleLow;
    uint64_t pMiddleHigh;
    uint64_t pHigh;
    uint32_t CurrentPackage_PackageLock_OwningThread;
};

extern "C" float AITimer_fTimer;

extern "C" void AIProcess_NotifyGunStateChanged(AIProcess* self)
{
    uint64_t rdx_val = self->pHigh;

    if (rdx_val != 0)
    {
        float val = AITimer_fTimer;
        uint32_t* target = (uint32_t*)rdx_val;
        target[0x18 / 4] = *(uint32_t*)&val;
    }
}
}   // namespace ns_AIProcess_NotifyGunStateChanged

// @f4 0x140e49430  game/ai/AIProcess_High.cpp:18772
namespace ns_AIProcess_GetTalkIdle {
// The part's value at +0x418.  src: reasoned name
class TESIdleForm;
struct HighProcessData {
    char unknown000[0x418];
    TESIdleForm* value;
};

// An object with an optional part at +0x10.  src: reasoned name
struct AIProcess {
    char unknown000[0x10];
    HighProcessData* part;

    TESIdleForm* AIProcess_GetTalkIdle() const;
};

// The part's value, or null when there is no part.
TESIdleForm* AIProcess::AIProcess_GetTalkIdle() const
{
    return part ? part->value : 0;
}
}   // namespace ns_AIProcess_GetTalkIdle

// @f4 0x140e49450  game/ai/AIProcess_High.cpp:18779
class DispatchInterface_2d {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

void AIProcess_SetTalkIdle(uint64_t self, uint64_t apIdle)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (!(value131 == 0)) {
        const uint64_t value251 = *reinterpret_cast<const uint64_t*>(value131 + 0x418);
        if (!(value251 == 0)) {
            const uint64_t value371 = *reinterpret_cast<const uint64_t*>(value251);
            reinterpret_cast<DispatchInterface_2d*>(value251)->Invoke(1);
        }
        const uint64_t value471 = *reinterpret_cast<const uint64_t*>(self + 0x10);
        *reinterpret_cast<uint64_t*>(value471 + 0x418) = apIdle;
    }
}

// @f4 0x140e49510  game/ai/AIProcess_High.cpp:18793
namespace ns_AIProcess_SetEyeTrackingState {
class Actor;
extern "C" void* AIProcess_GetFaceAnimationData(void* self, void* a);
extern "C" void SetupEyeTrackingTarget(void* self, void* a, uint32_t b, void* c);
extern "C" void EyeTrackingService_RemoveEyeTarget(void* a, void* b);
extern "C" uint32_t EyeTrackingService_uiInvalidEyeHandleC;
extern "C" uint8_t PlayerEyeSwapUV[];

struct AIProcess {
    uint8_t unk00[0x10];
    uint8_t* pHigh;
};

extern "C" void AIProcess_SetEyeTrackingState(AIProcess* self, bool abEnable, Actor* apActor)
{
    if (abEnable) {
        if (apActor == nullptr) {
            return;
        }
        uint8_t* p = self->pHigh;
        if (p == nullptr) {
            return;
        }
        if (*reinterpret_cast<uint32_t*>(p + 0x26c) != EyeTrackingService_uiInvalidEyeHandleC) {
            return;
        }
        void* r = AIProcess_GetFaceAnimationData(self, apActor);
        SetupEyeTrackingTarget(self->pHigh, apActor, 0, r);
        return;
    }
    uint8_t* p = self->pHigh;
    if (p == nullptr) {
        return;
    }
    uint32_t* slot = reinterpret_cast<uint32_t*>(p + 0x26c);
    if (*slot == EyeTrackingService_uiInvalidEyeHandleC) {
        return;
    }
    EyeTrackingService_RemoveEyeTarget(slot, PlayerEyeSwapUV);
    *reinterpret_cast<uint32_t*>(self->pHigh + 0x26c) = EyeTrackingService_uiInvalidEyeHandleC;
}
}   // namespace ns_AIProcess_SetEyeTrackingState

// @f4 0x140e495d0  game/ai/AIProcess_High.cpp:18819
namespace ns_AIProcess_PlayVoiceFile {

class BGSKeyword;
class BGSSoundOutput;
class BGSSoundDescriptorForm;
class TESIdleForm;
class LipSynchAnim;

// An interned string compared case-sensitively.
class BSFixedStringCS
{
public:
    unsigned int QLength() const;
    void* pData;
};


// One line of dialogue: its text, the face animation it uses and its voice file.
class DialogueResponse
{
public:
    BSFixedStringCS cText;                  // 00
    BGSKeyword* pAnimFaceArchType;          // 08
    unsigned short uiPercent;               // 10
    BSFixedString strVoice;                 // 18
    TESIdleForm* pSpeakerIdle;              // 20
    TESIdleForm* pListenIdle;               // 28
    BGSSoundDescriptorForm* pVoiceSound;    // 30
    bool bUseEmotion;                       // 38
    bool bSoundLip;                         // 39
    bool bEndonSceneEnd;                    // 3a
};

class TESTopic;
struct DialogueItem
{
    char pad00[0x20];
    TESTopic* pTopic;   // 20
};

// The high-process data the voice code touches.
struct HighProcessData
{
    char pad000[0x26c];
    unsigned int uiEyeTrackingID;       // 26c
    char pad270[0x158];
    float fVoiceTimer;                  // 3c8
    BSSoundHandle VoiceHandle;          // 3cc
    char pad3d8[0x60];
    DialogueItem* pSayToDialogueItem;   // 438
    char pad440[0x12c];
    bool bSayToPending;                 // 56c
    char pad56d[3];
    bool bVoicePlaying;                 // 570
};

// The process data the voice code reads (layout as in AIProcess.h; declared here for the member function).
class MiddleLowProcessData;
class MiddleHighProcessData;
class AIProcess
{
public:
    void PlayVoiceFile(DialogueResponse* apResponse, Actor* apActor, BGSSoundOutput* apOutputModel, bool abPCapcall);

    MiddleLowProcessData* pMiddleLow;          // 00
    MiddleHighProcessData* pMiddleHigh;         // 08
    HighProcessData* pHigh;    // 10
    char pad18[0xd0];
};

extern SettingT<INISettingCollection> bBackgroundLoadLipFiles;
extern SettingT<GameSettingCollection> fEyeHoldTimeDuringSpeaking;

namespace EyeTrackingService
{
    void TrackTargetFor(unsigned int auiID, float afDuration);
}

const char* BSFixedString_QString(const BSFixedString* apString);   // BSFixedString::QString
const LipSynchAnim* GetLipAnim_Util(HighProcessData& arHigh);   // GetLipAnim_Util, file-local
bool AIProcess_GetWaitingforLipFile(const AIProcess* apProcess);               // AIProcess::GetWaitingforLipFile

float Actor_SpeakSoundFunction(Actor* apActor, const char* apSound, BSSoundHandle& arHandle, BGSKeyword* apKeyword, int aiLength,
                               bool abAlways, BGSSoundOutput* apOutputModel, bool abBackgroundLoad, bool abSoundLip, bool abPCapcall);
void TESObjectREFR_SetSayToTopic(Actor* apActor, void* apTopic);
void TESObjectREFR_SetSayToTopicInfo(Actor* apActor, DialogueItem* apItem, BGSSoundOutput* apOutputModel, int aiFlags);

// src: PC_PDB_2019 0x140e495d0
// Starts the response's voice file on the actor and records its length; unless the player is speaking, also sets the
// actor's emotion flag, starts eye tracking once the lip file is ready and passes on any pending say-to topic.
void AIProcess::PlayVoiceFile(DialogueResponse* apResponse, Actor* apActor, BGSSoundOutput* apOutputModel, bool abPCapcall)
{
    if (!pHigh || !apResponse || !apActor)
        return;

    bool bBackgroundLoad = abPCapcall ? false : bBackgroundLoadLipFiles.uValue.b;
    bool bSoundLip = apResponse->bSoundLip;
    BGSKeyword* pKeyword = apResponse->pAnimFaceArchType;

    const char* pVoice = BSFixedString_QString(&apResponse->strVoice);
    int iLength = apResponse->cText.QLength();
    pHigh->fVoiceTimer = Actor_SpeakSoundFunction(apActor, pVoice, pHigh->VoiceHandle, pKeyword, iLength, true, apOutputModel, bBackgroundLoad, bSoundLip, abPCapcall);

    if (abPCapcall)
        return;

    unsigned int& uFlags = *reinterpret_cast<unsigned int*>(apActor->m_uFlags);
    if (apResponse->bUseEmotion)
        uFlags |= 0x20000000;
    else
        uFlags &= ~0x20000000;

    pHigh->bVoicePlaying = true;
    if (!GetLipAnim_Util(*pHigh) && AIProcess_GetWaitingforLipFile(this))
        return;

    EyeTrackingService::TrackTargetFor(pHigh->uiEyeTrackingID, fEyeHoldTimeDuringSpeaking.uValue.f);
    uFlags &= ~0x100;

    if (pHigh->bSayToPending)
    {
        if (pHigh->pSayToDialogueItem)
        {
            TESObjectREFR_SetSayToTopic(apActor, pHigh->pSayToDialogueItem->pTopic);
            TESObjectREFR_SetSayToTopicInfo(apActor, pHigh->pSayToDialogueItem, apOutputModel, 0);
        }
        pHigh->bSayToPending = false;
    }
}
}   // namespace ns_AIProcess_PlayVoiceFile

// @f4 0x140e49f10  game/ai/AIProcess_High.cpp:14740
namespace ns_AIProcess_ForceMountToLand {
// src: PC_PDB_2019 0x140e49f10
// bool AIProcess::ForceMountToLand(Actor& arActor) (Game/AI/Process/AIProcess.cpp): an actor in combat is flagged
// to dismount instead; otherwise, when the running package is at its flying-mount procedure, the package is told to
// land and the call reports it.

class AIProcess;

// src: PC_PDB_2019 (TESPackage, reduced)
class TESPackage
{
public:
    char unk00[0x2A];
    unsigned short usPackFlags2;   // 2A
    char unk2C[0xC0 - 0x2C];
    int iPackageType;              // C0
};

// src: PC_PDB_2019 (Actor, reduced: the ActorState flags at +0x134, the process at +0x300)
class Actor
{
public:
    bool IsInActiveCombat() const;

    char unk000[0x134];
    unsigned int uiActorStateFlags;   // 134
    char unk138[0x300 - 0x138];
    AIProcess* pCurrentProcess;       // 300
};

// AIProcess::GetPackageThatIsRunning
TESPackage* AIProcess_GetPackageThatIsRunning_2(const AIProcess* apProcess);

// The procedure list of every package type (indexed by the procedure index).
extern int* Procedure_Action[];

class AIProcess
{
public:
    static bool ForceMountToLand(Actor& arActor);

    int GetProcedureIndexRunning() const;
};

bool AIProcess::ForceMountToLand(Actor& arMount)
{
    bool bLanding = false;
    if (arMount.IsInActiveCombat()) {
        arMount.uiActorStateFlags |= 0x20;
    } else {
        AIProcess* pProcess = arMount.pCurrentProcess;
        if (pProcess) {
            TESPackage* pPackage = AIProcess_GetPackageThatIsRunning_2(pProcess);
            if (pPackage) {
                int iType = pPackage->iPackageType;
                if (Procedure_Action[iType][pProcess->GetProcedureIndexRunning()] == 0x35) {
                    pPackage->usPackFlags2 |= 0x800;
                    bLanding = true;
                }
            }
        }
    }
    return bLanding;
}
}   // namespace ns_AIProcess_ForceMountToLand

// @f4 0x140e49fc0  game/ai/AIProcess_High.cpp:18874
namespace ns_AIProcess_SetIdleChatterTimer {
// AIProcess_SetIdleChatterTimer: sets the float at +0x36C of the object held at +0x10, if there is one.
// src: reasoned (name unknown)
struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t KnowledgeLock;  // 300
    uint64_t QueueofGreetingsArray_pBuffer;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t spAttackData;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t pOutputModel;  // 338
    uint64_t unk340;  // 340
    uint64_t unk348;  // 348
    uint64_t unk350;  // 350
    uint64_t unk358;  // 358
    uint64_t unk360;  // 360
    uint32_t fDetectListTimer;  // 368
    float    value;  // 36C
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* pHigh;  // 10

    void AIProcess_SetIdleChatterTimer(float a_value);
};

void AIProcess::AIProcess_SetIdleChatterTimer(float afTimer)
{
    if (pHigh) {
        pHigh->value = afTimer;
    }
}
}   // namespace ns_AIProcess_SetIdleChatterTimer

// @f4 0x140e49fe0  game/ai/AIProcess_High.cpp:18881
// src: REASONED reads the pointed-to float field or returns zero when the pointer is null.
float ReadOptionalFloatAt10Offset36C(const float* const* pointers) {
    const float* values = pointers[2];
    if (values) {
        return values[219];
    }
    return 0.0f;
}

// @f4 0x140e4a000  game/ai/AIProcess_High.cpp:4196
namespace ns_AIProcess_SetAnimationActiveFlag {
struct AIProcess {
    char m_pad_0x0[0x10];
    char* pHigh;
    void SetAnimationActiveFlag(bool v);
};

void AIProcess::SetAnimationActiveFlag(bool abflag) { if (pHigh) pHigh[0x578] = abflag; }
}   // namespace ns_AIProcess_SetAnimationActiveFlag

// @f4 0x140e4b2b0  game/ai/AIProcess_High.cpp:3101
namespace ns_AIProcess_SetDefaultSubgraph {
uint64_t BSTArray_CopyTo_SubgraphHandle_16(uint64_t, uint64_t);
uint64_t BSTArray_CopyTo_SubgraphIdentifier(uint64_t, uint64_t);
uint64_t BGSAnimationSystemUtils_ReleaseSubGraph(uint64_t, uint64_t, uint8_t);

uint64_t AIProcess_SetDefaultSubgraph(uint64_t self, uint64_t arActorC, uint64_t arNewDefaultSubgraphHandle, uint64_t arNewDefaultSubgraphID)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value181 == 0) {
        return arActorC;
    } else {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value181 + 0x2b8);
        const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value361 + 0x18);
        if (!(value431 == 0)) {
            BGSAnimationSystemUtils_ReleaseSubGraph(arActorC, value361, 1);
        }
        const uint64_t value601 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t value671 = *reinterpret_cast<const uint64_t*>(value601 + 0x2b8);
        BSTArray_CopyTo_SubgraphHandle_16(arNewDefaultSubgraphHandle, value671);
        const uint64_t value791 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t callResult931 = BSTArray_CopyTo_SubgraphIdentifier(arNewDefaultSubgraphID, (value791 + 0x2d0));
        return callResult931;
    }
}
}   // namespace ns_AIProcess_SetDefaultSubgraph

// @f4 0x140e4b330  game/ai/AIProcess_High.cpp:3117
namespace ns_AIProcess_SetFurnitureSubgraph {
uint64_t BSTArray_CopyTo_SubgraphHandle_16(uint64_t, uint64_t);
uint64_t BGSAnimationSystemUtils_ReleaseSubGraph(uint64_t, uint64_t, uint8_t);

uint64_t AIProcess_SetFurnitureSubgraph(uint64_t self, uint64_t arActorC, uint64_t arNewFurnitureSubgraphHandle)
{
    const uint64_t value131 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value131 == 0) {
        return arActorC;
    } else {
        const uint64_t value281 = *reinterpret_cast<const uint64_t*>(value131 + 0x2b8);
        const uint32_t value351 = *reinterpret_cast<const uint32_t*>(value281 + 0xb8);
        if (!(value351 == 0)) {
            BGSAnimationSystemUtils_ReleaseSubGraph(arActorC, (value281 + 0xa0), 1);
        }
        const uint64_t value621 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value621 + 0x2b8);
        const uint64_t callResult831 = BSTArray_CopyTo_SubgraphHandle_16(arNewFurnitureSubgraphHandle, (value691 + 0xa0));
        return callResult831;
    }
}
}   // namespace ns_AIProcess_SetFurnitureSubgraph

// @f4 0x140e4b3a0  game/ai/AIProcess_High.cpp:3133
namespace ns_AIProcess_SetWeaponSubgraph {
uint64_t BSTArray_CopyTo_SubgraphHandle_16(uint64_t, uint64_t);
uint64_t BSTArray_CopyTo_SubgraphIdentifier(uint64_t, uint64_t);
uint64_t BGSAnimationSystemUtils_ReleaseSubGraph(uint64_t, uint64_t, uint8_t);

uint64_t AIProcess_SetWeaponSubgraph(uint64_t self, uint64_t arActorC, uint64_t arNewWeaponSubgraphHandle, uint64_t arNewWeaponSubgraphID)
{
    const uint64_t value181 = *reinterpret_cast<const uint64_t*>(self + 0x8);
    if (value181 == 0) {
        return arActorC;
    } else {
        const uint64_t value361 = *reinterpret_cast<const uint64_t*>(value181 + 0x2b8);
        const uint32_t value431 = *reinterpret_cast<const uint32_t*>(value361 + 0x58);
        if (!(value431 == 0)) {
            BGSAnimationSystemUtils_ReleaseSubGraph(arActorC, (value361 + 0x40), 1);
        }
        const uint64_t value641 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t value711 = *reinterpret_cast<const uint64_t*>(value641 + 0x2b8);
        BSTArray_CopyTo_SubgraphHandle_16(arNewWeaponSubgraphHandle, (value711 + 0x40));
        const uint64_t value871 = *reinterpret_cast<const uint64_t*>(self + 0x8);
        const uint64_t callResult1011 = BSTArray_CopyTo_SubgraphIdentifier(arNewWeaponSubgraphID, (value871 + 0x310));
        return callResult1011;
    }
}
}   // namespace ns_AIProcess_SetWeaponSubgraph

// @f4 0x140e4ba40  game/ai/AIProcess_High.cpp:10610
namespace ns_AIProcess_QKnowledgeLock {

struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    uint64_t KnowledgeArray_pBuffer;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    Part part;  // 300
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* inner;  // 10

    Part* AIProcess_QKnowledgeLock();
};

Part* AIProcess::AIProcess_QKnowledgeLock()
{
    return &inner->part;
}
}   // namespace ns_AIProcess_QKnowledgeLock

// @f4 0x140e4ba60  game/ai/AIProcess_High.cpp:10618
namespace ns_AIProcess_QKnowledgeArray {

struct HighProcessData {
    uint64_t NonMorphChannelsInstance;  // 00
    uint64_t GunState_CollisionRequest;  // 08
    uint64_t GunState_UpdateTimer;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t replayDelayA_ExtendedBuffer_Core_Buffer;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t pCurrentShout;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t pSandBoxLocation;  // 70
    uint64_t LastSpokenToArray_pBuffer;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t AnimSequencer_ActionsM_pTerminator;  // B0
    uint64_t unkB8;  // B8
    uint64_t AnimSequencer_ActionsM_pTable;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t PathingIdleSelectionEnums_FromState;  // 110
    uint64_t PathingIdleSelectionEnums_ToState;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t MyReanimateData_pReanimateSpell;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t CurrentMovementType_TypeName;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t pTeleportFadeRef;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    uint64_t unk278;  // 278
    uint64_t unk280;  // 280
    uint64_t CachedPathingLocation_pNavMesh;  // 288
    uint64_t CachedPathingLocation_pNavMeshes;  // 290
    uint64_t CachedPathingLocation_spCell;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t pCachedPathingLocationNavmesh;  // 2A8
    uint64_t CachedPathingLocationLock;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t pAvoidAreas;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t strVoiceSubtitle;  // 2E0
    Part part;  // 2E8
};

struct AIProcess {
    uint64_t pMiddleLow;  // 00
    uint64_t pMiddleHigh;  // 08
    HighProcessData* inner;  // 10

    Part* AIProcess_QKnowledgeArray();
};

Part* AIProcess::AIProcess_QKnowledgeArray()
{
    return &inner->part;
}
}   // namespace ns_AIProcess_QKnowledgeArray

// @f4 0x140e4ba80  game/ai/AIProcess_High.cpp:1975
void AIProcess_UpdateHitReactionTimer(uint64_t self, float afDelta)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x10);
    if (value1 == 0) {
        return;
    }
    const float value2 = *reinterpret_cast<const float*>(value1 + 0x540);
    if (!(value2 >= _mm_cvtss_f32(_mm_setzero_ps()))) {
        return;
    }
    *reinterpret_cast<float*>(value1 + 0x540) = (value2 - afDelta);
    return;
}

// @f4 0x140e51c30  game/ai/AIProcess_High.cpp:5187
namespace ns_AIProcess_ProcessGreet_High {
class BSHandleRefObject : public NiRefObject {
public:
  virtual void DeleteThis() throw();
  void Release() throw() {
    unsigned count =
        _InterlockedDecrement(reinterpret_cast<long *>(&m_uiRefCount));
    if (!(count & 1023))
      DeleteThis();
  }
};
class BGSLocation;
class ExtraDataList;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Predestroy();
  virtual void PreModelLoaderQueueing();
  virtual BGSLocation *GetEditorLocation() const;
  virtual bool GetEditorLocation(NiPoint3 &, NiPoint3 &, TESForm *&, TESForm *);
  virtual bool IsTalking() const;
  virtual void ForceEditorLocation(BGSLocation *);
  virtual void Update3DPosition(bool);
  char referenceData[0x100 - 0x30];
  ExtraDataList *spExtraList;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() throw() : ptr(0) {}
  ~NiPointer() throw() {
    if (ptr)
      ptr->Release();
  }
  operator T *() const { return ptr; }
  T *operator->() const { return ptr; }
  void Set(T *value) throw() {
    T *old = ptr;
    if (old != value) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->Release();
    }
  }
};
template <unsigned I, unsigned A> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class H> class BSPointerHandle : public H {
public:
  BSPointerHandle(unsigned bits = 0) { value = bits; }
  BSPointerHandle(const BSPointerHandle &rhs) throw() { value = rhs.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectRefHandle;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class M> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(const H &handle, NiPointer<T> &out) throw() {
    if (handle.value) {
      unsigned index = handle.value & 0x1fffff;
      unsigned age = handle.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (out.ptr->m_uiRefCount >> 11) != index) {

        out.Set(0);
      }
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

class Actor : public TESObjectREFR {
public:
  char actorData[0x37c - sizeof(TESObjectREFR)];
  ObjectRefHandle hDialogueItemTarget;
  static void DialogueConversationCallBack(void *, bool) throw();
};
class PlayerCharacter : public Actor {
public:
  char playerData[0xdfd - sizeof(Actor)];
  unsigned char : 4;
  unsigned char bGreetingPlayer : 1;
};
extern PlayerCharacter *pPlayer_2;

class TESTopicInfo;
class DialogueResponse;
class DialogueItem {
public:
  char responseData[0x3c];
  bool bEndResponse;
  DialogueResponse *GetCurrentResponse() const throw();
  bool FirstResponse() throw();
};
class TESTopic : public TESForm {
public:
  DialogueItem *CreateDialogueItem(TESObjectREFR *, TESObjectREFR *,
                                   TESTopicInfo *, TESTopic *,
                                   BSSimpleList<DialogueItem *> *) throw();
};
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  bool IsReady() const throw();
};
extern unsigned BSSoundHandle_IsValid(const BSSoundHandle *) throw();
extern BSSoundHandle BSSoundHandle_NullHandle;
class LipSynchAnim;
struct LipSynchEntry {
  char resourceData[12];
  volatile unsigned state;
  bool IsLoading() const {
    unsigned status = state & 0x70000000;
    return status == 0x10000000 || status == 0x20000000;
  }
};
struct HighProcessData {
  char processState[0x308];
  struct Greetings : BSTArrayHeapAllocator, BSTArrayBase {
  } QueueofGreetingsArray;
  char soundData[0x3cc - 0x320];
  BSSoundHandle SoundHandle[2];
  char dialogueData[0x438 - 0x3dc];
  DialogueItem *pGreetTopic;
  ObjectRefHandle hDialogTarget;
  char resourceData[0x4a0 - 0x444];
  LipSynchEntry *hLipSynchAnim;
  char animationState[0x56c - 0x4a8];
  bool bProcessGreetSayTo;
  char greetingState[0x579 - 0x56d];
  bool bStop;
  char dialogueFlags[0x584 - 0x57a];
  bool bIsDoingSayTo;
  char sceneFlags[0x596 - 0x585];
  bool bpCapLineFired;
};
class AIProcess {
public:
  class MiddleLowProcessData *pMiddleLow;
  class MiddleHighProcessData *pMiddleHigh;
  HighProcessData *pHigh;
  const LipSynchAnim *GetLipAnim() const throw();
  bool GetLipFileFailed() const throw();
  void PlayQueuedGreeting(Actor *) throw();
  bool ProcessGreet(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                    bool) throw();

private:
  void ProcessResponse(DialogueItem *, Actor *, Actor *) throw();

public:
  void CleanUpGreetingInfo() throw();
  bool SoundReady() const {
    const BSSoundHandle &sound = pHigh ? pHigh->SoundHandle[0] : BSSoundHandle_NullHandle;
    return !static_cast<unsigned char>(BSSoundHandle_IsValid(&sound)) ||
           sound.IsReady();
  }
  bool ProcessGreet_High(Actor *, TESTopic *, TESTopicInfo *, bool, bool, bool,
                         bool) throw();
};
extern void TESObjectREFR_SetSayToTopic(TESObjectREFR *, TESTopic *) throw();
extern void ExtraDataList_RemoveSayToInfoExtra(ExtraDataList *) throw();
extern __declspec(thread) unsigned etMemContextS;
struct MemoryContextScope {

  unsigned previous;
  explicit MemoryContextScope(unsigned value) : previous(etMemContextS) {
    etMemContextS = value;
  }
  ~MemoryContextScope() { etMemContextS = previous; }
};
// src: PC_PDB_2019 0x140e51c30
bool AIProcess::ProcessGreet_High(Actor *apActor, TESTopic *apGreetTopic,
                                  TESTopicInfo *apGreetTopicInfo, bool,
                                  bool abStop, bool,
                                  bool abSayCallBack) throw() {
  MemoryContextScope context(0x72);
  bool result = true;
  pHigh->bStop = abStop;
  if (abSayCallBack)
    pHigh->bIsDoingSayTo = true;
  NiPointer<TESObjectREFR> spactortarget;
  typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> Handles;
  Handles::GetSmartPointer(ObjectRefHandle(apActor->hDialogueItemTarget),
                           spactortarget);
  if (abSayCallBack)
    pHigh->bProcessGreetSayTo = true;
  Actor *target = 0;
  if ((apGreetTopic || apGreetTopicInfo) && pHigh)
    pHigh->bpCapLineFired = true;
  if (!spactortarget)
    Handles::GetSmartPointer(ObjectRefHandle(pHigh->hDialogTarget),
                             spactortarget);
  if (spactortarget.ptr == pPlayer_2)
    pPlayer_2->bGreetingPlayer = true;
  if ((!pHigh || !pHigh->hLipSynchAnim || !pHigh->hLipSynchAnim->IsLoading()) &&
      SoundReady() && pHigh && pHigh->bpCapLineFired) {
    if (!apActor->IsTalking()) {
      if (apGreetTopic || GetLipAnim() || GetLipFileFailed() ||
          (pHigh->pGreetTopic && pHigh->pGreetTopic->GetCurrentResponse() &&
           !pHigh->pGreetTopic->bEndResponse)) {
        if (spactortarget)
          target = spactortarget->cFormType == 0x41
                       ? static_cast<Actor *>(spactortarget.ptr)
                       : 0;
        DialogueItem *voice;
        if (apGreetTopic) {
          voice = apGreetTopic->CreateDialogueItem(apActor, spactortarget.ptr,
                                                   apGreetTopicInfo, 0, 0);
          if (voice)
            voice->FirstResponse();
        } else {
          voice = pHigh->pGreetTopic;
        }
        if (voice) {
          ProcessResponse(voice, apActor, target);
        } else {
          result = false;
          if (abSayCallBack) {
            TESObjectREFR_SetSayToTopic(apActor, 0);
            ExtraDataList_RemoveSayToInfoExtra(apActor->spExtraList);
            if (pHigh)
              pHigh->bIsDoingSayTo = false;
            CleanUpGreetingInfo();
          } else {
            Actor::DialogueConversationCallBack(
                reinterpret_cast<void *>(static_cast<size_t>(apActor->iFormID)),
                true);
          }
        }
      } else if (pHigh->pGreetTopic &&
                 pHigh->pGreetTopic->GetCurrentResponse() &&
                 !pHigh->pGreetTopic->bEndResponse) {
        ProcessGreet(apActor, 0, 0, false, false, false, false);
      } else if (pHigh->QueueofGreetingsArray.size > 0) {
        PlayQueuedGreeting(apActor);
      }
    }
  } else {
    result = true;
  }
  return result;
}
}   // namespace ns_AIProcess_ProcessGreet_High

// @f4 0x140e54a30  game/ai/AIProcess_High.cpp:14998
namespace ns_AIProcess_ProcessFleeNonCombat_High {
class TESObjectCELL;
extern void BSFixedString_ctor(BSFixedString *) throw();
extern void BSFixedString_dtor(BSFixedString *) throw();
class ActionEventString : public BSFixedString {
public:
  ActionEventString() { BSFixedString_ctor(this); }
  ~ActionEventString() { BSFixedString_dtor(this); }
};
class TESIdleForm;
class TESObjectREFR;
class AIProcess;
class Actor;
class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis() throw();
  volatile long refCount;
  void release() throw() {
    unsigned count = _InterlockedDecrement(&refCount);
    if (!(count & 0x3ff))
      DeleteThis();
  }
};

template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  explicit BSPointerHandle(unsigned v) { this->value = v; }
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> Handle;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  Handle GetHandle() throw();
};
class ActorState {
public:
  void **vtable;
  unsigned flags;
  unsigned GetSitSleepState() {
    return reinterpret_cast<unsigned (*)(ActorState *)>(vtable[36])(this);
  }
};
class Actor : public TESObjectREFR {
public:
  char referenceData[0x128 - 0x30];
  ActorState state;
  char animationData[0x2d0 - 0x138];
  unsigned m_uFlags;
  void InitiateFlee(TESObjectREFR *from, bool once, bool knows, bool combat,
                    void *cell, TESObjectREFR *to, float fromDistance,
                    float toDistance) {
    typedef void (*Flee)(Actor *, TESObjectREFR *, bool, bool, bool, void *,
                         TESObjectREFR *, float, float);
    reinterpret_cast<Flee>((*reinterpret_cast<void ***>(this))[248])(
        this, from, once, knows, combat, cell, to, fromDistance, toDistance);
  }
  bool IsAnimationBlocked() const { return (m_uFlags >> 31) & 1; }
};
class TESBoundObject {
public:
  struct Methods {
    void *formMethods[51];
    TESObjectREFR *(*GetReference)(TESBoundObject *);
  } *methods;
};
template <class T> class NiPointer {
public:
  T *ptr;
  NiPointer() : ptr(0) {}
  explicit NiPointer(const Handle &h);
  ~NiPointer() {
    if (ptr)
      ptr->release();
  }
  void Set(T *value) {
    T *old = ptr;
    if (old != value) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old)
        old->release();
    }
  }
  NiPointer &operator=(const NiPointer &rhs) {
    if (ptr != rhs.ptr) {
      T *old = ptr;
      if (rhs.ptr)
        _InterlockedIncrement(&rhs.ptr->refCount);
      ptr = rhs.ptr;
      if (old)
        old->release();
    }
    return *this;
  }
};
typedef NiPointer<TESObjectREFR> RefPointer;
struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool
  GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
                  NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        aHandle.value = 0;
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
  static bool GetSmartPointer(
      const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> &aHandle,
      NiPointer<T> &spSmartPointerOut) throw() {
    unsigned value = aHandle.value;
    if (!value) {
      spSmartPointerOut.Set(0);
    } else {
      unsigned index = value & 0x1fffff;
      HandleEntry &entry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[index];
      spSmartPointerOut.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) ||
          ((entry.state ^ value) & 0x3e00000) != 0 ||
          (static_cast<unsigned>(spSmartPointerOut.ptr->refCount) >> 11) !=
              index) {
        spSmartPointerOut.Set(0);
      }
    }
    return spSmartPointerOut.ptr != 0;
  }
};

typedef BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>
    RefManager;
template <>
inline NiPointer<TESObjectREFR>::NiPointer(const Handle &h) : ptr(0) {
  RefManager::GetSmartPointer(h, *this);
}
class HighProcessData {
public:
  char state[0x3e4];
  float fIdleTimer;
  char idleSettings[0x410 - 0x3e8];
  TESIdleForm* pIdleToPlay;
  char fileData[8];
  BSFixedString LoadingDynamicIdleFilename;
  unsigned hIdleTarget;
  char idleState[0x571 - 0x42c];
  bool bPickNewIdle, bSkipVoiceEndIdleStop;
};
class AIProcess {
public:
  void AddToProcedureIndexRunning(Actor *, int) throw();
  Handle GetGenericLocation() const throw();

private:
  void ProcessFleeNonCombat_High(Actor *) throw();

public:
  void *pMiddleLow, *pMiddleHigh;
  HighProcessData *pHigh;
  char packageState[0xa8 - 0x18];
  TESBoundObject *pItemBeingUsed;
  char targetState[0xbc - 0xb0];
  Handle hTarget;
};
class TESPackage : public TESForm {
public:
  unsigned iPackFlags;
  bool HasFlag(unsigned bit) const {
    return ((unsigned char)(iPackFlags >> bit) & 1) != 0;
  }
  unsigned char cPackType;
  char conditions[0x40 - 0x25];
  class PackageTarget *pPackTarg;
};
struct DialogueState {
  char state[0x40];
  unsigned mode;
};
class BGSSynchronizedAnimationManager {
public:
  bool IsReferenceInSynchronizedScene(Handle) const throw();
};
extern BGSSynchronizedAnimationManager *BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
extern DialogueState *BSTSingletonSDMBase_pinstanceS_VATS;
extern Actor *pPlayer_2;
extern unsigned BSUntypedPointerHandle_21_5_hNull, Main_iSceneIsComplex;
extern float fAIIdleWaitTimeComplexScene_uValue_str, fAIIdleWaitTime_uValue_str;
class ActionInput {
public:
  enum ACTIONPRIORITY { Normal = 2 };
  struct Data {
    union {
      float f;
      unsigned u;
    };
    Data(float value) : f(value) {}
  };

protected:
  ActionInput(ACTIONPRIORITY, TESObjectREFR *, BGSAction *, TESObjectREFR *,
              Data) throw();

public:
  virtual ~ActionInput() throw();
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  TESObjectREFR *spRef;
  TESObjectREFR *spTargetRef;
  BGSAction *pAction;
  unsigned ePriority;
  Data ActionData;
};
class ActionOutput {
public:
  ActionEventString AnimEvent, TargetAnimEvent;
  unsigned iResult;
  TESIdleForm *pSequence;
  const TESIdleForm *pAnimObjIdle;
  unsigned uiSequenceIndex;
  ActionOutput() throw()
      : iResult(0), pSequence(0), pAnimObjIdle(0), uiSequenceIndex(0) {}
};
class BGSActionData : public ActionInput, public ActionOutput {
public:
  virtual ~BGSActionData() throw() {}
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  unsigned uiFlags;
  BGSActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : ActionInput(priority, source, action, target, data), uiFlags(0) {}
};
class TESActionData : public BGSActionData {
public:
  virtual void *GetSourceContext() const;
  virtual void *GetTargetContext() const;
  virtual void *GetSourceObject() const;
  virtual BGSActionData *CreateCopy() const;
  virtual bool DoIt() throw();
  TESActionData(ACTIONPRIORITY priority, Actor *source, BGSAction *action,
                TESObjectREFR *target, Data data) throw()
      : BGSActionData(priority, source, action, target, data) {}
};

extern class TESPackage *AIProcess_GetPackageThatIsRunning_2(AIProcess *self) throw();
extern bool AIProcess_SetTargetForPackage(AIProcess *self, class Actor *apActor) throw();
extern bool Actor_IsKnockedOut(Actor const *self) throw();
extern bool Actor_IsKnockedDown(Actor const *self) throw();
extern class BGSDefaultObjectManager &BSTSingletonImplicit_BGSDefaultObjectManager_QInstance() throw();
extern bool BGSAnimationSystemUtils_RunActionOnActorGetFile(class Actor &arActor,
                          class TESActionData &arActionData,
                          class BSFixedString &arDynamicAnimationFilename,
                          bool abAllowActiveButReleasedRoots) throw();
__forceinline bool CanPlayIdle(AIProcess *process, Actor *actor) {
  if (!process->pHigh || (actor == pPlayer_2 && BSTSingletonSDMBase_pinstanceS_VATS->mode == 1))
    return false;
  BGSSynchronizedAnimationManager *manager = BSTSingletonSDMBase_pinstanceS_BGSSynchronizedAnimationManager;
  if (manager->IsReferenceInSynchronizedScene(actor->GetHandle()))
    return false;
  switch (actor->state.GetSitSleepState()) {
  case 0:
  case 3:
  case 7:
    break;
  default:
    return false;
  }
  return (actor->state.flags & 0x1e0000) != 0xc0000 &&
         !actor->IsAnimationBlocked() && !Actor_IsKnockedOut(actor) &&
         !Actor_IsKnockedDown(actor);
}

__forceinline void PlayIdle(AIProcess *process, Actor *actor) {
  const Handle invalid(BSUntypedPointerHandle_21_5_hNull);
  RefPointer hIdleTarget;
  RefManager::GetSmartPointer(invalid, hIdleTarget);
  {
    RefPointer packageTarget;
    RefManager::GetSmartPointer(process->hTarget, packageTarget);
    hIdleTarget = packageTarget;
  }
  TESObjectREFR *target = process->pItemBeingUsed
                              ? process->pItemBeingUsed->methods->GetReference(
                                    process->pItemBeingUsed)
                              : hIdleTarget.ptr;
  if (process->pHigh->bPickNewIdle) {
    BGSDefaultObjectManager &defaults = BSTSingletonImplicit_BGSDefaultObjectManager_QInstance();
    TESActionData action(ActionInput::Normal, actor, defaults.objects[53],
                         target, ActionInput::Data(0));
    if (BGSAnimationSystemUtils_RunActionOnActorGetFile(*actor, action,
                      process->pHigh->LoadingDynamicIdleFilename, false) &&
        (action.pSequence || action.pAnimObjIdle)) {
      process->pHigh->bSkipVoiceEndIdleStop = false;
      process->pHigh->bPickNewIdle = false;
      float timer = Main_iSceneIsComplex ? fAIIdleWaitTimeComplexScene_uValue_str : fAIIdleWaitTime_uValue_str;
      if (process->pHigh)
        process->pHigh->fIdleTimer = timer;
      process->pHigh->pIdleToPlay = 0;
      process->pHigh->hIdleTarget = BSUntypedPointerHandle_21_5_hNull;
    } else {
      process->pHigh->bPickNewIdle = true;
    }
  }
}

class PackageTarget {
public:
  friend class AIProcess;

private:
  Handle GetTargReference() const throw();

public:
  int GetTargValue() const throw();
};
class FleePackage : public TESPackage {
public:
  void AddAvoidedRef(Handle) throw();
};
extern bool Actor_IsOverEncumbered(const Actor *) throw();
extern TESObjectREFR *AIProcess_SetLocationForPackage(AIProcess *, Actor *, bool) throw();
extern void AIProcess_SetTarget(AIProcess *, Actor *, const Handle &) throw();
extern unsigned TESPackage_GetLocationRadius(TESPackage *, Actor *) throw();
extern float TESObjectREFR_GetDistanceSqFromReference(const TESObjectREFR *, const TESObjectREFR *, bool,
                           bool, bool) throw();
extern void Actor_EndInterruptPackage(Actor *, bool) throw();
extern Handle BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(TESObjectREFR *) throw();
extern bool Actor_IsPathingComplete(const Actor *) throw();
extern void AIProcess_SetCurrentActionComplete(AIProcess *, bool) throw();
extern bool AIProcess_CheckforNewPackage(AIProcess *, Actor *, bool) throw();

// src: PC_PDB_2019 0x140e54a30
void AIProcess::ProcessFleeNonCombat_High(Actor *apActor) throw() {
  TESPackage *package = AIProcess_GetPackageThatIsRunning_2(this);
  if (Actor_IsOverEncumbered(apActor)) {
    AddToProcedureIndexRunning(apActor, 1);
    return;
  }
  RefPointer sptarget;
  RefManager::GetSmartPointer(hTarget, sptarget);
  if (!sptarget.ptr) {
    AIProcess_SetTargetForPackage(this, apActor);
    RefManager::GetSmartPointer(hTarget, sptarget);
  }
  AIProcess_SetLocationForPackage(this, apActor, false);
  PackageTarget *target = package->pPackTarg;
  if (!sptarget.ptr && target)
    AIProcess_SetTarget(this, apActor, target->GetTargReference());
  RefPointer sprefFleeTo(GetGenericLocation());
  if (!sptarget.ptr && !sprefFleeTo.ptr) {
    AddToProcedureIndexRunning(apActor, 1);
    return;
  }
  float toRadius = static_cast<float>(TESPackage_GetLocationRadius(package, apActor));
  float fromRadius =
      target ? static_cast<float>(target->GetTargValue()) : -1.0f;
  bool flee = sprefFleeTo.ptr
                  ? TESObjectREFR_GetDistanceSqFromReference(apActor, sprefFleeTo.ptr, false, false,
                                  true) > toRadius * toRadius
                  : TESObjectREFR_GetDistanceSqFromReference(apActor, sptarget.ptr, false, false, true) <
                        fromRadius * fromRadius;
  if (flee) {
    Actor_EndInterruptPackage(apActor, false);
    TESObjectREFR *from = sptarget.ptr;
    apActor->InitiateFlee(from, true, true, false, 0, sprefFleeTo.ptr,
                          fromRadius, toRadius);
    TESPackage *next = AIProcess_GetPackageThatIsRunning_2(this);
    if (from && next && next->cPackType == 0x16)
      static_cast<FleePackage *>(next)->AddAvoidedRef(BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_GetHandle(from));
  } else if (!Actor_IsPathingComplete(apActor)) {
    if (CanPlayIdle(this, apActor))
      PlayIdle(this, apActor);
  } else if (package->HasFlag(2) || package->HasFlag(1)) {
    AIProcess_SetCurrentActionComplete(this, true);
    AddToProcedureIndexRunning(apActor, 1);
    AIProcess_CheckforNewPackage(this, apActor, false);
  }
}
}   // namespace ns_AIProcess_ProcessFleeNonCombat_High

// @f4 0x140e59ac0  game/ai/AIProcess_High.cpp:17022
namespace ns_AIProcess_ProcessEatOneHour_High {

enum SIT_SLEEP_STATE
{
    SIT_SLEEP_STATE_NORMAL = 0,
    SIT_SLEEP_STATE_IS_SITTING = 3
};

// src: PC_PDB_2019 (ActorState is a base of Actor at +0x128; slot 36 is DoGetSitSleepState).
// Only the slot this function calls is named; the earlier slots keep the layout.
class ActorState
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual SIT_SLEEP_STATE DoGetSitSleepState() const;
};

inline ActorState* GetActorState(Actor* apActor)
{
    return (ActorState*)((char*)apActor + 0x128);
}

// src: PC_PDB_2019 (TESPackage vtable slot 74 is IsActorAtLocation).
class TESPackage
{
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual void VirtualSlot41();
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual void VirtualSlot45();
    virtual void VirtualSlot46();
    virtual void VirtualSlot47();
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void VirtualSlot62();
    virtual void VirtualSlot63();
    virtual void VirtualSlot64();
    virtual void VirtualSlot65();
    virtual void VirtualSlot66();
    virtual void VirtualSlot67();
    virtual void VirtualSlot68();
    virtual void VirtualSlot69();
    virtual void VirtualSlot70();
    virtual void VirtualSlot71();
    virtual void VirtualSlot72();
    virtual void VirtualSlot73();
    virtual bool IsActorAtLocation(Actor* apActor, bool abUseSecond, float afRadius, bool abExact);
};

class AIProcess
{
public:
    TESPackage* GetPackageThatIsRunning();  // GetPackageThatIsRunning
    void SetCurrentActionComplete(bool abComplete);
    void SetProcedureIndexRunning(int aiIndex);

private:
    bool ProcessEatOneHour_High(Actor* apActor);
};

// src: PC_PDB_2019 0x140e59ac0
bool AIProcess::ProcessEatOneHour_High(Actor* apActor)
{
    TESPackage* pPackage = GetPackageThatIsRunning();
    if (!pPackage)
        return false;
    if (pPackage->IsActorAtLocation(apActor, false, -1.0f, false)
        || GetActorState(apActor)->DoGetSitSleepState() == SIT_SLEEP_STATE_IS_SITTING)
    {
        SetCurrentActionComplete(true);
        return false;
    }
    SetProcedureIndexRunning(0);
    return true;
}
}   // namespace ns_AIProcess_ProcessEatOneHour_High

// @f4 0x140e5aea0  game/ai/AIProcess_High.cpp:16936
namespace ns_AIProcess_ProcessSurfaceOneHour_High {
class AIProcess;
// AIProcess::ProcessSurfaceOneHour_High  // src: PDB 1.10.155

extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

// BSPathingRequest // src: PDB 1.10.155
struct PathingRequest
{
    virtual void Destroy(int) = 0;  // +0x00 (deleting destructor)
    volatile long uiRefCount;       // +0x08
    unsigned char pad_0x0C[0x7C];
    float fZDelta;                  // +0x88 (Goal.fZDelta)
};

float __fastcall TESObjectREFR_GetRelevantWaterHeight(Actor*);
void __fastcall MemoryManager_UpdateInitState(unsigned char*, unsigned*);
void* __fastcall MemoryManager_Allocate(void*, unsigned __int64, unsigned int, bool);
PathingRequest* __fastcall PathingRequest_ctor(void*);
void* __fastcall TESObjectREFR_GetWorldSpace(Actor*);
void __fastcall Actor_BuildRequest_TESObjectCELL(Actor*, PathingRequest**, NiPoint3*, void*, void*, float, void*, bool);
void __fastcall Actor_SetPathfindingGoal_BSTSmartPointer(Actor*, PathingRequest**);
void __fastcall AIProcess_ClearRunOncePackage(void*, Actor*);

void __fastcall AIProcess_ProcessSurfaceOneHour_High(AIProcess* this_, Actor* apActor)
{
    if (apActor == nullptr)
        return;

    NiPoint3 surfacepos = apActor->data.Location;
    surfacepos.z = TESObjectREFR_GetRelevantWaterHeight(apActor) + 25.0f;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    PathingRequest* request;
    void* memory = MemoryManager_Allocate(MemoryManager_Instance_cbuffer, 0x140, 0, false);
    if (memory != nullptr)
    {
        request = PathingRequest_ctor(memory);
        if (request != nullptr)
            _InterlockedIncrement(&request->uiRefCount);
    }
    else
    {
        request = nullptr;
    }
    PathingRequest* apActora = request;
    if (request != nullptr)
        _InterlockedIncrement(&request->uiRefCount);

    void* parentCell = apActor->pParentCell;
    void* worldSpace = TESObjectREFR_GetWorldSpace(apActor);
    Actor_BuildRequest_TESObjectCELL(apActor, &apActora, &surfacepos, parentCell, worldSpace, 25.0f, nullptr, false);

    PathingRequest* v10 = apActora;
    if (apActora != nullptr && _InterlockedDecrement(&apActora->uiRefCount) == 0)
        v10->Destroy(1);

    request->fZDelta = 25.0f;
    PathingRequest* goal = request;
    _InterlockedIncrement(&goal->uiRefCount);
    Actor_SetPathfindingGoal_BSTSmartPointer(apActor, &goal);
    PathingRequest* v11 = goal;
    if (goal != nullptr && _InterlockedDecrement(&goal->uiRefCount) == 0)
        v11->Destroy(1);

    AIProcess_ClearRunOncePackage(this_, apActor);

    if (_InterlockedDecrement(&request->uiRefCount) == 0)
        request->Destroy(1);
}
}   // namespace ns_AIProcess_ProcessSurfaceOneHour_High

// @f4 0x140e5b540  game/ai/AIProcess_High.cpp:13633
namespace ns_AIProcess_ProcessClearPowerArmorExit_High {
class IMovementParameters {
public:
  virtual ~IMovementParameters() throw();
  long refCount;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  T *ptr;
  BSTSmartPointer() : ptr(0) {}
  BSTSmartPointer(T *value) : ptr(value) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  template <class U>
  BSTSmartPointer(const BSTSmartPointer<U, Policy> &rhs) : ptr(rhs.ptr) {
    if (ptr)
      _InterlockedIncrement(&ptr->refCount);
  }
  ~BSTSmartPointer() throw() {
    T *old = ptr;
    if (old && !_InterlockedDecrement(&old->refCount))
      delete old;
  }
  BSTSmartPointer &operator=(const BSTSmartPointer &rhs) throw() {
    T *old = ptr;
    T *value = rhs.ptr;
    if (value != old) {
      if (value)
        _InterlockedIncrement(&value->refCount);
      ptr = value;
      if (old && !_InterlockedDecrement(&old->refCount))
        delete old;
    }
    return *this;
  }
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest() throw();
  long refCount;
  char pathData[0x100 - 12];
  BSTSmartPointer<IMovementParameters> spDefaultParameters;
  char meanderSettingsAndOptions[0x140 - 0x108];
  bool IsValid() const throw();
};
void *AllocateDefaultAlignedBytes(size_t) throw();
class PathingRequest : public BSPathingRequest {
public:
  static void *operator new(size_t size) throw() {
    return AllocateDefaultAlignedBytes(size);
  }
  PathingRequest() throw();
};
class TESWorldSpace;
class TESObjectCELL;
class ExtraDataList {
public:
  char GetPowerArmorState() const throw();
};
class TESObjectREFR {
public:
  char referenceData[0xb8];
  TESObjectCELL *parentCell;
  char orientation[0x10];
  NiPoint3 location;
  char bounds[0x100 - 0xdc];
  ExtraDataList *extraList;
  TESWorldSpace *GetWorldspace() throw();
};
class BSPathingAvoidNodeArray;
class Actor : public TESObjectREFR {
public:
  void StopMoving(float) throw();
  void BuildRequest(const BSTSmartPointer<BSPathingRequest> &, const NiPoint3 &,
                    TESObjectCELL *, TESWorldSpace *, float,
                    BSPathingAvoidNodeArray *, bool) throw();
  void
  MakeMovementParametersWalk(BSTSmartPointer<IMovementParameters> &) throw();
  bool SetPathfindingGoal(const BSTSmartPointer<BSPathingRequest> &) throw();
};
extern bool Actor_GetCurrentPathingRequest(const Actor *,
                          BSTSmartPointer<BSPathingRequest> &) throw();
extern bool Actor_IsPathingComplete(const Actor *) throw();
extern bool Actor_DidPathingFail(const Actor *) throw();
namespace PowerArmor {
bool IsExitLocationClear(const Actor &, TESObjectREFR **) throw();
void SwitchFromPowerArmorStart(Actor &) throw();
} // namespace PowerArmor
class Pathing {
public:
  bool FindPointOnNavMesh(TESWorldSpace *, TESObjectCELL *, const NiPoint3 &,
                          float, NiPoint3 *) throw();
};
extern Pathing *BSTSingletonSDMBase_pinstanceS_Pathing;
class AIProcess {
public:
  void AddToProcedureIndexRunning(Actor *, int) throw();

private:
  void ProcessClearPowerArmorExit_High(Actor *apActor);
};

// src: PC_PDB_2019 0x140e5b540
void AIProcess::ProcessClearPowerArmorExit_High(Actor *apActor) {
  if (!apActor)
    return;
  char state = apActor->extraList->GetPowerArmorState();
  if (state == 6 || state == 7 || state == 0)
    AddToProcedureIndexRunning(apActor, 1);
  else if (state <= 2) {
    TESObjectREFR *prefInWay = 0;
    BSTSmartPointer<BSPathingRequest> spcurrentPathRequest;
    Actor_GetCurrentPathingRequest(apActor, spcurrentPathRequest);
    if (PowerArmor::IsExitLocationClear(*apActor, &prefInWay)) {
      apActor->StopMoving(1.0f);
      PowerArmor::SwitchFromPowerArmorStart(*apActor);
    } else if (!spcurrentPathRequest.ptr ||
               !spcurrentPathRequest.ptr->IsValid() || Actor_IsPathingComplete(apActor) ||
               Actor_DidPathingFail(apActor)) {
      NiPoint3 gotoPoint;
      Pathing *pathing = BSTSingletonSDMBase_pinstanceS_Pathing;
      TESObjectCELL *cell = apActor->parentCell;
      pathing->FindPointOnNavMesh(apActor->GetWorldspace(), cell,
                                  apActor->location, 200.0f, &gotoPoint);
      BSTSmartPointer<PathingRequest> request(new PathingRequest);
      {
        BSTSmartPointer<BSPathingRequest> baseRequest(request);
        TESObjectCELL *goalCell = apActor->parentCell;
        apActor->BuildRequest(baseRequest, gotoPoint, goalCell,
                              apActor->GetWorldspace(), -1.0f, 0, false);
      }
      BSTSmartPointer<IMovementParameters> spparameters;
      apActor->MakeMovementParametersWalk(spparameters);
      request.ptr->spDefaultParameters = spparameters;
      apActor->SetPathfindingGoal(request);
    }
  }
}
}   // namespace ns_AIProcess_ProcessClearPowerArmorExit_High

// @f4 0x140e5c830  game/ai/AIProcess_High.cpp:14657
namespace ns_AIProcess_ProcessGreetDead_High {
// AIProcess::ProcessGreetDead_High  // src: PC_PDB_2019 0x140e5c830

struct TESObjectREFR;
struct BGSDialogueBranch;

struct NiRefObject  // src: PDB 1.10.155
{
    void* __vftable;
    volatile long m_uiRefCount;  // src: PDB 1.10.155

    void DecRefHandle()  // src: F4SE
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
        {
            void** vtable = static_cast<void**>(__vftable);
            ((void(__fastcall*)(NiRefObject*))vtable[1])(this);
        }
    }
};

struct TESObjectREFR  // src: PDB 1.10.155
{
    void* __vftable;
    unsigned char pad08[0x12];
    unsigned char cFormType;  // src: PDB 1.10.155
    unsigned char formTail[5];
    NiRefObject BSHandleRefObject;  // src: PDB 1.10.155
    unsigned char pad30[0x384 - 0x30];
    unsigned int hDialogueItemTarget;  // src: PDB 1.10.155
};

struct BSPointerHandleSmartPointer  // src: PDB 1.10.155
{
    TESObjectREFR* m_pObject;
};

struct HighProcessData  // src: PDB 1.10.155
{
    unsigned char pad00[0x570];
    unsigned char bIgnoreGreetDead;
};

class MiddleLowProcessData;
class MiddleHighProcessData;
class AIProcess  // src: PC_PDB_2019 0x140e5c830
{
public:
    MiddleLowProcessData* pMiddleLow;  // src: PDB 1.10.155
    MiddleHighProcessData* pMiddleHigh;  // src: PDB 1.10.155
    HighProcessData* pHigh;  // src: PDB 1.10.155
    unsigned char pad18[0xbc - 0x18];
    unsigned int hTarget;  // src: PDB 1.10.155

private:
    void ProcessGreetDead_High(Actor* apActor);  // src: PC_PDB_2019 0x140e5c830
};

extern unsigned __int64 pPlayer_2;
extern float fDeadReactionDistance_uValue_str;

extern "C" {
bool __fastcall PlayerCharacter_IsSleepingorResting(void* apThis);  // PlayerCharacter::IsSleepingorResting
void __fastcall Actor_EndInterruptPackage(Actor* apActor, bool aSkip);  // Actor::EndInterruptPackage
void __declspec(noalias) __fastcall BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(const void* apHandle, BSPointerHandleSmartPointer* spOut);  // GetSmartPointer
bool __fastcall AIProcess_SetTargetForPackage(AIProcess* apThis, Actor* apActor);  // AIProcess::SetTargetForPackage
void __fastcall AIProcess_AddToProcedureIndexRunning(AIProcess* apThis, Actor* apActor, int aIndex);  // AIProcess::AddToProcedureIndexRunning
float __fastcall TESObjectREFR_GetDistanceSqFromReference(TESObjectREFR* apThis, TESObjectREFR* apTarget, bool aCheck1, bool aCheck2, bool aCheck3);  // TESObjectREFR::GetDistanceSqFromReference
unsigned int* __fastcall TESObjectREFR_GetHandle(TESObjectREFR* apThis, unsigned int* apOut);  // TESObjectREFR::GetHandle
bool __fastcall AIProcess_GetCurrentActionComplete(AIProcess* apThis);  // AIProcess::GetCurrentActionComplete
bool __fastcall AIProcess_ProcessGreet_DIALOGUE_TYPE(AIProcess* apThis, Actor* apActor, int aType, int aSubType, TESObjectREFR* apTarget, BGSDialogueBranch* apBranch, bool a1, bool a2, bool a3, bool a4);  // AIProcess::ProcessGreet
void __fastcall AIProcess_SetCurrentActionComplete(AIProcess* apThis, bool aComplete);  // AIProcess::SetCurrentActionComplete
bool __fastcall AIProcess_StopCurrentIdle(AIProcess* apThis, Actor* apActor, bool a1, bool a2);  // AIProcess::StopCurrentIdle
}

void AIProcess::ProcessGreetDead_High(Actor* apActor)  // src: PC_PDB_2019 0x140e5c830
{
    if (PlayerCharacter_IsSleepingorResting(reinterpret_cast<void*>(pPlayer_2)))
    {
        Actor_EndInterruptPackage(apActor, false);
        return;
    }

    BSPointerHandleSmartPointer sptarget;
    sptarget.m_pObject = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hTarget, &sptarget);
    if (sptarget.m_pObject == nullptr)
        AIProcess_SetTargetForPackage(this, apActor);

    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&hTarget, &sptarget);
    TESObjectREFR* target = sptarget.m_pObject;
    if (target == nullptr)
    {
        AIProcess_AddToProcedureIndexRunning(this, apActor, 1);
        return;
    }

    Actor* greetTarget = target->cFormType == 0x41 ? reinterpret_cast<Actor*>(target) : nullptr;
    if (greetTarget != nullptr)
    {
        float maxDistance = fDeadReactionDistance_uValue_str;
        float distanceSq = TESObjectREFR_GetDistanceSqFromReference(reinterpret_cast<TESObjectREFR*>(apActor), reinterpret_cast<TESObjectREFR*>(greetTarget), false, false, true);
        if (distanceSq > maxDistance * maxDistance)
            goto addProcedure;

        unsigned int handleBits;
        unsigned int* handle = TESObjectREFR_GetHandle(reinterpret_cast<TESObjectREFR*>(apActor), &handleBits);
        if (reinterpret_cast<TESObjectREFR*>(greetTarget)->hDialogueItemTarget == *handle)
        {
            AIProcess_StopCurrentIdle(this, apActor, false, true);
        }
        else
        {
            if (!AIProcess_GetCurrentActionComplete(this))
            {
                AIProcess_ProcessGreet_DIALOGUE_TYPE(this, apActor, DT_MISCELLANEOUS, DST_MISC_CORPSE, target, nullptr, false, false, false, false);
                AIProcess_SetCurrentActionComplete(this, true);
                goto releaseTarget;
            }
            HighProcessData* high = pHigh;
            if (high != nullptr && high->bIgnoreGreetDead)
                goto releaseTarget;
            AIProcess_StopCurrentIdle(this, apActor, false, true);
        }
    }

addProcedure:
    AIProcess_AddToProcedureIndexRunning(this, apActor, 1);

releaseTarget:
    target->BSHandleRefObject.DecRefHandle();
}
}   // namespace ns_AIProcess_ProcessGreetDead_High
