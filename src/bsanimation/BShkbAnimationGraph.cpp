// Functions of bsanimation/BShkbAnimationGraph in the original source (src: PDB 1.10.155).
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiMatrix3.h"
#include "BSIntrusiveRefCounted.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTEventSource.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <type_traits>
#include <windows.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <algorithm>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "Setting.h"
#include "hkbContext.h"
#include "hkbGeneratorOutput.h"
#include "MemoryManager.h"
#include <string.h>
#include <xmmintrin.h>
#include <new>
#include <emmintrin.h>
#include <stddef.h>
#include <atomic>
#include "shared/ArenaPage.h"
#include "shared/ArrayCount.h"
#include "shared/BSIRagdollDriver.h"
#include "shared/BSTScatterTableDefaultKVStorage.h"
#include "shared/BSTScatterTableEntry.h"
#include "shared/BSTScatterTableHeapAllocator.h"
#include "shared/BSTScatterTableScrapAllocator.h"
#include "shared/BShkNonTransformController.h"
#include "shared/DatabaseHandles.h"
#include "shared/FixedStr.h"
#include "shared/FixedString.h"
#include "shared/HandleOwner.h"
#include "shared/HkReferencedObject.h"
#include "shared/InitObject.h"
#include "shared/InitializedOwner.h"
#include "shared/ManagedObject.h"
#include "shared/ObjectArena.h"
#include "shared/Pointer.h"
#include "shared/RefBase.h"
#include "shared/ScatterTable.h"
#include "shared/TargetStruct.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "shared/hkbVariableValue.h"
#include "NiPointer.h"
#include "NiTransform.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/BSTArrayIterator.h"
#include "NiAVObject.h"
#include "shared/MapEntry.h"
#include "shared/HashEntry.h"
#include "shared/ScatterEntry.h"
#include "shared/NoOpFunctor.h"
#include "fields/BShkbAnimationGraph.h"
#include "types/ScrapHeap.h"
#include "types/bhkPhysicsSystem.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/BSMovementDataChangedEvent.h"
#include "types/BSSubGraphActivationUpdate.h"
#include "types/BSFlattenedBoneRef.h"
#include "types/BSBoneLODSetting.h"
#include "types/hkbEventPayload.h"
#include "types/hkbRagdollInterface.h"
#include "types/hkbnpSerializedRagdollInterface.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/hkbnpPhysicsInterface.h"

// @f4 0x14161b6b0  bsanimation/BShkbAnimationGraph.cpp:99
namespace ns_BSAnimationGraphEventUtils_QStateEnterPayload {
extern int S2_BShkbAnimationGraph;
extern unsigned char StateEnterPayloadNameSC[];
void BSFixedString_ctor_char(void*, const char*);
void atexit_atonexit(void (*)());
void atexit_BSAnimationGraphEventUtils_QStateEnterPayload_StateEnterPayloadNameSC();

void* BSAnimationGraphEventUtils_QStateEnterPayload()
{
    if ((S2_BShkbAnimationGraph & 1) == 0)
    {
        S2_BShkbAnimationGraph = S2_BShkbAnimationGraph | 1;
        BSFixedString_ctor_char(StateEnterPayloadNameSC, "Enter");
        atexit_atonexit(atexit_BSAnimationGraphEventUtils_QStateEnterPayload_StateEnterPayloadNameSC);
    }
    return StateEnterPayloadNameSC;
}
}   // namespace ns_BSAnimationGraphEventUtils_QStateEnterPayload

// @f4 0x14161b710  bsanimation/BShkbAnimationGraph.cpp:105
namespace ns_BSAnimationGraphEventUtils_QStateExitPayload {

extern FixedString StateExitPayloadNameSC;
extern uint32_t S3_BShkbAnimationGraph;
void atexit_BSAnimationGraphEventUtils_QStateExitPayload_StateExitPayloadNameSC();

void BSFixedString_ctor_char(FixedString* destination, const char* text);
int atexit_atonexit(void (*cleanup)());

FixedString* BSAnimationGraphEventUtils_QStateExitPayload()
{
    const uint32_t initialized = 1;
    if (!(S3_BShkbAnimationGraph & initialized))
    {
        S3_BShkbAnimationGraph |= initialized;
        BSFixedString_ctor_char(&StateExitPayloadNameSC, "Exit");
        atexit_atonexit(atexit_BSAnimationGraphEventUtils_QStateExitPayload_StateExitPayloadNameSC);
    }
    return &StateExitPayloadNameSC;
}
}   // namespace ns_BSAnimationGraphEventUtils_QStateExitPayload

// @f4 0x14161bb00  bsanimation/BShkbAnimationGraph.cpp:630
namespace ns_BShkbAnimationGraph_dtor {
struct BShkbAnimationGraph;
struct Object2;
struct Object4;
struct hkMemoryAllocator;
struct Object6;
struct NiAVObject;
struct hkbBehaviorGraph;
struct Object9;

struct BShkbAnimationGraph
{
    void* m0;
    uint8_t pad8[0x8];
    unsigned char m10;
    uint8_t pad11[0x57];
    unsigned char m68;
    uint8_t pad69[0x57];
    unsigned char mc0;
    uint8_t padc1[0x57];
    unsigned char m118;
    uint8_t pad119[0x57];
    unsigned char m170;
    uint8_t pad171[0x57];
    unsigned char m1c8;
    uint8_t pad1c9[0xb7];
    Object2* CharacterInstance_m_eventQueue;
    uint8_t pad288[0x18];
    unsigned char m2a0;
    uint8_t pad2a1[0x17];
    void* NonTransControllerA_pBuffer;
    uint8_t pad2c0[0x8];
    int NonTransControllerA_iSize;
    uint8_t pad2cc[0x4];
    void* BoneLODA_pBuffer;
    uint8_t pad2d8[0x8];
    int BoneLODA_iSize;
    uint8_t pad2e4[0x4];
    unsigned char m2e8;
    uint8_t pad2e9[0xf];
    unsigned char m2f8;
    uint8_t pad2f9[0x7];
    int m300;
    uint8_t pad304[0x4];
    void* iStateQueueA_ExtendedBuffer_Core_Buffer;
    uint8_t pad310[0x10];
    int iStateQueueA_iSize;
    uint8_t pad324[0x4];
    unsigned char m328;
    uint8_t pad329[0x37];
    unsigned char m360;
    uint8_t pad361[0x7];
    void* ProjectHandle;
    uint8_t pad370[0x8];
    hkbBehaviorGraph* sphkbBehaviorGraph;
    uint8_t pad380[0x8];
    NiAVObject* spSkeletonRoot;
    hkbGeneratorOutput* pOutput;
    Object6* pLastOutput;
};

struct Object2
{
    uint8_t pad0[0xc];
    void* mc;
    uint8_t pad14[0x4];
    int m14;
};


struct Object4
{
    uint8_t pad0[0x58];
    hkMemoryAllocator* m58;
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void* blockFree(void*, int);
};

struct Object6
{
    void* m0;
    unsigned char m8;
};

struct NiAVObject
{
    virtual void vf0();
    virtual void* DeleteThis();
    int m_uiRefCount;
};

struct hkbBehaviorGraph
{
    virtual void vf0();
    virtual void vf1();
    virtual void getClassType();
    virtual void* deleteThisReferencedObject();
    int m_memSizeAndRefCount;
    unsigned short ma;
};

struct Object9
{
    uint8_t pad0[0x22a00];
    uint32_t m22a00;
};

extern Object9* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char BSIRagdollDriver_vftable[];
extern unsigned char BShkbAnimationGraph_vftable[];
extern void* BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void BSResource_EntryQueue_Push_BSAnimationDBData(void*, void*);
void hkMemoryRouter_easyFree(void*, void*);
void BShkbAnimationGraph_KillNonTransControllers(void*);
void SetRagdollInterfaceOnCharacter(void*, int);
void BSTArray_dtor_PushedSpeedContourInfo(void*);
void BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_dtor(void*);
void BSTEventSource_BSActiveGraphIfInactiveEvent_dtor(void*);
void BSTEventSource_BSAnimationGraphEvent_dtor(void*);
void BSTEventSource_BSMovementDataChangedEvent_dtor(void*);
void BSTEventSource_BSSubGraphActivationUpdate_dtor(void*);
void BSTEventSource_BSTransformDeltaEvent_dtor(void*);
void BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(void*, bool);
void BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs(void*, void*);
void hkbCharacter_dtor(void*);
void hkbCharacter_deactivate(void*, int);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void*);
void BSFixedString_dtor(void*);
bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*);

void* BShkbAnimationGraph_dtor(BShkbAnimationGraph* apArg1)
{
    apArg1->m0 = BShkbAnimationGraph_vftable;
    if (apArg1->sphkbBehaviorGraph != 0)
    {
        hkbCharacter_deactivate(&apArg1->m1c8, 0);
        if (apArg1->CharacterInstance_m_eventQueue != 0)
        {
            Object2* value2 = apArg1->CharacterInstance_m_eventQueue;
            *(void**)((uint8_t*)value2 + 0xc) = 0;
            *(int*)((uint8_t*)value2 + 0x14) = 0;
        }
    }
    if (BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton != 0)
    {
        BSBehaviorGraphSwapSingleton_ReleaseAllSubGraphs(BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton, apArg1);
    }
    void* value11 = apArg1->pOutput;
    if (apArg1->pOutput != 0)
    {
        void* value8 = apArg1->pOutput;
        if (apArg1->pOutput->m_deleteTracks != 0)
        {
            void* value4 = apArg1->pOutput;
            void* value5 = apArg1->pOutput->m_tracks;
            Object4* result3 = (Object4*)TlsGetValue((unsigned long)hkMemoryRouter_s_memoryRouter);
            hkMemoryRouter_easyFree(result3->m58, value5);
            value8 = value4;
        }
        {
            Object4* result5 = (Object4*)TlsGetValue((unsigned long)hkMemoryRouter_s_memoryRouter);
            result5->m58->blockFree(value8, 0x10);
        }
        value11 = value8;
    }
    if (apArg1->pLastOutput != 0)
    {
        void* value16 = apArg1->pLastOutput;
        if (apArg1->pLastOutput->m8 != 0)
        {
            void* value12 = apArg1->pLastOutput;
            void* value13 = apArg1->pLastOutput->m0;
            Object4* result7 = (Object4*)TlsGetValue((unsigned long)hkMemoryRouter_s_memoryRouter);
            hkMemoryRouter_easyFree(result7->m58, value13);
            value16 = value12;
        }
        Object4* result9 = (Object4*)TlsGetValue((unsigned long)hkMemoryRouter_s_memoryRouter);
        result9->m58->blockFree(value16, 0x10);
    }
    apArg1->pLastOutput = 0;
    apArg1->pOutput = 0;
    SetRagdollInterfaceOnCharacter(&apArg1->m1c8, 0);
    BShkbAnimationGraph_KillNonTransControllers(apArg1);
    if (apArg1->spSkeletonRoot != 0)
    {
        NiAVObject* value22 = apArg1->spSkeletonRoot;
        long newRefCount22 = _InterlockedDecrement((long*)&apArg1->spSkeletonRoot->m_uiRefCount);
        if (newRefCount22 == 0)
        {
            value22->DeleteThis();
        }
    }
    if (apArg1->sphkbBehaviorGraph != 0 && *(uint16_t*)((uint8_t*)apArg1->sphkbBehaviorGraph + 0xa) != 0)
    {
        hkbBehaviorGraph* value24 = apArg1->sphkbBehaviorGraph;
        long* refCount = (long*)&value24->m_memSizeAndRefCount;
        long oldRefCount;
        long newRefCount;
        do
        {
            oldRefCount = *refCount;
            newRefCount = (oldRefCount & 0xffff0000) | ((oldRefCount - 1) & 0xffff);
        } while (_InterlockedCompareExchange(refCount, newRefCount, oldRefCount) != oldRefCount);
        if ((newRefCount & 0xffff) == 0)
        {
            value24->deleteThisReferencedObject();
        }
    }
    (&apArg1->sphkbBehaviorGraph)[0] = 0;
    void* handle = apArg1->ProjectHandle;
    if (handle != 0)
    {
        Object9* value26 = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
        unsigned char result15 = BSResource_EntryDBBaseUtil_ReleaseEntryAction(handle);
        if (result15 != 0)
        {
            const uint32_t& q = value26->m22a00 + 0x1f;
            uint64_t slot = q % 32;
            uint64_t offset = slot * 3;
            offset = offset + 0x44e0;
            BSResource_EntryQueue_Push_BSAnimationDBData((uint8_t*)value26 + offset * 8, handle);
        }
    }
    BSFixedString_dtor(&apArg1->m360);
    BSTArray_dtor_PushedSpeedContourInfo((uint8_t*)apArg1 + 0x328);
    uint8_t* queue = (uint8_t*)apArg1 + 0x300;
    void* value35 = ((*(uint32_t*)queue & 0x80000000) != 0) ? (void*)(queue + 8) : *(void**)(queue + 8);
    if (value35 != 0)
    {
        BSTSmallArrayHeapAllocatorCore_Deallocate(queue);
        *(uint32_t*)(queue + 0x20) = 0;
    }
    BSTArrayBase_dtor(queue + 0x20);
    BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(&apArg1->m2e8, true);
    BSTArrayBase_dtor(&apArg1->m2f8);
    if (apArg1->BoneLODA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->BoneLODA_pBuffer);
        apArg1->BoneLODA_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->BoneLODA_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->BoneLODA_pBuffer);
    if (apArg1->NonTransControllerA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->NonTransControllerA_pBuffer);
        apArg1->NonTransControllerA_iSize = 0;
    }
    BSTArrayBase_dtor(&apArg1->NonTransControllerA_iSize);
    BSTArrayHeapAllocator_dtor(&apArg1->NonTransControllerA_pBuffer);
    BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_dtor(&apArg1->m2a0);
    hkbCharacter_dtor(&apArg1->m1c8);
    BSTEventSource_BSTransformDeltaEvent_dtor(&apArg1->m170);
    BSTEventSource_BSSubGraphActivationUpdate_dtor(&apArg1->m118);
    BSTEventSource_BSMovementDataChangedEvent_dtor(&apArg1->mc0);
    BSTEventSource_BSAnimationGraphEvent_dtor(&apArg1->m68);
    BSTEventSource_BSActiveGraphIfInactiveEvent_dtor(&apArg1->m10);
    apArg1->m0 = BSIRagdollDriver_vftable;
    return BSIRagdollDriver_vftable;
}
}   // namespace ns_BShkbAnimationGraph_dtor

// @f4 0x14161be00  bsanimation/BShkbAnimationGraph.cpp:1751
namespace ns_BShkbAnimationGraph_GetVariableSlot {
class hkbBehaviorGraph;

// src: RTTI and Havok variable value storage.
class hkbVariableValueSet : public hkReferencedObject {
public:
    hkArray<hkbVariableValue> m_wordVariableValues;
};

namespace BShkbUtils {
    // src: PC_PDB_2019 0x1417043a0
    hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* graph);
}

namespace BSCRC32 {
    // src: PC_PDB_2019 0x141b10830
    void GenerateCRC(unsigned int& crc, unsigned __int64 value, unsigned int seed);
}

// src: reasoned names from the string-to-index scatter table.
class VariableIndexMap {
public:
    struct Entry {
        BSFixedString key;
        int index;
        const Entry* next;
    };

    bool GetAt(const BSFixedString& key, int& index) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, reinterpret_cast<uintptr_t>(key.pData), 0);
        const Entry* result = nullptr;
        const Entry* entry = entries ? &entries[crc & (capacity - 1)] : nullptr;
        if (entry && entry->next) {
            const BSStringPool::Entry* keyData = key.pData;
            do {
                if (entry->key.pData == keyData) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        const bool found = result != nullptr;
        if (found) {
            index = result->index;
        }
        return found;
    }

private:
    unsigned int mutationCount;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    void* allocator;
    Entry* entries;
};

namespace BShkbHkxDB {
    // src: RTTI. The loader and project metadata precede the variable index map.
    class ProjectDBData {
        std::aligned_storage<0x80, 8>::type projectMetadata;
    public:
        VariableIndexMap variableIndices;
    };
}


struct BSActiveGraphIfInactiveEvent;
struct BSTransformDeltaEvent;
class BShkNonTransformController;

class BShkbAnimationGraph :
    public BSIRagdollDriver,
    public BSIntrusiveRefCounted,
    public BSTEventSource<BSActiveGraphIfInactiveEvent>,
    public BSTEventSource<BSAnimationGraphEvent>,
    public BSTEventSource<BSMovementDataChangedEvent>,
    public BSTEventSource<BSSubGraphActivationUpdate>,
    public BSTEventSource<BSTransformDeltaEvent> {
    std::aligned_storage<216, 8>::type CharacterInstance;
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA;
    BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator> NonTransControllerA;
    BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator> BoneLODA;
    std::aligned_storage<24, 8>::type LoadedEventPayloadA;
    std::aligned_storage<40, 8>::type iStateQueueA;
    std::aligned_storage<40, 8>::type SpeedContourQueueA;
    float fInterpolationTimeOffsetA[2];
    BSSpinLock SwapDataLock;
    BSFixedString ProjectName;
    void* ProjectHandle;
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;

public:
    hkbVariableValue* GetVariableSlot(const BSFixedString& arVarName) const;
};

// src: PC_PDB_2019 0x14161be00
hkbVariableValue* BShkbAnimationGraph::GetVariableSlot(const BSFixedString& arVarName) const
{
    hkbVariableValue* slot = nullptr;
    hkbVariableValueSet* variables = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    int index;
    if (variables && pProjectDBData->variableIndices.GetAt(arVarName, index) &&
        index >= 0 && index < variables->m_wordVariableValues.getSize()) {
        slot = &variables->m_wordVariableValues[index];
    }
    return slot;
}
}   // namespace ns_BShkbAnimationGraph_GetVariableSlot

// @f4 0x14161bee0  bsanimation/BShkbAnimationGraph.cpp:1764
namespace ns_BShkbAnimationGraph_VisitGraph {
struct BShkbAnimationGraph;
class BShkbVisitor;

struct hkbCharacter
{
	char data[0x1b0];
};

struct BShkbAnimationGraph
{
	char pad00[0x1c8];
	hkbCharacter CharacterInstance;
	unsigned __int64 sphkbBehaviorGraph;
    void VisitGraph(BShkbVisitor* apArg1);
};

class BShkbVisitor
{

public:
	virtual void V0();
	virtual void TraverseAnimationGraphNodes(unsigned __int64);
};

void BSAnimGraphVisit_BShkbVisitor_SetCharacter(BShkbVisitor*, void*);

void BShkbAnimationGraph::VisitGraph(BShkbVisitor* arVisitor)
{
	BSAnimGraphVisit_BShkbVisitor_SetCharacter(arVisitor, &CharacterInstance);
	arVisitor->TraverseAnimationGraphNodes(sphkbBehaviorGraph);
}
}   // namespace ns_BShkbAnimationGraph_VisitGraph

// @f4 0x14161bf20  bsanimation/BShkbAnimationGraph.cpp:1790
namespace ns_BShkbAnimationGraph_PushiState {
struct hkbStateMachine {
    uint64_t unk00;
};

struct PushedState {
    int key;
    uint32_t unk04;
    const hkbStateMachine* machine;
    int stateId;
    uint32_t unk14;
};

union StateStorage {
    PushedState* data;
    PushedState inlineState;
};

struct PushedStateArray {
    uint32_t flags;
    uint32_t unk04;
    StateStorage storage;
    uint32_t count;
};

static __forceinline PushedState* stateData(PushedStateArray* array)
{
    return (array->flags & 0x80000000u) ? &array->storage.inlineState : array->storage.data;
}

struct BSSpinLock {
    uint8_t unk00;
};

struct MovementEvent {
    uint32_t unk00;
};

struct Object2 {
    const char* text;
};

struct BShkbAnimationGraph {
    uint8_t unk00[0xc0];
    BSSpinLock mLock;
    uint8_t unkC1[0x23f];
    PushedStateArray iStateQueueA;
    uint8_t unk328[0x9b];
    uint8_t bIsInLoad;
    void PushiState(int stateId, int key, const hkbStateMachine* machine);
};

extern Object2 StateIDVariableNameSC;

bool BSTArray_Insert_BShkbAnimationGraph(PushedStateArray* array, uint32_t index, const PushedState& value);
bool BShkbAnimationGraph_SetWordVariableImplHelper_int(BShkbAnimationGraph* graph, const Object2& name, int value);
void BSTEventSource_BSMovementDataChangedEvent_Notify(BSSpinLock* source, const MovementEvent& event);

void BShkbAnimationGraph::PushiState(int aiiStateToSet, int aiPriority, const hkbStateMachine* arStateMachine)
{
    int low = 0;
    int previousStateId;
    if (iStateQueueA.count > 0)
        previousStateId = stateData(&iStateQueueA)[0].stateId;
    else
        previousStateId = 0;

    PushedStateArray* states = &iStateQueueA;

    PushedState istateInfo;
    istateInfo.machine = arStateMachine;
    int insertionIndex = -1;
    istateInfo.key = aiPriority;
    istateInfo.stateId = aiiStateToSet;

    if (states->count == 0) {
        insertionIndex = low;
    } else {
        int high = (int)states->count - 1;
        while (low <= high) {
            if (insertionIndex != -1)
                break;
            int mid = low + ((high - low) >> 1);
            int midKey = stateData(states)[(uint32_t)mid].key;
            if (aiPriority >= midKey) {
                if (midKey < aiPriority)
                    high = mid - 1;
                else
                    insertionIndex = mid;
            } else {
                low = mid + 1;
            }
        }
    }
    if (insertionIndex == -1)
        insertionIndex = low;

    if (insertionIndex != -1)
        BSTArray_Insert_BShkbAnimationGraph(states, (uint32_t)insertionIndex, istateInfo);

    if (iStateQueueA.count == 1 || previousStateId != stateData(states)[0].stateId) {
        int newStateId = stateData(states)[0].stateId;
        BShkbAnimationGraph_SetWordVariableImplHelper_int(this, StateIDVariableNameSC, newStateId);
        if (!bIsInLoad) {
            MovementEvent event;
            BSTEventSource_BSMovementDataChangedEvent_Notify(&mLock, event);
        }
    }
}
}   // namespace ns_BShkbAnimationGraph_PushiState

// @f4 0x14161c070  bsanimation/BShkbAnimationGraph.cpp:1832
namespace ns_BShkbAnimationGraph_PopiState {
class hkbStateMachine;


struct PushediStateInfo
{
    const hkbStateMachine* pMachine;
    int iStateToSet;
    int iPriority;
};

struct StateQueueEntry
{
    int first;
    PushediStateInfo second;
};

struct StateQueue
{
    uint32_t flags;
    union
    {
        void* data_;
        char inlineBuffer[24];
    };
    uint32_t size;
};

class BShkbAnimationGraph
{
public:
    char pad0[0x300];
    StateQueue iStateQueueA;
    char pad328[0x3c3 - 0x328];
    bool bIsInLoad;

    void PopiState(int aiiStateToSet, int aiPriority, hkbStateMachine const& arStateMachine);
};

extern BSFixedString StateIDVariableNameSC;

extern "C" void BSTArray_Remove_PushediStateInfo(StateQueue* array, uint32_t index, uint32_t count);
extern "C" bool BShkbAnimationGraph_SetWordVariableImplHelper_int(BShkbAnimationGraph* graph, const BSFixedString& name, int value);
extern "C" void BSTEventSource_BSMovementDataChangedEvent_Notify(void* source, const BSMovementDataChangedEvent& event);


// src: PC_PDB_2019 0x14161c070
void BShkbAnimationGraph::PopiState(int aiiStateToSet, int aiPriority, hkbStateMachine const& arStateMachine)
{
    if (iStateQueueA.size > 0)
    {
        StateQueue* queue = &iStateQueueA;
        StateQueueEntry* entries = (queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_;
        int oldState = entries[0].second.iStateToSet;
        uint32_t found = 0xffffffff;
        uint32_t index = 0;

        while (index < queue->size && found == 0xffffffff)
        {
            StateQueueEntry* entry = ((queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_) + index;
            if (entry->first == aiPriority && entry->second.iStateToSet == aiiStateToSet && entry->second.pMachine == &arStateMachine)
                found = index;
            ++index;
        }

        if (found != 0xffffffff)
            BSTArray_Remove_PushediStateInfo(queue, found, 1);

        bool notify = false;
        if (iStateQueueA.size > 0)
        {
            if (oldState == ((queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_)[0].second.iStateToSet)
                return;
            BShkbAnimationGraph_SetWordVariableImplHelper_int(this, StateIDVariableNameSC, ((queue->flags >> 31) ? (StateQueueEntry*)queue->inlineBuffer : (StateQueueEntry*)queue->data_)[0].second.iStateToSet);
            notify = true;
        }
        else
        {
            BShkbAnimationGraph_SetWordVariableImplHelper_int(this, StateIDVariableNameSC, 0);
            notify = oldState != 0;
        }

        if (notify && !bIsInLoad)
        {
            BSMovementDataChangedEvent event;
            BSTEventSource_BSMovementDataChangedEvent_Notify((uint8_t*)this + 0xc0, event);
        }
    }
}
}   // namespace ns_BShkbAnimationGraph_PopiState

// @f4 0x14161c410  bsanimation/BShkbAnimationGraph.cpp:1891
namespace ns_BShkbAnimationGraph_PopSpeedContour {
struct BShkbAnimationGraph;

struct BShkbAnimationGraph
{
    uint8_t pad0[0xc0];
    unsigned char mc0; // +0xc0
    uint8_t padc1[0x267];
    unsigned char m328; // +0x328
    uint8_t pad329[0x1f];
    int SpeedContourQueueA_iSize; // +0x348
    uint8_t pad34c[0x77];
    unsigned char bIsInLoad; // +0x3c3
    void PopSpeedContour(void* apArg2, void* apArg3);
};

struct StackObj28
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void SubgraphIdentifier_ctor_BSSubGraphDataTypes(void*, void*, void*);
unsigned char BShkbAnimationGraph_RemoveStateMachineFromContourQueue(void*, void*, void*, void*);
void BSTArray_Add_PushedSpeedContourInfo(void*, void*);
void BSTEventSource_BSMovementDataChangedEvent_Notify(void*, void*);
void BSFixedString_ctor(void*);
void BSFixedString_dtor(void*);

void BShkbAnimationGraph::PopSpeedContour(void* arContextC, void* arStateMachineC)
{
    // The queue functions access the identifier, name and flag as one record.
    struct ContourInfo {
        uint64_t identifier;
        StackObj28 nameAndFlag;
    } contourInfo;
    static_assert(sizeof(ContourInfo) == 24, "speed contour queue stride");
    static_assert(offsetof(ContourInfo, nameAndFlag) == 8, "contour name");
    void* tmp = &contourInfo;
    StackObj28& nameAndFlag2 = contourInfo.nameAndFlag;
    int event;
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(tmp, arContextC, arStateMachineC);
    BSFixedString_ctor(&nameAndFlag2);
    nameAndFlag2.m8 = 1;
    if ((BShkbAnimationGraph_RemoveStateMachineFromContourQueue(this, arContextC, arStateMachineC, tmp)) != 0)
    {
        if (SpeedContourQueueA_iSize == 0)
        {
            nameAndFlag2.m8 = 0;
            BSTArray_Add_PushedSpeedContourInfo(&m328, tmp);
        }
        else
        {
            if (bIsInLoad == 0)
            {
                BSTEventSource_BSMovementDataChangedEvent_Notify(&mc0, &event);
            }
        }
    }
    BSFixedString_dtor(&nameAndFlag2);
}
}   // namespace ns_BShkbAnimationGraph_PopSpeedContour

// @f4 0x14161c4c0  bsanimation/BShkbAnimationGraph.cpp:1909
namespace ns_BShkbAnimationGraph_GetCurrentSpeedContourData {
void BSFixedString_operator_assign(void* destination, void* source);

struct BShkbAnimationGraph
{
    uint8_t unknown000[0x328];
    uint32_t flags;
    uint8_t unknown32c[0x4];
    void* SpeedContourQueueA_ExtendedBuffer_Core_Buffer;
    void* second;
    uint8_t unknown340[0x8];
    uint32_t SpeedContourQueueA_iSize;
    bool GetCurrentSpeedContourData(void* out, void* destination);
};

bool BShkbAnimationGraph::GetCurrentSpeedContourData(void* arIdentifier, void* arContourName)
{
    bool active = SpeedContourQueueA_iSize != 0;
    if (active)
    {
        void* source = (flags & 0x80000000) != 0 ? &SpeedContourQueueA_ExtendedBuffer_Core_Buffer : SpeedContourQueueA_ExtendedBuffer_Core_Buffer;
        *static_cast<void**>(arIdentifier) = *static_cast<void**>(source);
        void* next = static_cast<uint8_t*>(source) + 8;
        BSFixedString_operator_assign(arContourName, next);
    }
    return active;
}
}   // namespace ns_BShkbAnimationGraph_GetCurrentSpeedContourData

// @f4 0x14161c520  bsanimation/BShkbAnimationGraph.cpp:3463
namespace ns_BShkbAnimationGraph_BeforeWholePhysicsUpdate {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern float bhkWorld_fPhysicsUpdateTimeS;
extern uint32_t hkMemoryRouter_s_memoryRouter;

struct Object {
    uint32_t unk00;
    int32_t refCount;
    uint8_t unk08[0x30];
    float duration;
    uint8_t flags;
    uint8_t unk3d[3];
};

struct hkbGeneratorOutput {
    Object* m_tracks;
    uint8_t m_deleteTracks;
};

inline bool IsOutputValid(hkbGeneratorOutput* output)
{
    Object* object = output->m_tracks;
    if (object->refCount <= 2)
        return false;
    if (object->flags & 0x10)
        return false;
    return !(0.0f >= object->duration);
}

struct hkbCharacter {
    uint8_t unk00[8];
};

struct bhkWorld {
    uint8_t unk00[0x30];
    hkbnpPhysicsInterface* spBehaviorInterface;
};

struct BShkbAutoScrapTracks {
    void* pScrapTracks;
    uint8_t bBorrowedMemory;
};

struct hkbContext {
    uint8_t unk00[0x60];
};

class hkbRagdollDriver;
class hkbBehaviorGraph;
struct BShkbAnimationGraph {
    uint8_t unk000[0x1c8];
    hkbCharacter CharacterInstance;
    uint8_t unk1d0[0x38];
    hkbRagdollDriver* CharacterInstance_m_ragdollDriver;
    uint8_t unk210[0x168];
    hkbBehaviorGraph* sphkbBehaviorGraph;
    uint8_t unk380[0x10];
    hkbGeneratorOutput* pOutput;
    hkbGeneratorOutput* pLastOutput;
    uint8_t unk3a0[0xc];
    float fCurrentOutputWeight;
    uint8_t unk3b0[8];
    bhkWorld* pPhysicsWorld;
    void BeforeWholePhysicsUpdate(void* workingMemory);
};

struct ThreadStorage {
    uint8_t unk00[0x58];
    void* allocator;
};

struct Heap;
void MemoryManager_UpdateInitState(void*,void*);
Heap* MemoryManager_GetThreadScrapHeap(uint64_t* heap);
void ScrapHeap_Deallocate(Heap* heap, void* ptr);
void hkbContext_ctor_hkbCharacter(hkbContext* context, hkbCharacter* character, void* physicsInterface, void* attachmentManager);
void BShkbAutoScrapTracks_ctor(BShkbAutoScrapTracks* result, hkbCharacter* character, void* behaviorGraph, void* workingMemory);
uint16_t BShkbAnimationGraph_BlendPoses(BShkbAnimationGraph* graph, float weight, hkbGeneratorOutput& output, uint16_t index);
void hkbRagdollDriver_driveToPose(void* driver, float weight, const hkbContext& context, hkbGeneratorOutput& output);
void hkMemoryRouter_easyFree(void* allocator, void* ptr);
void hkbContext_dtor(hkbContext* context);


// src: PC_PDB_2019 0x14161c520
void BShkbAnimationGraph::BeforeWholePhysicsUpdate(void* apWorkingMemory)
{
    bhkWorld* physicsWorld = pPhysicsWorld;
    if (!physicsWorld)
        return;

    hkbGeneratorOutput* output = pOutput;
    if (!output || !IsOutputValid(output))
        return;

    hkbGeneratorOutput temp;
    BShkbAutoScrapTracks tracks;
    hkbContext context;

    hkbContext_ctor_hkbCharacter(&context, &CharacterInstance, physicsWorld->spBehaviorInterface, 0);
    BShkbAutoScrapTracks_ctor(&tracks, &CharacterInstance, sphkbBehaviorGraph, apWorkingMemory);

    hkbGeneratorOutput* lastOutput = pLastOutput;
    void* scratchPtr = tracks.pScrapTracks;
    temp.m_tracks = (Object *)(scratchPtr);
    temp.m_deleteTracks = 0;

    hkbGeneratorOutput* selected = output;
    if (lastOutput && pOutput && IsOutputValid(lastOutput) && IsOutputValid(pOutput)) {
        BShkbAnimationGraph_BlendPoses(this, fCurrentOutputWeight, temp, 0xffff);
        selected = &temp;
    }

    hkbRagdollDriver_driveToPose(CharacterInstance_m_ragdollDriver, bhkWorld_fPhysicsUpdateTimeS, context, *selected);

    if (temp.m_deleteTracks) {
        void* held = temp.m_tracks;
        void* allocator = ((ThreadStorage*)TlsGetValue(hkMemoryRouter_s_memoryRouter))->allocator;
        hkMemoryRouter_easyFree(allocator, held);
    }

    if (!tracks.bBorrowedMemory) {
        if ((*&MemoryManager_Instance_uiinitFence) != 2)
            MemoryManager_UpdateInitState((void*)(&MemoryManager_Instance_cbuffer), (void*)(&MemoryManager_Instance_uiinitFence));
        Heap* heap =MemoryManager_GetThreadScrapHeap(reinterpret_cast<uint64_t*>(&MemoryManager_Instance_cbuffer));
        ScrapHeap_Deallocate(heap, scratchPtr);
    }

    hkbContext_dtor(&context);
}
}   // namespace ns_BShkbAnimationGraph_BeforeWholePhysicsUpdate

// @f4 0x14161ca20  bsanimation/BShkbAnimationGraph.cpp:3580
namespace ns_BShkbAnimationGraph_PerformDeferredMove {
struct BShkbAnimationGraph;
struct hkbRagdollDriver;

struct BShkbAnimationGraph
{
	char pad00[0x208];
	hkbRagdollDriver* CharacterInstance_m_ragdollDriver;
    void PerformDeferredMove();
};

struct hkbRagdollDriver
{
	char pad00[0x1e];
	unsigned char m_wroteTransformToCharacter;
};

void BShkbAnimationGraph_MoveCharacter();

void BShkbAnimationGraph::PerformDeferredMove()
{
	BShkbAnimationGraph_MoveCharacter();
	hkbRagdollDriver* p2082 = CharacterInstance_m_ragdollDriver;
	CharacterInstance_m_ragdollDriver->m_wroteTransformToCharacter = 0;
}
}   // namespace ns_BShkbAnimationGraph_PerformDeferredMove

// @f4 0x14161ccd0  bsanimation/BShkbAnimationGraph.cpp:934
namespace ns_BShkbAnimationGraph_PostGenerate {
uint64_t BShkbAnimationGraph_InterpPose(uint64_t, uint32_t, uint32_t);
class BSIRagdollDriver {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual uint64_t IsPhysicsDrivenImpl() = 0;
};
uint64_t BShkbUtils_SyncSceneGraphs(uint64_t, uint64_t, uint32_t, uint64_t);
uint64_t BShkbAnimationGraph_SyncNonTransControllers(uint64_t, uint64_t);

uint64_t BShkbAnimationGraph_PostGenerate(uint64_t self, uint64_t apResults)
{
    if (!(apResults == 0)) {
        const uint64_t value141 = *reinterpret_cast<const uint64_t*>(self + 0x390);
        const uint64_t value211 = *reinterpret_cast<const uint64_t*>(value141);
        *reinterpret_cast<uint32_t*>(value211 + 0x38) = 0x3f800000;
        const uint64_t value311 = *reinterpret_cast<const uint64_t*>(self + 0x390);
        BShkbAnimationGraph_SyncNonTransControllers(self, value311);
    }
    const uint16_t value431 = *reinterpret_cast<const uint16_t*>(self + 0x3c0);
    BShkbAnimationGraph_InterpPose(self, static_cast<uint32_t>(value431), 0);
    const uint64_t callResult671 = reinterpret_cast<BSIRagdollDriver*>(self)->IsPhysicsDrivenImpl();
    if (static_cast<uint8_t>(callResult671) != 0) {
        return callResult671;
    } else {
        const uint16_t value771 = *reinterpret_cast<const uint16_t*>(self + 0x3c0);
        if (static_cast<uint16_t>(static_cast<uint32_t>(value771)) == 0) {
            return callResult671;
        } else {
            const uint64_t value891 = *reinterpret_cast<const uint64_t*>(self + 0x1f8);
            const uint64_t value1071 = *reinterpret_cast<const uint64_t*>(value891);
            const int16_t value1171 = *reinterpret_cast<const int16_t*>(value1071 + 0x34);
            return BShkbUtils_SyncSceneGraphs((static_cast<uint64_t>(static_cast<int64_t>(value1171)) + value1071), self + 0x2a0, static_cast<uint32_t>(static_cast<uint16_t>(static_cast<uint32_t>(value771))), self + 0x360);
        }
    }
}
}   // namespace ns_BShkbAnimationGraph_PostGenerate

// @f4 0x14161d2d0  bsanimation/BShkbAnimationGraph.cpp:656
namespace ns_BShkbAnimationGraph_KillNonTransControllers {
template <class T>
class LocalBSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t i) { return ((T*)data)[i]; }
    uint32_t QSize() const { return size; }
    void Clear() { if (data) { Deallocate(); size = 0; } }
};

class BShkbAnimationGraph
{
public:
    void KillNonTransControllers();

    char pad000[0x2b8];
    LocalBSTArray<BShkNonTransformController*> NonTransControllerA;  // 0x2b8
};

// src: PC_PDB_2019 0x14161d2d0
void BShkbAnimationGraph::KillNonTransControllers()
{
    for (uint32_t i = 0; i < NonTransControllerA.QSize(); ++i)
    {
        BShkNonTransformController* controller = NonTransControllerA[i];
        if (controller)
            delete controller;
    }
    NonTransControllerA.Clear();
}
}   // namespace ns_BShkbAnimationGraph_KillNonTransControllers

// @f4 0x14161d350  bsanimation/BShkbAnimationGraph.cpp:1592
namespace ns_BShkbAnimationGraph_OutputToGamebryo {
extern void BShkbUtils_SyncSceneGraphs(uint64_t, uint64_t, uint64_t, uint64_t);

short BShkbAnimationGraph_OutputToGamebryo(int64_t self, uint16_t auiNumBones)
{
  if (auiNumBones != 0) {
    BShkbUtils_SyncSceneGraphs((uint64_t)((int64_t)*(short *)(**(int64_t * *)&((fields::BShkbAnimationGraph *)self)->CharacterInstance_m_generatorOutput + 0x34) +
                  **(int64_t * *)&((fields::BShkbAnimationGraph *)self)->CharacterInstance_m_generatorOutput), (uint64_t)(self + 0x2a0), (uint64_t)(auiNumBones), (uint64_t)(self + 0x360));
  }
  return auiNumBones;
}
}   // namespace ns_BShkbAnimationGraph_OutputToGamebryo

// @f4 0x14161d3a0  bsanimation/BShkbAnimationGraph.cpp:3359
namespace ns_BShkbAnimationGraph_SyncNonTransControllers {

struct NonTransformControllerVTable {
    void* pad00[2];
    void (*Sync)(void* controller, hkbGeneratorOutput& arOutput);
};

struct NonTransformController {
    NonTransformControllerVTable* vtable;
};

struct BShkbAnimationGraph {
    uint8_t pad00[0x2b8];
    BSTArrayHeapAllocator NonTransControllerA_allocator;
    BSTArrayBase NonTransControllerA_base;
    uint8_t pad2c8[0xf6];
    bool bDirtyNonTransTargets;
    uint8_t pad3c3[0x1ad];

    void SyncNonTransControllers(hkbGeneratorOutput& arOutput);
};

void BShkbAnimationGraph_RescanNonTransTargets(BShkbAnimationGraph* graph);

// src: PC_PDB_2019 0x14161d3a0
void BShkbAnimationGraph::SyncNonTransControllers(hkbGeneratorOutput& arOutput)
{
    if (bDirtyNonTransTargets)
        BShkbAnimationGraph_RescanNonTransTargets(this);

    NonTransformController** begin = NonTransControllerA_base.size == 0 ? nullptr : static_cast<NonTransformController**>(NonTransControllerA_allocator.data);
    NonTransformController** end = NonTransControllerA_base.size == 0 ? nullptr : static_cast<NonTransformController**>(NonTransControllerA_allocator.data) + NonTransControllerA_base.size;
    for (NonTransformController** it = begin; it != end; ++it) {
        NonTransformController* controller = *it;
        if (controller)
            controller->vtable->Sync(controller, arOutput);
    }
}
}   // namespace ns_BShkbAnimationGraph_SyncNonTransControllers

// @f4 0x14161d430  bsanimation/BShkbAnimationGraph.cpp:3435
namespace ns_BShkbAnimationGraph_RescanNonTransTargets {
uint64_t BSTArray_ForEach_BShkNonTransformController(int64_t *a1, int64_t *a2);
int64_t * NonTransControllerTargetFinder_ctor(int64_t *a1, int64_t *a2, int64_t a3);

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void BShkbAnimationGraph_RescanNonTransTargets(int64_t self)
{
    int64_t characterInstance_m_setup_m_pntr = *(int64_t *)&((fields::BShkbAnimationGraph *)self)->CharacterInstance_m_setup_m_pntr;
    int64_t l3 = *(int64_t *)(characterInstance_m_setup_m_pntr + 0x20);
    if (l3 != 0) {
        HkAddReference((void *)l3);
    }
    int64_t *pl4 = *(int64_t **)(characterInstance_m_setup_m_pntr + 0x20);
    if (pl4 != (int64_t *)0x0) {
        uint64_t u5 = *(uint64_t *)&((fields::BShkbAnimationGraph *)self)->spSkeletonRoot_m_pObject;
        HkAddReference(pl4);
        int64_t *h8 = pl4;
        int64_t *tfinder[4];
        NonTransControllerTargetFinder_ctor((int64_t *)tfinder, (int64_t *)&h8, u5);
        BSTArray_ForEach_BShkNonTransformController((int64_t *)(self + 0x2b8), (int64_t *)tfinder);
        *(uint8_t *)&((fields::BShkbAnimationGraph *)self)->bDirtyNonTransTargets = 0;
        if (tfinder[0] != (int64_t *)0x0) {
            HkReferencedObject* o = (HkReferencedObject*)tfinder[0];
            if (((o->m8 >> 16) & 0xffff) != 0)
            {
                long* word = (long*)&o->m8;
                long oldVal, newVal;
                do
                {
                    oldVal = *word;
                    newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
                } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
                if ((newVal & 0xffff) == 0)
                {
                    ((HkReferencedObject*)tfinder[0])->vf3();
                }
            }
        }
        HkRemoveReference(pl4);
    }
}
}   // namespace ns_BShkbAnimationGraph_RescanNonTransTargets

// @f4 0x14161d570  bsanimation/BShkbAnimationGraph.cpp:3279
#pragma push_macro("NIPOINT3COPY_SPECIAL_MEMBERS")
namespace ns_BShkbAnimationGraph_GetBoneLOD {
#define NIPOINT3COPY_SPECIAL_MEMBERS

extern const float fBoneLODDistanceScaleS_uValue_str;

class NiTransform {
public:
    float rotate[12];
    NiPoint3 translate;
    float scale;
};
class BSFlattenedBoneRef {
public:
    NiAVObject* object;
    const NiTransform& GetWorldTransform() const;
};
struct BSBoneLODSetting {
    float distanceSquared;
    unsigned short bones;
    bool footIK;
};
class NiAVObject {
public:
    char objectData[0x6c];
    float localScale;
    char worldRotation[0x30];
    NiPoint3 worldPosition;
    float worldScale;
    NiPoint3 boundCenter;
    float boundRadius;
};
struct hkaSkeleton {
    char skeletonData[0x30];
    unsigned m_bones_m_size;
};
struct hkbCharacterSetup {
    char setupData[0x20];
    hkaSkeleton* m_animationSkeleton;
};
template <class T>
struct BoneArray : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](unsigned int i) const { return static_cast<T*>(data)[i]; }
};
class BShkbAnimationGraph {
    char characterData[0x240];
    hkbCharacterSetup* setup;
    char remainingCharacterData[0x58];
    BoneArray<BSFlattenedBoneRef> BoneMappingA;
    BoneArray<void*> NonTransControllerA;
    BoneArray<BSBoneLODSetting> BoneLODA;
    char eventAndProjectData[0xa0];
    NiAVObject* spSkeletonRoot;
public:
    unsigned short GetBoneLOD(const NiPoint3* apOptionalEyePosition, bool abVisible, bool& abFootIKEnabled, unsigned short ausMinBones);
};

// src: PC_PDB_2019 0x14161d570
unsigned short BShkbAnimationGraph::GetBoneLOD(const NiPoint3* apOptionalEyePosition, bool abVisible, bool& abFootIKEnabled, unsigned short ausMinBones) {
    unsigned totalMapped = BoneMappingA.size;
    unsigned totalAvailable = setup->m_animationSkeleton->m_bones_m_size;
    abFootIKEnabled = false;
    unsigned short mapped = static_cast<unsigned short>(totalMapped);
    unsigned short available = static_cast<unsigned short>(totalAvailable);
    unsigned short minimum = ausMinBones < mapped ? ausMinBones : mapped;
    unsigned short count = minimum;
    NiAVObject* root = spSkeletonRoot;
    if (root && abVisible) {
        count = available < mapped ? available : mapped;
        abFootIKEnabled = true;
        if (apOptionalEyePosition) {
            float invScale = fBoneLODDistanceScaleS_uValue_str / spSkeletonRoot->localScale;
            float invScaleSquared = invScale * invScale;
            NiPoint3 delta;
            delta.x = spSkeletonRoot->worldPosition.x - apOptionalEyePosition->x;
            delta.y = spSkeletonRoot->worldPosition.y - apOptionalEyePosition->y;
            delta.z = spSkeletonRoot->worldPosition.z - apOptionalEyePosition->z;
            float distance = invScaleSquared * (delta.y * delta.y + delta.x * delta.x);
            for (unsigned i = 0; i < BoneLODA.size; ++i) {
                const BSBoneLODSetting& setting = BoneLODA[i];
                if (!(distance > setting.distanceSquared)) break;
                count = setting.bones > minimum ? setting.bones : minimum;
                abFootIKEnabled = setting.footIK;
            }
        }
    } else if (!count && root && BoneMappingA.size > 0 && BoneMappingA[0].object) {
        NiPoint3 delta = BoneMappingA[0].GetWorldTransform().translate;
        delta.x -= root->boundCenter.x;
        delta.y -= root->boundCenter.y;
        delta.z -= root->boundCenter.z;
        if (delta.y * delta.y + delta.x * delta.x + delta.z * delta.z > root->boundRadius * root->boundRadius) count = 1;
    }
    return count;
}
}   // namespace ns_BShkbAnimationGraph_GetBoneLOD
#pragma pop_macro("NIPOINT3COPY_SPECIAL_MEMBERS")

// @f4 0x14161e410  bsanimation/BShkbAnimationGraph.cpp:1418
namespace ns_BShkbAnimationGraph_BlendPoses {
class hkaSkeleton;
class hkbGeneratorOutput { public: char* m_tracks; bool m_deleteTracks;
    int boneCount() const { return *(int*)(m_tracks+4)>2 && !(m_tracks[0x3c]&16) ? *(short*)(m_tracks+0x32) : 0; }
    hkQsTransformf* pose() const { return (hkQsTransformf*)(m_tracks+*(short*)(m_tracks+0x34)); }
};
class hkaSkeletonUtils { public: static void blendPoses(unsigned,const hkQsTransformf* __restrict,const hkQsTransformf*,float,hkQsTransformf*); };
class hkbGeneratorOutputUtils { public: static void blendOutputs(const hkaSkeleton*,const hkbGeneratorOutput&,const hkbGeneratorOutput&,float,hkbGeneratorOutput&); };
void SetNumData(hkbGeneratorOutput&,unsigned,const hkaSkeleton*);
class BShkbAnimationGraph { unsigned short BlendPoses(float,hkbGeneratorOutput&,unsigned short) const;
    const hkaSkeleton* skeleton() const { return *(const hkaSkeleton**)(*(char**)(this+0x240)+0x20); }
    hkbGeneratorOutput& previous() const { return **(hkbGeneratorOutput**)(this+0x398); }
    hkbGeneratorOutput& current() const { return **(hkbGeneratorOutput**)(this+0x390); }
};
// src: PC_PDB_2019 0x14161e410
unsigned short BShkbAnimationGraph::BlendPoses(float afPercent,hkbGeneratorOutput& arBlendedOutput,unsigned short ausNumBones) const {
    int oldCount=previous().boneCount();
    int newCount=current().boneCount();
    unsigned short available=(unsigned short)(newCount<oldCount?newCount:oldCount);
    unsigned short count=ausNumBones<available?ausNumBones:available;
    SetNumData(arBlendedOutput,0,skeleton());
    hkbGeneratorOutputUtils::blendOutputs(skeleton(),previous(),current(),afPercent,arBlendedOutput);
    hkaSkeletonUtils::blendPoses(count,previous().pose(),current().pose(),afPercent,arBlendedOutput.pose());
    SetNumData(arBlendedOutput,count,skeleton());
    *(float*)(arBlendedOutput.m_tracks+0x38)=1.0f;
    float* weights=(float*)(arBlendedOutput.pose()+*(short*)(arBlendedOutput.m_tracks+0x32));
    for(int i=0;i<count+1;++i) weights[i]=1.0f;
    return count;
}
}   // namespace ns_BShkbAnimationGraph_BlendPoses

// @f4 0x14161eb00  bsanimation/BShkbAnimationGraph.cpp:1535
namespace ns_BShkbAnimationGraph_ResetGeneratingInternals {
class hkaSkeleton;
struct hkbCharacterSetup
{
    char pad00[0x20];
    hkaSkeleton* handle;                     // 0x20
};

class hkbGeneratorOutput;
struct BShkbAnimationGraph
{
    char pad00[0x240];
    hkbCharacterSetup* CharacterInstance_m_setup;           // 0x240
    char pad248[0x350 - 0x248];
    float minX;                       // 0x350
    float minY;                       // 0x354
    char pad358[0x390 - 0x358];
    hkbGeneratorOutput* pOutput;                      // 0x390
    hkbGeneratorOutput* pLastOutput;                     // 0x398
    char pad3a0[0x3ac - 0x3a0];
    uint32_t cleared[2];               // 0x3ac

    void BShkbAnimationGraph_ResetGeneratingInternals();
};

void SetNumData(void* object, void* arg, void* handle);

void BShkbAnimationGraph::BShkbAnimationGraph_ResetGeneratingInternals()
{
    cleared[0] = cleared[1] = 0;
    minX = -3.402823466e+38f;
    minY = -3.402823466e+38f;
    if (pOutput)
        SetNumData(pOutput, 0, CharacterInstance_m_setup->handle);
    if (pLastOutput)
        SetNumData(pLastOutput, 0, CharacterInstance_m_setup->handle);
}
}   // namespace ns_BShkbAnimationGraph_ResetGeneratingInternals

// @f4 0x141620eb0  bsanimation/BShkbAnimationGraph.cpp:898
namespace ns_BShkbAnimationGraph_GetProjectNameImpl {
    struct BShkbAnimationGraph { char m_pad[1];
    BShkbAnimationGraph* GetProjectNameImpl();
};
BShkbAnimationGraph* BShkbAnimationGraph::GetProjectNameImpl() { return (BShkbAnimationGraph*)(this + 0x360); }
}   // namespace ns_BShkbAnimationGraph_GetProjectNameImpl

// @f4 0x141621380  bsanimation/BShkbAnimationGraph.cpp:1134
namespace ns_BShkbAnimationGraph_BroadcastQueuedEventsImpl {
// src: PC_PDB_2019 0x141621380

class BSFixedString {
public:
    BSFixedString(const BSFixedString& src) throw();
    ~BSFixedString() throw();
    const char* data;
};

template <class A, class B>
struct BSTTuple {
    A first;
    B second;
};

template <class T>
class BSScrapArray {
public:
    char pad00[8];
    T* m_data;
    char pad10[8];
    unsigned int m_count;
    char pad1c[4];
};

struct BSAnimationGraphEvent {
    void* type;
    BSFixedString name;
    BSFixedString argument;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& event);
    char pad[0x58];
};

class BShkbAnimationGraph {
private:
    void BroadcastQueuedEventsImpl(const BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >& arEvents) throw();
    void* vptr;
    char pad08[0x68 - 8];
    BSTEventSource<BSAnimationGraphEvent> eventSource;
    char padc0[0x380 - 0x68 - 0x58];
    void* type380;
};

void BShkbAnimationGraph::BroadcastQueuedEventsImpl(const BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >& arEvents) throw()
{
    for (unsigned int i = 0; i < arEvents.m_count; ++i) {
        const BSTTuple<BSFixedString, BSFixedString>& tuple = arEvents.m_data[i];
        BSAnimationGraphEvent animEvent = { type380, tuple.first, tuple.second };
        eventSource.Notify(animEvent);
    }
}
}   // namespace ns_BShkbAnimationGraph_BroadcastQueuedEventsImpl

// @f4 0x141621430  bsanimation/BShkbAnimationGraph.cpp:906
namespace ns_BShkbAnimationGraph_GenerateImpl {
// The server's unit declares these two globals.
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton;   // BSBehaviorGraphSwapSingleton* pinstanceS
extern unsigned tls_index;           // _tls_index (etMemContextS comes from Setting.h)

class hkaSkeleton;
enum MEM_CONTEXT
{
    MC_HAVOK_BEHAVIOR = 0x73
};

class AutoMemContext
{
public:
    AutoMemContext(MEM_CONTEXT memContext, bool overridable, const char* apFile, int aiLine)
    {
        Enter(memContext, overridable, apFile, aiLine);
    }
    AutoMemContext() {}

    void Enter(MEM_CONTEXT memContext, bool, const char*, int)
    {
        const MEM_CONTEXT previous = static_cast<MEM_CONTEXT>(etMemContextS); iOldMemContext = previous;
        etMemContextS = memContext;
    }
    void Leave() { etMemContextS = iOldMemContext; }

    MEM_CONTEXT iOldMemContext;
};

class hkbCharacterSetup;
class hkbBehaviorGraph;
class bhkWorld;
class hkbPhysicsInterface;

// hkbCharacter: m_generatorOutput at 0x30, m_setup at 0x78, size 0xD8 (BoneMappingA follows at 0x2A0-0x1C8).
// src: PDB 1.10.155
class hkbCharacter
{
public:
    uint8_t pad00[0x30];
    hkbGeneratorOutput* m_generatorOutput;   // 0x30
    uint8_t pad38[0x78 - 0x38];
    hkbCharacterSetup* m_setup;                            // 0x78  (hkRefPtr<hkbCharacterSetup>::m_pntr)
    uint8_t pad80[0xD8 - 0x80];
};

// hkbCharacterSetup: m_animationSkeleton at 0x20.  src: PDB 1.10.155
class hkbCharacterSetup
{
public:
    uint8_t pad00[0x20];
    hkaSkeleton* m_animationSkeleton;                // 0x20  (hkRefPtr<hkaSkeleton const>::m_pntr)
};

// hkbBehaviorGraph: m_isActive at 0x1AA.  src: PDB 1.10.155
class hkbBehaviorGraph
{
public:
    uint8_t pad000[0x1AA];
    bool m_isActive;                          // 0x1AA
};

// bhkWorld: spBehaviorInterface at 0x30.  src: reasoned
class bhkWorld
{
public:
    uint8_t pad00[0x30];
    hkbPhysicsInterface* spBehaviorInterface; // 0x30
};

// The tracks block hkbGeneratorOutput points at: the pose track's header carries its data offset at 0x34.
// src: reasoned (disassembly)
struct GeneratorOutputTracks
{
    uint8_t pad00[0x34];
    short m_dataOffset;                       // 0x34: signed byte offset of the pose data in this block
};

// BSTTuple: the pair the event queue holds.  src: PC_PDB_2019 (decorated name)
template <class T0, class T1>
struct BSTTuple
{
    T0 first;
    T1 second;
};

// BSScrapArray<T>: a BSTArray on the scrap-heap allocator.  src: PC_PDB_2019 (decorated name)
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
};

// ---------------------------------------------------------------------------------------------------------------
// BShkbAnimationGraph.  The vtable is BSIRagdollDriver's: IsPhysicsDrivenImpl sits at slot 19 (0x98).  Fields at
// their PC_PDB_2019 offsets.
// ---------------------------------------------------------------------------------------------------------------
class BShkbAnimationGraph
{
public:
    virtual ~BShkbAnimationGraph();           // slot 0
    virtual void HasRagdollImpl(); virtual void GetWroteTransformToCharacterImpl(); virtual void AddRagdollToPhysicsWorldImpl(); virtual void RemoveRagdollFromPhysicsWorldImpl();
    virtual void SetPhysicsWorldImpl(); virtual void ResetRagdollImpl(); virtual void InitRagdollImpl(); virtual void UpdateRagdollConstraintsImpl();
    virtual void ChangeMotionOnAttachmentsImpl(); virtual void RemoveAttachmentsFromWorldImpl(); virtual void RestoreOriginalMassInRagdollImpl(); virtual void SetRagdollTargetSyncImpl();
    virtual void EaseInConstraintsImpl(); virtual void SetConstraintsEnabledForUnlockedBonesImpl(); virtual void UpdateRagdollConstraintStateImpl(); virtual void GetRagdollPoseAABBImpl();
    virtual void GetRagdollPhysicsWorldImpl(); virtual void RagdollInstanceCreatedImpl();
    virtual bool IsPhysicsDrivenImpl() const;  // slot 19 -> 0x98

    uint8_t pad008[0x1C8 - 0x08];
    hkbCharacter CharacterInstance;                                  // 0x1C8
    BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator> BoneMappingA; // 0x2A0
    uint8_t pad2B8[0x360 - 0x2B8];
    BSFixedString ProjectName;                                       // 0x360
    uint8_t pad368[0x378 - 0x368];
    hkbBehaviorGraph* sphkbBehaviorGraph;                            // 0x378
    uint8_t pad380[0x3B8 - 0x380];
    bhkWorld* pPhysicsWorld;                                         // 0x3B8
    unsigned short usNumBones;                                       // 0x3C0
    uint8_t pad3C2[0x3C6 - 0x3C2];
    bool bGenerate;                                                  // 0x3C6
    uint8_t pad3C7[0x3CA - 0x3C7];
    bool bQueuedRelinkGlobalTransitions;                              // 0x3CA

    void GenerateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* apEventQueue);
};

// ---------------------------------------------------------------------------------------------------------------
// Callees (real names from the pack's callee_names).
// ---------------------------------------------------------------------------------------------------------------
void BShkbAnimationGraph_GenerateHavokBones();   // BShkbAnimationGraph::GenerateHavokBones
void BShkbAnimationGraph_InterpPose(BShkbAnimationGraph* apThis, unsigned short ausNumBones, void* apDeferredMove);   // BShkbAnimationGraph::InterpPose
void BShkbAnimationGraph_UseContextEventQueue(BShkbAnimationGraph* apThis, hkbContext* apContext, BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* apEventQueue);   // BShkbAnimationGraph::UseContextEventQueue
void BSBehaviorGraphSwapSingleton_PerformQueuedGlobalTransitionRelink(void* apSingleton, BShkbAnimationGraph* apThis);   // BSBehaviorGraphSwapSingleton::PerformQueuedGlobalTransitionRelink
void BShkbUtils_SyncSceneGraphs(const hkQsTransformf* apPose, BSTArray<BSFlattenedBoneRef, BSTArrayHeapAllocator>* arBoneMappingA, int aiNumBones, const BSFixedString* arProjectName);   // BShkbUtils::SyncSceneGraphs
void hkbContext_ctor_hkbCharacter(hkbContext* apContext, hkbCharacter* apCharacter, hkbPhysicsInterface* apPhysics, void* apAttachments);   // hkbContext::hkbContext
void hkbContext_dtor(hkbContext* apContext);   // hkbContext::~hkbContext

// src: PC_PDB_2019 0x141621430
void BShkbAnimationGraph::GenerateImpl(BSScrapArray<BSTTuple<BSFixedString, BSFixedString> >* apEventQueue)
{
    AutoMemContext memContext;
    memContext.Enter(MC_HAVOK_BEHAVIOR, false, __FILE__, __LINE__);
    float fLocal = 1.0f;
    (void)fLocal;

    hkbCharacterSetup* pSetup = CharacterInstance.m_setup;
    if (pSetup && pSetup->m_animationSkeleton)
    {
        hkbBehaviorGraph* pGraph = sphkbBehaviorGraph;
        if (pGraph && pGraph->m_isActive)
        {
            if (bGenerate)
            {
                BShkbAnimationGraph_GenerateHavokBones();
            }
            else
            {
                BShkbAnimationGraph_InterpPose(this, usNumBones, 0);
                if (!IsPhysicsDrivenImpl() && usNumBones != 0)
                {
                    GeneratorOutputTracks* pTracks = reinterpret_cast<GeneratorOutputTracks*>(CharacterInstance.m_generatorOutput->m_tracks);
                    const hkQsTransformf* pPose = reinterpret_cast<const hkQsTransformf*>(reinterpret_cast<const char*>(pTracks) + pTracks->m_dataOffset);
                    BShkbUtils_SyncSceneGraphs(pPose, &BoneMappingA, usNumBones, &ProjectName);
                }
            }

            hkbPhysicsInterface* pPhysics = pPhysicsWorld ? pPhysicsWorld->spBehaviorInterface : 0;
            // The context lives in a raw block: its real constructor and destructor are the FUN_ calls, so the
            // compiler emits no hkRefPtr member code of its own.  src: reasoned
            __declspec(align(16)) char context[0x60];
            hkbContext* pContext = reinterpret_cast<hkbContext*>(context);
            hkbContext_ctor_hkbCharacter(pContext, &CharacterInstance, pPhysics, 0);
            BShkbAnimationGraph_UseContextEventQueue(this, pContext, apEventQueue);
            if (bQueuedRelinkGlobalTransitions)
            {
                BSBehaviorGraphSwapSingleton_PerformQueuedGlobalTransitionRelink(reinterpret_cast<void*>(BSTSingletonSDMBase_pinstanceS_BSBehaviorGraphSwapSingleton), this);
                bQueuedRelinkGlobalTransitions = false;
            }
            hkbContext_dtor(pContext);
        }
    }

    memContext.Leave();
}
}   // namespace ns_BShkbAnimationGraph_GenerateImpl

// @f4 0x1416215a0  bsanimation/BShkbAnimationGraph.cpp:1636
namespace ns_BShkbAnimationGraph_ReceiveChannelsImpl {
namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};

class hkbBehaviorGraph
{
public:
    unsigned char pad00[0x110];
    hkbVariableValueSet* m_variableValueSet; // +0x110
    unsigned char pad118[0x92];
    bool m_isActive; // +0x1aa
};

namespace BShkbHkxDB {
struct VariableEntry
{
    BSStringPool::Entry* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;

    bool GetVariableIndex(const BSFixedString& arName, int& arIndex) const
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arName.pData), 0);
        VariableEntry* found = 0;
        if (entries)
        {
            VariableEntry* it = entries + (hash & (capacity - 1));
            if (it && it->next)
            {
                do
                {
                    if (it->name == arName.pData) { found = it; break; }
                    it = it->next;
                } while (it && it != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
        {
            arIndex = found->index;
        }
        return ok;
    }
};
}

class BSAnimationGraphChannel
{
public:
    unsigned char pad00[0x10];
    BSFixedString kName; // +0x10
    int iValue;          // +0x18
};


template<class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int idx) const { return static_cast<const T*>(this->data)[idx]; }
};

class BShkbAnimationGraph
{
public:
    void ReceiveChannelsImpl(const BSTArray<NiPointer<BSAnimationGraphChannel> >& arChannels);

private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x1416215a0
void BShkbAnimationGraph::ReceiveChannelsImpl(const BSTArray<NiPointer<BSAnimationGraphChannel> >& arChannelA)
{
    hkbBehaviorGraph* pGraph = sphkbBehaviorGraph.val();
    if (!pGraph || !pGraph->m_isActive || !pGraph->m_variableValueSet)
        return;

    for (unsigned int i = 0; i < arChannelA.size; ++i)
    {
        int iIndex;
        unsigned int uiIdx = i;
        if (pProjectDBData->GetVariableIndex(arChannelA[uiIdx]->kName, iIndex))
        {
            sphkbBehaviorGraph.val()->m_variableValueSet->words[iIndex] = arChannelA[uiIdx]->iValue;
        }
    }
}
}   // namespace ns_BShkbAnimationGraph_ReceiveChannelsImpl

// @f4 0x1416218d0  bsanimation/BShkbAnimationGraph.cpp:1676
namespace ns_BShkbAnimationGraph_ClearCachedEventImpl {
// BShkbAnimationGraph::ClearCachedEventImpl (0x1416218d0): drops a queued behaviour event by name; true if one was
// queued.

extern __declspec(thread) unsigned int etMemContextS;   // the thread's memory context id

// Files the allocations of a scope under one memory context.
struct MemoryContextScope
{
    MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }

    unsigned int uiPrevious;
};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <>
struct BSTScatterTableDefaultHashPolicy<BSFixedString>
{
    unsigned int operator()(const BSFixedString& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pData, 0);
        return uiHash;
    }
};

inline bool operator==(const BSFixedString& arLhs, const BSFixedString& arRhs) { return arLhs.pData == arRhs.pData; }

template <>
struct BSTScatterTableDefaultHashPolicy<unsigned int>
{
    unsigned int operator()(const unsigned int& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    __forceinline bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    entry_type* FindIn(entry_type* apEntries, unsigned int uiHash, const key_type& kKey) const
    {
        entry_type* pFound = 0;
        if (apEntries)
        {
            entry_type* pEntry = &apEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

public:
    template <class V>
    __forceinline bool GetValueData(const key_type& kKey, unsigned __int64 aulData, V& rValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        return GetValueImpl(kKey, uiHash, rValue);
    }

protected:

    template <class V>
    __forceinline bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindIn(pEntries, uiHash, kKey);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    // Copies out the key's value; false when the key is not there.
    template <class V>
    bool GetAt(const entry_type* apEntries, unsigned int auiHash, const key_type& akKey, V& arValue) const;

    template <class V>
    __forceinline bool GetAt(const key_type& akKey, V& arValue) const
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        return GetAt(this->pEntries, uiHash, akKey, arValue);
    }

    // Removes whatever entry the key has.
    struct AlwaysMatchFunctor
    {
    };

    __forceinline void Remove(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchFunctor kFunctor;
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    // Hands the removed value to the caller.
    struct AlwaysMatchExtractValueFunctor
    {
        explicit AlwaysMatchExtractValueFunctor(value_type* apValue) : pValue(apValue) {}

        value_type* pValue;
    };

    template <class F>
    bool ConditionalRemoveAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, F& arFunctor);

    __forceinline void RemoveAtData(const key_type& akKey, unsigned __int64 aulData, value_type& arValue)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aulData, 0);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void RemoveAtHash(const key_type& akKey, unsigned int auiHash, value_type& arValue)
    {
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, auiHash, akKey, kFunctor);
    }

    __forceinline value_type RemoveAndGet(const key_type& akKey)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        value_type kValue;
        AlwaysMatchExtractValueFunctor kFunctor(&kValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
        return kValue;
    }

    __forceinline void RemoveAt(const key_type& akKey, value_type& arValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        AlwaysMatchExtractValueFunctor kFunctor(&arValue);
        ConditionalRemoveAt(this->pEntries, uiHash, akKey, kFunctor);
    }

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};

// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
public:
    bool BSTHashMapBase_Remove_WaitingOnQuestStageScripts(const Key& akKey);     // BSTHashMapBase<...>::Remove
};

struct BSTSmartPointerIntrusiveRefCount
{
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    ~BSTSmartPointer()
    {
        if (pPtr && !pPtr->DecRef())
            delete pPtr;
    }
    BSTSmartPointer& operator=(const BSTSmartPointer& arRhs)
    {
        if (pPtr == arRhs.pPtr)
            return *this;
        T* pNew = arRhs.pPtr;
        if (pNew)
            pNew->IncRef();
        T* pOld = pPtr;
        pPtr = pNew;
        if (pOld && !pOld->DecRef())
            delete pOld;
        return *this;
    }
    operator T*() const { return pPtr; }
    T* operator->() const { return pPtr; }

    T* pPtr;
};

template <class T>
struct BSTScatterTableDefaultHashPolicy<BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> >
{
    unsigned int operator()(const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount>& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)akKey.pPtr, 0);
        return uiHash;
    }
};

class hkbNode;

class hkbEvent
{
public:
    hkbEvent() {}
    hkbEvent(const hkbEvent& arEvent) : m_id(arEvent.m_id), m_payload(arEvent.m_payload), m_sender(arEvent.m_sender) {}

    int m_id;                       // 00
    hkbEventPayload* m_payload;     // 08
    hkbNode* m_sender;              // 10
};

template <class T>
class hkQueue
{
public:
    int getSize() const { return m_elementsInUse; }
    void dequeue(T& data)
    {
        data = m_data[m_head];
        if (++m_head == m_capacity)
            m_head = 0;
        m_elementsInUse--;
    }
    void enqueue(const T& element);

    T* m_data;              // 00
    int m_capacity;         // 08
    int m_head;             // 0c
    int m_tail;             // 10
    int m_elementsInUse;    // 14
};

class hkbBehaviorGraph
{
public:
    char cPad000[0x1aa];
    bool m_isActive;        // 1aa
};

class hkbCharacter
{
public:
    char cPad00[0xb8];
    hkQueue<hkbEvent>* m_eventQueue;    // b8
};

namespace BShkbHkxDB
{
    struct ProjectDBData
    {
        char cPad000[0xa8];
        BSTHashMap<BSFixedString, int> kEventNameToID;     // a8 (table at b0)
        char cPad0d8[0x78];
        void* pCharacterData;                               // 150
    };
}

class BShkbAnimationGraph
{
public:
    bool ClearCachedEventImpl(const BSFixedString& arEvent);

    char cPad000[0x1c8];
    hkbCharacter CharacterInstance;                 // 1c8
    char cPad288[0xe8];
    BShkbHkxDB::ProjectDBData* pProjectDBData;      // 370
    hkbBehaviorGraph* sphkbBehaviorGraph;           // 378
};

// src: PC_PDB_2019 0x1416218d0
bool BShkbAnimationGraph::ClearCachedEventImpl(const BSFixedString& arEvent)
{
    bool bCleared = false;
    if (sphkbBehaviorGraph && sphkbBehaviorGraph->m_isActive)
    {
        BShkbHkxDB::ProjectDBData* pData = pProjectDBData;
        int iEventID;
        if (pData->pCharacterData && pData->kEventNameToID.GetValue(arEvent, iEventID))
        {
            hkQueue<hkbEvent>* pQueue = CharacterInstance.m_eventQueue;
            if (pQueue)
            {
                unsigned int uiCount = pQueue->getSize();
                for (unsigned int i = 0; i < uiCount; ++i)
                {
                    hkbEvent kEvent;
                    pQueue->dequeue(kEvent);
                    if (kEvent.m_id != iEventID)
                        pQueue->enqueue(hkbEvent(kEvent));
                    else
                        bCleared = true;
                }
            }
        }
    }
    return bCleared;
}
}   // namespace ns_BShkbAnimationGraph_ClearCachedEventImpl

// @f4 0x141621a50  bsanimation/BShkbAnimationGraph.cpp:1726
namespace ns_BShkbAnimationGraph_PublishChannelsImpl {
// src: PC_PDB_2019 0x141621a50
// BShkbAnimationGraph::PublishChannelsImpl releases the fixed-string arena and
// publishes the character's channels through the scatter table.

extern "C" void BSFixedString_dtor(void* pItem);
extern "C" void BSTScatterTableBase_ForEachImpl_BShkbAnimationGraphInternal(void* pTable, void* pFunctor);

class ScrapHeap;
struct BSTObjectArenaScrapAlloc {
    ScrapHeap* allocatorData;
};

template <class T, class Alloc, int N>
class BSTObjectArena {
public:
    struct Page {
        char data[N * 8];
        Page* next;
    };

    Alloc scrapAlloc;
    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    uint32_t Size;
};

typedef BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> ChannelArena;
typedef ChannelArena::Page ArenaPage;

struct PublishChannelsFunctor {
    ChannelArena* arena;
};

class BShkbAnimationGraph {
public:
    char pad[0x370];
    void* pProjectDBData;

private:
    void PublishChannelsImpl(BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32>& arChannelsA);
};

void BShkbAnimationGraph::PublishChannelsImpl(ChannelArena& arChannelsA)
{
    while (arChannelsA.Size != 0) {
        BSFixedString_dtor(arChannelsA.pCurrHeadPos);
        ArenaPage* page = arChannelsA.pHead;
        arChannelsA.pCurrHeadPos = arChannelsA.pCurrHeadPos + 8;
        if (arChannelsA.pCurrHeadPos >= reinterpret_cast<char*>(&arChannelsA.pHead->next)) {
            ArenaPage* next = page->next;
            if (page == arChannelsA.pCurr) {
                arChannelsA.pCurrAddPos = 0;
                arChannelsA.pCurrHeadPos = 0;
                arChannelsA.ppTail = &arChannelsA.pHead;
                arChannelsA.pCurr = 0;
            } else {
                arChannelsA.pCurrHeadPos = reinterpret_cast<char*>(next);
            }
            ArenaPage* available = arChannelsA.pAvail;
            page->next = available;
            ArenaPage* oldHead = arChannelsA.pHead;
            arChannelsA.pHead = next;
            arChannelsA.pAvail = oldHead;
        }
        --arChannelsA.Size;
    }

    ArenaPage** tail = &arChannelsA.pHead;
    if (arChannelsA.pHead != 0) {
        ArenaPage* next;
        do {
            ArenaPage* page = arChannelsA.pHead;
            ArenaPage* released = *tail;
            next = page->next;
            if (page == arChannelsA.pCurr) {
                arChannelsA.pCurrAddPos = 0;
                arChannelsA.pCurrHeadPos = 0;
                arChannelsA.ppTail = tail;
                arChannelsA.pCurr = 0;
            } else {
                arChannelsA.pCurrHeadPos = reinterpret_cast<char*>(next);
            }
            ArenaPage* available = arChannelsA.pAvail;
            released->next = available;
            ArenaPage* oldHead = *tail;
            *tail = next;
            arChannelsA.pAvail = oldHead;
        } while (next != 0);
    }
    arChannelsA.pCurr = 0;
    arChannelsA.pCurrAddPos = 0;
    arChannelsA.pCurrHeadPos = 0;
    arChannelsA.ppTail = tail;

    if (pProjectDBData != 0) {
        PublishChannelsFunctor functor;
        functor.arena = &arChannelsA;
        BSTScatterTableBase_ForEachImpl_BShkbAnimationGraphInternal(reinterpret_cast<char*>(pProjectDBData) + 0x80, &functor);
    }
}
}   // namespace ns_BShkbAnimationGraph_PublishChannelsImpl

// @f4 0x141622180  bsanimation/BShkbAnimationGraph.cpp:2224
struct BShkbAnimationGraph {
    char m_pad_0x0[0x388];
    NiAVObject* spSkeletonRoot;
    NiAVObject* GetTargetImpl();
};

NiAVObject* BShkbAnimationGraph::GetTargetImpl() { return spSkeletonRoot; }

// @f4 0x141622190  bsanimation/BShkbAnimationGraph.cpp:3787
#pragma push_macro("hkSse_floatHalf")
#pragma push_macro("hkSse_floatThree")
namespace ns_BShkbAnimationGraph_SyncFromTargetImpl {
#define hkSse_floatThree hkMath_hkSse_floatThree
#define hkSse_floatHalf hkMath_hkSse_floatHalf



class NiQuaternion {
public:
    float m_fW, m_fX, m_fY, m_fZ;
    void FromRotation(const NiMatrix3 &rot);
};

class NiAVObject {
public:
    char header[0x30];
    NiTransform m_kLocal;
    char rest[0x148 - 0x70];
    struct BoneEntry *m_pBones;
};

struct BoneEntry {
    NiTransform m_kLocal;
    char pad[0x88 - sizeof(NiTransform)];
    NiAVObject *m_pObject;
    char tail[0xa0 - 0x90];
};

extern const NiTransform NiTransform_IDENTITY;

struct BSFlattenedBoneRef {
    NiAVObject *pObject;
    int iIndex;
    inline const NiTransform *GetLocalTransform() const {
        const NiTransform *result = &NiTransform_IDENTITY;
        if (pObject) {
            if (iIndex >= 0) {
                BoneEntry &entry = pObject->m_pBones[iIndex];
                result = &entry.m_kLocal;
                if (entry.m_pObject)
                    result = &entry.m_pObject->m_kLocal;
            } else {
                result = &pObject->m_kLocal;
            }
        }
        return result;
    }
};

struct hkbGeneratorOutput {
    struct Tracks {
        char masterHeader[0x10];
        struct {
            short capacity, numData, dataOffset, elementSizeBytes;
            float onFraction;
            char flags, type;
            char pad[2];
        } trackHeaders[3];
    } *m_tracks;
    hkQsTransformf *accessPoseLocal() {
        return reinterpret_cast<hkQsTransformf *>(reinterpret_cast<char *>(m_tracks) + m_tracks->trackHeaders[2].dataOffset);
    }
};

struct hkbCharacter {
    char header[0x30];
    hkbGeneratorOutput *m_generatorOutput;
    char rest[0xd8 - 0x38];
};

extern void NiQuaternion_FromRotation(NiQuaternion *self, const NiMatrix3 &rot);

class BShkbAnimationGraph {
public:
    char header[0x1c8];
    hkbCharacter CharacterInstance;
    BSTArrayHeapAllocator BoneMappingAlloc;
    BSTArrayBase BoneMappingBase;
    void SyncFromTargetImpl();
    const BSFlattenedBoneRef &BoneRef(unsigned i) const { return static_cast<const BSFlattenedBoneRef *>(BoneMappingAlloc.data)[i]; }
};

// src: PC_PDB_2019 0x141622190
void BShkbAnimationGraph::SyncFromTargetImpl() {
    hkQsTransformf *pose = CharacterInstance.m_generatorOutput->accessPoseLocal();
    for (unsigned i = 0; i < BoneMappingBase.size; ++i) {
        if (!BoneRef(i).pObject)
            continue;
        const NiTransform *local = BoneRef(i).GetLocalTransform();
        NiQuaternion niquat;
        NiQuaternion_FromRotation(&niquat, local->m_Rotate);
        hkVector4f pos;
        pos(3) = 0.0f;
        hkQuaternionf &rot = pose[i].m_rotation;
        rot.m_vec(0) = niquat.m_fX;
        rot.m_vec(1) = niquat.m_fY;
        rot.m_vec(2) = niquat.m_fZ;
        rot.m_vec(3) = niquat.m_fW;
        rot.normalize<HK_ACC_23_BIT, HK_SQRT_IGNORE>();
        pos(0) = local->m_Translate.x;
        pos(1) = local->m_Translate.y;
        pos(2) = local->m_Translate.z;
        pose[i].m_translation = pos;
    }
}
}   // namespace ns_BShkbAnimationGraph_SyncFromTargetImpl
#pragma pop_macro("hkSse_floatHalf")
#pragma pop_macro("hkSse_floatThree")

// @f4 0x141622310  bsanimation/BShkbAnimationGraph.cpp:2232
namespace ns_BShkbAnimationGraph_GetStateImpl {
struct BSFixedString
{
    const char* data;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed) throw();
void BSFixedString_operator_assign(BSFixedString* self, const BSFixedString* other) throw();     // BSFixedString::operator=

extern BSFixedString StateIDVariableNameSC;

struct Entry
{
    const char* key;
    int value;
    Entry* next;
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;          // 0x04
    uint32_t free;              // 0x08
    uint32_t pad0c;
    Entry* sentinel;  // 0x10
    uint64_t pad18;
    Entry* entries;   // 0x20

    Entry* Find(const BSFixedString& key) throw()
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key.data, 0);
        Entry* found = 0;
        if (entries)
        {
            Entry* e = &entries[hash & (capacity - 1)];
            if (e && e->next)
            {
                do
                {
                    if (e->key == key.data)
                    {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return found;
    }
};

inline Entry* LocalFind(Table* table, Entry* entries, uint32_t hash, const char* const* key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct ProjectDBData
{
    char pad00[0x80];
    Table table;                  // 0x80
    char padA8[0xf0 - 0xa8];
    BSFixedString* names;         // 0xf0
    uint64_t padF8;
    uint32_t nameCount;                     // 0x100
};

struct IndexData
{
    char pad00[0x10];
    int* indices;           // 0x10
    int count;              // 0x18
};

IndexData* BShkbUtils_GetCurrentVariableSetFromGraph(void* source) throw();

class hkbBehaviorGraph;
struct BShkbAnimationGraph
{
    char pad000[0x370];
    ProjectDBData* data;       // 0x370
    hkbBehaviorGraph* sphkbBehaviorGraph;                   // 0x378

    bool BShkbAnimationGraph_GetStateImpl(BSFixedString& out);
};

bool BShkbAnimationGraph::BShkbAnimationGraph_GetStateImpl(BSFixedString& arState)
{
    IndexData* indexData = BShkbUtils_GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
    if (indexData)
    {
        Table* table = &data->table;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, StateIDVariableNameSC.data, 0);
        Entry* found = LocalFind(table, table->entries, hash, &StateIDVariableNameSC.data);
        int index = 0;
        bool ok = found != 0;
        if (ok)
            index = found->value;
        if (ok && index >= 0 && index < indexData->count)
        {
            int nameIndex = indexData->indices[index];
            if (nameIndex >= 0 && (uint32_t)nameIndex < data->nameCount)
            {
                BSFixedString_operator_assign(&arState, &data->names[(uint32_t)nameIndex]);
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_BShkbAnimationGraph_GetStateImpl

// @f4 0x1416269a0  bsanimation/BShkbAnimationGraph.cpp:3036
namespace ns_BShkbAnimationGraph_GetGraphTypeImpl {
extern char BShkbAnimationGraph_GraphTypeName;

class BGSProcedureRangeExecState
{
public:
    const void* BShkbAnimationGraph_GetGraphTypeImpl() const;
};

const void* BGSProcedureRangeExecState::BShkbAnimationGraph_GetGraphTypeImpl() const
{
    return &BShkbAnimationGraph_GraphTypeName;
}
}   // namespace ns_BShkbAnimationGraph_GetGraphTypeImpl

// @f4 0x1416269b0  bsanimation/BShkbAnimationGraph.cpp:3645
namespace ns_BShkbAnimationGraph_GetRootTransformImpl {
void HK2NINS_NiTransform(void* target, void* data);

struct Tracks {
    char unk00[0x14];
    short offset;  // 14
};

struct hkbGeneratorOutput {
    Tracks* m_tracks;  // 00
};

struct BShkbAnimationGraph {
    char unk000[0x1f8];
    hkbGeneratorOutput* CharacterInstance_m_generatorOutput;  // 1f8
    bool GetRootTransformImpl(void* target) const;
};

// src: reasoned; HK2NINS_NiTransform on the target with the block data at its +0x14 offset; returns true. Name unknown.
bool BShkbAnimationGraph::GetRootTransformImpl(void* arTransf) const
{
    Tracks* block = CharacterInstance_m_generatorOutput->m_tracks;
    HK2NINS_NiTransform(arTransf, (char*)block + block->offset);
    return true;
}
}   // namespace ns_BShkbAnimationGraph_GetRootTransformImpl

// @f4 0x141626a00  bsanimation/BShkbAnimationGraph.cpp:3092
namespace ns_BShkbAnimationGraph_SetVariableImpl_bool {
void BShkbAnimationGraph_SetWordVariableImplHelper_bool();

void BShkbAnimationGraph_SetVariableImpl_bool(void)
{
    BShkbAnimationGraph_SetWordVariableImplHelper_bool();
    return;
}
}   // namespace ns_BShkbAnimationGraph_SetVariableImpl_bool

// @f4 0x141626a10  bsanimation/BShkbAnimationGraph.cpp:3100
namespace ns_BShkbAnimationGraph_SetVariableImpl_float {
void BShkbAnimationGraph_SetWordVariableImplHelper_float();

void BShkbAnimationGraph_SetVariableImpl_float(void)
{
    BShkbAnimationGraph_SetWordVariableImplHelper_float();
    return;
}
}   // namespace ns_BShkbAnimationGraph_SetVariableImpl_float

// @f4 0x141626a20  bsanimation/BShkbAnimationGraph.cpp:3108
namespace ns_BShkbAnimationGraph_SetVariableImpl_int {
void BShkbAnimationGraph_SetWordVariableImplHelper_int();

void BShkbAnimationGraph_SetVariableImpl_int(void)
{
    BShkbAnimationGraph_SetWordVariableImplHelper_int();
    return;
}
}   // namespace ns_BShkbAnimationGraph_SetVariableImpl_int

// @f4 0x141626a30  bsanimation/BShkbAnimationGraph.cpp:3116
namespace ns_BShkbAnimationGraph_SetVariableImpl_NiPoint3 {
struct Vector4
{
    Vector4(const NiPoint3& point) : x(point.x), y(point.y), z(point.z), w(0.0f) {}

    float x;
    float y;
    float z;
    float w;
};

struct VectorTarget;
void BShkbAnimationGraph_SetQuadVariableImplHelper_hkVector4f(VectorTarget* target, void* key, const Vector4& value);

// Forwards a point as a four-component vector with w = 0.
void BShkbAnimationGraph_SetVariableImpl_NiPoint3(VectorTarget* target, void* arVarName, const NiPoint3& arVal)
{
    BShkbAnimationGraph_SetQuadVariableImplHelper_hkVector4f(target, arVarName, Vector4(arVal));
}
}   // namespace ns_BShkbAnimationGraph_SetVariableImpl_NiPoint3

// @f4 0x141626a80  bsanimation/BShkbAnimationGraph.cpp:3126
namespace ns_BShkbAnimationGraph_SetVariableImpl_NiQuaternion {
struct PhysicsPose;
struct BoneName;

struct NiQuaternion
{
    float w, x, y, z;
};

struct __declspec(align(16)) PhysicsQuaternion
{
    float x, y, z, w;
};

bool BShkbAnimationGraph_SetQuadVariableImplHelper_hkQuaternionf(PhysicsPose* pose, const BoneName& bone,
                  const PhysicsQuaternion& rotation);

bool BShkbAnimationGraph_SetVariableImpl_NiQuaternion(PhysicsPose* pose, const BoneName& arVarName,
                  const NiQuaternion& arVal)
{
    PhysicsQuaternion quat;
    quat.x = arVal.x;
    quat.y = arVal.y;
    quat.z = arVal.z;
    quat.w = arVal.w;
    return BShkbAnimationGraph_SetQuadVariableImplHelper_hkQuaternionf(pose, arVarName, quat);
}
}   // namespace ns_BShkbAnimationGraph_SetVariableImpl_NiQuaternion

// @f4 0x141626af0  bsanimation/BShkbAnimationGraph.cpp:3186
namespace ns_BShkbAnimationGraph_GetVariableImpl_bool {
void BShkbAnimationGraph_GetWordVariableImplHelper_bool();

void BShkbAnimationGraph_GetVariableImpl_bool(void)
{
    BShkbAnimationGraph_GetWordVariableImplHelper_bool();
    return;
}
}   // namespace ns_BShkbAnimationGraph_GetVariableImpl_bool

// @f4 0x141626b00  bsanimation/BShkbAnimationGraph.cpp:3194
namespace ns_BShkbAnimationGraph_GetVariableImpl_float {
void BShkbAnimationGraph_GetWordVariableImplHelper_float();

void BShkbAnimationGraph_GetVariableImpl_float(void)
{
    BShkbAnimationGraph_GetWordVariableImplHelper_float();
    return;
}
}   // namespace ns_BShkbAnimationGraph_GetVariableImpl_float

// @f4 0x141626b10  bsanimation/BShkbAnimationGraph.cpp:3202
namespace ns_BShkbAnimationGraph_GetVariableImpl_int {
void BShkbAnimationGraph_GetWordVariableImplHelper_int();

void BShkbAnimationGraph_GetVariableImpl_int(void)
{
    BShkbAnimationGraph_GetWordVariableImplHelper_int();
    return;
}
}   // namespace ns_BShkbAnimationGraph_GetVariableImpl_int

// @f4 0x141626b20  bsanimation/BShkbAnimationGraph.cpp:3210
namespace ns_BShkbAnimationGraph_GetVariableImpl_NiPoint3 {
__declspec(align(16)) struct hkVector4
{
    __m128 quad;
};

// Lane masks selecting x, y and z.
extern const hkVector4 hkVector4fComparison_maskToComparison_4_BShkbAnimationGraph;
extern const hkVector4 hkVector4fComparison_maskToComparison_8_BShkbAnimationGraph;
extern const hkVector4 hkVector4fComparison_maskToComparison_16_BShkbAnimationGraph;

// Picks the lane selected by mask and returns it as a scalar.
inline float SelectLane(const __m128& value, const hkVector4& mask)
{
    __m128 masked = _mm_and_ps(mask.quad, value);
    __m128 pair = _mm_or_ps(_mm_shuffle_ps(masked, masked, 0x4e), masked);
    __m128 lane = _mm_or_ps(_mm_shuffle_ps(pair, pair, 0xb1), pair);
    return _mm_cvtss_f32(lane);
}

struct BShkbAnimationGraph
{
    bool BShkbAnimationGraph_GetQuadVariableImplHelper_hkVector4f(void* key, hkVector4& position);
    bool BShkbAnimationGraph_GetVariableImpl_NiPoint3(void* key, NiPoint3& position);
};

bool BShkbAnimationGraph::BShkbAnimationGraph_GetVariableImpl_NiPoint3(void* arVarName, NiPoint3& arVal)
{
    hkVector4 vector;
    bool found = BShkbAnimationGraph_GetQuadVariableImplHelper_hkVector4f(arVarName, vector);
    if (found)
    {
        arVal.x = SelectLane(vector.quad, hkVector4fComparison_maskToComparison_4_BShkbAnimationGraph);
        arVal.y = SelectLane(vector.quad, hkVector4fComparison_maskToComparison_8_BShkbAnimationGraph);
        arVal.z = SelectLane(vector.quad, hkVector4fComparison_maskToComparison_16_BShkbAnimationGraph);
    }
    return found;
}
}   // namespace ns_BShkbAnimationGraph_GetVariableImpl_NiPoint3

// @f4 0x141626bb0  bsanimation/BShkbAnimationGraph.cpp:3222
namespace ns_BShkbAnimationGraph_GetVariableImpl_NiQuaternion {
class BShkbAnimationGraph;
extern "C" bool BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf(void* self, void* a2, void* out);

extern "C" void BShkbAnimationGraph_GetVariableImpl_NiQuaternion(void* self, void* arVarName, float* arVal)
{
    float quat[4];
    if (BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf(self, arVarName, quat)) {
        arVal[1] = quat[0];
        arVal[2] = quat[1];
        arVal[3] = quat[2];
        arVal[0] = quat[3];
    }
}
}   // namespace ns_BShkbAnimationGraph_GetVariableImpl_NiQuaternion

// @f4 0x141626c10  bsanimation/BShkbAnimationGraph.cpp:3242
namespace ns_BShkbAnimationGraph_GetVariableImpl_hkQuaternionf {
void BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf();

void BShkbAnimationGraph_GetVariableImpl_hkQuaternionf(void)
{
    BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf();
    return;
}
}   // namespace ns_BShkbAnimationGraph_GetVariableImpl_hkQuaternionf

// @f4 0x141626c20  bsanimation/BShkbAnimationGraph.cpp:3653
namespace ns_BShkbAnimationGraph_HasRagdollImpl {
class hkbRagdollInterface;
struct BShkbAnimationGraph {
    char m_pad_0x0[0x210];
    hkbRagdollInterface* CharacterInstance_m_ragdollInterface;
};

bool BShkbAnimationGraph_HasRagdollImpl(const BShkbAnimationGraph* self) { return self->CharacterInstance_m_ragdollInterface != 0; }
}   // namespace ns_BShkbAnimationGraph_HasRagdollImpl

// @f4 0x141626c40  bsanimation/BShkbAnimationGraph.cpp:3660
namespace ns_BShkbAnimationGraph_GetWroteTransformToCharacterImpl {
struct hkBool {
    uint8_t value;

    hkBool(uint8_t value) : value(value) {}
    bool IsSet() const { return value != 0; }
};

struct hkbRagdollDriver {
    char unknown[0x1e];
    hkBool m_wroteTransformToCharacter;
};

struct BShkbAnimationGraph {
    char unknown[0x208];
    const hkbRagdollDriver* state;

    bool GetWroteTransformToCharacterImpl() const;
};

bool BShkbAnimationGraph::GetWroteTransformToCharacterImpl() const
{
    const hkBool flag = state
        ? state->m_wroteTransformToCharacter : hkBool(0);
    return flag.IsSet();
}
}   // namespace ns_BShkbAnimationGraph_GetWroteTransformToCharacterImpl

// @f4 0x141627180  bsanimation/BShkbAnimationGraph.cpp:3774
namespace ns_BShkbAnimationGraph_SetPhysicsWorldImpl {
class bhkWorld;
struct BShkbAnimationGraph {
    char m_pad_0x0[0x3b8];
    void* pPhysicsWorld;
};

void BShkbAnimationGraph_SetPhysicsWorldImpl(BShkbAnimationGraph* self, bhkWorld* apPhysicsWorld) { self->pPhysicsWorld = apPhysicsWorld; }
}   // namespace ns_BShkbAnimationGraph_SetPhysicsWorldImpl

// @f4 0x141627190  bsanimation/BShkbAnimationGraph.cpp:3780
namespace ns_BShkbAnimationGraph_ResetRagdollImpl {
struct Part;
void hkbRagdollDriver_reset(Part* part);

// An object with an optional part at +0x208.  src: reasoned name
struct BShkbAnimationGraph {
    char unknown000[0x208];
    Part* CharacterInstance_m_ragdollDriver;

    void BShkbAnimationGraph_ResetRagdollImpl();
};

// Hands the part on when there is one.
void BShkbAnimationGraph::BShkbAnimationGraph_ResetRagdollImpl()
{
    if (CharacterInstance_m_ragdollDriver)
        hkbRagdollDriver_reset(CharacterInstance_m_ragdollDriver);
}
}   // namespace ns_BShkbAnimationGraph_ResetRagdollImpl

// @f4 0x141627360  bsanimation/BShkbAnimationGraph.cpp:3829
namespace ns_BShkbAnimationGraph_UpdateRagdollConstraintsImpl {
class BShkbAnimationGraph;

void BShkbAnimationGraph_UpdateRagdollConstraintsImpl(BShkbAnimationGraph*)
{
}
}   // namespace ns_BShkbAnimationGraph_UpdateRagdollConstraintsImpl

// @f4 0x1416277c0  bsanimation/BShkbAnimationGraph.cpp:3984
namespace ns_BShkbAnimationGraph_RemoveAttachmentsFromWorldImpl {
class BShkbAnimationGraph;

void BShkbAnimationGraph_RemoveAttachmentsFromWorldImpl(BShkbAnimationGraph*)
{
}
}   // namespace ns_BShkbAnimationGraph_RemoveAttachmentsFromWorldImpl

// @f4 0x1416277d0  bsanimation/BShkbAnimationGraph.cpp:3990
namespace ns_BShkbAnimationGraph_RestoreOriginalMassInRagdollImpl {
struct hkbPhysicsInterface;
struct RagdollData;
struct hkbRagdollInterface;
struct bhkWorld;

struct RagdollData
{
    uint8_t pad0[0x30];
    short NumBones;
};

struct hkbRagdollInterface
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void isInWorld() = 0;
    virtual void clone() = 0;
    virtual void scaleBy() = 0;
    virtual void* GetBone(int) = 0;
    virtual void getConstraintOfBone() = 0;
    virtual void updateConstraints() = 0;
    virtual RagdollData* GetRagdollData() = 0;
};

struct hkbPhysicsInterface
{
    virtual void vf0() = 0;
    virtual void vf1() = 0;
    virtual void getClassType() = 0;
    virtual void deleteThisReferencedObject() = 0;
    virtual void createRagdollInterface() = 0;
    virtual void createCharacterController() = 0;
    virtual void createRagdollController() = 0;
    virtual void isRigidBodyInWorld() = 0;
    virtual void isCollisionEnabled() = 0;
    virtual void getGravity() = 0;
    virtual void step() = 0;
    virtual void endFrame() = 0;
    virtual void getRigidBodyCenterOfMassImpl() = 0;
    virtual void setRigidBodyTransformImpl() = 0;
    virtual void getRigidBodyTransformImpl() = 0;
    virtual void getRigidBodyFutureTransformImpl() = 0;
    virtual void getRigidBodyLocalFrameImpl() = 0;
    virtual void setRigidBodyLinearVelocityImpl() = 0;
    virtual void getRigidBodyLinearVelocityImpl() = 0;
    virtual void setRigidBodyAngularVelocityImpl() = 0;
    virtual void getRigidBodyAngularVelocityImpl() = 0;
    virtual void getRigidBodyTypeImpl() = 0;
    virtual void RestoreOriginalMass(void*, int, void*) = 0;
};

struct bhkWorld
{
    uint8_t pad0[0x30];
    hkbPhysicsInterface* mPhysicsInterface;
};

struct BShkbAnimationGraph
{
    uint8_t pad0[0x1c8];
    uint8_t CharacterInstance[1];
    uint8_t pad1c9[0x47];
    hkbRagdollInterface* pRagdollDriver;
    uint8_t pad218[0x1a0];
    bhkWorld* pPhysicsWorld;

    void RestoreOriginalMassInRagdollImpl();
    __forceinline BShkbAnimationGraph(const BShkbAnimationGraph& rhs_) : pRagdollDriver((&rhs_.pRagdollDriver)[0]), pPhysicsWorld(rhs_.pPhysicsWorld) { memcpy(pad0, rhs_.pad0, sizeof(pad0)); memcpy(CharacterInstance, rhs_.CharacterInstance, sizeof(CharacterInstance)); memcpy(pad1c9, rhs_.pad1c9, sizeof(pad1c9)); memcpy(pad218, rhs_.pad218, sizeof(pad218)); }
    BShkbAnimationGraph() {}
};

extern "C" void* hkbContext_ctor_hkbCharacter(void*, void*, void*, void*) throw();
extern "C" hkbPhysicsInterface* hkbContext_getPhysicsInterface(void*) throw();
extern "C" void hkbContext_dtor(void*) throw();

void BShkbAnimationGraph::RestoreOriginalMassInRagdollImpl()
{

    hkbPhysicsInterface* physicsFromWorld = pPhysicsWorld != 0 ? pPhysicsWorld->mPhysicsInterface : 0;
    int i = 0;
    uint8_t context[0x60];
    hkbContext_ctor_hkbCharacter(context, CharacterInstance, physicsFromWorld, 0);
    {
      hkbPhysicsInterface* physicsInterface = hkbContext_getPhysicsInterface(context);
      hkbRagdollInterface* ragdoll = pRagdollDriver;
      if (physicsInterface != 0 && ragdoll != 0)
      {
          RagdollData* ragdollData = ragdoll->GetRagdollData();
          auto* fieldPtr1 = &ragdollData->NumBones;
          const int& numBones = (fieldPtr1)[0];
          if (numBones > 0)
          {
              for (; i < numBones; ++i)
              {
                  void* bone = ragdoll->GetBone(i);
                  physicsInterface->RestoreOriginalMass(bone, 1, ragdoll);
              }
          }
      }
      hkbContext_dtor(context);
    }
}
}   // namespace ns_BShkbAnimationGraph_RestoreOriginalMassInRagdollImpl

// @f4 0x1416278b0  bsanimation/BShkbAnimationGraph.cpp:3905
namespace ns_BShkbAnimationGraph_SetRagdollTargetSyncImpl {
struct hknpBodyId
{
    int32_t m_value;
};

struct bhkNPCollisionObject
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t m_pkSceneObject;
    uint16_t m_uFlags;

    enum { Disabled = 0x80 };
};

struct PhysicsWorld;
struct BodyList
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    PhysicsWorld* world;
    hknpBodyId* ids;
    int32_t count;

    hknpBodyId* Begin() const { return ids; }
};

struct PhysicsCollection
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    BodyList* bodies;
};

PhysicsCollection* BSRagdollUtils_GetNPRagdollInterface(PhysicsCollection* collection);
bhkNPCollisionObject* bhkNPCollisionObject_Getbhk_hknpBSWorld(PhysicsWorld* world, const hknpBodyId& id);

inline bhkNPCollisionObject* ResolveBody(PhysicsCollection* collection, const hknpBodyId& source)
{
    hknpBodyId id = source;
    BodyList* bodies = collection->bodies;
    PhysicsWorld* world = bodies->world;
    return bhkNPCollisionObject_Getbhk_hknpBSWorld(world, id);
}

struct BShkbAnimationGraph
{
    PhysicsCollection* GetCollection() const
    {
        const size_t collectionOffset = 0x210;
        return *reinterpret_cast<PhysicsCollection* const*>(reinterpret_cast<const char*>(this) + collectionOffset);
    }

    void BShkbAnimationGraph_SetRagdollTargetSyncImpl(bool enabled);
};

void BShkbAnimationGraph::BShkbAnimationGraph_SetRagdollTargetSyncImpl(bool abGraphSync)
{
    PhysicsCollection* collection = BSRagdollUtils_GetNPRagdollInterface(GetCollection());
    if (collection && collection->bodies)
    {
        BodyList* bodies = collection->bodies;
        hknpBodyId* body = bodies->Begin();
        hknpBodyId* end = body + bodies->count;
        for (; body != end; ++body)
        {
            bhkNPCollisionObject* entry = ResolveBody(collection, *body);
            if (entry)
            {
                if (!abGraphSync)
                {
                    entry->m_uFlags |= bhkNPCollisionObject::Disabled;
                }
                else
                {
                    entry->m_uFlags &= static_cast<uint16_t>(~bhkNPCollisionObject::Disabled);
                }
            }
        }
    }
}
}   // namespace ns_BShkbAnimationGraph_SetRagdollTargetSyncImpl

// @f4 0x141627970  bsanimation/BShkbAnimationGraph.cpp:3950
namespace ns_BShkbAnimationGraph_EaseInConstraintsImpl {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;  // hkMemoryRouter::s_memoryRouter (TLS slot of the thread's router)






typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpWorld
{
};

// src: PC_PDB_2019 (hknpBSWorld)
class hknpBSWorld : public hknpWorld
{
};

class hknpAction : public hkReferencedObject
{
};

// src: Havok (hknpActionManager)
class hknpActionManager
{
public:
    hkResult addAction(hknpAction* action);
};

// hknpBSWorld::getActionManager (src: PC_PDB_2019; not bound in the symbol map yet)
hknpActionManager* hknpBSWorld_getActionManager(hknpBSWorld* apWorld) throw();

// src: Havok (hknpEaseConstraintsAction)
class hknpEaseConstraintsAction : public hknpAction
{
public:
    void loosenConstraints(const hknpWorld& world);
    void restoreConstraints(const hknpWorld& world, float duration);
};

// src: PC_PDB_2019 (hknpSafeEaseConstraintsAction)
class hknpSafeEaseConstraintsAction : public hknpEaseConstraintsAction
{
public:
    hknpSafeEaseConstraintsAction(hknpBSWorld* apWorld, const hknpConstraintId* apConstraintIds, int aiNumConstraints);

    char unk10[0x58 - 0x10];    // fields of the action, not used here (0x58 bytes in all)
};

// src: Havok (hknpRagdoll, reduced)
class hknpRagdoll
{
public:
    char unk00[0x18];
    hknpBSWorld* m_world;                       // 18
    char unk20[0x10];
    hknpConstraintId* m_constraintIds;          // 30 (hkArray data)
    int m_numConstraintIds;                     // 38 (hkArray size)
};


// src: Havok (hkbnpRagdollInterface, reduced)
class hkbnpRagdollInterface
{
public:
    char unk00[0x18];
    hknpRagdoll* m_ragdoll;                     // 18
};

// src: PC_PDB_2019 (BSRagdollUtils)
namespace BSRagdollUtils
{
    hkbnpRagdollInterface* GetNPRagdollInterface(hkbRagdollInterface* apInterface);
}

// src: Havok (hkbCharacter, reduced)
class hkbCharacter
{
public:
    char unk00[0x48];
    hkbRagdollInterface* m_ragdollInterface;    // 48
};

// src: PC_PDB_2019 (BShkbAnimationGraph, reduced)
class BShkbAnimationGraph
{
private:
    virtual void EaseInConstraintsImpl(float afDuration) throw();

public:
    char unk08[0x1c8 - 0x08];
    hkbCharacter CharacterInstance;             // 1c8
};

// src: PC_PDB_2019 0x141627970
// Eases the ragdoll's constraints back in over the given time through a one-shot physics action.
void BShkbAnimationGraph::EaseInConstraintsImpl(float afDuration) throw()
{
    hkbnpRagdollInterface* pInterface = BSRagdollUtils::GetNPRagdollInterface(CharacterInstance.m_ragdollInterface);
    if (pInterface)
    {
        hknpRagdoll* pRagdoll = pInterface->m_ragdoll;
        if (pRagdoll)
        {
            hknpBSWorld* pWorld = pRagdoll->m_world;
            if (pWorld)
            {
                hknpSafeEaseConstraintsAction* pAction =
                    new hknpSafeEaseConstraintsAction(pWorld, pRagdoll->m_constraintIds, pRagdoll->m_numConstraintIds);
                pAction->loosenConstraints(*pWorld);
                pAction->restoreConstraints(*pWorld, afDuration);
                hknpBSWorld_getActionManager(pWorld)->addAction(pAction);
                pAction->removeReference();
            }
        }
    }
}
}   // namespace ns_BShkbAnimationGraph_EaseInConstraintsImpl

// @f4 0x141627a70  bsanimation/BShkbAnimationGraph.cpp:3974
namespace ns_BShkbAnimationGraph_SetConstraintsEnabledForUnlockedBonesImpl {
class BShkbAnimationGraph;

void BShkbAnimationGraph_SetConstraintsEnabledForUnlockedBonesImpl(BShkbAnimationGraph*)
{
}
}   // namespace ns_BShkbAnimationGraph_SetConstraintsEnabledForUnlockedBonesImpl

// @f4 0x141627a80  bsanimation/BShkbAnimationGraph.cpp:3979
namespace ns_BShkbAnimationGraph_UpdateRagdollConstraintStateImpl {
class BShkbAnimationGraph;

void BShkbAnimationGraph_UpdateRagdollConstraintStateImpl(BShkbAnimationGraph*)
{
}
}   // namespace ns_BShkbAnimationGraph_UpdateRagdollConstraintStateImpl

// @f4 0x141627a90  bsanimation/BShkbAnimationGraph.cpp:4008
namespace ns_BShkbAnimationGraph_GetRagdollPoseAABBImpl {
// src: RTTI / symbols in the executable
extern "C" void* BSRagdollUtils_GetNPRagdollInterface(void* ragdoll);
extern "C" void hknpWorld_getBodyAabb(void* world, uint32_t bodyId, void* aabb);

struct hkAabb
{
    __m128 min;
    __m128 max;
};
struct RagdollData
{
    char        pad[0x18];
    void*       world;
    uint32_t*   bodyIds;
    int32_t     count;
};
struct Interface
{
    char pad[0x18];
    RagdollData* data;
};
struct BShkbAnimationGraph
{
    char pad[0x210];
    hkbRagdollInterface* CharacterInstance_m_ragdollInterface;
};

void BShkbAnimationGraph_GetRagdollPoseAABBImpl(const BShkbAnimationGraph* self, hkAabb& arPoseAABBOut)
{
    void* iface = BSRagdollUtils_GetNPRagdollInterface(self->CharacterInstance_m_ragdollInterface);
    if (!iface)
        return;
    RagdollData* data = ((Interface*)iface)->data;
    if (!data)
        return;
    uint32_t* begin = data->bodyIds;
    void* world = data->world;
    uint32_t* end = begin + data->count;
    for (; begin != end; ++begin) {
        hkAabb bodyAABB;
        hknpWorld_getBodyAabb(world, *begin, &bodyAABB);
        arPoseAABBOut.min = _mm_min_ps(arPoseAABBOut.min, bodyAABB.min);
        arPoseAABBOut.max = _mm_max_ps(arPoseAABBOut.max, bodyAABB.max);
    }
}
}   // namespace ns_BShkbAnimationGraph_GetRagdollPoseAABBImpl

// @f4 0x141627b30  bsanimation/BShkbAnimationGraph.cpp:4025
namespace ns_BShkbAnimationGraph_GetRagdollPhysicsWorldImpl {
class BShkbAnimationGraph;
extern "C" void* BSRagdollUtils_GetNPRagdollInterface(void*);
void BShkbAnimationGraph_GetRagdollPhysicsWorldImpl(BShkbAnimationGraph* self, void** arpWorld, void** arpbhkWorld) {
    void* rag = *(void**)((const char*)self + 0x210);
    void* iface = BSRagdollUtils_GetNPRagdollInterface(rag);
    if (iface && *(void**)((char*)iface + 0x18)) {
        void* vt = *(void**)iface;
        void** v2 = (void**)vt;
        if (((bool(__fastcall*)(void*))v2[4])(iface)) {
            void* p = *(void**)((char*)iface + 0x18);
            *arpWorld = *(void**)((char*)p + 0x18);
        }
    }
    *arpbhkWorld = *(void**)((const char*)self + 0x3b8);
}
}   // namespace ns_BShkbAnimationGraph_GetRagdollPhysicsWorldImpl

// @f4 0x141627bb0  bsanimation/BShkbAnimationGraph.cpp:4035
namespace ns_BShkbAnimationGraph_RagdollInstanceCreatedImpl {
// src: reasoned layout from this function's three offsets
class NiAVObject;
struct BShkbAnimationGraph {
    char unk000[0x1c8];
    char first[0xd8];    // 1c8
    char second[0xe8];   // 2a0
    NiAVObject* spSkeletonRoot;         // 388
};

void* ReplaceRagdoll(void* first, void* value, void* second);

// src: reasoned; ReplaceRagdoll on the +0x1c8 part with the +0x388 pointer and the +0x2a0 part. Name unknown.
void* BShkbAnimationGraph_RagdollInstanceCreatedImpl(BShkbAnimationGraph* owner)
{
    return ReplaceRagdoll(owner->first, owner->spSkeletonRoot, owner->second);
}
}   // namespace ns_BShkbAnimationGraph_RagdollInstanceCreatedImpl

// @f4 0x141627bd0  bsanimation/BShkbAnimationGraph.cpp:3635
namespace ns_BShkbAnimationGraph_IsPhysicsDrivenImpl {
struct BShkbAnimationGraph;
class hkbRagdollInterface;

struct BShkbAnimationGraph
{
	char pad00[0x210];
	hkbRagdollInterface* CharacterInstance_m_ragdollInterface;
	char pad218[0x1a0];
	unsigned __int64 pPhysicsWorld;
};

class hkbRagdollInterface
{

public:
	virtual void V0();
	virtual void V1();
	virtual void getClassType();
	virtual void deleteThisReferencedObject();
	virtual unsigned char isInWorld();
};

unsigned __int64 BSRagdollUtils_GetNPRagdollInterface(hkbRagdollInterface*);

unsigned char BShkbAnimationGraph_IsPhysicsDrivenImpl(const BShkbAnimationGraph* apThis)
{
	if (apThis->pPhysicsWorld)
	{
	unsigned __int64 p2102 = BSRagdollUtils_GetNPRagdollInterface(apThis->CharacterInstance_m_ragdollInterface);
	if (p2102)
	{
	unsigned char r1 = apThis->CharacterInstance_m_ragdollInterface->isInWorld();
	unsigned __int64 v0 = r1;
	if ((unsigned char)v0)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_BShkbAnimationGraph_IsPhysicsDrivenImpl

// @f4 0x141627c20  bsanimation/BShkbAnimationGraph.cpp:4044
namespace ns_BShkbAnimationGraph_ReleaseRagdollImpl {
// src: PC_PDB_2019 0x141627c20

extern "C" __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;
extern "C" unsigned long hkMemoryRouter_s_memoryRouter; // hkMemoryRouter::s_memoryRouter slot

class hknpRagdollData;
class hkbnpRagdollInterface;

extern "C" {
hkbnpRagdollInterface* __cdecl BSRagdollUtils_GetNPRagdollInterface(void* p);
hknpRagdollData* __cdecl hkbnpRagdollInterface_getRagdollData(hkbnpRagdollInterface* p);
void __cdecl hknpBSWorld_markForWrite(void* p);
void __cdecl hknpBSWorld_unmarkForWrite(void* p);
void __cdecl hknpBSWorld_unmarkForRead(void* p);
void __cdecl hkbCharacter_setRagdollInterface(void* character, hkbRagdollInterface* iface);
}

struct hknpRagdoll
{
    char m_pad00[0x18];
    void* m_world;
};

class hkbnpRagdollInterface
{
public:
    char m_pad00[0x18];
    hknpRagdoll* m_physicsInterface;
};

extern "C" hkbnpSerializedRagdollInterface* __cdecl hkbnpSerializedRagdollInterface_ctor(void* mem, hknpRagdollData* data);

struct hkbCharacter
{
    char m_pad00[0x48];
    void* m_ragdollInterface;
};

class BShkbAnimationGraph
{
    char m_pad00[0x1c0];
public:
    hkbCharacter m_character;
private:
    virtual void ReleaseRagdollImpl();
};

// src: PC_PDB_2019 0x141627c20
void BShkbAnimationGraph::ReleaseRagdollImpl()
{
    hkbnpRagdollInterface* iface = BSRagdollUtils_GetNPRagdollInterface(m_character.m_ragdollInterface);
    if (!iface || !iface->m_physicsInterface)
        return;

    hknpRagdollData* data = hkbnpRagdollInterface_getRagdollData(iface);

    void* worldForLock = iface->m_physicsInterface->m_world;
    int mode = 1;

    if (!bhkAutoWorldMark_UseEmptyMarks)
    {
        if (worldForLock)
            hknpBSWorld_markForWrite(worldForLock);
    }
    else
    {
        worldForLock = 0;
        mode = 2;
    }

    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryAllocator& allocator = router->heap();
    void* mem = 0;
    void* newIface = 0;
    if ((mem = allocator.blockAlloc(0x18)) != 0)
        newIface = hkbnpSerializedRagdollInterface_ctor(mem, data);

    hkbCharacter_setRagdollInterface(&m_character, (hkbRagdollInterface*)newIface);

    hkbnpSerializedRagdollInterface* ser = (hkbnpSerializedRagdollInterface*)newIface;
    if (ser->getMemorySizeAndFlags() != 0)
        ser->removeReference();

    if (worldForLock)
    {
        if (mode == 0)
            hknpBSWorld_unmarkForRead(worldForLock);
        else
            hknpBSWorld_unmarkForWrite(worldForLock);
    }
}
}   // namespace ns_BShkbAnimationGraph_ReleaseRagdollImpl

// @f4 0x141627d60  bsanimation/BShkbAnimationGraph.cpp:4060
namespace ns_BShkbAnimationGraph_SetRagdollInWorldCacheValueImpl {
void* BSRagdollUtils_GetNPRagdollInterface(void* source);
void hkbnpRagdollInterface_setAddedToWorld(void* item, bool flag);

class hkbRagdollInterface;
struct BShkbAnimationGraph {
    char unk000[0x210];
    hkbRagdollInterface* CharacterInstance_m_ragdollInterface;  // 210
};

// src: reasoned; hkbnpRagdollInterface_setAddedToWorld with the flag on what BSRagdollUtils_GetNPRagdollInterface finds for the +0x210 source. Name unknown.
void BShkbAnimationGraph_SetRagdollInWorldCacheValueImpl(BShkbAnimationGraph* object, bool aInWorld)
{
    void* item = BSRagdollUtils_GetNPRagdollInterface(object->CharacterInstance_m_ragdollInterface);
    if (item) {
        hkbnpRagdollInterface_setAddedToWorld(item, aInWorld);
    }
}
}   // namespace ns_BShkbAnimationGraph_SetRagdollInWorldCacheValueImpl

// @f4 0x141627da0  bsanimation/BShkbAnimationGraph.cpp:4070
namespace ns_BShkbAnimationGraphHelpers_GetGraphFromContext {
class BShkbAnimationGraph;
class hkbBehaviorGraph { public: uint8_t pad[0x30]; BShkbAnimationGraph* m_userData; };
class hkbCharacter { public: uint8_t pad[0x80]; hkbBehaviorGraph* m_behaviorGraph; };
class hkbContext { public: hkbCharacter* m_character; hkbBehaviorGraph* m_behavior; };
namespace BShkbAnimationGraphHelpers {
// src: PC_PDB_2019 0x141627da0
BShkbAnimationGraph* GetGraphFromContext(const hkbContext& arContext) {
hkbBehaviorGraph* p = arContext.m_behavior ? arContext.m_behavior : arContext.m_character->m_behaviorGraph; return p ? p->m_userData : 0;
}
}
}   // namespace ns_BShkbAnimationGraphHelpers_GetGraphFromContext

// @f4 0x141627dd0  bsanimation/BShkbAnimationGraph.cpp:4078
namespace ns_BShkbAnimationGraphHelpers_GetGraphFromRootBehavior {
class BShkbAnimationGraph;
struct hkbBehaviorGraph {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t m_variableBindingSet;
    uint64_t m_cachedBindables_m_data;
    uint64_t unk20;
    uint64_t unk28;
    void* m_userData;
};

void* BShkbAnimationGraphHelpers_GetGraphFromRootBehavior(const hkbBehaviorGraph& arRootBehavior) {
    return arRootBehavior.m_userData;
}
}   // namespace ns_BShkbAnimationGraphHelpers_GetGraphFromRootBehavior

// @f4 0x141627de0  bsanimation/BShkbAnimationGraph.cpp:4085
namespace ns_BShkbAnimationGraphHelpers_GetMinimumInterpolationDistance {
extern float fAnimInterpNearDistS_uValue_str;

float BShkbAnimationGraphHelpers_GetMinimumInterpolationDistance()
{
    return fAnimInterpNearDistS_uValue_str;
}
}   // namespace ns_BShkbAnimationGraphHelpers_GetMinimumInterpolationDistance

// @f4 0x141627df0  bsanimation/BShkbAnimationGraph.cpp:4092
namespace ns_BShkbAnimationGraphHelpers_GetStringEventPayloadFromPayload {
class hkbStringEventPayload;
class hkbEventPayload;
void* BShkbAnimationGraphHelpers_GetStringEventPayloadFromPayload(hkbEventPayload* apPayload)
{
    return apPayload;
}
}   // namespace ns_BShkbAnimationGraphHelpers_GetStringEventPayloadFromPayload

// @f4 0x141627ef0  bsanimation/BShkbAnimationGraph.cpp:401
namespace ns_FindRootRagdollBoneChain {
// Layout of the Havok 2014 skeleton and skeleton mapper (only the used fields are named).
class hkaSkeleton
{
public:
    char pad00[0x18];
    hkArray<short, hkContainerHeapAllocator> m_parentIndices; // 0x18
};

struct hkaSkeletonMapperData
{
    struct SimpleMapping
    {
        short m_boneA;
        short m_boneB;
        __m128 m_aFromBTransform[3];
    };

    const hkaSkeleton* m_skeletonA;                                      // 0x00
    const hkaSkeleton* m_skeletonB;                                      // 0x08
    char pad10[0x30];
    hkArray<SimpleMapping, hkContainerHeapAllocator> m_simpleMappings;   // 0x40
};

class hkaSkeletonMapper
{
public:
    char pad00[0x10];
    hkaSkeletonMapperData m_mapping; // 0x10
};

namespace BShkbUtils
{
    bool GetRootIndex(const hkaSkeleton& arSkeleton, short& arRootIdx);
}

class hkaSkeletonUtils
{
public:
    static hkBool getBoneChain(const hkaSkeleton& arSkeleton, short asStart, short asEnd,
                               hkArray<short, hkContainerHeapAllocator>& arBoneChain);
};

// Returns the bone that the first matching simple mapping assigns to asBone, or -1.
static inline short FindMappedBone(const hkaSkeletonMapperData& arData, short asBone)
{
    short sResult = -1;
    for (int i = 0; i < arData.m_simpleMappings.getSize() && sResult == -1; ++i)
    {
        if (arData.m_simpleMappings[i].m_boneA == asBone)
            sResult = arData.m_simpleMappings[i].m_boneB;
    }
    return sResult;
}

namespace
{
    // src: PC_PDB_2019 0x141627ef0
    bool FindRootRagdollBoneChain(const hkaSkeletonMapper& arRagdollToAnimMapper,
                                  hkArray<short, hkContainerHeapAllocator>& arBoneChainOutA)
    {
        short sragdollRootIdx = -1;
        short sAnimBone = -1;
        const hkaSkeletonMapperData& data = arRagdollToAnimMapper.m_mapping;
        if (!data.m_skeletonA || !data.m_skeletonB)
            return false;
        if (!BShkbUtils::GetRootIndex(*data.m_skeletonA, sragdollRootIdx) || sragdollRootIdx == -1)
            return false;
        sAnimBone = FindMappedBone(data, sragdollRootIdx);
        if (sAnimBone == -1)
            return false;
        const hkaSkeleton* pAnim = data.m_skeletonB;
        short sRoot = sAnimBone;
        for (short sParent = pAnim->m_parentIndices[sAnimBone]; sParent != -1; sParent = pAnim->m_parentIndices[sParent])
        {
            sRoot = sParent;
        }
        // Q14: explicit true/false returns instead of returning the hkBool conversion directly.
        if (hkaSkeletonUtils::getBoneChain(*pAnim, sRoot, sAnimBone, arBoneChainOutA))
            return true;
        return false;
    }
}
}   // namespace ns_FindRootRagdollBoneChain

// @f4 0x141628000  bsanimation/BShkbAnimationGraph.cpp:478
namespace ns_SetRagdollInterfaceOnCharacter {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context
extern __declspec(thread) char bhkAutoWorldMark_UseEmptyMarks;       // thread already holds the world lock

void hknpBSWorld_markForWrite(void* target) throw();   // lock for read
void hknpBSWorld_unmarkForWrite(void* target) throw();   // unlock read
void hknpBSWorld_unmarkForRead(void* target) throw();   // unlock write

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct World
{
    char pad00[0x18];
    void* lock;                 // 0x18
};

struct Cell
{
    char pad00[0x18];
    World* world;     // 0x18
};

// Holds the world lock for reading unless this thread already holds it.
struct WorldLock
{
    void* target;
    int mode;

    explicit WorldLock(Cell* cell) throw()
    {
        target = 0;
        mode = 2;
        if (cell)
        {
            World* world = cell->world;
            if (world)
            {
                void* lock = world->lock;
                if (!bhkAutoWorldMark_UseEmptyMarks && lock)
                {
                    hknpBSWorld_markForWrite(lock);
                    target = lock;
                    mode = 1;
                }
            }
        }
    }

    ~WorldLock() throw()
    {
        if (target)
        {
            if (mode == 0)
                hknpBSWorld_unmarkForRead(target);
            else
                hknpBSWorld_unmarkForWrite(target);
        }
    }
};

Cell* BSRagdollUtils_GetNPRagdollInterface(void* object) throw();

struct Owner
{
    char pad00[0x48];
    void* object;               // 0x48

    void hkbCharacter_setRagdollInterface(void* arg) throw();
    void SetRagdollInterfaceOnCharacter(void* arg);
};

void Owner::SetRagdollInterfaceOnCharacter(void* apInterface)
{
    Cell* cell = BSRagdollUtils_GetNPRagdollInterface(object);
    WorldLock lock(cell);
    ScopedMemoryContext context(0x73);
    hkbCharacter_setRagdollInterface(apInterface);
}
}   // namespace ns_SetRagdollInterfaceOnCharacter

// @f4 0x1416280e0  bsanimation/BShkbAnimationGraph.cpp:492
namespace ns_WriteSavedHavokVectorData {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block {
    char data[16];
};

class IAnimationStreamWrite {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void* Slot04(const Block* block);
};

// src: CRT import (memcpy_s); copies the value into a local block and hands it to vtable slot 4. Name unknown.
void* WriteSavedHavokVectorData(IAnimationStreamWrite* arWriteTo, const void* arSavedHavokVectorDataC)
{
    Block tempVector;
    memcpy_s(&tempVector, 16, arSavedHavokVectorDataC, 16);
    return arWriteTo->Slot04(&tempVector);
}
}   // namespace ns_WriteSavedHavokVectorData

// @f4 0x141628120  bsanimation/BShkbAnimationGraph.cpp:502
namespace ns_ReadSavedHavokVectorData {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block {
    char data[16];
};

class IAnimationStreamRead {
public:
    virtual void Slot00();
    virtual void DoGetVersion();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05(Block* block);
};

// src: CRT import (memcpy_s); reads the value through vtable slot 5 into a local block and copies it out. Name unknown.
int ReadSavedHavokVectorData(IAnimationStreamRead* arReadFrom, void* arSavedHavokVectorData)
{
    Block tempVector;
    arReadFrom->Slot05(&tempVector);
    return memcpy_s(arSavedHavokVectorData, 16, &tempVector, 16);
}
}   // namespace ns_ReadSavedHavokVectorData

// @f4 0x141628160  bsanimation/BShkbAnimationGraph.cpp:512
namespace ns_WriteSavedHavokQuaternionData {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block {
    char data[16];
};

class IAnimationStreamWrite {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void* Slot03(const Block* block);
};

// src: CRT import (memcpy_s); copies the value into a local block and hands it to vtable slot 3. Name unknown.
void* WriteSavedHavokQuaternionData(IAnimationStreamWrite* arWriteTo, const void* arSavedHavokQuaternionDataC)
{
    Block tempQuaternion;
    memcpy_s(&tempQuaternion, 16, arSavedHavokQuaternionDataC, 16);
    return arWriteTo->Slot03(&tempQuaternion);
}
}   // namespace ns_WriteSavedHavokQuaternionData

// @f4 0x1416281a0  bsanimation/BShkbAnimationGraph.cpp:522
namespace ns_ReadSavedHavokQuaternionData {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 16-byte value block
struct Block {
    char data[16];
};

class IAnimationStreamRead {
public:
    virtual void Slot00();
    virtual void DoGetVersion();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04(Block* block);
};

// src: CRT import (memcpy_s); reads the value through vtable slot 4 into a local block and copies it out. Name unknown.
int ReadSavedHavokQuaternionData(IAnimationStreamRead* arReadFrom, void* arSavedHavokQuaternionData)
{
    Block tempQuaternion;
    arReadFrom->Slot04(&tempQuaternion);
    return memcpy_s(arSavedHavokQuaternionData, 16, &tempQuaternion, 16);
}
}   // namespace ns_ReadSavedHavokQuaternionData

// @f4 0x1416281e0  bsanimation/BShkbAnimationGraph.cpp:532
namespace ns_WriteSavedHavokQsTransformData {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 48-byte value block
struct Block {
    char data[48];
};

class IAnimationStreamWrite {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void* Slot02(const Block* block);
};

// src: CRT import (memcpy_s); copies the value into a local block and hands it to vtable slot 2. Name unknown.
void* WriteSavedHavokQsTransformData(IAnimationStreamWrite* arWriteTo, const void* arSavedHavokQsTransformDataC)
{
    Block tempTransf;
    memcpy_s(&tempTransf, 48, arSavedHavokQsTransformDataC, 48);
    return arWriteTo->Slot02(&tempTransf);
}
}   // namespace ns_WriteSavedHavokQsTransformData

// @f4 0x141628220  bsanimation/BShkbAnimationGraph.cpp:542
namespace ns_ReadSavedHavokQsTransformData {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* destination, unsigned long long size, const void* source, unsigned long long count);

// src: reasoned; a 48-byte value block
struct Block {
    char data[48];
};

class IAnimationStreamRead {
public:
    virtual void Slot00();
    virtual void DoGetVersion();
    virtual void Slot02();
    virtual void Slot03(Block* block);
};

// src: CRT import (memcpy_s); reads the value through vtable slot 3 into a local block and copies it out. Name unknown.
int ReadSavedHavokQsTransformData(IAnimationStreamRead* arReadFrom, void* arSavedHavokQsTransformData)
{
    Block tempTransf;
    arReadFrom->Slot03(&tempTransf);
    return memcpy_s(arSavedHavokQsTransformData, 48, &tempTransf, 48);
}
}   // namespace ns_ReadSavedHavokQsTransformData

// @f4 0x141628260  bsanimation/BShkbAnimationGraph.cpp:552
namespace ns_WriteSavedLookAtModifierBoneData {
struct hkVector4
{
    float x;
    float y;
    float z;
    float w;
};

typedef hkVector4 hkQuaternion;

struct hkMatrix3
{
    float m00;
    float m01;
    float m02;
    float m03;
    float m10;
    float m11;
    float m12;
    float m13;
    float m20;
    float m21;
    float m22;
    float m23;
};

struct SavedLookAtModifierBoneData
{
    hkVector4 translation;       // 0x00
    hkQuaternion rotation;       // 0x10
    float f20;                   // 0x20
    float f24;                   // 0x24
    float f28;                   // 0x28
    hkMatrix3 matrix0;           // 0x2c
    hkMatrix3 matrix1;           // 0x5c
    float f8c;                   // 0x8c
    float f90;                   // 0x90
    hkMatrix3 matrix2;           // 0x94
    hkMatrix3 matrix3;           // 0xc4
    float fF4;                   // 0xf4
    float fF8;                   // 0xf8
};

struct IAnimationStreamWrite
{
    virtual void WriteBool(bool value) = 0;                                // 0x00
    virtual void WriteInt32(int32_t value) = 0;                            // 0x08
    virtual void WriteMatrix3(const hkMatrix3& value) = 0;                 // 0x10
    virtual void WriteQuaternion(const hkQuaternion& value) = 0;           // 0x18
    virtual void WriteVector4(const hkVector4& value) = 0;                 // 0x20
    virtual void WriteUnknown(const void* value) = 0;                      // 0x28
    virtual void WriteFloat(const float& value) = 0;                       // 0x30
};

// src: PC_PDB_2019 0x141628260
void WriteSavedLookAtModifierBoneData(IAnimationStreamWrite& arWriteTo, const SavedLookAtModifierBoneData& arBoneDataC)
{
    {
        hkVector4 vec;
        hkMatrix3 mat;

        memcpy_s(&vec, sizeof(vec), &arBoneDataC.translation, sizeof(vec));
        arWriteTo.WriteVector4(vec);

        memcpy_s(&vec, sizeof(vec), &arBoneDataC.rotation, sizeof(vec));
        arWriteTo.WriteQuaternion(vec);

        arWriteTo.WriteFloat(arBoneDataC.f20);
        arWriteTo.WriteFloat(arBoneDataC.f24);
        arWriteTo.WriteFloat(arBoneDataC.f28);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix0, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix1, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);

        arWriteTo.WriteFloat(arBoneDataC.f8c);
        arWriteTo.WriteFloat(arBoneDataC.f90);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix2, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);

        memcpy_s(&mat, sizeof(mat), &arBoneDataC.matrix3, sizeof(mat));
        arWriteTo.WriteMatrix3(mat);
    }

    arWriteTo.WriteFloat(arBoneDataC.fF4);
    arWriteTo.WriteFloat(arBoneDataC.fF8);
}
}   // namespace ns_WriteSavedLookAtModifierBoneData

// @f4 0x1416283d0  bsanimation/BShkbAnimationGraph.cpp:572
namespace ns_ReadSavedLookAtModifierBoneData {
class IAnimationStreamRead
{
public:
    virtual void Unk_00();
    virtual void DoGetVersion();
    virtual void Unk_02();
    virtual void ReadMatrix(void *out);
    virtual void ReadVector4(void *out);
    virtual void ReadQuaternion(void *out);
    virtual void Unk_06();
    virtual void ReadFloat(void *out);
};

struct Quad_ReadSavedLookAtModifierBoneData { uint8_t bytes[16]; };
struct Mat_ReadSavedLookAtModifierBoneData { uint8_t bytes[48]; };

inline void ReadQuat(IAnimationStreamRead *s, uint8_t *dst)
{
    Quad_ReadSavedLookAtModifierBoneData tmp;
    s->ReadQuaternion(&tmp);
    memcpy_s(dst, sizeof(tmp), &tmp, sizeof(tmp));
}

inline void ReadVec(IAnimationStreamRead *s, uint8_t *dst)
{
    Quad_ReadSavedLookAtModifierBoneData tmp;
    s->ReadVector4(&tmp);
    memcpy_s(dst, sizeof(tmp), &tmp, sizeof(tmp));
}

inline void ReadMat(IAnimationStreamRead *s, uint8_t *dst)
{
    Mat_ReadSavedLookAtModifierBoneData tmp;
    s->ReadMatrix(&tmp);
    memcpy_s(dst, sizeof(tmp), &tmp, sizeof(tmp));
}

void ReadSavedLookAtModifierBoneData(IAnimationStreamRead *arReadFrom, uint8_t *arBoneData)
{
    ReadQuat(arReadFrom, arBoneData);
    ReadVec(arReadFrom, arBoneData + 0x10);
    arReadFrom->ReadFloat(arBoneData + 0x20);
    arReadFrom->ReadFloat(arBoneData + 0x24);
    arReadFrom->ReadFloat(arBoneData + 0x28);
    ReadMat(arReadFrom, arBoneData + 0x2c);
    ReadMat(arReadFrom, arBoneData + 0x5c);
    arReadFrom->ReadFloat(arBoneData + 0x8c);
    arReadFrom->ReadFloat(arBoneData + 0x90);
    ReadMat(arReadFrom, arBoneData + 0x94);
    ReadMat(arReadFrom, arBoneData + 0xc4);
    arReadFrom->ReadFloat(arBoneData + 0xf4);
    arReadFrom->ReadFloat(arBoneData + 0xf8);
}
}   // namespace ns_ReadSavedLookAtModifierBoneData

// @f4 0x141628540  bsanimation/BShkbAnimationGraph.cpp:1198
namespace ns_AssignBoneWeights {
// The owner.  src: reasoned name
struct Self
{
    char* m_p0;  // 0x00
};

// Fills the indexed 32-bit run with the value's bits.
// src: reasoned name
void AssignBoneWeights(Self* arOutput, float afWeight, int aiNumBones)
{
    char* base = arOutput->m_p0;
    long long row = *(short*)(base + 0x32);
    long long col = *(short*)(base + 0x34);
    int* p = (int*)(base + row * 0x30 + col);

    for (int i = 0; i < aiNumBones; ++i)
        p[i] = *(int*)&afWeight;
}
}   // namespace ns_AssignBoneWeights

// @f4 0x1416296c0  bsanimation/BShkbAnimationGraph.cpp:1973
namespace ns_BShkbAnimationGraph_lambda_e1b71fb1_operator_call {
// Find functor: when the item's object at +0x20 is of the RTTI type bhkRagdollSystem_ms_RTTI (or derived from it), stores the
// object in the result slot; returns whether a result has been found.

struct NiRTTI
{
	const char* name;      // 00
	const NiRTTI* base;    // 08
};

extern NiRTTI bhkRagdollSystem_ms_RTTI;

class NiObject
{
public:
	virtual void Unk00();
	virtual void DeleteThis();
	virtual const NiRTTI* GetRTTI();  // 10
};

struct Item
{
	uint64_t unk00;    // 00
	uint64_t unk08;    // 08
	uint64_t unk10;    // 10
	uint64_t unk18;    // 18
	NiObject* object;  // 20
};

struct FindObjectFunctor
{
	bool BShkbAnimationGraph_lambda_e1b71fb1_operator_call(Item* a_item);

	NiObject** result;  // 00
};

bool FindObjectFunctor::BShkbAnimationGraph_lambda_e1b71fb1_operator_call(Item* apColObj)
{
	NiObject* object = apColObj->object;
	if (object) {
		for (const NiRTTI* rtti = object->GetRTTI(); rtti; rtti = rtti->base) {
			if (rtti == &bhkRagdollSystem_ms_RTTI) {
				*result = apColObj->object;
				break;
			}
		}
	}
	return *result != 0;
}
}   // namespace ns_BShkbAnimationGraph_lambda_e1b71fb1_operator_call

// @f4 0x1416297c0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BShkbAnimationGraph_lambda_9d03d896_operator_call {
// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool BShkbAnimationGraph_lambda_9d03d896_operator_call(HandleOwner* owner, void** aHandle)
{
    void* entry = *aHandle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData((char*)BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace ns_BShkbAnimationGraph_lambda_9d03d896_operator_call

// @f4 0x141629850  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BShkbAnimationGraph_lambda_2af8fd66_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BShkbAnimationGraph_lambda_2af8fd66_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_BShkbAnimationGraph_lambda_2af8fd66_operator_call

// @f4 0x1416298a0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BShkbAnimationGraph_lambda_2af8fd66_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BShkbAnimationGraph_lambda_2af8fd66_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BShkbAnimationGraph_lambda_2af8fd66_helper_func_cdecl

// @f4 0x141629930  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BSTTuple_BSFixedString_BSFixedString_BSScrapArrayAllocator {
class BSFixedString {
public:
    const char* m_data;

    bool operator==(const BSFixedString& a_rhs) const {
        return m_data == a_rhs.m_data;
    }
};

template <class T1, class T2>
struct BSTTuple {
    T1 First;
    T2 Second;

    bool operator==(const BSTTuple& a_rhs) const {
        return First == a_rhs.First && Second == a_rhs.Second;
    }
};


template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T& a_value);

    const T& operator[](uint32_t a_index) const {
        return reinterpret_cast<const T*>(this->data)[a_index];
    }
};

template <class T, class Allocator>
inline unsigned int Find(const BSTArray<T, Allocator>& arArray, const T& arValue)
{
    unsigned int index = (unsigned int)-1;
    for (unsigned int i = 0; i < arArray.size && index == (unsigned int)-1; ++i) {
        if (arArray[i] == arValue) {
            index = i;
        }
    }
    return index;
}

template <class T, class Allocator>
unsigned int AddUnique(BSTArray<T, Allocator>& arArray, const T& arValue);

// src: PC_PDB_2019 0x141629930
template <>
unsigned int AddUnique<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>(
    BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>& arArray,
    const BSTTuple<BSFixedString, BSFixedString>& arValue)
{
    unsigned int index = Find(arArray, arValue);
    if (index == (unsigned int)-1) {
        index = arArray.Add(arValue);
    }
    return index;
}
}   // namespace ns_AddUnique_BSTTuple_BSFixedString_BSFixedString_BSScrapArrayAllocator

// @f4 0x1416299a0  bscore/bstarrayalg.h:351
namespace ns_AddUnique_BShkbAnimationGraph {
struct AnimGraphPtr {
    void* ptr;
};

struct AnimGraphArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    uint32_t Find(const AnimGraphPtr& item) const
    {
        uint32_t index = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < base.size && index == 0xFFFFFFFFu; ++i) {
            AnimGraphPtr* entries = static_cast<AnimGraphPtr*>(allocator.data);
            if (entries[i].ptr == item.ptr) {
                index = i;
            }
        }
        return index;
    }
};

extern uint32_t BSTArray_Add_BSTSmartPointer_BShkbAnimationGraph(AnimGraphArray* self, const AnimGraphPtr& item);

uint32_t AddUnique_BShkbAnimationGraph(AnimGraphArray* arArray, const AnimGraphPtr& arValue)
{
    uint32_t index = arArray->Find(arValue);
    if (index == 0xFFFFFFFFu) {
        index = BSTArray_Add_BSTSmartPointer_BShkbAnimationGraph(arArray, arValue);
    }
    return index;
}
}   // namespace ns_AddUnique_BShkbAnimationGraph

// @f4 0x141629a00  bscore/bstbtree.h:359
namespace ns_BSTBTreePolicy_ClearEachImpl_hkbNode {
extern void BSTBTreePolicy_ClearNode_hkbNode(void* self, void* a2, void* arg, bool flag);
extern void BSTObjectArenaScrapAlloc_Deallocate(void* self, void* node);

void BSTBTreePolicy_ClearEachImpl_hkbNode(void* self, void* arFunctor, bool abFreeMemory)
{
    uint8_t* base = static_cast<uint8_t*>(self);
    BSTBTreePolicy_ClearNode_hkbNode(self, base + 0x10, arFunctor, abFreeMemory);
    if (abFreeMemory) {
        for (uint8_t* node = *reinterpret_cast<uint8_t**>(base + 0x18); node != nullptr; ) {
            uint8_t* cur = node;
            node = *reinterpret_cast<uint8_t**>(node + 0x30);
            BSTObjectArenaScrapAlloc_Deallocate(self, cur);
        }
    }
    *reinterpret_cast<uint32_t*>(base + 0x8) = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearEachImpl_hkbNode

// @f4 0x141629a60  bscore/bstbtree.h:1145
namespace ns_BSTBTreePolicy_ClearNode_hkbNode {
struct TreeNode;

struct TreeOwner {
    char field_00[0xc];
    int total;
    char field_10[8];
    TreeNode* free_list;
};

struct TreeNode {
    char field_00[0x30];
    TreeNode* children[7];
    unsigned int count;
};

extern void BSTObjectArenaScrapAlloc_Deallocate(TreeOwner* owner, TreeNode* node);

// Recursively releases a node and its children, either freeing or recycling it.
void BSTBTreePolicy_ClearNode_hkbNode(TreeOwner* owner, TreeNode** appNode, void* arFunctor, bool abFreeMemory)
{
    TreeNode* node = *appNode;
    if (node != 0) {
        unsigned int count = node->count;
        if (count != 0) {
            TreeNode** child = node->children;
            do {
                BSTBTreePolicy_ClearNode_hkbNode(owner, child, arFunctor, abFreeMemory);
                ++child;
                --count;
            } while (count != 0);
            BSTBTreePolicy_ClearNode_hkbNode(owner, child, arFunctor, abFreeMemory);
        }
        if (abFreeMemory) {
            BSTObjectArenaScrapAlloc_Deallocate(owner, node);
            owner->total -= 6;
        } else {
            node->children[0] = owner->free_list;
            node->count = 0;
            owner->free_list = node;
        }
    }
    *appNode = 0;
}
}   // namespace ns_BSTBTreePolicy_ClearNode_hkbNode

// @f4 0x141629d70  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_LoadedBehavior_8 {
void LoadedBehavior_ctor_BSLoadedBehavior_2(void* element, void* argument);

struct ElementArray
{
    uint32_t flags;
    uint8_t unknown004[4];
    void* elements;
};

void BSTArray_ConstructItems_LoadedBehavior_8(ElementArray* object, uint32_t aiStartIndex, uint32_t aiCount, void* aP0)
{
    void** elements;
    if (object->flags & 0x80000000)
        elements = &object->elements;
    else
        elements = (void**)object->elements;
    void** current = elements + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (current != NULL)
            LoadedBehavior_ctor_BSLoadedBehavior_2(current, aP0);
        ++current;
    }
}
}   // namespace ns_BSTArray_ConstructItems_LoadedBehavior_8

// @f4 0x141629e40  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_SavedLayerData {
struct SavedLayerData
{
    void* LayersGeneratorName;
    uint32_t OnFraction;
    uint8_t FadingState;
};

struct StringOwner
{
    void* unk00;
    SavedLayerData* slots;
};

void BSFixedString_ctor_2(SavedLayerData* destination, const SavedLayerData* source);

void BSTArray_ConstructItems_SavedLayerData(StringOwner* owner, uint32_t aiStartIndex, uint32_t aiCount, const SavedLayerData* aP0)
{
    SavedLayerData* slot = &owner->slots[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        if (slot != 0)
        {
            BSFixedString_ctor_2(slot, aP0);
            slot->OnFraction = aP0->OnFraction;
            slot->FadingState = aP0->FadingState;
        }
        ++slot;
    }
}
}   // namespace ns_BSTArray_ConstructItems_SavedLayerData

// @f4 0x141629ea0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_SavedLookAtModifierBoneData {
namespace BShkbUtils {

struct SavedHavokVectorData {
    float x;
    float y;
    float z;
    float w;
};

struct SavedHavokQuaternionData {
    float x;
    float y;
    float z;
    float w;
};

struct SavedHavokQsTransformData {
    SavedHavokVectorData Translation;
    SavedHavokQuaternionData Rotation;
    SavedHavokVectorData Scale;
};

// The saved state of one bone of a look-at modifier.
struct SavedLookAtModifierBoneData {
    SavedHavokVectorData CurrentFwdAxisLS;
    SavedHavokQuaternionData CurrentRotMS;
    float fCurrentGain;
    float fDefaultOffsetFwd;
    float fDefaultOffsetVert;
    SavedHavokQsTransformData CustomRefTransformMS;
    SavedHavokQsTransformData CustomRefTransformLS;
    float fCustomOffsetFwd;
    float fCustomOffsetVert;
    SavedHavokQsTransformData CurrentRefTransformMS;
    SavedHavokQsTransformData CurrentRefTransformLS;
    float fCurrentOffsetFwd;
    float fCurrentOffsetVert;
};

} // namespace BShkbUtils

// An array buffer taken from the thread's scrap heap.
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    unsigned int uiBufferSize;
};

template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    template <class Arg>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, Arg aP0);

    unsigned int uiSize;
};

// Copy-constructs aiCount items from aP0 starting at aiStartIndex.  src: PC_PDB_2019 0x141629ea0
template <>
template <>
void BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>::ConstructItems<const BShkbUtils::SavedLookAtModifierBoneData&>(
    unsigned int aiStartIndex, unsigned int aiCount, const BShkbUtils::SavedLookAtModifierBoneData& aP0)
{
    BShkbUtils::SavedLookAtModifierBoneData* pItem = static_cast<BShkbUtils::SavedLookAtModifierBoneData*>(pBuffer) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i, ++pItem)
        ::new (pItem) BShkbUtils::SavedLookAtModifierBoneData(aP0);
}
}   // namespace ns_BSTArray_ConstructItems_SavedLookAtModifierBoneData

// @f4 0x14162a0a0  bscore/BSTArray.inl:166
namespace ns_BSTArray_CopyTo_BShkbUtils {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable[];
extern const void* BSTArrayBase_IAllocatorFunctor_vftable[];


// The scrap-heap block of a BSScrapArray.  src: PC_PDB_2019 (layout)
class BSScrapArrayAllocator {
public:
    ScrapHeap* pScrapHeap;
    void* pBuffer;
    uint32_t uiAllocSize;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown_Functor {
    const void* const* vtable;
    BSScrapArrayAllocator* allocator;
};

// BSTArrayBase::SetAllocSize.  src: f4decomp_symbols.json
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown_Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

namespace BShkbUtils {
    // A saved hkVector4.  src: PC_PDB_2019 BShkbUtils::SavedLookAtModifierBoneData (field type)
    struct SavedHavokVectorData {
        float x;
        float y;
        float z;
        float w;
    };

    // A saved hkQuaternion.  src: PC_PDB_2019 BShkbUtils::SavedLookAtModifierBoneData (field type)
    struct SavedHavokQuaternionData {
        float x;
        float y;
        float z;
        float w;
    };

    // A saved hkQsTransform: translation, rotation and scale.  src: PC_PDB_2019 (field type)
    struct SavedHavokQsTransformData {
        SavedHavokVectorData Translation;
        SavedHavokQuaternionData Rotation;
        SavedHavokVectorData Scale;
    };

    // The saved state of one look-at bone.  src: PC_PDB_2019 BShkbUtils::SavedLookAtModifierBoneData
    struct SavedLookAtModifierBoneData {
        SavedHavokVectorData CurrentFwdAxisLS;
        SavedHavokQuaternionData CurrentRotMS;
        float fCurrentGain;
        float fDefaultOffsetFwd;
        float fDefaultOffsetVert;
        SavedHavokQsTransformData CustomRefTransformMS;
        SavedHavokQsTransformData CustomRefTransformLS;
        float fCustomOffsetFwd;
        float fCustomOffsetVert;
        SavedHavokQsTransformData CurrentRefTransformMS;
        SavedHavokQsTransformData CurrentRefTransformLS;
        float fCurrentOffsetFwd;
        float fCurrentOffsetVert;
    };
}

// A position in the array.
template <class T>
class Unknown_Iterator {
public:
    explicit Unknown_Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown_Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown_Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray<BShkbUtils::SavedLookAtModifierBoneData, BSScrapArrayAllocator>.  src: PC_PDB_2019 0x14162a0a0
class Unknown : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    typedef BShkbUtils::SavedLookAtModifierBoneData Item;

    Item* Data() const { return static_cast<Item*>(pBuffer); }

    Unknown_Iterator<const Item> begin() const
    {
        const Item* first = nullptr;
        if (size) {
            first = Data();
        }
        return Unknown_Iterator<const Item>(first);
    }
    Unknown_Iterator<const Item> end() const
    {
        const Item* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = Data() + size;
        }
        return Unknown_Iterator<const Item>(last);
    }

    void Add(const Item& item)
    {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), uiAllocSize, sizeof(Item));
        functor.vtable = BSTArrayBase_IAllocatorFunctor_vftable;
        if (index != 0xffffffff) {
            BSTArray_ConstructItems_SavedLookAtModifierBoneData(index, 1, item);
        }
    }

    // BSTArray::SetSize.  src: f4decomp_symbols.json
    bool BSTArray_SetSize_BShkbUtils(uint32_t count);

    // CopyTo: copies every item into arDestArray, growing it when it is shorter.  src: PC_PDB_2019 0x14162a0a0
    bool BSTArray_CopyTo_BShkbUtils(Unknown& arDestArray) const;

private:
    // Copy-constructs count items from item at index.  src: f4decomp_symbols.json (BSTArray::ConstructItems)
    void BSTArray_ConstructItems_SavedLookAtModifierBoneData(uint32_t index, uint32_t count, const Item& item);
};

bool Unknown::BSTArray_CopyTo_BShkbUtils(Unknown& arDestArray) const
{
    if (arDestArray.size >= size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            arDestArray.Data()[i++] = item;
        }
        arDestArray.BSTArray_SetSize_BShkbUtils(size);
        return true;
    }
    if (arDestArray.uiAllocSize < size) {
        Unknown_Functor functor;
        functor.vtable = BSTArrayAllocatorFunctor_BSScrapArrayAllocator_vftable;
        functor.allocator = &arDestArray;
        if (!BSTArrayBase_SetAllocSize(&arDestArray, functor, arDestArray.uiAllocSize, size, sizeof(Item))) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = arDestArray.size;
    for (auto& item : *this) {
        if (i < count) {
            arDestArray.Data()[i++] = item;
        } else {
            arDestArray.Add(item);
        }
    }
    return true;
}
}   // namespace ns_BSTArray_CopyTo_BShkbUtils

// @f4 0x14162a3b0  bscore/BSTObjectArena.h:259
namespace ns_BSTObjectArena_CopyTo_LoadedBehavior {
class hkbBehaviorGraph;

template <class T>
struct BSTSmartPointerHavokRefCount;

// src: PC_PDB_2019 (BSTSmartPointer<T, RefManager>; operator= is out of line, 0x1416391f0)
template <class T, template <class> class RefManager>
class BSTSmartPointer
{
public:
    const BSTSmartPointer& operator=(const BSTSmartPointer& arRHS);

    T* pPtr;
};

// src: PC_PDB_2019 (LoadedBehavior: the loaded behavior graph)
struct LoadedBehavior
{
    BSTSmartPointer<hkbBehaviorGraph, BSTSmartPointerHavokRefCount> spBehaviorGraph;
};


// A heap allocator with a local buffer of N bytes, used until the array outgrows it (top bit of the size).
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return (uiAllocSize & 0x80000000) ? cLocalBuffer : pHeapBuffer; }
    uint32_t QAllocSize() const { return uiAllocSize & 0x7FFFFFFF; }

    uint32_t uiAllocSize;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }
    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    // Grows the buffer to hold auiCount items.
    bool Reserve(uint32_t auiCount)
    {
        const uint32_t uiCapacity = this->QAllocSize();
        return uiCapacity >= auiCount || BSTArrayBase::SetAllocSize(BSTArrayAllocatorFunctor<Allocator>(this), uiCapacity, auiCount, sizeof(T));
    }
};

template <class T, class Alloc, unsigned int N>
class BSTObjectArena : public Alloc
{
public:
    struct Page
    {
        T aItems[N];
        Page* pNext;
    };

    class const_iterator
    {
    public:
        const_iterator(const T* apCurrent, const Page* apPage) : pCurrent(apCurrent), pPage(apPage) {}
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const_iterator& operator++()
        {
            const T* pPageEnd = pPage->aItems + N;
            ++pCurrent;
            if (pCurrent >= pPageEnd) {
                pPage = pPage->pNext;
                if (pPage)
                    pCurrent = pPage->aItems;
            }
            return *this;
        }
        const T& operator*() const { return *pCurrent; }
        const T* pCurrent;
        const Page* pPage;
    };

    const_iterator end() const
    {
        const T* p = reinterpret_cast<const T*>(pCurrAddPos);
        if (pCurr) {
            if (p >= pCurr->aItems + N && pCurr->pNext)
                p = pCurr->pNext->aItems;
        }
        return const_iterator(p, 0);
    }

    const_iterator begin() const
    {
        return pCurrHeadPos == pCurrAddPos ? end() : const_iterator(pHead ? reinterpret_cast<const T*>(pCurrHeadPos) : 0, pHead);
    }

    template <class A>
    bool CopyTo(BSTArray<T, A>& arDestArray) const;

    Page* pHead;          // +08
    Page** ppTail;        // +10
    Page* pCurr;          // +18
    Page* pAvail;         // +20
    char* pCurrAddPos;    // +28
    char* pCurrHeadPos;   // +30
    unsigned int Size;    // +38
};

// src: PC_PDB_2019 0x14162a3b0
template <>
template <>
bool BSTObjectArena<LoadedBehavior, BSTObjectArenaScrapAlloc, 32>::CopyTo<BSTSmallArrayHeapAllocator<8> >(BSTArray<LoadedBehavior, BSTSmallArrayHeapAllocator<8> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= Size)
    {
        uint32_t uiIndex = 0;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
            arDestArray[uiIndex++] = *kIter;
        arDestArray.SetSize(Size);
        bResult = true;
    }
    else if (arDestArray.Reserve(Size))
    {
        uint32_t uiIndex = 0;
        const uint32_t uiDestSize = arDestArray.size;
        for (const_iterator kIter = begin(), kEnd = end(); kIter != kEnd; ++kIter)
        {
            if (uiIndex < uiDestSize)
                arDestArray[uiIndex++] = *kIter;
            else
                arDestArray.Add(*kIter);
        }
        bResult = true;
    }
    return bResult;
}
}   // namespace ns_BSTObjectArena_CopyTo_LoadedBehavior

// @f4 0x14162a600  bscore/bstarrayalg.h:197
namespace ns_Find_PushediStateInfo {
namespace BShkbAnimationGraph {
struct PushediStateInfo {
    uint64_t state;
    uint32_t priority;
    uint32_t pad10;
};
}

struct BSTTupleIntPushediStateInfo {
    int First;
    uint8_t pad04[4];
    BShkbAnimationGraph::PushediStateInfo Second;
};

namespace {
struct iStateComparison {
};
}

struct StateInfoArray {
    uint32_t capacityAndFlags;   // 0x00
    uint32_t pad04;              // 0x04
    uint8_t data[8];             // 0x08
    uint32_t pad10[4];           // 0x10
    uint32_t size;               // 0x20
    uint32_t pad24;              // 0x24
};

// src: PC_PDB_2019 0x14162a600
unsigned int Find(StateInfoArray const& arArray, BSTTupleIntPushediStateInfo const& arValue, unsigned int aiStartIndex, iStateComparison const& arFunctor)
{
    unsigned int result = 0xffffffffu;
    for (unsigned int index = aiStartIndex; index < arArray.size && result == 0xffffffffu; ++index) {
        BSTTupleIntPushediStateInfo* entries = (arArray.capacityAndFlags & 0x80000000u) ? (BSTTupleIntPushediStateInfo*)((uint8_t*)&arArray + 8) : *(BSTTupleIntPushediStateInfo**)((uint8_t*)&arArray + 8);
        const BSTTupleIntPushediStateInfo& item = entries[index];
        if (item.First == arValue.First && item.Second.priority == arValue.Second.priority && item.Second.state == arValue.Second.state)
            result = index;
    }
    return result;
}
}   // namespace ns_Find_PushediStateInfo

// @f4 0x14162a680  bscore/bstarrayalg.h:197
namespace ns_Find_BSTTuple_BSFixedString_ArrayEqualFunctor_BSScrapArrayAllocator {
struct Entry
{
    uint64_t first;
    uint64_t second;
};

struct Container
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t first;
    uint64_t second;
};

int Find_BSTTuple_BSFixedString_ArrayEqualFunctor_BSScrapArrayAllocator(Container* arArray, SearchValue* arValue, uint32_t aiStartIndex)
{
    uint32_t count = arArray->count;
    int result = -1;
    while (aiStartIndex < count)
    {
        if (result != -1)
            break;
        if (arArray->entries[aiStartIndex].first == arValue->first &&
            arArray->entries[aiStartIndex].second == arValue->second)
            result = (int)aiStartIndex;
        ++aiStartIndex;
    }
    return result;
}
}   // namespace ns_Find_BSTTuple_BSFixedString_ArrayEqualFunctor_BSScrapArrayAllocator

// @f4 0x14162a6e0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTTuple_BSFixedString_BSScrapArrayAllocator_BSTArray {
struct Key
{
    uint64_t a;
    uint64_t b;
};

struct KeyArray
{
    char pad00[8];
    Key* data;        // 0x08
    char pad10[8];
    uint32_t size;              // 0x18

    uint32_t Find_BSTTuple_BSFixedString_BSScrapArrayAllocator_BSTArray(const Key* key);
};

uint32_t KeyArray::Find_BSTTuple_BSFixedString_BSScrapArrayAllocator_BSTArray(const Key* arValue)
{
    uint32_t found = 0xffffffff;
    for (uint32_t i = 0; i < size && found == 0xffffffff; ++i)
    {
        if (data[i].a == arValue->a && data[i].b == arValue->b)
            found = i;
    }
    return found;
}
}   // namespace ns_Find_BSTTuple_BSFixedString_BSScrapArrayAllocator_BSTArray

// @f4 0x14162a740  bscore/bstarrayalg.h:197
namespace ns_Find_BSTSmartPointer_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_BSTSmartPointer_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor(BSTPointerArray* arArray, void* const* arValue, uint32_t aiStartIndex) {
    int32_t index = -1;
    for (uint32_t i = aiStartIndex; i < arArray->base.size && index == -1; ++i) {
        if (static_cast<void**>(arArray->allocator.data)[i] == *arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTSmartPointer_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount_ArrayEqualFunctor

// @f4 0x14162a790  bscore/bstarrayalg.h:220
namespace ns_Find_BSTSmartPointer_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount_BSTArray {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTSmartPointer_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount_BSTArray(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTSmartPointer_BShkbAnimationGraph_BSTSmartPointerIntrusiveRefCount_BSTArray

// @f4 0x14162a7e0  bscore/bstarrayalg.inl:262
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_int_BShkbAnimationGraph_BShkbAnimationGraph {
struct PushediStateInfo
{
    uint64_t stateData[2];
};

struct StateTuple
{
    int First;
    PushediStateInfo Second;
};

template <unsigned Bytes>
class BSTSmallArrayHeapAllocator
{
protected:
    const void* GetData() const
    {
        return capacityAndFlags & 0x80000000u ? inlineStorage : data;
    }

private:
    uint32_t capacityAndFlags;
    union
    {
        uint8_t inlineStorage[Bytes];
        void* data;
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->GetData())[index];
    }
};

struct iStateReverseSortingFunctor
{
    int operator()(const StateTuple& left, const StateTuple& right) const
    {
        if (left.First < right.First)
            return 1;
        if (right.First >= left.First)
            return 0;
        return -1;
    }
};

unsigned int FindFirstGreaterEqualSorted_BSTTuple_int_BShkbAnimationGraph_BShkbAnimationGraph(
    const BSTArray<StateTuple, BSTSmallArrayHeapAllocator<24> >& arArray,
    const StateTuple& arValue, const iStateReverseSortingFunctor& arFunctor)
{
    unsigned int found = 0xffffffffu;
    if (arArray.size == 0) {
        found = 0;
    } else {
        int low = 0;
        int high = static_cast<int>(arArray.size) - 1;
        while (low <= high && found == 0xffffffffu) {
            const int middle = low + ((high - low) >> 1);
            const int result = arFunctor(arValue, arArray[middle]);
            if (result < 0)
                high = middle - 1;
            else if (result > 0)
                low = middle + 1;
            else
                found = static_cast<unsigned int>(middle);
        }
        if (found == 0xffffffffu)
            found = static_cast<unsigned int>(low);
    }
    return found;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_int_BShkbAnimationGraph_BShkbAnimationGraph

// @f4 0x14162a870  bscore/bstarrayalg.inl:210
namespace ns_FindFirstGreaterEqualSorted_BSTTuple_int_BShkbAnimationGraph_BShkbAnimationGraph_2 {
// src: PC_PDB_2019 0x14162a870
// Binary search (FindFirstGreaterEqualSorted) over a reverse-sorted small array of iState entries.

struct PushediStateInfo
{
    uint64_t pStateMachine;
    uint64_t field08;
};

struct StateTuple
{
    int First;
    int pad04;
    PushediStateInfo Second;
};

struct SmallStateArray
{
    uint32_t uiCapacityAndFlags;
    uint32_t pad04;
    union
    {
        StateTuple* pHeap;
        uint8_t kLocal[24];
    };
    uint32_t uiSize;

    const StateTuple* GetData() const
    {
        return (uiCapacityAndFlags & 0x80000000u)
            ? reinterpret_cast<const StateTuple*>(kLocal)
            : pHeap;
    }

    const StateTuple& operator[](uint32_t i) const
    {
        return GetData()[i];
    }
};

struct iStateReverseSortingFunctor
{
    int operator()(const StateTuple& a, const StateTuple& b) const
    {
        if (a.First < b.First)
            return 1;
        if (b.First >= a.First)
            return 0;
        return -1;
    }
};

unsigned int FindFirstGreaterEqualSorted_BSTTuple_int_BShkbAnimationGraph_BShkbAnimationGraph_2(const SmallStateArray& arArray, const StateTuple& arValue, const iStateReverseSortingFunctor& arFunctor, bool& arbFoundExact)
{
    arbFoundExact = false;
    int iFound = -1;
    int iLow = 0;
    if (arArray.uiSize == 0) {
        iFound = iLow;
    } else {
        int iHigh = static_cast<int>(arArray.uiSize) - 1;
        while (iLow <= iHigh && iFound == -1) {
            const int iMid = iLow + ((iHigh - iLow) >> 1);
            const int iCmp = arFunctor(arValue, arArray[iMid]);
            if (iCmp < 0)
                iHigh = iMid - 1;
            else if (iCmp > 0)
                iLow = iMid + 1;
            else {
                iFound = iMid;
                arbFoundExact = true;
            }
        }
        if (iFound == -1)
            iFound = iLow;
    }
    return iFound;
}
}   // namespace ns_FindFirstGreaterEqualSorted_BSTTuple_int_BShkbAnimationGraph_BShkbAnimationGraph_2

// @f4 0x14162a940  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_NonTransControllerSyncFunctor {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};


// A controller that runs outside the bone transforms.  src: PC_PDB_2019 (class name).  Reasoned virtual functions.
class BShkNonTransformController {
public:
    virtual ~BShkNonTransformController();
    virtual void Reset();
    virtual void SyncOutput(hkbGeneratorOutput& arOutput);
};

// src: PC_PDB_2019 (class and field names)
class NonTransControllerSyncFunctor {
public:
    BSContainer::ForEachResult operator()(BShkNonTransformController* apController)
    {
        if (apController) {
            apController->SyncOutput(rOutput);
        }
        return BSContainer::Continue;
    }

    hkbGeneratorOutput& rOutput;
};

// src: PC_PDB_2019 0x14162a940
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>::ForEach(NonTransControllerSyncFunctor&);
}   // namespace ns_BSTArray_ForEach_NonTransControllerSyncFunctor

// @f4 0x14162a9a0  bscore/BSTArray.h:676
namespace ns_BSTArray_ForEach_NonTransControllerTargetFinder {
namespace BSContainer {
    enum ForEachResult {
        Stop,
        Continue
    };
}


// src: PC_PDB_2019 (class and member names)
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data)); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(this->data) + size); }

    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};


// src: Havok SDK (class and member names).  Only the float slot names are used here.
class hkaSkeleton {
public:
    hkUint8 m_unk00[0x58];
    hkArray<const char*> m_floatSlots;   // hkStringPtr: one tagged char pointer each
};

// A controller that runs outside the bone transforms.  src: PC_PDB_2019 (class and member names).  Reasoned fields.
class BShkNonTransformController {
public:
    // What a controller is built from: the float slot name it drives and the scene root.
    class ConstructionInfo {
    public:
        struct Target {
            uint8_t unk00[0x4c];
        };

        const char* const* pSlotName;
        NiAVObject* pRoot;
        uint8_t unk10[0x54 - 0x10];
        Target kTarget;

    protected:
        friend class NonTransControllerTargetFinder;
        void ParseName();
    };

    virtual ~BShkNonTransformController();
    virtual void Reset();
    virtual void SyncOutput(void* apOutput);
    virtual void FindTarget(ConstructionInfo::Target& arTarget, NiAVObject* apRoot);

    int iFloatSlot;
};

// src: PC_PDB_2019 (class and field names)
class NonTransControllerTargetFinder {
public:
    BSContainer::ForEachResult operator()(BShkNonTransformController* apController)
    {
        if (apController && static_cast<unsigned int>(apController->iFloatSlot) < uiFloatSlots) {
            BShkNonTransformController::ConstructionInfo kInfo;
            kInfo.pSlotName = &pSkeleton->m_floatSlots[apController->iFloatSlot];
            kInfo.ParseName();
            kInfo.pRoot = pRoot;
            apController->FindTarget(kInfo.kTarget, kInfo.pRoot);
        }
        return BSContainer::Continue;
    }

    hkRefPtr<const hkaSkeleton> pSkeleton;
    NiAVObject* pRoot;
    unsigned int uiFloatSlots;
};

// src: PC_PDB_2019 0x14162a9a0
template <class T, class Allocator>
template <class F>
BSContainer::ForEachResult BSTArray<T, Allocator>::ForEach(F& functor)
{
    auto current = begin();
    const auto last = end();
    BSContainer::ForEachResult result = BSContainer::Continue;
    for (; current != last; ++current) {
        result = functor(*current);
        if (result != BSContainer::Continue) {
            break;
        }
    }
    return result;
}

template BSContainer::ForEachResult BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>::ForEach(NonTransControllerTargetFinder&);
}   // namespace ns_BSTArray_ForEach_NonTransControllerTargetFinder

// @f4 0x14162aba0  bscore/BSTScatterTable.h:1520
namespace ns_BSTScatterTableBase_ForEachImpl_SaveVariablesFunctor {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A hash table: variable names to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class VariableTable {
public:
    struct Entry {
        BSFixedString key;
        int32_t value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<`anonymous_namespace'::SaveVariablesFunctor>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_SaveVariablesFunctor(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

namespace {
// Saves each variable.  src: modding community (Buffout 4 PDB, name)
struct SaveVariablesFunctor {
    // SaveVariablesFunctor::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult SaveVariablesFunctor_operator_call(BSFixedString& key, int32_t value);

    BSContainer::ForEachResult operator()(BSFixedString& key, int32_t& value) { return SaveVariablesFunctor_operator_call(key, value); }
};
}

// Calls the functor on each used entry until it says to stop.
template <>
void VariableTable::BSTScatterTableBase_ForEachImpl_SaveVariablesFunctor<SaveVariablesFunctor>(SaveVariablesFunctor& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_SaveVariablesFunctor

// @f4 0x14162ad10  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_ClipGeneratorSaveData {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

class BSFixedString {
public:
    BSFixedString& operator=(const BSFixedString& other);
    bool operator==(const BSFixedString& other) const { return data == other.data; }

private:
    const void* data;
};

class BGSMaterialSwap {
public:
    struct Entry {
        BSFixedString material;
        float colorRemappingIndex;
    };
};


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Storage, class Hash, class Allocator,
          unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;

public:
    template <class Value>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Value& aValue) const;

private:
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* result = nullptr;
        if (apTable) {
            const Entry* entry = apTable + (auiHashValue & (uiSize - 1));
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage>
    ScatterEntry;
typedef BSTScatterTableTraits<BSFixedString, BGSMaterialSwap::Entry, BSTScatterTableDefaultKVStorage,
                             BSTScatterTableDefaultHashPolicy<BSFixedString>,
                             BSTScatterTableHeapAllocator<ScatterEntry>, 8> ScatterTraits;

// src: PC_PDB_2019 0x14162ad10
template <>
template <>
bool BSTScatterTableKernel<ScatterTraits>::GetAt(const ScatterEntry* apTable, unsigned int auiHashValue,
                                                const BSFixedString& aKey, BGSMaterialSwap::Entry& aValue) const
{
    const ScatterEntry* entry = FindEntry(apTable, auiHashValue, aKey);
    const bool found = entry != nullptr;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_ClipGeneratorSaveData

// @f4 0x14162ada0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_SavedDirectAtModifierData {
// src: PC_PDB_2019 0x14162ada0
// BSTScatterTableKernel<BSFixedString -> BShkbUtils::SavedDirectAtModifierData>::GetAt<SavedDirectAtModifierData>
// (BSAnimation/BShkbAnimationGraph.cpp): finds the key's entry and copies its value out; true when found.

namespace BSStringPool
{
    struct Entry;
}

// src: PC_PDB_2019 (BSFixedString, reduced: pooled strings compare by entry)
class BSFixedString
{
public:
    bool operator==(const BSFixedString& rhs) const { return pData == rhs.pData; }

    BSStringPool::Entry* pData;
};

namespace BShkbUtils
{
    // src: PC_PDB_2019 (BShkbUtils::SavedHavokVectorData)
    struct SavedHavokVectorData
    {
        float x;
        float y;
        float z;
        float w;
    };

    // src: PC_PDB_2019 (BShkbUtils::SavedHavokQsTransformData, 0x30 bytes: translation, rotation, scale)
    struct SavedHavokQsTransformData
    {
        SavedHavokVectorData Translation;
        SavedHavokVectorData Rotation;
        SavedHavokVectorData Scale;
    };

    // src: PC_PDB_2019 (BShkbUtils::SavedDirectAtModifierData)
    struct SavedDirectAtModifierData
    {
        bool bFirstModify;                                  // 00
        float fHeadingOffset;                               // 04
        float fPitchOffset;                                 // 08
        bool bUseSourceBonePoseCapture;                     // 0c
        float fSourceBonePoseGain;                          // 10
        SavedHavokQsTransformData SourceBonePoseCapture;    // 14
        SavedHavokQsTransformData SourceBonePose;           // 44
        SavedHavokVectorData SourceBoneDirWS;               // 74
        bool SnapToTarget;                                  // 84
    };
}

// src: PC_PDB_2019 (BSTScatterTable building blocks)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef HashPolicy hash_policy;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::entry_type entry_type;

    const entry_type* GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& aKey) const
    {
        const entry_type* pResult = 0;
        if (apTable)
        {
            const entry_type* pEntry = &apTable[auiHashValue & (uiSize - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->key == aKey)
                    {
                        pResult = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pTerminator);
            }
        }
        return pResult;
    }

    template <class V>
    bool GetAt(const entry_type* apTable, unsigned int auiHashValue, const key_type& aKey, V& aValue) const
    {
        const entry_type* pEntry = GetAt(apTable, auiHashValue, aKey);
        bool bFound = pEntry != 0;
        if (bFound)
            aValue = pEntry->value;
        return bFound;
    }

    unsigned int uiSize;           // 04
    unsigned int uiFree;           // 08
    unsigned int uiLastFree;       // 0c
    entry_type* pTerminator;       // 10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedDirectAtModifierData,
                                                                                 BSTScatterTableDefaultKVStorage> >,
                              8>
    SavedDirectAtModifierTableTraits;

template bool BSTScatterTableKernel<SavedDirectAtModifierTableTraits>::GetAt<BShkbUtils::SavedDirectAtModifierData>(
    const SavedDirectAtModifierTableTraits::entry_type* apTable, unsigned int auiHashValue, const BSFixedString& aKey,
    BShkbUtils::SavedDirectAtModifierData& aValue) const;
}   // namespace ns_BSTScatterTableKernel_GetAt_SavedDirectAtModifierData

// @f4 0x14162aea0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph {
struct TextPart;
void BSTArray_CopyTo_BShkbUtils(const TextPart* source, TextPart* destination) throw();

// A part of a value that is copied by the engine's own code.
struct TextPart {
    TextPart& operator=(const TextPart& other) throw()
    {
        BSTArray_CopyTo_BShkbUtils(&other, this);
        return *this;
    }

    uint64_t storage[4];
};

// What the table stores for a key.
struct SavedLookAtModifierData {
    uint8_t flag0;
    uint8_t flag1;
    uint8_t flag2;
    uint32_t number;
    uint8_t flag3;
    TextPart first;
    TextPart second;
};

// A slot of the table: the key, the value and the chain link (null while the slot is free).
struct TableEntry {
    uint64_t key;
    SavedLookAtModifierData value;
    TableEntry* next;
};

// The bookkeeping of a scatter table.  src: modding community (BSTScatterTable field names)
struct ScatterTableState {
    TableEntry* Find(TableEntry* entries, uint32_t hash, const uint64_t& key) const throw()
    {
        TableEntry* found = 0;
        if (entries) {
            TableEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        return found;
    }

    bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph(TableEntry* entries, uint32_t hash, const uint64_t& key, SavedLookAtModifierData* value) const throw();

    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    TableEntry* sentinel;
};

// Looks the key up and copies its value out; false when the key is not in the table.
bool ScatterTableState::BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph(TableEntry* apTable, uint32_t auiHashValue, const uint64_t& aKey, SavedLookAtModifierData* aValue) const throw()
{
    TableEntry* found = Find(apTable, auiHashValue, aKey);
    bool present = found != 0;
    if (present) {
        *aValue = found->value;
    }
    return present;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph

// @f4 0x14162af60  bscore/BSTScatterTable.h:342
struct HashEntry5 {
    void* key;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    HashEntry5* next;
};

struct HashTable5 {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry5* end;
};

struct Payload5 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    uint32_t d;
    uint32_t e;
};

bool BSTScatterTableKernel_GetAt_SavedPoseMatchingGenData(HashTable5* table, HashEntry5* buckets, uint32_t hash, void** key, Payload5* out)
{
    HashEntry5* found = 0;
    if (buckets != 0) {
        HashEntry5* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        out->a = found->unk08;
        out->b = found->unk0c;
        out->c = found->unk10;
        out->d = found->unk14;
        out->e = found->unk18;
    }
    return ok;
}

// @f4 0x14162aff0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3 {
struct Entry
{
    uint64_t key;                     // 0x00
    char name[8];                     // 0x08
    uint64_t data;                    // 0x10
    uint32_t dword18;                 // 0x18
    uint16_t w1c;                     // 0x1c
    uint16_t w1e;                     // 0x1e
    uint16_t w20;                     // 0x20
    uint16_t w22;                     // 0x22
    char pad24[4];
    Entry* next;            // 0x28
};

struct Table
{
    uint32_t pad00;
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry* sentinel;        // 0x10
};

struct SavedStateMachineData
{
    char name[8];                     // 0x00
    uint64_t data;                    // 0x08
    uint32_t dword10;                 // 0x10
    uint16_t w14;                     // 0x14
    uint16_t w16;                     // 0x16
    uint16_t w18;                     // 0x18
    uint16_t w1a;                     // 0x1a
};

void* BSFixedString_operator_assign(void* dst, void* src) throw();

static Entry* Find(Table* table, Entry* entries, uint32_t hash, const uint64_t* key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

bool BSTScatterTableKernel_GetAt_SavedStateMachineData(Table* table, Entry* apTable, uint32_t auiHashValue, const uint64_t* aKey, SavedStateMachineData* aValue)
{
    Entry* found = Find(table, apTable, auiHashValue, aKey);
    bool ok = found != 0;
    if (ok)
    {
        BSFixedString_operator_assign(aValue, found->name);
        aValue->data = found->data;
        aValue->dword10 = found->dword18;
        aValue->w14 = found->w1c;
        aValue->w16 = found->w1e;
        aValue->w18 = found->w20;
        aValue->w1a = found->w22;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3

// @f4 0x14162b0b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_SavedSyncClipGenData {
// src: PC_PDB_2019 0x14162b0b0
typedef unsigned int UInt32;
typedef unsigned long long UInt64;

struct BSStringPool { struct Entry; };

class BSFixedString
{
public:
	BSStringPool::Entry* pData;

	bool operator==(const BSFixedString& arRHS) const { return pData == arRHS.pData; }
};

namespace BShkbUtils
{
	struct SavedHavokQsTransformData
	{
		float fRotation[4];
		float fTranslation[4];
		float fScale[4];
	};

	struct SavedSyncClipGenData
	{
		SavedHavokQsTransformData StartWS;
		SavedHavokQsTransformData StartMS;
		SavedHavokQsTransformData EndWS;
		float fCurrentLerp;
		bool bLeadChar;
		bool bAtMark;
	};
}

template <class TKey> struct BSTScatterTableDefaultHashPolicy {};

template <class TKey, class TValue, class TStorage>
struct BSTScatterTableEntry
{
	TKey key;
	TValue value;
	BSTScatterTableEntry<TKey, TValue, TStorage>* pNext;
};

template <class TKey, class TValue, class TStorage, class THashPolicy, class TAllocator, int N>
struct BSTScatterTableTraits {};

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage> SyncClipEntry;

template <class TTraits>
class BSTScatterTableKernel
{
public:
	template <class TValue>
	bool GetAt(const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* apTable,
		UInt32 auiHashValue, const BSFixedString& aKey, TValue& aValue) const;

	UInt32 uiUnk0;
	UInt32 uiSize;
	UInt32 uiFree;
	UInt32 uiLastFree;
	SyncClipEntry* pTerminator;
};

extern "C" void* memcpy(void*, const void*, UInt64);

template <class TTraits>
template <class TValue>
bool BSTScatterTableKernel<TTraits>::GetAt(
	const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* apTable,
	UInt32 auiHashValue, const BSFixedString& aKey, TValue& aValue) const
{
	const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* pEntry = 0;

	if (apTable)
	{
		const BSTScatterTableEntry<BSFixedString, TValue, BSTScatterTableDefaultKVStorage>* pFound =
			&apTable[auiHashValue & (uiSize - 1)];

		if (pFound != 0 && pFound->pNext != 0)
		{
			do
			{
				if (pFound->key == aKey)
				{
					pEntry = pFound;
					break;
				}

				pFound = pFound->pNext;
			}
			while (pFound != 0 && pFound != pTerminator);
		}
	}

	bool bFound = pEntry != 0;

	if (bFound)
		memcpy(&aValue, &pEntry->value, sizeof(TValue));

	return bFound;
}

typedef BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedSyncClipGenData,
	BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
	BSTScatterTableScrapAllocator<SyncClipEntry>, 8> > SyncClipKernel;

template bool SyncClipKernel::GetAt<BShkbUtils::SavedSyncClipGenData>(
	const SyncClipEntry*, UInt32, const BSFixedString&, BShkbUtils::SavedSyncClipGenData&) const;
}   // namespace ns_BSTScatterTableKernel_GetAt_SavedSyncClipGenData

// @f4 0x14162b1b0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_SavedTweenerModifierData {
struct HashEntry {
    uint64_t key;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint32_t unk38;
    uint32_t unk3c;
    uint32_t unk40;
    uint32_t unk44;
    uint32_t unk48;
    uint32_t unk4c;
    uint32_t unk50;
    uint32_t unk54;
    uint32_t unk58;
    uint32_t unk5c;
    uint32_t unk60;
    uint32_t unk64;
    uint32_t unk68;
    uint32_t unk6c;
    HashEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t bucketCount;
    uint32_t unk08;
    uint32_t unk0c;
    HashEntry* end;
};

struct SavedTweenerModifierData {
    uint32_t data[24];
};

bool BSTScatterTableKernel_GetAt_SavedTweenerModifierData(HashTable* table, HashEntry* apTable, uint32_t auiHashValue, uint64_t* aKey, SavedTweenerModifierData* aValue)
{
    HashEntry* found = 0;
    if (apTable != 0) {
        HashEntry* entry = &apTable[(table->bucketCount - 1) & auiHashValue];
        if (entry != 0 && entry->next != 0) {
            uint64_t wanted = *aKey;
            do {
                if (entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    bool ok = found != 0;
    if (ok) {
        aValue->data[0] = found->unk08;
        aValue->data[1] = found->unk0c;
        aValue->data[2] = found->unk10;
        aValue->data[3] = found->unk14;
        aValue->data[4] = found->unk18;
        aValue->data[5] = found->unk1c;
        aValue->data[6] = found->unk20;
        aValue->data[7] = found->unk24;
        aValue->data[8] = found->unk28;
        aValue->data[9] = found->unk2c;
        aValue->data[10] = found->unk30;
        aValue->data[11] = found->unk34;
        aValue->data[12] = found->unk38;
        aValue->data[13] = found->unk3c;
        aValue->data[14] = found->unk40;
        aValue->data[15] = found->unk44;
        aValue->data[16] = found->unk48;
        aValue->data[17] = found->unk4c;
        aValue->data[18] = found->unk50;
        aValue->data[19] = found->unk54;
        aValue->data[20] = found->unk58;
        aValue->data[21] = found->unk5c;
        aValue->data[22] = found->unk60;
        aValue->data[23] = found->unk64;
        aValue->data[24] = found->unk68;
        aValue->data[25] = found->unk6c;
    }
    return ok;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_SavedTweenerModifierData

// @f4 0x14162b2c0  bscore/BSTScatterTable.h:342
namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph {
// Scatter-table lookup: finds the entry for a key in a bucket chain and copies out its byte value.


struct ScatterTable
{
    unsigned int unk00;
    unsigned int capacity;
    unsigned int free;
    unsigned int unk0C;
    ScatterEntry* sentinel;

    ScatterEntry* FindEntry(ScatterEntry* entries, unsigned int hash, const unsigned long long& key) const
    {
        ScatterEntry* result = 0;
        if (entries) {
            ScatterEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                    if (!entry)
                        break;
                } while (entry != sentinel);
            }
        }
        return result;
    }
};

bool BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph(ScatterTable* table, ScatterEntry* apTable, unsigned int auiHashValue, const unsigned long long* aKey, unsigned char* aValue)
{
    ScatterEntry* entry = table->FindEntry(apTable, auiHashValue, *aKey);
    bool found = entry != 0;
    if (found)
        *aValue = entry->value;
    return found;
}
}   // namespace ns_BSTScatterTableKernel_GetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph

// @f4 0x14162b330  bsanimation/BShkbAnimationGraph.cpp:3170
namespace ns_BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf {
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed) throw();

struct Entry
{
    uint64_t key;                     // 0x00
    int value;                        // 0x08
    uint32_t pad0c;
    Entry* next;            // 0x10
};

struct Table
{
    char pad00[0x4];
    uint32_t capacity;                // 0x04
    char pad08[0x8];
    Entry* sentinel;        // 0x10
    uint64_t pad18;
    Entry* entries;         // 0x20
};

inline Entry* Find(Table* table, Entry* entries, uint32_t hash, const uint64_t* key)
{
    Entry* result = 0;
    if (entries)
    {
        Entry* entry = &entries[hash & (table->capacity - 1)];
        if (entry && entry->next)
        {
            do
            {
                if (entry->key == *key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    return result;
}

struct IndexData
{
    char pad00[0x10];
    int* indices;                     // 0x10
    int count;                        // 0x18
    int pad1c;
    __m128* values;                   // 0x20
};

struct ProjectDBData
{
    char pad00[0x80];
    Table table;            // 0x80
};

IndexData* BShkbUtils_GetCurrentVariableSetFromGraph(void* source) throw();

class hkbBehaviorGraph;
struct BShkbAnimationGraph
{
    char pad000[0x370];
    ProjectDBData* data;             // 0x370
    hkbBehaviorGraph* sphkbBehaviorGraph;                     // 0x378

    bool BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf(const uint64_t* key, __m128* out);
};

bool BShkbAnimationGraph::BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf(const uint64_t* arVarName, __m128* arVal)
{
    IndexData* indexData = BShkbUtils_GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
    if (indexData)
    {
        Table* table = &data->table;
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, *arVarName, 0);
        Entry* found = Find(table, table->entries, hash, arVarName);
        int index = 0;
        bool ok = found != 0;
        if (ok)
            index = found->value;
        if (ok && index >= 0 && index < indexData->count)
        {
            *arVal = indexData->values[indexData->indices[index]];
            return true;
        }
    }
    return false;
}
}   // namespace ns_BShkbAnimationGraph_GetQuadVariableImplHelper_hkQuaternionf

// @f4 0x14162b520  bsanimation/BShkbAnimationGraph.cpp:3153
namespace ns_BShkbAnimationGraph_GetWordVariableImplHelper_int {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetWordVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b520
template<> bool BShkbAnimationGraph::GetWordVariableImplHelper<int>(const BSFixedString& arVarName, int& arVal) const
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    arVal = set->words[index];
    return true;
}
}   // namespace ns_BShkbAnimationGraph_GetWordVariableImplHelper_int

// @f4 0x14162b600  bsanimation/BShkbAnimationGraph.cpp:3153
namespace ns_BShkbAnimationGraph_GetWordVariableImplHelper_float {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetWordVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b600
template<> bool BShkbAnimationGraph::GetWordVariableImplHelper<float>(const BSFixedString& arVarName, float& arVal) const
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    float real;
    memcpy(&real, &set->words[index], sizeof(real));
    arVal = real;
    return true;
}
}   // namespace ns_BShkbAnimationGraph_GetWordVariableImplHelper_float

// @f4 0x14162b6e0  bsanimation/BShkbAnimationGraph.cpp:3153
namespace ns_BShkbAnimationGraph_GetWordVariableImplHelper_bool {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool GetWordVariableImplHelper(const BSFixedString& arVarName, T& arVal) const;
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162b6e0
template<> bool BShkbAnimationGraph::GetWordVariableImplHelper<bool>(const BSFixedString& arVarName, bool& arVal) const
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    arVal = set->words[index] != 0;
    return true;
}
}   // namespace ns_BShkbAnimationGraph_GetWordVariableImplHelper_bool

// @f4 0x14162b7c0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
// BSTScatterTableBase_KillTable_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator: empties a scatter table with 16-bit keys: every entry in use is handed (key and value) to the given
// function and marked free; when asked, the entry block goes back to the table's scrap allocator (ScrapHeap_Deallocate,
// ScrapHeap::Deallocate per CommonLibF4 id 923307) and the table is left without entries and capacity (a table without
// entries just loses its capacity); the free count and the free index then take the capacity. The table is a private
// stand-in of BSTScatterTable (CommonLibF4 BSTHashMap.h) with field names in own words.

class ScrapHeap
{
public:
    void ScrapHeap_Deallocate(void* block);   // ScrapHeap::Deallocate (src: CommonLibF4 id 923307)
};

class ScatterTable
{
public:
    struct Value
    {
        uint8_t unknown000[0x6];
    };

    struct Entry
    {
        uint16_t key;
        Value value;
        Entry* next;
    };

    typedef void (*Visit)(const uint16_t& key, const Value& value);

    void BSTScatterTableBase_KillTable_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(Visit visit, bool freeMemory);

    uint8_t unknown000[0x4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    uint8_t unknown010[0x8];
    ScrapHeap* allocator;
    Entry* entries;
};

void ScatterTable::BSTScatterTableBase_KillTable_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator(Visit aFunctor, bool abFreeMemory)
{
    if (entries)
    {
        Entry* entry = entries;
        uint32_t count = capacity;
        while (count--)
        {
            if (entry->next)
            {
                aFunctor(entry->key, entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (abFreeMemory)
        {
            allocator->ScrapHeap_Deallocate(entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeIndex = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x14162b860  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_short_BSTScatterTableScrapAllocator {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_BSFixedString_short_BSTScatterTableScrapAllocator(Table* table, Callback aFunctor, bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    aFunctor(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_short_BSTScatterTableScrapAllocator

// @f4 0x14162b900  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BSFixedString_float_BSTScatterTableScrapAllocator {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_BSFixedString_float_BSTScatterTableScrapAllocator(Table* table, Callback aFunctor, bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    aFunctor(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BSFixedString_float_BSTScatterTableScrapAllocator

// @f4 0x14162b9a0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_ClipGeneratorSaveData {
// src: symbol map (destructor symbol)
struct BSFixedString
{
    ~BSFixedString();
    const char* data;   // 0x00
};

// One chained hash-map slot with two string handles.  src: reasoned name
struct MapEntry
{
    BSFixedString key;              // 0x00
    BSFixedString value;            // 0x08
    uint64_t unk10;
    MapEntry* next;       // 0x18
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, BSFixedString* value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_ClipGeneratorSaveData(HashMap* map, EntryCallback aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    aFunctor(entry, &entry->value);
                    entry->next = 0;
                    entry->value.~BSFixedString();
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_ClipGeneratorSaveData

// @f4 0x14162ba60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SavedDirectAtModifierData {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls {
    uint8_t unk00[4];
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[8];
    void* data;
    void* end;
};

struct Node {
    uint8_t unk00[8];
    uint8_t unk08[0x88];
    void* unk90;
};

extern "C" void BSTScatterTableBase_KillTable_SavedDirectAtModifierData(Cls* self, void (*aFunctor)(void*, void*), uint8_t abFreeMemory)
{
    Node* node = static_cast<Node*>(self->end);
    if (node != nullptr) {
        uint32_t count = self->count;
        if (count != 0) {
            do {
                --count;
                if (node->unk90 != nullptr) {
                    aFunctor(node, node->unk08);
                    node->unk90 = nullptr;
                    BSFixedString_dtor(node);
                }
                node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x98);
            } while (count != 0);
        }
        if (abFreeMemory != 0) {
            ScrapHeap_Deallocate(self->data, self->end);
            self->count = 0;
            self->end = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t n = self->count;
    self->unk08 = n;
    self->unk0c = n;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SavedDirectAtModifierData

// @f4 0x14162bb10  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SavedLayerGeneratorData {
struct Entry {
    void* name;
    uint64_t value;
    void* object;
};

struct Table {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* allocator;
    Entry* entries;
};

typedef void (*Callback)(Entry* entry, uint64_t* value);

extern void ScrapHeap_Deallocate(void* allocator, void* memory);
extern void BSFixedString_dtor(Entry* entry);

// Runs a callback on each live entry, releases it and optionally frees the entry storage.
void BSTScatterTableBase_KillTable_SavedLayerGeneratorData(Table* table, Callback aFunctor, bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->object) {
                    aFunctor(entry, &entry->value);
                    entry->object = 0;
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(table->allocator, table->entries);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SavedLayerGeneratorData

// @f4 0x14162bca0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SavedManualSelectorGeneratorData {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint64_t unk10;
    void* unk18;
    void* unk20;
};

extern "C" void BSTScatterTableBase_KillTable_SavedManualSelectorGeneratorData(Cls* self, void (*aFunctor)(void*, void*), uint8_t abFreeMemory)
{
    void* rsi = self->unk20;
    if (rsi != nullptr) {
        uint32_t ebp = self->count;
        if (ebp != 0) {
            uint8_t* rbx = static_cast<uint8_t*>(rsi) + 8;
            do {
                --ebp;
                if (*reinterpret_cast<void**>(rbx + 0x10) != nullptr) {
                    aFunctor(rsi, rbx);
                    *reinterpret_cast<void**>(rbx + 0x10) = nullptr;
                    BSFixedString_dtor(rbx);
                    BSFixedString_dtor(rsi);
                }
                rsi = static_cast<uint8_t*>(rsi) + 0x20;
                rbx += 0x20;
            } while (ebp != 0);
        }
        if (abFreeMemory != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t eax = self->count;
    self->unk08 = eax;
    self->unk0c = eax;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SavedManualSelectorGeneratorData

// @f4 0x14162bd60  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SavedPoseMatchingGenData {
extern "C" void BSFixedString_dtor(void* self);
extern "C" void ScrapHeap_Deallocate(void* a, void* b);

struct Cls {
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    uint8_t unk10[0x8];
    void* unk18;
    void* unk20;
};

struct Node {
    uint8_t unk00[0x8];
    uint8_t unk08[0x18];
    void* unk20;
};

extern "C" uint32_t BSTScatterTableBase_KillTable_SavedPoseMatchingGenData(Cls* self, void (*aFunctor)(void*, void*), uint8_t abFreeMemory)
{
    Node* node = static_cast<Node*>(self->unk20);
    if (node != nullptr) {
        uint32_t n = self->count;
        if (n != 0) {
            do {
                --n;
                if (node->unk20 != nullptr) {
                    aFunctor(node, reinterpret_cast<uint8_t*>(node) + 8);
                    node->unk20 = nullptr;
                    BSFixedString_dtor(node);
                }
                node = reinterpret_cast<Node*>(reinterpret_cast<uint8_t*>(node) + 0x28);
            } while (n != 0);
        }
        if (abFreeMemory != 0) {
            ScrapHeap_Deallocate(self->unk18, self->unk20);
            self->count = 0;
            self->unk20 = nullptr;
        }
    } else {
        self->count = 0;
    }
    uint32_t result = self->count;
    self->unk08 = result;
    self->unk0c = result;
    return result;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SavedPoseMatchingGenData

// @f4 0x14162be00  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SavedStateMachineData {
void BSFixedString_dtor(void** string);

// One chained hash-map slot with a string key and a script value.  src: reasoned name
struct MapEntry
{
    void* key;                      // 0x00
    void* value;                    // 0x08
    uint64_t unk10;                 // 0x10
    uint64_t unk18;                 // 0x18
    uint64_t unk20;                 // 0x20
    MapEntry* next;       // 0x28
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

typedef void (*EntryCallback)(MapEntry* entry, void** value);

void ScrapHeap_Deallocate(void* allocator, void* memory);

void BSTScatterTableBase_KillTable_SavedStateMachineData(HashMap* map, EntryCallback aFunctor, bool abFreeMemory)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    aFunctor(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor(&entry->value);
                    BSFixedString_dtor(&entry->key);
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            ScrapHeap_Deallocate(map->allocator, map->buckets);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SavedStateMachineData

// @f4 0x14162bec0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SavedSyncClipGenData {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

void ScrapHeap_Deallocate(void* heap, void* block) throw();

struct Element
{
    BSFixedString name;         // 0x00
    void* shared;               // 0x08
    char pad10[0x90];
    void* owner;                // 0xa0
};

typedef void (*Callback)(Element* element, void** shared);

struct Owner
{
    char pad00[4];
    uint32_t count;             // 0x04
    uint32_t used;              // 0x08
    uint32_t used2;             // 0x0c
    char pad10[8];
    void* heap;                 // 0x18
    Element* elements; // 0x20

    void BSTScatterTableBase_KillTable_SavedSyncClipGenData(Callback callback, bool freeMemory);
};

void Owner::BSTScatterTableBase_KillTable_SavedSyncClipGenData(Callback aFunctor, bool abFreeMemory)
{
    Element* e = elements;
    if (e)
    {
        uint32_t n = count;
        if (n)
        {
            do
            {
                --n;
                if (e->owner)
                {
                    aFunctor(e, &e->shared);
                    e->owner = 0;
                    e->name.~BSFixedString();
                }
                ++e;
            } while (n);
        }
        if (abFreeMemory)
        {
            ScrapHeap_Deallocate(heap, elements);
            count = 0;
            elements = 0;
        }
    }
    else
    {
        count = 0;
    }
    used = count;
    used2 = count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SavedSyncClipGenData

// @f4 0x14162bf70  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_SavedTweenerModifierData {
struct BSFixedString {
    void* m_pData;
    ~BSFixedString();
};

struct SavedTweenerModifierData {
    unsigned char _pad[0x68];
};

struct ScatterEntry {
    BSFixedString            key;     // +0x00
    SavedTweenerModifierData value;   // +0x08
    unsigned long long       hash;    // +0x70
};                                    // 0x78


struct ScatterTable {
    unsigned char _pad0[4];   // +0x00
    unsigned int  count;      // +0x04
    unsigned int  num;        // +0x08
    unsigned int  occupied;   // +0x0c
    unsigned char _pad1[8];   // +0x10
    ScrapHeap*    heap;       // +0x18
    ScatterEntry* pTable;     // +0x20

    void KillTable(void (&aFunctor)(BSFixedString const&, SavedTweenerModifierData const&), bool abFreeMemory);
};

// src: PC_PDB_2019 0x14162bf70
void ScatterTable::KillTable(void (&aFunctor)(BSFixedString const&, SavedTweenerModifierData const&), bool abFreeMemory)
{
    ScatterEntry* p = this->pTable;
    if (p)
    {
        unsigned int n = this->count;
        while (n--)
        {
            if (p->hash)
            {
                aFunctor(p->key, p->value);
                p->hash = 0;
                p->key.~BSFixedString();
            }
            ++p;
        }
        if (abFreeMemory)
        {
            this->heap->Deallocate(this->pTable);
            this->count = 0;
            this->pTable = 0;
        }
    }
    else
    {
        this->count = 0;
    }
    unsigned int c = this->count;
    this->num = c;
    this->occupied = c;
}
}   // namespace ns_BSTScatterTableBase_KillTable_SavedTweenerModifierData

// @f4 0x14162c010  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_BShkbAnimationGraph {
void BSFixedString_dtor(FixedString* string);


void ScrapHeap_Deallocate(ScrapHeap* heap, void* memory);

// Hash-map bucket keyed by string: key, value and the chain link (null marks a free bucket).
struct HashEntry
{
    FixedString key;
    void* value;      // 0x08
    HashEntry* next;  // 0x10
};

typedef void (*EntryDestroyer)(HashEntry* entry, void* value);

// String-keyed hash map whose buckets come from a scrap heap.
struct StringHashMap
{
    uint32_t unk00;
    uint32_t capacity;    // 0x04
    uint32_t freeCount;   // 0x08
    uint32_t freeCursor;  // 0x0c
    void* sentinel;       // 0x10
    ScrapHeap* heap;      // 0x18
    HashEntry* entries;   // 0x20

    void BSTScatterTableBase_KillTable_BShkbAnimationGraph(EntryDestroyer destroy, bool freeMemory);
};

// Destroys every used bucket and its key, optionally releases the bucket array, and resets the free list.
void StringHashMap::BSTScatterTableBase_KillTable_BShkbAnimationGraph(EntryDestroyer aFunctor, bool abFreeMemory)
{
    HashEntry* entry = entries;
    if (entry)
    {
        for (uint32_t remaining = capacity; remaining != 0; ++entry)
        {
            --remaining;
            if (entry->next)
            {
                aFunctor(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
        }
        if (abFreeMemory)
        {
            ScrapHeap_Deallocate(heap, entries);
            capacity = 0;
            entries = 0;
        }
    }
    else
    {
        capacity = 0;
    }
    freeCount = capacity;
    freeCursor = capacity;
}
}   // namespace ns_BSTScatterTableBase_KillTable_BShkbAnimationGraph

// @f4 0x14162c3b0  bsanimation/BShkbAnimationGraph.cpp:2553
namespace ns_ReadNodeData_bool {
extern void BSFixedString_ctor(BSFixedString*);
extern void BSFixedString_ctor_2(BSFixedString*, const BSFixedString&);
extern void BSFixedString_dtor(BSFixedString*);
namespace BSCRC32 { void GenerateCRC(unsigned&, unsigned __int64, unsigned); }
extern void BSTScatterTableBase_Rehash_BSFixedString_bool_BSTScatterTableScrapAllocator(void *);

template<class Key, class Value>
class BSTScrapHashMap {
public:
  void *vptr;
  struct Entry {
    Key key;
    Value value;
    Entry *next;
    void Construct(const Key &newKey, const Value &newValue, Entry *following) {
      BSFixedString_ctor_2(&key, newKey);
      value = newValue;
      next = following;
    }
  };
  unsigned metadata, capacity, freeCount, freeIndex;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  __forceinline void insert(const Key &key, const Value &value) {
    unsigned secondHash;
    BSCRC32::GenerateCRC(secondHash, reinterpret_cast<uintptr_t>(key.pData), 0);
    const unsigned hash = secondHash;
    for (;;) {
      Entry *cells = entries;
      if (cells) {
        Entry *entry = cells + (size_t(hash) & (capacity - 1));
        if (!entry->next) {
          entry->Construct(key, value, sentinel);
          --freeCount;
          break;
        }
        if (updateExisting(entry, key, value))
          break;
        Entry *slot = getFree(cells);
        if (slot) {
          unsigned homeHash;
          BSCRC32::GenerateCRC(homeHash, reinterpret_cast<uintptr_t>(entry->key.pData), 0);
          Entry *home = cells + (size_t(homeHash) & (capacity - 1));
          if (entry == home) {
            slot->Construct(key, value, entry->next);
            entry->next = slot;
          } else {
            while (home->next != entry)
              home = home->next;
            memcpy_s(slot, sizeof(Entry), entry, sizeof(Entry));
            home->next = slot;
            entry->Construct(key, value, sentinel);
          }
          break;
        }
      }
      BSTScatterTableBase_Rehash_BSFixedString_bool_BSTScatterTableScrapAllocator(&metadata);
    }
  }
  Entry *getFree(Entry *cells) {
    Entry *slot = 0;
    unsigned remaining = freeCount;
    if (remaining) {
      do {
        freeIndex = (freeIndex - 1) & (capacity - 1);
        Entry *entry = cells + freeIndex;
        if (!entry->next)
          slot = entry;
      } while (!slot);
      freeCount = remaining - 1;
    }
    return slot;
  }
  bool updateExisting(Entry *entry, const Key &key, const Value &value) {
    do {
      if (entry->key.pData == key.pData) {
        entry->value = value;
        return true;
      }
      entry = entry->next;
    } while (entry != sentinel);
    return false;
  }
  __forceinline bool find(const Key &key, Value &out) const {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(key.pData), 0);
    Entry *found = 0;
    if (entries) {
      Entry *e = entries + (hash & (capacity - 1));
      if (e && e->next) {
        do {
          if (e->key.pData == key.pData) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    bool exists = found != 0;
    if (exists)
      out = found->value;
    return exists;
  }
};

class IAnimationStreamRead {
public:
  virtual ~IAnimationStreamRead();
  virtual void DoGetVersion();
  virtual void v2();
  virtual void v3();
  virtual void v4();
  virtual void v5();
  virtual void v6();
  virtual void v7();
  virtual void Read(bool &);
  virtual void v9();
  virtual void v10();
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void ReadString(BSFixedString &);
};

namespace {
// src: PC_PDB_2019 0x14162c3b0
template<class T>
void ReadNodeData(IAnimationStreamRead &arReadFrom, BSTScrapHashMap<BSFixedString, T> &arDataMap,
                  unsigned auiNumItems) {
  BSFixedString readDataName;
  BSFixedString_ctor(&readDataName);
  for (unsigned i = 0; i < auiNumItems; ++i) {
    T readData;
    arReadFrom.ReadString(readDataName);
    arReadFrom.Read(readData);
    T oldValue;
    arDataMap.find(readDataName, oldValue);
    arDataMap.insert(readDataName, readData);
  }
  BSFixedString_dtor(&readDataName);
}
template void ReadNodeData<bool>(IAnimationStreamRead&, BSTScrapHashMap<BSFixedString, bool>&, unsigned);
}
}   // namespace ns_ReadNodeData_bool

// @f4 0x14162c600  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_int {
struct Item {
    uint32_t id;
    uint32_t pad;
    uint64_t key;
    uint32_t variant;
    uint32_t pad2;
};

struct ItemList {
    uint32_t flags;
    uint32_t pad;
    union {
        Item* heap;
        Item inlineItems[1];
    };
    uint32_t count;
};

void BSTArray_Remove_PushediStateInfo(ItemList* list, uint32_t index, uint32_t count);

bool RemoveFirstEqual_int(ItemList* arArray, const Item* arValue)
{
    uint32_t found = 0xFFFFFFFF;
    for (uint32_t i = 0; i < arArray->count && found == 0xFFFFFFFF; ++i) {
        Item* items = (arArray->flags & 0x80000000) ? arArray->inlineItems : arArray->heap;
        if (items[i].id == arValue->id && items[i].variant == arValue->variant && items[i].key == arValue->key)
            found = i;
    }
    if (found != 0xFFFFFFFF)
        BSTArray_Remove_PushediStateInfo(arArray, found, 1);
    return found != 0xFFFFFFFF;
}
}   // namespace ns_RemoveFirstEqual_int

// @f4 0x14162c690  bscore/bstarrayalg.h:409
namespace ns_RemoveFirstEqual_BSTTuple_BSFixedString_ArrayEqualFunctor_BSScrapArrayAllocator {
struct PairEntry {
    uint64_t first;
    uint64_t second;
};

struct PairArray {
    uint64_t unk00;
    PairEntry* items;
    uint64_t unk10;
    uint32_t size;
};

void BSTArray_Remove_BSFixedString_BSScrapArrayAllocator(PairArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_BSTTuple_BSFixedString_ArrayEqualFunctor_BSScrapArrayAllocator(PairArray* arArray, const PairEntry* arValue)
{
    uint32_t size = arArray->size;
    uint32_t index = UINT32_MAX;
    uint32_t i = 0;
    while (i < size && index == UINT32_MAX)
    {
        PairEntry* entry = &arArray->items[i];
        if (entry->first == arValue->first && entry->second == arValue->second)
            index = i;
        ++i;
    }

    if (index != UINT32_MAX)
        BSTArray_Remove_BSFixedString_BSScrapArrayAllocator(arArray, index, 1);

    return index != UINT32_MAX;
}
}   // namespace ns_RemoveFirstEqual_BSTTuple_BSFixedString_ArrayEqualFunctor_BSScrapArrayAllocator

// @f4 0x14162c710  bscore/bstarrayalg.h:417
namespace ns_RemoveFirstEqual_BSTTuple_BSFixedString {
struct PairEntry {
    uint64_t first;
    uint64_t second;
};

struct PairArray {
    uint64_t unk00;
    PairEntry* items;
    uint64_t unk10;
    uint32_t size;
};

void BSTArray_Remove_BSFixedString_BSScrapArrayAllocator(PairArray* array, uint32_t index, uint32_t count);

bool RemoveFirstEqual_BSTTuple(PairArray* arArray, const PairEntry* arValue)
{
    uint32_t size = arArray->size;
    uint32_t index = UINT32_MAX;
    uint32_t i = 0;
    while (i < size && index == UINT32_MAX)
    {
        PairEntry* entry = &arArray->items[i];
        if (entry->first == arValue->first && entry->second == arValue->second)
            index = i;
        ++i;
    }

    if (index != UINT32_MAX)
        BSTArray_Remove_BSFixedString_BSScrapArrayAllocator(arArray, index, 1);

    return index != UINT32_MAX;
}
}   // namespace ns_RemoveFirstEqual_BSTTuple_BSFixedString

// @f4 0x14162c790  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_short_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor {
struct ScatterEntry {
    uint16_t key;
    uint16_t value;
    ScatterEntry* next;

    void Set(const uint16_t& newKey, const uint16_t& newValue, ScatterEntry* nextEntry) {
        key = newKey;
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_short(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint16_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;

    // src: reasoned name (insert key-value entry into scatter table without growing)
    bool BSTScatterTableKernel_SetAt_short_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(ScatterEntry* entries, uint32_t hash, const uint16_t* key, const uint16_t* value);
};

bool ScatterTable::BSTScatterTableKernel_SetAt_short_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(ScatterEntry* entries, uint32_t auiHashValue, const uint16_t* aKey, const uint16_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*aKey, *aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSTScatterTableTraits_short(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*aKey, *aValue, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        entry->Set(*aKey, *aValue, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_short_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor

// @f4 0x14162c920  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, short, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, short, BSTScatterTableDefaultKVStorage> >, 8>
    StringShortMapTraits_t;
typedef BSTScatterTableKernel<StringShortMapTraits_t> StringShortMapKernel_t;

// src: PC_PDB_2019 0x14162c920
template bool StringShortMapKernel_t::SetAt<StringShortMapKernel_t::NoOpPreviousValueFunctor>(
    StringShortMapKernel_t::Entry* apTable, unsigned int auiHashValue, const StringShortMapKernel_t::Key& aKey, const StringShortMapKernel_t::Value& aValue,
    StringShortMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph

// @f4 0x14162ca90  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph {
extern "C" {
void BSFixedString_ctor_2(FixedStr* dst, const FixedStr* src);
}

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_float_BSTScatterTableScrapAllocator(ScatterEntry* dst, ScatterEntry* next, const FixedStr* key, const uint32_t* value);

struct ScatterEntry {
    FixedStr key;
    uint32_t value;
    ScatterEntry* next;

    ScatterEntry(ScatterEntry* nextEntry, const FixedStr& newKey, const uint32_t& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_float_BSTScatterTableScrapAllocator(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph(ScatterEntry* entries, uint32_t hash, const FixedStr* key, const uint32_t* value);
};

// src: PC_PDB_2019 0x14162ca90
bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph(ScatterEntry* entries, uint32_t auiHashValue, const FixedStr* aKey, const uint32_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_float_BSTScatterTableScrapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_float_BSTScatterTableScrapAllocator(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_float_BSTScatterTableScrapAllocator(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph

// @f4 0x14162cc00  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry2cc00
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry2cc00* m_next;     // 10

	ScatterEntry2cc00(const BSFixedString& a_key, void* const& a_value, ScatterEntry2cc00* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_BSAnimationGraphLoadScrapper(ScatterEntry2cc00* a_entry, ScatterEntry2cc00* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable2cc00
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry2cc00* m_eolPtr;   // 10

	ScatterEntry2cc00* BSTScatterTableKernel_GetNewEntry_BSAnimationGraphLoadScrapper(ScatterEntry2cc00* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry2cc00* Find(ScatterEntry2cc00* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry2cc00* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph(ScatterEntry2cc00* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
bool ScatterTable2cc00::BSTScatterTableKernel_SetAt_BShkbAnimationGraph(ScatterEntry2cc00* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry2cc00* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry2cc00(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry2cc00* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry2cc00* freeEntry = BSTScatterTableKernel_GetNewEntry_BSAnimationGraphLoadScrapper(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry2cc00* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_BSAnimationGraphLoadScrapper(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry2cc00* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry2cc00), entry, sizeof(ScatterEntry2cc00));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_BSAnimationGraphLoadScrapper(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BShkbAnimationGraph

// @f4 0x14162cd70  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" {
void* __fastcall BSFixedString_ctor_2(void* dst, const void* src);
void* __fastcall BSFixedString_operator_assign(void* dst, const void* src);
void* __fastcall BSTScatterTableKernel_GetNewEntry_ClipGeneratorSaveData(void* table, void* entries);
void __fastcall BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);
void __fastcall BSTScatterTableKernel_ConstructEntry_ClipGeneratorSaveData(void* dst, void* next, const void* key, const void* val);
}

struct BSFixedString {
    const char* pData;
    __forceinline BSFixedString(const BSFixedString& o) { BSFixedString_ctor_2(this, &o); }
    __forceinline BSFixedString& operator=(const BSFixedString& o) { BSFixedString_operator_assign(this, &o); return *this; }
};

struct ClipGeneratorSaveData {
    BSFixedString name;
    uint32_t f08;
    __forceinline ClipGeneratorSaveData(const ClipGeneratorSaveData& o) : name(o.name), f08(o.f08) {}
    __forceinline ClipGeneratorSaveData& operator=(const ClipGeneratorSaveData& o) {
        name = o.name;
        f08 = o.f08;
        return *this;
    }
};

struct ScatterEntry {
    BSFixedString key;
    ClipGeneratorSaveData val;
    ScatterEntry* next;
    __forceinline ScatterEntry(const BSFixedString& k, const ClipGeneratorSaveData& v, ScatterEntry* n)
        : key(k), val(v), next(n) {}
};

struct ScatterTable {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0c;
    ScatterEntry* sentinel;

    // Inserts or updates a fixed-string key/value entry in the scatter table.
    // src: PC_PDB_2019 0x14162cd70
    bool SetAt(ScatterEntry* entries, uint32_t hash, const BSFixedString& key, const ClipGeneratorSaveData& val);
};

bool ScatterTable::SetAt(ScatterEntry* entries, uint32_t auiHashValue, const BSFixedString& aKey, const ClipGeneratorSaveData& aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* slot = &entries[(capacity - 1) & auiHashValue];
        if (!slot->next) {
            new (slot) ScatterEntry(aKey, aValue, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = slot;
            const char* k = aKey.pData;
            bool found = false;
            do {
                if (cur->key.pData == k) {
                    found = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (found) {
                cur->val = aValue;
                result = true;
            } else {
                ScatterEntry* spare = reinterpret_cast<ScatterEntry*>(BSTScatterTableKernel_GetNewEntry_ClipGeneratorSaveData(this, entries));
                if (spare) {
                    uint32_t homeHash;
                    BSCRC32_GenerateCRC_uint64(&homeHash, reinterpret_cast<uint64_t>(slot->key.pData), 0);
                    ScatterEntry* home = &entries[(capacity - 1) & homeHash];
                    if (slot == home) {
                        BSTScatterTableKernel_ConstructEntry_ClipGeneratorSaveData(spare, slot->next, &aKey, &aValue);
                        slot->next = spare;
                    } else {
                        ScatterEntry* prev = home;
                        while (prev->next != slot) {
                            prev = prev->next;
                        }
                        memcpy_s(spare, sizeof(ScatterEntry), slot, sizeof(ScatterEntry));
                        prev->next = spare;
                        BSTScatterTableKernel_ConstructEntry_ClipGeneratorSaveData(slot, sentinel, &aKey, &aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph

// @f4 0x14162cee0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_2 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedDirectAtModifierData, 0x88 bytes of saved modifier state, copied as a plain struct)
struct SavedDirectAtModifierData
{
    float afData[34];
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage<Key, Value>: the entry's key and value; its constructor 0x1416315c0
// for this table is kept out of line)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const Key& akKey, const Value& akValue) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : Storage<Key, Value>(akKey, akValue), pNext(apNext) {}

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedDirectAtModifierData, BSTScatterTableDefaultKVStorage> >, 8>
    DirectAtMapTraits_t;
typedef BSTScatterTableKernel<DirectAtMapTraits_t> DirectAtMapKernel_t;

// src: PC_PDB_2019 0x14162cee0
template bool DirectAtMapKernel_t::SetAt<DirectAtMapKernel_t::NoOpPreviousValueFunctor>(
    DirectAtMapKernel_t::Entry* apTable, unsigned int auiHashValue, const DirectAtMapKernel_t::Key& aKey, const DirectAtMapKernel_t::Value& aValue,
    DirectAtMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_2

// @f4 0x14162d0e0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3 {
// BSFixedString: a pooled engine string, one pointer wide; the copy constructor is bound by name.
class BSFixedString
{
public:
	BSFixedString(const BSFixedString& a_other) throw();

	const char* m_data;
};

// One slot of a scatter table keyed by an engine string: key, value, next in chain (the sentinel ends a chain,
// null marks a free slot).
struct ScatterEntry2d0e0
{
	BSFixedString m_key;           // 00
	void* m_value;                 // 08
	ScatterEntry2d0e0* m_next;     // 10

	ScatterEntry2d0e0(const BSFixedString& a_key, void* const& a_value, ScatterEntry2d0e0* a_next) :
		m_key(a_key), m_value(a_value), m_next(a_next)
	{
	}
};

// CRC-32 of a 64-bit value into a_result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned long long a_value, unsigned int a_seed);

// Builds an entry in place (null-tested) from its next link, key and value.
void BSTScatterTableKernel_ConstructEntry_SavedLayerGeneratorData(ScatterEntry2d0e0* a_entry, ScatterEntry2d0e0* a_next, const BSFixedString& a_key, void* const& a_value);

struct ScatterTable2d0e0
{
	uint32_t unk00;                // 00
	uint32_t m_size;               // 04
	uint32_t m_free;               // 08
	uint32_t m_lastFree;           // 0C
	ScatterEntry2d0e0* m_eolPtr;   // 10

	ScatterEntry2d0e0* BSTScatterTableKernel_GetNewEntry_SavedLayerGeneratorData(ScatterEntry2d0e0* a_entries);

	// The entry holding the key in the chain that starts at a_start, or null.
	ScatterEntry2d0e0* Find(ScatterEntry2d0e0* a_start, const BSFixedString& a_key) const
	{
		ScatterEntry2d0e0* iter = a_start;
		do {
			if (iter->m_key.m_data == a_key.m_data) {
				return iter;
			}
			iter = iter->m_next;
		} while (iter != m_eolPtr);
		return 0;
	}
	bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_2(ScatterEntry2d0e0* a_entries, unsigned int a_hash, const BSFixedString& a_key, void* const& a_value);
};

// Inserts or overwrites the value for a key whose hash is given; moves an entry that sits outside its own chain.
// src: PC_PDB_2019 0x14162d0e0
bool ScatterTable2d0e0::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_2(ScatterEntry2d0e0* a_entries, unsigned int auiHashValue, const BSFixedString& aKey, void* const& aValue)
{
	bool inserted = false;
	if (a_entries) {
		ScatterEntry2d0e0* entry = &a_entries[auiHashValue & (m_size - 1)];
		if (!entry->m_next) {
			new (entry) ScatterEntry2d0e0(aKey, aValue, m_eolPtr);
			--m_free;
			inserted = true;
		} else {
			ScatterEntry2d0e0* found = Find(entry, aKey);
			if (found) {
				found->m_value = aValue;
				inserted = true;
			} else {
				ScatterEntry2d0e0* freeEntry = BSTScatterTableKernel_GetNewEntry_SavedLayerGeneratorData(a_entries);
				if (freeEntry) {
					unsigned int hash;
					BSCRC32_GenerateCRC_uint64(&hash, (unsigned long long)entry->m_key.m_data, 0);
					ScatterEntry2d0e0* home = &a_entries[hash & (m_size - 1)];
					if (entry == home) {
						BSTScatterTableKernel_ConstructEntry_SavedLayerGeneratorData(freeEntry, entry->m_next, aKey, aValue);
						entry->m_next = freeEntry;
					} else {
						ScatterEntry2d0e0* prev = home;
						while (prev->m_next != entry) {
							prev = prev->m_next;
						}
						memcpy_s(freeEntry, sizeof(ScatterEntry2d0e0), entry, sizeof(ScatterEntry2d0e0));
						prev->m_next = freeEntry;
						BSTScatterTableKernel_ConstructEntry_SavedLayerGeneratorData(entry, m_eolPtr, aKey, aValue);
					}
					inserted = true;
				}
			}
		}
	}
	return inserted;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3

// @f4 0x14162d250  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSFixedString {
public:
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};
struct BoneArray {
    void* data[4];
    void BSTArray_CopyTo_BShkbUtils(BoneArray& arDest) const;
};
struct SavedLookAtModifierData {
    bool bPrevLookAtTarget;
    bool bTargetOutsideLimits;
    bool bUseCustomRefPose;
    float fRefPoseGain;
    bool bSnapToTarget;
    BoneArray bonesA;
    BoneArray eyeBonesA;
    __forceinline SavedLookAtModifierData& operator=(const SavedLookAtModifierData& arOther) {
        bPrevLookAtTarget = arOther.bPrevLookAtTarget;
        bTargetOutsideLimits = arOther.bTargetOutsideLimits;
        bUseCustomRefPose = arOther.bUseCustomRefPose;
        fRefPoseGain = arOther.fRefPoseGain;
        bSnapToTarget = arOther.bSnapToTarget;
        arOther.bonesA.BSTArray_CopyTo_BShkbUtils(bonesA);
        arOther.eyeBonesA.BSTArray_CopyTo_BShkbUtils(eyeBonesA);
        return *this;
    }
};
struct HandleEntry {
    BSFixedString key;
    SavedLookAtModifierData value;
    HandleEntry* next;
    void BSTScatterTableEntry_ctor_SavedLookAtModifierData(HandleEntry* apNext, const BSFixedString& aKey, const SavedLookAtModifierData& aValue);
};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_SavedLookAtModifierData(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const SavedLookAtModifierData& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x14162d250
bool HandleKernel::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const SavedLookAtModifierData& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->BSTScatterTableEntry_ctor_SavedLookAtModifierData(pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_SavedLookAtModifierData(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        pFree->BSTScatterTableEntry_ctor_SavedLookAtModifierData(pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        pEntry->BSTScatterTableEntry_ctor_SavedLookAtModifierData(pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4

// @f4 0x14162d3f0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_5 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    BSFixedString& operator=(const BSFixedString& arOther);
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};
struct SavedManualSelectorGeneratorData {
    BSFixedString CurrentGeneratorName;
    short CurrentGeneratorIndex;
    unsigned short ActiveTransitionInfoArrayIndex;
    unsigned short NumActiveTransitions;
    __forceinline SavedManualSelectorGeneratorData& operator=(const SavedManualSelectorGeneratorData& arOther) {
        CurrentGeneratorName = arOther.CurrentGeneratorName;
        CurrentGeneratorIndex = arOther.CurrentGeneratorIndex;
        ActiveTransitionInfoArrayIndex = arOther.ActiveTransitionInfoArrayIndex;
        NumActiveTransitions = arOther.NumActiveTransitions;
        return *this;
    }
};
struct HandleEntry {
    BSFixedString key;
    SavedManualSelectorGeneratorData value;
    HandleEntry* next;
};
void BSTScatterTableKernel_ConstructEntry_SavedManualSelectorGeneratorData(HandleEntry* apEntry, HandleEntry* apNext, const BSFixedString& aKey, const SavedManualSelectorGeneratorData& aValue);

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_SavedManualSelectorGeneratorData(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const SavedManualSelectorGeneratorData& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x14162d3f0
bool HandleKernel::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const SavedManualSelectorGeneratorData& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* __restrict pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            BSTScatterTableKernel_ConstructEntry_SavedManualSelectorGeneratorData(pEntry, pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_SavedManualSelectorGeneratorData(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        BSTScatterTableKernel_ConstructEntry_SavedManualSelectorGeneratorData(pFree, pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        BSTScatterTableKernel_ConstructEntry_SavedManualSelectorGeneratorData(pEntry, pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_5

// @f4 0x14162d570  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_6 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedPoseMatchingGenData: 20 bytes of saved generator state, copied as a plain struct)
struct SavedPoseMatchingGenData
{
    float fData0;
    float fData1;
    float fData2;
    float fData3;
    float fData4;
};
}

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : key(akKey), value(akValue), pNext(apNext) {}

    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedPoseMatchingGenData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedPoseMatchingGenData, BSTScatterTableDefaultKVStorage> >, 8>
    PoseMatchingMapTraits_t;
typedef BSTScatterTableKernel<PoseMatchingMapTraits_t> PoseMatchingMapKernel_t;

// src: PC_PDB_2019 0x14162d570
template bool PoseMatchingMapKernel_t::SetAt<PoseMatchingMapKernel_t::NoOpPreviousValueFunctor>(
    PoseMatchingMapKernel_t::Entry* apTable, unsigned int auiHashValue, const PoseMatchingMapKernel_t::Key& aKey, const PoseMatchingMapKernel_t::Value& aValue,
    PoseMatchingMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_6

// @f4 0x14162d710  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_7 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned __int64 auiKey, unsigned int auiSeed);
}

class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    BSFixedString& operator=(const BSFixedString& arOther);
    bool operator==(const BSFixedString& arOther) const { return pData == arOther.pData; }
    void* pData;
};
struct SavedStateMachineData {
    BSFixedString ActiveStateName;
    unsigned __int64 ActiveSubgraphIdentifier;
    int iActiveStateID;
    unsigned short us[4];
    __forceinline SavedStateMachineData& operator=(const SavedStateMachineData& arOther) {
        ActiveStateName = arOther.ActiveStateName;
        ActiveSubgraphIdentifier = arOther.ActiveSubgraphIdentifier;
        iActiveStateID = arOther.iActiveStateID;
        us[0] = arOther.us[0];
        us[1] = arOther.us[1];
        us[2] = arOther.us[2];
        us[3] = arOther.us[3];
        return *this;
    }
};
struct HandleEntry {
    BSFixedString key;
    SavedStateMachineData value;
    HandleEntry* next;
    void BSTScatterTableEntry_ctor_SavedStateMachineData(HandleEntry* apNext, const BSFixedString& aKey, const SavedStateMachineData& aValue);
};

class HandleKernel {
public:
    char pad00[4];
    unsigned int uiCapacity;
    unsigned int uiFreeCount;
    unsigned int uiFreeIndex;
    HandleEntry* pSentinel;

    HandleEntry* BSTScatterTableKernel_GetNewEntry_SavedStateMachineData(HandleEntry* apEntries);
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_6(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const SavedStateMachineData& aValue, NoOpFunctor& arFunctor);
};

// src: PC_PDB_2019 0x14162d710
bool HandleKernel::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_6(HandleEntry* apTable, unsigned int auiHashValue, const BSFixedString& aKey, const SavedStateMachineData& aValue, NoOpFunctor&)
{
    bool bResult = false;
    if (apTable) {
        HandleEntry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
        if (!pEntry->next) {
            HandleEntry* pSent = pSentinel;
            pEntry->BSTScatterTableEntry_ctor_SavedStateMachineData(pSentinel, aKey, aValue);
            --uiFreeCount;
            bResult = true;
        } else {
            HandleEntry* pIter = pEntry;
            bool bFound = false;
            do {
                if (pIter->key == aKey) {
                    pIter->value = aValue;
                    bFound = true;
                    break;
                }
                pIter = pIter->next;
            } while (pIter != pSentinel);
            if (bFound) {
                bResult = true;
            } else {
                HandleEntry* pFree = BSTScatterTableKernel_GetNewEntry_SavedStateMachineData(apTable);
                if (pFree) {
                    unsigned int uiHash;
                    BSCRC32::GenerateCRC(uiHash, *reinterpret_cast<const unsigned __int64*>(&pEntry->key), 0);
                    HandleEntry* pHome = &apTable[uiHash & (uiCapacity - 1)];
                    if (pEntry == pHome) {
                        pFree->BSTScatterTableEntry_ctor_SavedStateMachineData(pEntry->next, aKey, aValue);
                        pEntry->next = pFree;
                    } else {
                        HandleEntry* pPrev = pHome;
                        while (pPrev->next != pEntry)
                            pPrev = pPrev->next;
                        memcpy_s(pFree, sizeof(HandleEntry), pEntry, sizeof(HandleEntry));
                        pPrev->next = pFree;
                        pEntry->BSTScatterTableEntry_ctor_SavedStateMachineData(pSentinel, aKey, aValue);
                    }
                    bResult = true;
                }
            }
        }
    }
    return bResult;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_7

// @f4 0x14162d8b0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_8 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedSyncClipGenData, 0x98 bytes of saved generator state, copied as a plain struct)
struct SavedSyncClipGenData
{
    float afData[38];
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage<Key, Value>: the entry's key and value; its constructor 0x141631820
// for this table is kept out of line)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const Key& akKey, const Value& akValue) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : Storage<Key, Value>(akKey, akValue), pNext(apNext) {}

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedSyncClipGenData, BSTScatterTableDefaultKVStorage> >, 8>
    SyncClipMapTraits_t;
typedef BSTScatterTableKernel<SyncClipMapTraits_t> SyncClipMapKernel_t;

// src: PC_PDB_2019 0x14162d8b0
template bool SyncClipMapKernel_t::SetAt<SyncClipMapKernel_t::NoOpPreviousValueFunctor>(
    SyncClipMapKernel_t::Entry* apTable, unsigned int auiHashValue, const SyncClipMapKernel_t::Key& aKey, const SyncClipMapKernel_t::Value& aValue,
    SyncClipMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_8

// @f4 0x14162dab0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_9 {
namespace BSCRC32
{
void GenerateCRC(unsigned int& auiCRC, unsigned __int64 auiData, unsigned int auiSeed);
}

// src: PC_PDB_2019 (BSFixedString: one BSStringPool::Entry pointer; copy constructor 0x141b41d70)
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& arString);
    bool operator==(const BSFixedString& arString) const { return pData == arString.pData; }

    void* pData;
};

namespace BShkbUtils
{
// src: PC_PDB_2019 (BShkbUtils::SavedHavokQsTransform: translation, rotation, scale as 12 floats)
struct SavedHavokQsTransform
{
    float afData[12];
};

// src: PC_PDB_2019 (BShkbUtils::SavedTweenerModifierData, 0x68 bytes)
struct SavedTweenerModifierData
{
    SavedHavokQsTransform CurrentTransform;   // 0x00
    SavedHavokQsTransform StartTransform;     // 0x30
    float fDuration;                          // 0x60
    float fTime;                              // 0x64
};
}

// src: PC_PDB_2019 (BSTScatterTableDefaultKVStorage<Key, Value>: the entry's key and value; its constructor 0x1416318e0
// for this table is kept out of line)
template <class Key, class Value>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const Key& akKey, const Value& akValue) throw();   // Q14: declared nothrow so the /EHsc build constructs entries with no exception frame, as the game does

    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : public Storage<Key, Value>
{
    BSTScatterTableEntry(const Key& akKey, const Value& akValue, BSTScatterTableEntry* apNext) : Storage<Key, Value>(akKey, akValue), pNext(apNext) {}

    BSTScatterTableEntry* pNext;
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(akKey.pData), 0);
        return uiHash;
    }
};

template <class Key, class Value, template <class, class> class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef HashPolicy HashPolicyType;
};

template <class Traits>
class BSTScatterTableKernel : public Traits::HashPolicyType
{
public:
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;
    typedef typename Traits::EntryType Entry;

    struct NoOpPreviousValueFunctor
    {
        void operator()(const Value&) {}
    };

    static void ConstructEntry(Entry* apEntry, Entry* apNext, const Key& akKey, const Value& akValue)
    {
        new (apEntry) Entry(akKey, akValue, apNext);
    }
    Entry* GetNewEntry(Entry* apEntries);

    template <class Functor>
    bool SetAt(Entry* apTable, unsigned int auiHashValue, const Key& aKey, const Value& aValue, Functor& arPreviousValueHandler)
    {
        bool bResult = false;
        if (apTable)
        {
            Entry* pEntry = &apTable[auiHashValue & (uiCapacity - 1)];
            if (!pEntry->pNext)
            {
                ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                --uiFree;
                bResult = true;
            }
            else
            {
                Entry* pCurrent = pEntry;
                do
                {
                    if (pCurrent->key == aKey)
                    {
                        arPreviousValueHandler(pCurrent->value);
                        pCurrent->value = aValue;
                        bResult = true;
                        break;
                    }
                    pCurrent = pCurrent->pNext;
                } while (pCurrent != pSentinel);
                if (!bResult)
                {
                    Entry* pFree = GetNewEntry(apTable);
                    if (pFree)
                    {
                        Entry* pHome = &apTable[(*this)(pEntry->key) & (uiCapacity - 1)];
                        if (pEntry == pHome)
                        {
                            ConstructEntry(pFree, pEntry->pNext, aKey, aValue);
                            pEntry->pNext = pFree;
                        }
                        else
                        {
                            while (pHome->pNext != pEntry)
                                pHome = pHome->pNext;
                            memcpy_s(pFree, sizeof(Entry), pEntry, sizeof(Entry));
                            pHome->pNext = pFree;
                            ConstructEntry(pEntry, const_cast<Entry*>(pSentinel), aKey, aValue);
                        }
                        bResult = true;
                    }
                }
            }
        }
        return bResult;
    }

    unsigned int uiPad00;       // 0x00
    unsigned int uiCapacity;    // 0x04
    unsigned int uiFree;        // 0x08
    unsigned int uiGood;        // 0x0c
    const Entry* pSentinel;     // 0x10
};

typedef BSTScatterTableTraits<BSFixedString, BShkbUtils::SavedTweenerModifierData, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>,
                              BSTScatterTableScrapAllocator<BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedTweenerModifierData, BSTScatterTableDefaultKVStorage> >, 8>
    TweenerMapTraits_t;
typedef BSTScatterTableKernel<TweenerMapTraits_t> TweenerMapKernel_t;

// src: PC_PDB_2019 0x14162dab0
template bool TweenerMapKernel_t::SetAt<TweenerMapKernel_t::NoOpPreviousValueFunctor>(
    TweenerMapKernel_t::Entry* apTable, unsigned int auiHashValue, const TweenerMapKernel_t::Key& aKey, const TweenerMapKernel_t::Value& aValue,
    TweenerMapKernel_t::NoOpPreviousValueFunctor& arPreviousValueHandler);
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_9

// @f4 0x14162dcb0  bscore/BSTScatterTable.h:438
namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph {
struct BSFixedString { void* pData; };
extern "C" void BSFixedString_ctor_2(BSFixedString* dst, const BSFixedString* src);

struct ScatterEntry;
extern "C" void BSTScatterTableKernel_ConstructEntry_bool_BSTScatterTableScrapAllocator(ScatterEntry* dst, ScatterEntry* next, const BSFixedString* key, const uint8_t* value);

struct ScatterEntry {
    BSFixedString key;
    uint8_t value;
    ScatterEntry* next;
    __forceinline ScatterEntry(ScatterEntry* nextEntry, const BSFixedString& newKey, const uint8_t& newValue) {
        BSFixedString_ctor_2(&key, &newKey);
        value = newValue;
        next = nextEntry;
    }
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_BSFixedString_bool_BSTScatterTableScrapAllocator(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, void* key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph(ScatterEntry* entries, uint32_t hash, const BSFixedString* key, const uint8_t* value);
};

// src: PC_PDB_2019 0x14162dcb0
bool ScatterTable::BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph(ScatterEntry* entries, uint32_t auiHashValue, const BSFixedString* aKey, const uint8_t* aValue) {
    bool result = false;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(sentinel, *aKey, *aValue);
            --freeCount;
            result = true;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key.pData == aKey->pData) {
                    cur->value = *aValue;
                    result = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_BSFixedString_bool_BSTScatterTableScrapAllocator(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key.pData, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        BSTScatterTableKernel_ConstructEntry_bool_BSTScatterTableScrapAllocator(freeEntry, entry->next, aKey, aValue);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        BSTScatterTableKernel_ConstructEntry_bool_BSTScatterTableScrapAllocator(entry, sentinel, aKey, aValue);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph

// @f4 0x14162de20  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_short_BSTScatterTableScrapAllocator_BSTScatterTableKernel {
struct Entry;
struct EntryValue;

struct ShortKeyTable
{
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    Entry* chainEnd;
    void* allocator;
    Entry* entries;

    void BSTScatterTableBase_SetAtImpl_short_BSTScatterTableScrapAllocator_BSTScatterTableKernel(const uint16_t& key, const EntryValue& value, bool* inserted);
    bool BSTScatterTableKernel_SetAt_short_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(Entry* storage, uint32_t hash, const uint16_t& key,
                       const EntryValue& value, bool* inserted);
    void BSTScatterTableBase_Rehash_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator();
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, uint16_t key, uint32_t seed);

void ShortKeyTable::BSTScatterTableBase_SetAtImpl_short_BSTScatterTableScrapAllocator_BSTScatterTableKernel(const uint16_t& aKey, const EntryValue& aValue, bool* arPreviousValue)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_2(&hashValue, aKey, 0);
    const uint32_t hash = hashValue;
    while (!BSTScatterTableKernel_SetAt_short_BSTScatterTableScrapAllocator_NoOpPreviousValueFunctor(entries, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_short_BSTScatterTableScrapAllocator_BSTScatterTableKernel

// @f4 0x14162deb0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph {
void BSTScatterTableBase_Rehash_BSFixedString_short_BSTScatterTableScrapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_BSFixedString_short_BSTScatterTableScrapAllocator(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_short_BShkbAnimationGraph

// @f4 0x14162df40  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph {

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const void* key, uint32_t seed);

struct StringTable
{
    uint32_t flags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    MapEntry* chainEnd;
    void* allocator;
    MapEntry* entries;

    bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph(MapEntry* storage, uint32_t hash, const FixedString& key,
                       const uint32_t& value, bool* inserted);
    void BSTScatterTableBase_Rehash_BSFixedString_float_BSTScatterTableScrapAllocator();
    void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph(const FixedString& key, const uint32_t& value, bool* inserted);
};

void StringTable::BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph(const FixedString& aKey, const uint32_t& aValue, bool* arPreviousValue)
{
    uint32_t hashValue;
    BSCRC32_GenerateCRC_uint64(&hashValue, aKey.data, 0);
    const uint32_t hash = hashValue;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph(entries, hash, aKey, aValue, arPreviousValue))
    {
        BSTScatterTableBase_Rehash_BSFixedString_float_BSTScatterTableScrapAllocator();
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_float_BShkbAnimationGraph

// @f4 0x14162dfd0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph {
// BSFixedString: a reference-counted string handle; the character data pointer is first.
struct BSFixedString
{
  const char *pData;
};

// The scatter-table base of BSAnimationGraphLoadScrapper's lookup table.
struct ScatterTableBase
{
  char pad_0000[0xd8];
  void *pTable;
};

void BSCRC32_GenerateCRC_uint64(unsigned int *crc, const char *data, unsigned int seed);
bool BSTScatterTableKernel_SetAt_BShkbAnimationGraph(ScatterTableBase *self, void *pTable, unsigned int hash,
                   const BSFixedString *key, const void *const *value, void *previousValue);
void BSTScatterTableBase_Rehash_BSAnimationGraphLoadScrapper(ScatterTableBase *self);

bool BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph(ScatterTableBase *self, const BSFixedString *aKey,
                   const void *const *aValue, void *arPreviousValue)
{
  unsigned int crcValue;
  BSCRC32_GenerateCRC_uint64(&crcValue, aKey->pData, 0);
  const unsigned int hash = crcValue;
  bool result = BSTScatterTableKernel_SetAt_BShkbAnimationGraph(self, self->pTable, hash, aKey, aValue, arPreviousValue);
  while (!result)
  {
    BSTScatterTableBase_Rehash_BSAnimationGraphLoadScrapper(self);
    result = BSTScatterTableKernel_SetAt_BShkbAnimationGraph(self, self->pTable, hash, aKey, aValue, arPreviousValue);
  }
  return result;
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph

// @f4 0x14162e070  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph {
void BSTScatterTableBase_Rehash_ClipGeneratorSaveData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_ClipGeneratorSaveData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph

// @f4 0x14162e100  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_2 {
void BSTScatterTableBase_Rehash_SavedDirectAtModifierData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_SavedDirectAtModifierData(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_2(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_SavedDirectAtModifierData(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_SavedDirectAtModifierData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_2

// @f4 0x14162e190  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3 {
void BSTScatterTableBase_Rehash_SavedLayerGeneratorData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_2(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_2(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_SavedLayerGeneratorData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3

// @f4 0x14162e220  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4 {
void BSTScatterTableBase_Rehash_SavedLookAtModifierData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_3(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_SavedLookAtModifierData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4

// @f4 0x14162e2b0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_5 {
void BSTScatterTableBase_Rehash_SavedManualSelectorGeneratorData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_5(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_4(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_SavedManualSelectorGeneratorData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_5

// @f4 0x14162e340  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_6 {
void BSTScatterTableBase_Rehash_SavedPoseMatchingGenData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_6(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_5(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_SavedPoseMatchingGenData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_6

// @f4 0x14162e3d0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_7 {
struct MapEntry;
struct MapValue;

// Hash map keyed by a 64-bit key (BSTHashMap-style); only the entry table pointer is named.
struct KeyMap
{
    uint8_t headerData[0x20];
    MapEntry* entries;  // 0x20
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, int seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_6(KeyMap* map, MapEntry* entries, uint32_t hash, const uint64_t* key, MapValue* value, MapEntry** inserted);
void BSTScatterTableBase_Rehash_SavedStateMachineData(KeyMap* map);

// CRC32 of a 64-bit key.
inline uint32_t HashKey(uint64_t key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, key, 0);
    return hash;
}

// Inserts value under key, growing the table until the insert finds room; the new entry goes to inserted.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_7(KeyMap* map, const uint64_t* aKey, MapValue* aValue, MapEntry** arPreviousValue)
{
    uint32_t hash = HashKey(*aKey);
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_6(map, map->entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_SavedStateMachineData(map);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_7

// @f4 0x14162e460  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_8 {
void BSTScatterTableBase_Rehash_SavedSyncClipGenData(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_7(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_8(ScatterTable* table, const uint64_t* aKey, uint64_t aValue, uint64_t arPreviousValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_7(table, table->entries, keyHash, aKey, aValue, arPreviousValue)) {
        BSTScatterTableBase_Rehash_SavedSyncClipGenData(table);
    }
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_8

// @f4 0x14162e4f0  bscore/BSTScatterTable.h:1058
namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_9 {
struct EntryValue;
struct InsertPolicy;

struct ScatterTable
{
    uint32_t growth;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t nextFree;
    HashEntry* sentinel;
    void* allocator;
    HashEntry* entries;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_8(ScatterTable* table, HashEntry* entries, uint32_t hash, const uint64_t& key,
                   const EntryValue& value, const InsertPolicy& policy);
void BSTScatterTableBase_Rehash_SavedTweenerModifierData(ScatterTable* table);

void BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_9(ScatterTable* table, const uint64_t& aKey, const EntryValue& aValue, const InsertPolicy& arPreviousValue)
{
    uint32_t computedHash;
    BSCRC32_GenerateCRC_uint64(&computedHash, aKey, 0);
    const uint32_t hash = computedHash;

    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_8(table, table->entries, hash, aKey, aValue, arPreviousValue))
        BSTScatterTableBase_Rehash_SavedTweenerModifierData(table);
}
}   // namespace ns_BSTScatterTableBase_SetAtImpl_BSTScatterTableTraits_BSFixedString_BShkbUtils_BShkbAnimationGraph_9

// @f4 0x14162e580  bscore/BSTScatterTable.h:1058
void BSTScatterTableBase_Rehash_BSFixedString_bool_BSTScatterTableScrapAllocator(ScatterTable* table);
void BSCRC32_GenerateCRC_uint64(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_BSFixedString_bool_BSTScatterTableScrapAllocator_BSTScatterTableKernel(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_BSTScatterTableTraits_BSFixedString_bool_BShkbAnimationGraph(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_BSFixedString_bool_BSTScatterTableScrapAllocator(table);
    }
}

// @f4 0x14162e610  bsanimation/BShkbAnimationGraph.cpp:3076
namespace ns_BShkbAnimationGraph_SetQuadVariableImplHelper_hkQuaternionf {
// CRC-32 of a 64-bit value.
void BSCRC32_GenerateCRC_uint64(uint32_t& crc, uint64_t value, uint32_t seed);

// Scatter-table entry: key, value index, next in chain.
struct IndexEntry {
    uint64_t key;
    int32_t index;
    uint32_t unk0C;
    IndexEntry* next;
};

// Scatter table mapping keys to value indices.
struct IndexScatterTable {
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    IndexEntry* sentinel;
    void* allocator;
    IndexEntry* entries;

    bool Find(const uint64_t& key, IndexEntry*& result) {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(hash, key, 0);
        IndexEntry* found = 0;
        if (entries) {
            IndexEntry* entry = &entries[hash & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            result = found;
        return ok;
    }
};

// Owner of the scatter table at +0x80.
struct IndexMapOwner {
    IndexScatterTable& GetTable() { return *reinterpret_cast<IndexScatterTable*>(reinterpret_cast<uint8_t*>(this) + 0x80); }
};

// Vector storage: slot indices at +0x10, 16-byte vectors at +0x20.
struct VectorStorage {
    void* unk00;
    void* unk08;
    int32_t* slots;
    void* unk18;
    __m128* vectors;
};

VectorStorage* BShkbUtils_GetCurrentVariableSetFromGraph(void* source);

struct BShkbAnimationGraph {
    IndexMapOwner*& GetOwner() { return *reinterpret_cast<IndexMapOwner**>(reinterpret_cast<uint8_t*>(this) + 0x370); }
    void*& GetSource() { return *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(this) + 0x378); }

    bool BShkbAnimationGraph_SetQuadVariableImplHelper_hkQuaternionf(const uint64_t* key, const __m128* value);
};

// Writes value into the vector slot registered for key; false when the key or storage is missing.
bool BShkbAnimationGraph::BShkbAnimationGraph_SetQuadVariableImplHelper_hkQuaternionf(const uint64_t* arVarName, const __m128* arVal) {
    VectorStorage* storage = BShkbUtils_GetCurrentVariableSetFromGraph(GetSource());
    if (!storage)
        return false;
    IndexScatterTable& table = GetOwner()->GetTable();
    IndexEntry* entry;
    if (table.Find(*arVarName, entry)) {
        storage->vectors[storage->slots[entry->index]] = *arVal;
        return true;
    }
    return false;
}
}   // namespace ns_BShkbAnimationGraph_SetQuadVariableImplHelper_hkQuaternionf

// @f4 0x14162e6f0  bsanimation/BShkbAnimationGraph.cpp:3076
namespace ns_BShkbAnimationGraph_SetQuadVariableImplHelper_hkVector4f {
// src: PC_PDB_2019 0x14162e6f0
// BShkbAnimationGraph::SetQuadVariableImplHelper<hkVector4f>: look a behavior-graph
// variable up by name and, when the graph's current variable set knows it, store a
// four-float value into the set's quad array.


class hkbBehaviorGraph;


// The values a behavior graph's variables hold: the 32-bit ones, then the
// four-float ones.  src: PC_PDB_2019
class hkbVariableValueSet
{
public:
    void* m_pVfTable;                   // 0x00
    unsigned int m_uiRefCount;          // 0x08
    unsigned int m_uiUnused0c;          // 0x0c
    hkArray<int> m_wordValues;          // 0x10
    hkArray<hkVector4f> m_quadValues;   // 0x20
};

// The CRC the engine's hash tables key their entries by.  src: PC_PDB_2019
namespace BSCRC32
{
    void GenerateCRC(unsigned int& auiCRC, unsigned __int64 ullKey, unsigned int uiSeed);
}

namespace BShkbHkxDB
{
    // One slot of the project's variable table: the interned variable name, the
    // variable's index, and the next slot of the same hash chain.  src: reasoned name
    struct VariableEntry
    {
        BSFixedString sName;     // 0x00
        int iVariable;           // 0x08
        VariableEntry* pNext;    // 0x10  null while the slot is free
    };

    // The variable table: a slot array, one chain per slot.  src: reasoned name
    struct VariableTable
    {
        unsigned int uiUnused00;         // 0x00
        unsigned int uiCapacity;         // 0x04  slot count, a power of two
        unsigned int uiFree;             // 0x08
        unsigned int uiLastFree;         // 0x0c
        VariableEntry* pChainEnd;        // 0x10  what the last slot of a chain points at
        unsigned __int64 uiUnused18;     // 0x18
        VariableEntry* pSlots;           // 0x20
    };

    // The project's variable database.  src: PC_PDB_2019
    class ProjectDBData
    {
    public:
        char m_unknown000[0x80];      // 0x000  the project's other tables
        VariableTable kVariableTable; // 0x080
    };
}

// The animation graph, as far as this helper reads it.  src: PC_PDB_2019
class BShkbAnimationGraph
{
private:
    template <class T>
    bool SetQuadVariableImplHelper(BSFixedString const& arVarName, T const& arVal);

    char m_unknown000[0x370];                       // 0x000  driver, refcount and event sources
    BShkbHkxDB::ProjectDBData* pProjectDBData;      // 0x370
    hkbBehaviorGraph* sphkbBehaviorGraph;           // 0x378
};

namespace BShkbUtils
{
    hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* apGraph);
}

template <class T>
bool BShkbAnimationGraph::SetQuadVariableImplHelper(BSFixedString const& arVarName, T const& arVal)
{
    hkbVariableValueSet* pValues = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
    if (!pValues)
        return false;

    // The project database holds the table the graph's variable names live in.
    BShkbHkxDB::ProjectDBData* pDB = pProjectDBData;

    unsigned int uiHash;
    BSCRC32::GenerateCRC(uiHash, (unsigned __int64)arVarName.pData, 0);

    BShkbHkxDB::VariableEntry* pFound = 0;
    if (pDB->kVariableTable.pSlots)
    {
        BShkbHkxDB::VariableEntry* pEntry =
            &pDB->kVariableTable.pSlots[(size_t)uiHash & (pDB->kVariableTable.uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            const void* pName = arVarName.pData;
            do
            {
                if (pEntry->sName.pData == pName)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
            } while (pEntry && pEntry != pDB->kVariableTable.pChainEnd);
        }
    }

    bool bFound = pFound != 0;
    if (bFound)
    {
        int iVariable = pFound->iVariable;
        int iQuad = pValues->m_wordValues[iVariable];
        pValues->m_quadValues[iQuad].m_quad = arVal.m_quad;
        return true;
    }
    return bFound;
}

template bool BShkbAnimationGraph::SetQuadVariableImplHelper<hkVector4f>(
    BSFixedString const& arVarName, hkVector4f const& arVal);
}   // namespace ns_BShkbAnimationGraph_SetQuadVariableImplHelper_hkVector4f

// @f4 0x14162e7e0  bsanimation/BShkbAnimationGraph.cpp:3059
namespace ns_BShkbAnimationGraph_SetWordVariableImplHelper_int {
class BSFixedString
{
public:
    const char* data;
};

namespace BSCRC32 { void GenerateCRC(unsigned int&, unsigned __int64, unsigned int); }

class hkbBehaviorGraph;
class hkbVariableValueSet : public hkReferencedObject
{
public:
    hkArray<int> words;
};
namespace BShkbUtils { hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph*); }

namespace BShkbHkxDB {
struct VariableEntry
{
    const char* name;
    int index;
    VariableEntry* next;
};
class ProjectDBData
{
public:
    unsigned char state[0x84];
    unsigned int capacity;
    unsigned char tableState[8];
    VariableEntry* sentinel;
    unsigned char allocator[8];
    VariableEntry* entries;


};
}

class BShkbAnimationGraph
{
public:
    template<class T> bool SetWordVariableImplHelper(const BSFixedString& arVarName, T aVal);
private:
    unsigned char state[0x370];
    BShkbHkxDB::ProjectDBData* pProjectDBData;
    hkRefPtr<hkbBehaviorGraph> sphkbBehaviorGraph;
};

// src: PC_PDB_2019 0x14162e7e0
template<> bool BShkbAnimationGraph::SetWordVariableImplHelper<int>(const BSFixedString& arVarName, int aVal)
{
    hkbVariableValueSet* set = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph.val());
    if (!set) return false;
    typedef BShkbHkxDB::VariableEntry Entry;
    BShkbHkxDB::ProjectDBData* db = pProjectDBData;
    unsigned int hash;
    BSCRC32::GenerateCRC(hash, reinterpret_cast<uintptr_t>(arVarName.data), 0);
    Entry* found = 0;
    if (db->entries)
    {
        Entry* it = db->entries + (hash & (db->capacity - 1));
        if (it && it->next)
        {
            do
            {
                if (it->name == arVarName.data) { found = it; break; }
                it = it->next;
            } while (it && it != db->sentinel);
        }
    }
    bool ok = found != 0;
    int index;
    if (ok) index = found->index;
    if (!ok) return false;
    if (index < 0 || index >= set->words.getSize()) return false;
    set->words[index] = aVal;
    return true;
}
}   // namespace ns_BShkbAnimationGraph_SetWordVariableImplHelper_int

// @f4 0x14162e8c0  bsanimation/BShkbAnimationGraph.cpp:3059
namespace ns_BShkbAnimationGraph_SetWordVariableImplHelper_float {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& aiCRC, unsigned __int64 aiData, unsigned int aiStart);
}

class hkbBehaviorGraph;

class hkbVariableValueSet {
public:
    uint8_t unk00[0x10];
    int32_t* m_wordVariableValues;     // 10
    int m_wordVariableValuesSize;      // 18

    void SetWordValue(int index, float value) { m_wordVariableValues[index] = *reinterpret_cast<const int32_t*>(&value); }
};

namespace BShkbUtils {
    hkbVariableValueSet* GetCurrentVariableSetFromGraph(hkbBehaviorGraph* apGraph);
}

// Name to variable index scatter table.
struct VariableIndexTable {
    struct Entry {
        uint64_t key;
        int value;
        Entry* next;
    };

    uint32_t unk00;
    uint32_t capacity;     // 04
    uint32_t free;         // 08
    uint32_t lastFree;     // 0C
    Entry* sentinel;       // 10
    void* allocator;       // 18
    Entry* entries;        // 20

    bool Find(unsigned int crc, const uint64_t& key, Entry*& out) const
    {
        Entry* found = 0;
        if (entries) {
            Entry* entry = &entries[crc & (capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == key) {
                        found = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != sentinel);
            }
        }
        bool ok = found != 0;
        if (ok)
            out = found;
        return ok;
    }
};

struct ProjectDBData {
    uint8_t unk00[0x80];
    VariableIndexTable VariableIndexMap;  // 80
};

class BShkbAnimationGraph {
private:
    template <class T>
    bool SetWordVariableImplHelper(const BSFixedString& arVarName, T aVal);

public:
    uint8_t unk000[0x370];
    ProjectDBData* pProjectDBData;           // 370
    hkbBehaviorGraph* sphkbBehaviorGraph;    // 378
};

// Writes a word variable of the current behavior graph by name.
// src: PC_PDB_2019 0x14162e8c0
template <>
bool BShkbAnimationGraph::SetWordVariableImplHelper<float>(const BSFixedString& arVarName, float aVal)
{
    hkbVariableValueSet* pSet = BShkbUtils::GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
    if (pSet) {
        const uint64_t& key = reinterpret_cast<const uint64_t&>(arVarName.pData);
        VariableIndexTable& table = pProjectDBData->VariableIndexMap;
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        VariableIndexTable::Entry* pEntry;
        if (table.Find(crc, key, pEntry)) {
            int index = pEntry->value;
            if (index >= 0 && index < pSet->m_wordVariableValuesSize) {
                pSet->SetWordValue(index, aVal);
                return true;
            }
        }
    }
    return false;
}
}   // namespace ns_BShkbAnimationGraph_SetWordVariableImplHelper_float

// @f4 0x14162e9b0  bsanimation/BShkbAnimationGraph.cpp:3059
namespace ns_BShkbAnimationGraph_SetWordVariableImplHelper_bool {
// One entry of a scatter table keyed by a fixed string's data pointer.  src: modding community (BSTScatterTable)
struct NameIndexEntry {
    const char* key;
    int32_t index;
    NameIndexEntry* next;
};

void BSCRC32_GenerateCRC_uint64(uint32_t* hash, const char* key, uint32_t seed);

// A position in the table; null is the end.
struct NameIndexIterator {
    NameIndexIterator(NameIndexEntry* entry) : entry(entry) {}
    bool operator!=(const NameIndexIterator& other) const { return entry != other.entry; }

    NameIndexEntry* entry;
};

// A scatter table from names to indices.
struct NameIndexTable {
    NameIndexIterator end() { return NameIndexIterator(nullptr); }

    NameIndexIterator find(const char* const& key) {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, key, 0);
        NameIndexEntry* found = nullptr;
        NameIndexEntry* entry = entries ? &entries[hash & (capacity - 1)] : nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return NameIndexIterator(found);
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    NameIndexEntry* sentinel;
    uint64_t allocatorUnk20;
    NameIndexEntry* entries;
};

// An owner of the name table.
struct ProjectDBData {
    uint8_t unk00[0x78];
    NameIndexTable names;
};

// The values the indices refer to.
struct IndexedValues {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t* values;
    int32_t count;
};

// Reads the index of key; returns whether the table has it.
inline bool GetNameIndex(NameIndexTable& names, const char* const& key, int32_t& index) {
    NameIndexIterator it = names.find(key);
    bool found = it != names.end();
    if (found) {
        index = it.entry->index;
    }
    return found;
}

class hkbBehaviorGraph;
struct BShkbAnimationGraph {
    bool BShkbAnimationGraph_SetWordVariableImplHelper_bool(const char* const& name, bool value);

    uint8_t unk000[0x370];
    ProjectDBData* pProjectDBData;
    hkbBehaviorGraph* sphkbBehaviorGraph;
};

IndexedValues* BShkbUtils_GetCurrentVariableSetFromGraph(void* source);

// Looks up name and sets the value at its index; returns whether it was set.
bool BShkbAnimationGraph::BShkbAnimationGraph_SetWordVariableImplHelper_bool(const char* const& arVarName, bool aVal) {
    IndexedValues* values = BShkbUtils_GetCurrentVariableSetFromGraph(sphkbBehaviorGraph);
    if (values) {
        int32_t index;
        if (GetNameIndex(pProjectDBData->names, arVarName, index) && index >= 0 && index < values->count) {
            values->values[index] = aVal;
            return true;
        }
    }
    return false;
}
}   // namespace ns_BShkbAnimationGraph_SetWordVariableImplHelper_bool

// @f4 0x14162ea90  bscore/bstarrayalg.inl:336
namespace ns_SortedInsert_BShkbAnimationGraph {
class SortedPointerArray;
class ArrayEntry;
typedef int (*EntryCompare)(const ArrayEntry*, const ArrayEntry*);

extern int32_t FindFirstGreaterEqualSorted_BSTTuple_int_BShkbAnimationGraph_BShkbAnimationGraph(const SortedPointerArray* entries, ArrayEntry* const& entry, EntryCompare compare);
extern void BSTArray_Insert_BShkbAnimationGraph(SortedPointerArray* entries, uint32_t index, ArrayEntry* const& entry);

int32_t SortedInsert_BShkbAnimationGraph(SortedPointerArray* arArray, ArrayEntry* const& arValue, EntryCompare arFunctor)
{
    const int32_t index = FindFirstGreaterEqualSorted_BSTTuple_int_BShkbAnimationGraph_BShkbAnimationGraph(arArray, arValue, arFunctor);
    if (index != -1)
        BSTArray_Insert_BShkbAnimationGraph(arArray, index, arValue);
    return index;
}
}   // namespace ns_SortedInsert_BShkbAnimationGraph

// @f4 0x14162eaf0  bsmain/bsnodevisitation.h:394
namespace ns_BSVisit_TraverseScenegraphAVObjects_BShkbUtils_RemoveControllersFunctor {
struct TraversalVisitor;

int BShkbUtils_RemoveControllersFunctor_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_BShkbUtils_RemoveControllersFunctor(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = BShkbUtils_RemoveControllersFunctor_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_BShkbUtils_RemoveControllersFunctor(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_BShkbUtils_RemoveControllersFunctor

// @f4 0x14162ebc0  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_48478ede {
struct Node;

struct Visitor {
    void* unk00;
};

class CollisionObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual void unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void* IsbhkNPCollisionObject();

    uint8_t field08[0x10];
    uint16_t flags;
    uint16_t unk1a;
    uint32_t unk1c;
    void* boundObject;
};

class NiAVObject {
public:
    virtual void unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void unk18();
    virtual Node* unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();

    uint8_t field08[0xf8];
    CollisionObject* m_spCollisionObject;
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;
    uint16_t capacity;
    uint16_t count;
};

// src: PC_PDB_2019 0x14162ebc0
int BSVisit_TraverseScenegraphNPCollision_lambda_48478ede(NiAVObject* apAVObject, Visitor* visitor)
{
    uint32_t index = 0;
    int result = 0;

    if (apAVObject) {
        CollisionObject* collision = apAVObject->m_spCollisionObject;
        if (collision) {
            if (collision->IsbhkNPCollisionObject() != 0 && collision->boundObject == visitor->unk00)
                collision->flags |= 0x400;
        }

        Node* node = apAVObject->unk20();
        if (node) {
            uint32_t count = node->count;
            for (; index < count; ++index) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[index];
                result = BSVisit_TraverseScenegraphNPCollision_lambda_48478ede(child, visitor);
            }
        }
    }

    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_48478ede

// @f4 0x14162ec90  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e1b71fb1 {
struct Node;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    Node* (*getOwner)(Node* self);
    void* slots_28_c7[20];
    void* (*queryChild)(Node* self);
};

struct Node {
    NodeVtable* vtable;
    char pad_08[0xf8];
    Node* child;
    char pad_108[0x20];
    Node** items;
    char pad_130[2];
    unsigned short itemCount;
};

int BShkbAnimationGraph_lambda_e1b71fb1_operator_call(Context* context, Node* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_e1b71fb1(Node* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        Node* child = apAVObject->child;
        if (child && child->vtable->queryChild(child)) {
            result = BShkbAnimationGraph_lambda_e1b71fb1_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            Node* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    Node* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_e1b71fb1(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e1b71fb1

// @f4 0x14162ed70  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e7b98a6f {
// src: PC_PDB_2019 0x14162ed70
// BSVisit::TraverseScenegraphNPCollision<lambda> (BSAnimation/BShkbAnimationGraph.cpp): depth-first walk over a scene
// graph, handing each object's Havok NP collision object to the visitor, until the visitor asks to stop. The lambda's
// own name cannot be spelled in source, so this instance is written as a plain function under its placeholder name.

class NiNode;

// src: PC_PDB_2019 (NiCollisionObject); slot 25 tells whether the object is in a physics world
class NiAVObject;

class NiCollisionObject
{
public:
    virtual ~NiCollisionObject();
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
    virtual void* GetWorld();

    volatile long m_uiRefCount;      // 08
    NiAVObject* m_pkSceneObject;     // 10
};

// src: PC_PDB_2019 (bhkNPCollisionObject, reduced: physics system and the body index inside it)
class bhkNPCollisionObject : public NiCollisionObject
{
public:
    char pad18[0x20 - 0x18];
    bhkPhysicsSystem* spSystem;      // 20 BSTSmartPointer<bhkPhysicsSystem>
    uint32_t uiSystemBodyIdx;        // 28
};

// src: RTTI / vtable layout; fields from PC_PDB_2019 (NiAVObject; slot 4 IsNode returns this in NiNode)
class NiAVObject
{
public:
    virtual ~NiAVObject();
    virtual void VirtualSlot01();
    virtual void* GetRTTI() const;
    virtual NiNode* IsNode();
    virtual const NiNode* IsNode() const;

    char pad08[0x100 - 0x08];                     // NiObjectNET data, transforms, bounds: not used here
    bhkNPCollisionObject* m_spCollisionObject;    // 100 NiPointer<NiCollisionObject>
};

class NiNode : public NiAVObject
{
public:
    char pad108[0x128 - sizeof(NiAVObject)];   // NiAVObject tail and NiNode data before the children, not used here
    NiAVObject** m_children;                   // 128 NiTObjectArray<NiPointer<NiAVObject>>
    uint16_t m_childrenCapacity;               // 130
    uint16_t m_childrenSize;                   // 132
};

namespace BSVisit
{
    enum BSVisitControl
    {
        kContinue = 0,
        kStop = 1,
        kSkipChildren = 2
    };

    // The BShkbAnimationGraph.cpp lambda: finds the body index of the collision object that belongs to the given
    // physics system and scene object, and stops once one is known.
    struct FindSystemBodyFunctor
    {
        __forceinline BSVisitControl operator()(bhkNPCollisionObject* collision) const
        {
            if (!collision->GetWorld())
                return kContinue;
            if (collision->spSystem == pSystem && collision->m_pkSceneObject == pSceneObject)
                ruiBodyIdx = collision->uiSystemBodyIdx;
            return ruiBodyIdx != (uint32_t)-1 ? kStop : kContinue;
        }

        bhkPhysicsSystem* pSystem;
        NiAVObject* pSceneObject;
        uint32_t& ruiBodyIdx;
    };

    BSVisitControl TraverseScenegraphNPCollision(NiAVObject* apAVObject, const FindSystemBodyFunctor& visitor)
    {
        uint32_t i = 0;
        BSVisitControl result = kContinue;
        if (apAVObject) {
            bhkNPCollisionObject* collision = apAVObject->m_spCollisionObject;
            if (collision)
                result = visitor(collision);
            if (result == kSkipChildren) {
                result = kContinue;
            } else {
                NiNode* node = apAVObject->IsNode();
                if (node) {
                    uint32_t count = node->m_childrenSize;
                    for (; i < count; ++i) {
                        if (result == kStop)
                            break;
                        NiAVObject* child = node->m_children[i];
                        result = TraverseScenegraphNPCollision(child, visitor);
                    }
                }
            }
        }
        return result;
    }
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_e7b98a6f

// @f4 0x14162eef0  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_float {
// Allocates a float buffer and returns its actual element capacity.
struct hkMemoryAllocator {
 virtual ~hkMemoryAllocator(); virtual void* AllocateMemoryBlock(int); virtual void ReleaseBlock(void*,int);
 virtual void* AllocateBufferWithSize(int&); virtual void ReturnMemory(void*,int);
 float* hkMemoryAllocator_bufAlloc_float(int& requested);
};
float* hkMemoryAllocator::hkMemoryAllocator_bufAlloc_float(int& reqNumInOut) {
 int n=reqNumInOut*4;
 void* p=AllocateBufferWithSize(n); reqNumInOut=n/4; return static_cast<float*>(p);
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_float

// @f4 0x14162ef30  Havok/common/base/memory/allocator/hkMemoryAllocator.h:187
namespace ns_hkMemoryAllocator_bufAlloc_hkQsTransformf {
struct hkMemoryAllocator {
    virtual void v0(); virtual void blockAlloc(); virtual void blockFree();
    virtual void* Allocate(int& bytes);
};
struct hkQsTransformf { char data[0x30]; };
hkQsTransformf* hkMemoryAllocator_bufAlloc_hkQsTransformf(hkMemoryAllocator* a, int& reqNumInOut) {
    int bytes = reqNumInOut * (int)sizeof(hkQsTransformf);
    hkQsTransformf* p = (hkQsTransformf*)a->Allocate(bytes);
    reqNumInOut = bytes / (int)sizeof(hkQsTransformf);
    return p;
}
}   // namespace ns_hkMemoryAllocator_bufAlloc_hkQsTransformf

// @f4 0x14162efc0  Havok/common/base/container/array/hkArrayUtil.inl:52
namespace ns_hkArrayUtil_constructWithArray_hkaSkeleton_LocalFrameOnBone {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    // Takes a reference.
    LocalHkRefPtr(const LocalHkRefPtr& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A reference-counted object with a 16-bit value.  src: reasoned
struct hkRefPtrWithValue {
    // Takes a reference, copies the value.
    hkRefPtrWithValue(const hkRefPtrWithValue& other) : object(other.object), value(other.value) {}
    LocalHkRefPtr object;
    uint16_t value;
};

// src: reasoned name (copy-constructs count elements in place, as hkArrayUtil does)
void CopyConstructHavokReferences(hkRefPtrWithValue* t, int n, const hkRefPtrWithValue* tcopy)
{
    for (int i = 0; i < n; i++)
        new (&t[i]) hkRefPtrWithValue(tcopy[i]);
}
}   // namespace ns_hkArrayUtil_constructWithArray_hkaSkeleton_LocalFrameOnBone

// @f4 0x14162f160  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkaSkeleton_LocalFrameOnBone {




// src: RTTI (class key)
class hkaSkeleton {
public:
    // class key unknown (no RTTI)
    struct LocalFrameOnBone {
    public:
        hkRefPtr<hkReferencedObject> m_object;  // src: reasoned (the one member with a destructor)
        uint8_t pad08[0x8];  // src: reasoned (the loop step)
    };
};

// Type traits Havok's array code selects on.  src: modding community (Buffout 4 PDB)
namespace hkTrait {
template <int VALUE>
struct TraitBool {
};
}

// Havok's untyped array helpers.  src: modding community (Buffout 4 PDB)
struct hkArrayUtil {
    template <class T>
    static void destruct(T* t, int n, hkTrait::TraitBool<0> hasTrivialDestructor)
    {
        for (int i = n - 1; i >= 0; i--) {
            t[i].~T();
        }
    }
};

// Destroys count items, the last first.  src: modding community (Buffout 4 PDB)
template <>
void hkArrayUtil::destruct<hkaSkeleton::LocalFrameOnBone>(hkaSkeleton::LocalFrameOnBone* elements, int count, hkTrait::TraitBool<0> hasTrivialDestructor)
{
    for (int i = count - 1; i >= 0; i--) {
        elements[i].~LocalFrameOnBone();
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkaSkeleton_LocalFrameOnBone

// @f4 0x14162f1e0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkaSkeleton_Partition {

namespace hkaSkeleton
{
	class Partition
	{
	public:
		hkStringPtr m_name;
		unsigned __int64 m_rest;
	};

}

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~Partition();
}

template void hkArrayUtil::destruct<hkaSkeleton::Partition>(hkaSkeleton::Partition* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkaSkeleton_Partition

// @f4 0x14162f220  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbAssetBundle {
// hkArrayUtil_destruct_hkRefPtr_hkbAssetBundle: destroys a run of reference-counted object pointers from the last to the first, releasing each
// reference (the out-of-line copy of the SDK's hkArrayUtil::destruct for hkRefPtr elements).
// Written after the Havok 2014.1.0 SDK headers (hkArrayUtil, hkRefPtr, hkReferencedObject, hkBaseObject), whose
// HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins of those classes until include/ has them.


// src: Havok 2014.1.0 SDK, Common/Base/Object/hkReferencedObject.h and .inl
class hkClass;



// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArrayUtil.h and .inl (the class-type overload)
struct hkArrayUtil
{
    template <class T>
    static void hkArrayUtil_destruct_hkRefPtr_hkbAssetBundle(T* t, int n)
    {
        for (int i = n - 1; i >= 0; --i)
            t[i].~T();
    }
};

template void hkArrayUtil::hkArrayUtil_destruct_hkRefPtr_hkbAssetBundle<hkRefPtr<hkReferencedObject> >(hkRefPtr<hkReferencedObject>* t, int n);
}   // namespace ns_hkArrayUtil_destruct_hkRefPtr_hkbAssetBundle

// @f4 0x14162f2b0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkStringPtr {
void hkStringPtr_dtor(void** element);

// src: reasoned name, processes pointer slots from the last element to the first.
void ProcessPointerSlotsInReverse(void** t, int32_t n)
{
    for (int32_t index = n - 1; index >= 0; --index) {
        hkStringPtr_dtor(&t[index]);
    }
}
}   // namespace ns_hkArrayUtil_destruct_hkStringPtr

// @f4 0x14162f2f0  Havok/common/base/container/array/hkArrayUtil.inl:66
namespace ns_hkArrayUtil_destruct_hkaBone {

class hkUnnamedElement
{
public:
	hkStringPtr m_name;
	unsigned __int64 m_rest;
};

namespace hkTrait
{
	template <int N>
	struct TraitBool
	{
	};
}

class hkArrayUtil
{
public:
	template <typename T>
	static void destruct(T* p, int n, hkTrait::TraitBool<0> aTrait);
};

template <typename T>
void hkArrayUtil::destruct(T* t, int n, hkTrait::TraitBool<0>)
{
	for (int i = n - 1; i >= 0; --i)
		t[i].~hkUnnamedElement();
}

template void hkArrayUtil::destruct<hkUnnamedElement>(hkUnnamedElement* p, int n, hkTrait::TraitBool<0> aTrait);
}   // namespace ns_hkArrayUtil_destruct_hkaBone

// @f4 0x14162f3f0  Havok/common/base/memory/router/hkMemoryRouter.h:320
namespace ns_hkAllocateChunk_hkbEvent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator {
public:
    virtual void Slot00();
    virtual void* blockAlloc(unsigned int size);
};

// src: reasoned; the per-thread context keeps its allocator at +0x58
struct ThreadContext {
    char unk00[0x58];
    hkMemoryAllocator* allocator;  // 58
};

// src: Windows import (TlsGetValue); allocates count 24-byte items from this thread allocator (slot 1). Name unknown.
void* hkAllocateChunk_hkbEvent(unsigned int numberOfObjects)
{
    ThreadContext* context = static_cast<ThreadContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return context->allocator->blockAlloc(numberOfObjects * 24);
}
}   // namespace ns_hkAllocateChunk_hkbEvent

// @f4 0x14162f420  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_short {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

typedef uint16_t Elem;

Elem* hkAllocateStack_short(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(Elem)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (Elem*)cur;
    }
    return (Elem*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_short

// @f4 0x14162f470  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_CachedBodyInitData {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct CachedBodyInitData { uint64_t d[12]; };

CachedBodyInitData* hkAllocateStack_CachedBodyInitData(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(CachedBodyInitData)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (CachedBodyInitData*)cur;
    }
    return (CachedBodyInitData*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_CachedBodyInitData

// @f4 0x14162f4c0  Havok/common/base/memory/router/hkMemoryRouter.h:372
namespace ns_hkAllocateStack_hkbGeneratorOutputUtils_TrackInfo {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void* hkLifoAllocator_allocateFromNewSlab(void* stack, int bytes);

struct hkLifoAllocator {
    uint64_t unk00[2];
    int32_t m_maxAllocSize;
    uint32_t pad14;
    uint8_t* m_cur;
    uint8_t* m_end;
};

struct hkMemoryRouter {
    hkLifoAllocator m_stack;
};

struct TrackInfo { uint16_t d[3]; };

TrackInfo* hkAllocateStack_hkbGeneratorOutputUtils_TrackInfo(int n) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    int bytes = ((n * (int)sizeof(TrackInfo)) + 0x7f) & ~0x7f;
    uint8_t* cur = r->m_stack.m_cur;
    uint8_t* next = cur + bytes;
    if (bytes <= r->m_stack.m_maxAllocSize && next <= r->m_stack.m_end) {
        r->m_stack.m_cur = next;
        return (TrackInfo*)cur;
    }
    return (TrackInfo*)hkLifoAllocator_allocateFromNewSlab(&r->m_stack, bytes);
}
}   // namespace ns_hkAllocateStack_hkbGeneratorOutputUtils_TrackInfo

// @f4 0x14162f510  Havok/common/base/memory/router/hkMemoryRouter.h:296
namespace ns_hkDeallocate_hkVector4f {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_easyFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void hkDeallocate_hkVector4f(void* ptr) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_easyFree(r->m_heap, ptr);
}
}   // namespace ns_hkDeallocate_hkVector4f

// @f4 0x14162f540  Havok/common/base/memory/router/hkMemoryRouter.h:327
namespace ns_hkDeallocateChunk_hkbEvent {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

// The per-thread data block, reached through the thread's slot.  src: reasoned name
struct ThreadBlock {
    char pad00[0x58];
    class Dispatcher* dispatcher;  // 0x58
};

// The interface the thread dispatcher implements.  src: reasoned name
class Dispatcher {
public:
    virtual void unknown00();
    virtual void blockAlloc();
    virtual void blockFree(void* owner, uint32_t offset);  // 0x10
};

// Hands the item to the thread's dispatcher at a 0x18-byte stride.
void hkDeallocateChunk_hkbEvent(void* ptr, unsigned int numberOfObjects)
{
    ThreadBlock* block = (ThreadBlock*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    block->dispatcher->blockFree(ptr, numberOfObjects * 0x18);
}
}   // namespace ns_hkDeallocateChunk_hkbEvent

// @f4 0x14162f580  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_short {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    uint8_t pad20[0x8];
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;


// Frees numElements Ts taken from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
void hkDeallocateStack(T* elements, int numElements);

template <>
void hkDeallocateStack<short>(short* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(short)) + 127) & ~127;
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    allocator.blockFree(elements, numBytes);
}
}   // namespace ns_hkDeallocateStack_short

// @f4 0x14162f5f0  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_CachedBodyInitData {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct LifoAllocator
{
    void* vtable;
    uint64_t unk08;
    int slabSize;
    uint32_t unk14;
    char* cur;
    char* end;
    char* firstNonLifoEnd;
};

void hkLifoAllocator_slowBlockFree(LifoAllocator* allocator, void* p, int numBytes);

void hkDeallocateStack_CachedBodyInitData(void* ptr, int n)
{
    int numBytes = (n * 96 + 127) & ~127;
    LifoAllocator* allocator = static_cast<LifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int alignedSize = (numBytes + 15) & ~15;
    if (numBytes <= allocator->slabSize && static_cast<char*>(ptr) + alignedSize == allocator->cur &&
        allocator->firstNonLifoEnd != ptr)
    {
        allocator->cur = static_cast<char*>(ptr);
    }
    else
    {
        hkLifoAllocator_slowBlockFree(allocator, ptr, alignedSize);
    }
}
}   // namespace ns_hkDeallocateStack_CachedBodyInitData

// @f4 0x14162f660  Havok/common/base/memory/router/hkMemoryRouter.h:385
namespace ns_hkDeallocateStack_hkbGeneratorOutputUtils_TrackInfo {
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);

class hkLifoAllocator
{
public:
    inline void blockFree(void* p, int rounded)
    {
        int size = (rounded + 15) & 0xfffffff0;
        if (rounded > m_slabSize || (char*)p + size != m_cur || m_firstNonLifoEnd == p)
            slowBlockFree(p, size);
        else
            m_cur = p;
    }
protected:
    void slowBlockFree(void* p, int numBytes);
    char _pad[0x10];
    int m_slabSize;
    void* m_cur;
    void* m_end;
    void* m_firstNonLifoEnd;
};

namespace hkbGeneratorOutputUtils
{
struct TrackInfo
{
    short m_capacity;
    short m_elementSizeBytes;
    signed char m_flags;
    signed char m_type;
};
}

template<typename T>
void hkDeallocateStack(T* ptr, int n);

// src: PC_PDB_2019 0x14162f660
template<>
void hkDeallocateStack<hkbGeneratorOutputUtils::TrackInfo>(hkbGeneratorOutputUtils::TrackInfo* ptr, int n)
{
    int rounded = (n * (int)sizeof(hkbGeneratorOutputUtils::TrackInfo) + 127) & 0xffffff80;
    static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter))->blockFree(ptr, rounded);
}
}   // namespace ns_hkDeallocateStack_hkbGeneratorOutputUtils_TrackInfo

// @f4 0x14162f790  bssystem/bstfactory.h:205
// The factory vtable this constructor installs; src: RTTI vtable symbol
// ??_7?$AutoRegisterFactory@U?$BSTDerivedCreator@V?$CombatInventoryItemMagicT@VCombatInventoryItemStaff@@VCombatMagicCasterCloak@@@@VCombatObjectBase@@@@V?$BSTCreateFactoryManager@IVCombatObjectBase@@$0CAA@@@@@6B@
extern void *AutoRegisterFactory_vftable_BShkbAnimationGraphLoadScrapper;

// The object being registered.
struct RegisterObject {
    void **vtable;   // +0x00
};

// The registration manager the object registers itself with.
struct RegisterManager {
    uint64_t unk000;
    uint64_t unk008;
};

RegisterManager *BSTSingletonImplicit_QInstance_BSAnimationGraphLoadScrapper();
void BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_2(void *manager, void *creator, RegisterObject **registered);

void *AutoRegisterFactory_ctor_BShkbAnimationGraphLoadScrapper(RegisterObject *self, void *creator)
{
    self->vtable = &AutoRegisterFactory_vftable_BShkbAnimationGraphLoadScrapper;

    RegisterObject *registered = self;
    BSTScatterTableBase_SetAtImpl_BShkbAnimationGraph_2(&BSTSingletonImplicit_QInstance_BSAnimationGraphLoadScrapper()->unk008, creator, &registered);

    return self;
}

// @f4 0x14162f7e0  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_BShkbUtils_SavedActiveTransitionInfo_ctor {
// Stand-in for the member at 0x18; its constructor is BSTArrayBase_ctor (one of the BSTArray constructors listed in BSTArray.h).
class Member_BSTArrayBase_ctor
{
public:
    Member_BSTArrayBase_ctor();

    void* data[3];
};

class Container
{
public:
    Container(uint32_t first, uint32_t second);

    void* pointer00;               // 0x00
    uint64_t value08;              // 0x08
    uint32_t value10;              // 0x10
    Member_BSTArrayBase_ctor member;   // 0x18
};

void BSTArray_InitialSetup_SavedActiveTransitionInfo(Container* container, uint32_t first, uint32_t second);

// Clears the header fields, constructs the member, then initialises through BSTArray_InitialSetup_SavedActiveTransitionInfo.
Container::Container(uint32_t auiReserveSize, uint32_t auiInitialSize) : pointer00(0), value08(0), value10(0)
{
    BSTArray_InitialSetup_SavedActiveTransitionInfo(this, auiReserveSize, auiInitialSize);
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedActiveTransitionInfo_ctor

// @f4 0x14162f830  bscore/BSScrapArray.inl:48
namespace ns_BSScrapArray_BShkbUtils_SavedIntervalTransitionInfo_ctor {
struct Sub { uint64_t unk; };
extern "C" void BSTArrayBase_ctor(Sub* s);
extern "C" void BSTArray_InitialSetup_SavedIntervalTransitionInfo(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        BSTArrayBase_ctor(&sub18);
        BSTArray_InitialSetup_SavedIntervalTransitionInfo(this, a, b);
    }
};
Obj* BSScrapArray_BShkbUtils_SavedIntervalTransitionInfo_ctor(Obj* self, uint32_t auiReserveSize, uint32_t auiInitialSize) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->sub18);
    BSTArray_InitialSetup_SavedIntervalTransitionInfo(self, auiReserveSize, auiInitialSize);
    return self;
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedIntervalTransitionInfo_ctor

// @f4 0x14162f880  bscore/BSScrapArray.inl:35
namespace ns_BSScrapArray_BShkbUtils_SavedLayerData_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSScrapArray<BShkbUtils::SavedLayerData>: a BSTArray<BShkbUtils::SavedLayerData, BSScrapArrayAllocator>.
class BShkbUtils_SavedLayerDataScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSScrapArray::BSScrapArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_SavedLayerDataScrapArray* BSScrapArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_SavedLayerDataScrapArray* BShkbUtils_SavedLayerDataScrapArray::BSScrapArray(uint32_t auiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, auiReserveSize, 16  /* sizeof(BShkbUtils::SavedLayerData) */);
    return this;
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedLayerData_ctor

// @f4 0x14162f8f0  bscore/BSScrapArray.inl:72
namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_BShkbAnimationGraph {
void BSTArray_ctor_BShkbAnimationGraph(void* apThis);

void* BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_BShkbAnimationGraph(void* apThis)
{
	BSTArray_ctor_BShkbAnimationGraph(apThis);
	return apThis;
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_BShkbAnimationGraph

// @f4 0x14162f910  bscore/BSScrapArray.inl:23
namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_BShkbAnimationGraph_2 {
void BSTArrayBase_ctor(void* child);

InitializedOwner* BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_BShkbAnimationGraph_2(InitializedOwner* self)
{
    self->first = nullptr;
    self->second = nullptr;
    self->count = 0;
    BSTArrayBase_ctor(&self->childStorage);
    return self;
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_ctor_BShkbAnimationGraph_2

// @f4 0x14162f940  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSActiveGraphIfInactiveEvent {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSActiveGraphIfInactiveEvent: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSActiveGraphIfInactiveEvent(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSActiveGraphIfInactiveEvent

// @f4 0x14162f960  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_ctor

// @f4 0x14162f980  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTEventSink_BSMovementDataChangedEvent {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSTEventSink_BSMovementDataChangedEvent: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSTEventSink_BSMovementDataChangedEvent(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSTEventSink_BSMovementDataChangedEvent

// @f4 0x14162f9a0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSSubGraphActivationUpdate {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSSubGraphActivationUpdate: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSSubGraphActivationUpdate(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSSubGraphActivationUpdate

// @f4 0x14162f9c0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_ctor

// @f4 0x14162f9e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_ctor

// @f4 0x14162fa00  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PushediStateInfo {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_PushediStateInfo(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_PushediStateInfo

// @f4 0x14162fa30  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_ctor

// @f4 0x14162fa50  bscore/BSTArray.inl:43
namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_ctor

// @f4 0x14162fa70  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_PushedSpeedContourInfo {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor_PushedSpeedContourInfo(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTArray_ctor_PushedSpeedContourInfo

// @f4 0x14162faa0  bscore/BSTArray.inl:72
namespace ns_BSTArray_BShkbUtils_SavedActiveTransitionInfo_BSScrapArrayAllocator_ctor {
struct Sub { uint64_t unk; };
extern "C" void BSTArrayBase_ctor(Sub* s);
extern "C" void BSTArray_InitialSetup_SavedActiveTransitionInfo(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        BSTArrayBase_ctor(&sub18);
        BSTArray_InitialSetup_SavedActiveTransitionInfo(this, a, b);
    }
};
Obj* BSTArray_BShkbUtils_SavedActiveTransitionInfo_BSScrapArrayAllocator_ctor(Obj* self, uint32_t aiReserveSize, uint32_t aiInitialSize) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->sub18);
    BSTArray_InitialSetup_SavedActiveTransitionInfo(self, aiReserveSize, aiInitialSize);
    return self;
}
}   // namespace ns_BSTArray_BShkbUtils_SavedActiveTransitionInfo_BSScrapArrayAllocator_ctor

// @f4 0x14162faf0  bscore/BSTArray.inl:72
namespace ns_BSTArray_ctor_SavedIntervalTransitionInfo {
struct Sub { uint64_t unk; };
extern "C" void BSTArrayBase_ctor(Sub* s);
extern "C" void BSTArray_InitialSetup_SavedIntervalTransitionInfo(void* self, uint32_t a, uint32_t b);
struct Obj {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    Sub sub18;
    Obj(uint32_t a, uint32_t b) : unk00(0), unk08(0), unk10(0) {
        BSTArrayBase_ctor(&sub18);
        BSTArray_InitialSetup_SavedIntervalTransitionInfo(this, a, b);
    }
};
Obj* BSTArray_ctor_SavedIntervalTransitionInfo(Obj* self, uint32_t aiReserveSize, uint32_t aiInitialSize) {
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;
    BSTArrayBase_ctor(&self->sub18);
    BSTArray_InitialSetup_SavedIntervalTransitionInfo(self, aiReserveSize, aiInitialSize);
    return self;
}
}   // namespace ns_BSTArray_ctor_SavedIntervalTransitionInfo

// @f4 0x14162fb40  bscore/BSTArray.inl:56
namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_ctor {
class ScrapHeap;

// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(BSTArrayBase* array);
// BSTArrayBase::InitialReserve  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t count, uint32_t itemSize);

// BSTArray<BShkbUtils::SavedLayerData, BSScrapArrayAllocator>
class BShkbUtils_SavedLayerDataScrapBSTArray : public BSScrapArrayAllocator, public BSTArrayBase {
public:
    // BSTArray::BSTArray(uint)  // src: modding community (Buffout 4 PDB)
    BShkbUtils_SavedLayerDataScrapBSTArray* BSTArray(uint32_t count);
};

// Constructs an empty array and reserves room for count items.
BShkbUtils_SavedLayerDataScrapBSTArray* BShkbUtils_SavedLayerDataScrapBSTArray::BSTArray(uint32_t aiReserveSize)
{
    heap = nullptr;
    data = nullptr;
    capacity = 0;
    BSTArrayBase_ctor(this);
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(this);
    BSTArrayBase_InitialReserve(this, functor, aiReserveSize, 16  /* sizeof(BShkbUtils::SavedLayerData) */);
    return this;
}
}   // namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_ctor

// @f4 0x14162fca0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BShkbAnimationGraph_2 {
// Zeroes the three plain fields and constructs the embedded array.
// src: reasoned name (list constructor)

struct PointerListB {
    void* unk00;                      // 0x00
    BSTArrayHeapAllocator allocator;  // 0x08 data, 0x10 capacity
    BSTArrayBase base;                // 0x18 size
};

void* BSTArrayBase_ctor(BSTArrayBase* base);

PointerListB* BSTArray_ctor_BShkbAnimationGraph_2(PointerListB* self)
{
    self->unk00 = 0;
    self->allocator.data = 0;
    self->allocator.capacity = 0;
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_BShkbAnimationGraph_2

// @f4 0x14162fcd0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSTSmartPointer_BShkbAnimationGraph {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_BSTSmartPointer_BShkbAnimationGraph: construct the array allocator and base, then return it.
void* BSTArray_ctor_BSTSmartPointer_BShkbAnimationGraph(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_BSTSmartPointer_BShkbAnimationGraph

// @f4 0x14162fcf0  bscore/BSTArray.inl:43
namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_ctor {
void BSTArrayBase_ctor(void*);

void* BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_ctor

// @f4 0x14162fd20  bscore/BSTArray.inl:43
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_ctor

// @f4 0x14162fdf0  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_short_short_ctor {
void BSTScatterTableBase_ctor_short_BSTScatterTableScrapAllocator(void* apThis);

void* BSTDefaultScrapScatterTable_short_short_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_short_BSTScatterTableScrapAllocator(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_short_short_ctor

// @f4 0x14162fe10  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_short_ctor {
void BSTScatterTableBase_ctor_BSFixedString_short(void* apThis);

void* BSTDefaultScrapScatterTable_BSFixedString_short_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_short(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_short_ctor

// @f4 0x14162fe30  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_float_ctor {
void BSTScatterTableBase_ctor_BSFixedString_float(void* apThis);

void* BSTDefaultScrapScatterTable_BSFixedString_float_ctor(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_float(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_float_ctor

// @f4 0x14162fe50  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_ClipGeneratorSaveData {
void BSTScatterTableBase_ctor_ClipGeneratorSaveData(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_ClipGeneratorSaveData(void* apThis)
{
	BSTScatterTableBase_ctor_ClipGeneratorSaveData(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_ClipGeneratorSaveData

// @f4 0x14162fe70  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_SavedDirectAtModifierData {
void BSTScatterTableBase_ctor_SavedDirectAtModifierData(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_SavedDirectAtModifierData(void* apThis)
{
	BSTScatterTableBase_ctor_SavedDirectAtModifierData(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_SavedDirectAtModifierData

// @f4 0x14162fe90  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_ctor_SavedLayerGeneratorData {
extern const char BSTScatterTableKernel_deadbeef_SavedLayerGeneratorData[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_ctor_SavedLayerGeneratorData(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_SavedLayerGeneratorData;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_SavedLayerGeneratorData

// @f4 0x14162fef0  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_SavedLookAtModifierData {
void BSTScatterTableBase_ctor_SavedLookAtModifierData(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_SavedLookAtModifierData(void* apThis)
{
	BSTScatterTableBase_ctor_SavedLookAtModifierData(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_SavedLookAtModifierData

// @f4 0x14162ff10  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_SavedManualSelectorGeneratorData {
void BSTScatterTableBase_ctor_SavedManualSelectorGeneratorData(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_SavedManualSelectorGeneratorData(void* apThis)
{
	BSTScatterTableBase_ctor_SavedManualSelectorGeneratorData(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_SavedManualSelectorGeneratorData

// @f4 0x14162ff30  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_SavedPoseMatchingGenData {
void BSTScatterTableBase_ctor_SavedPoseMatchingGenData(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_SavedPoseMatchingGenData(void* apThis)
{
	BSTScatterTableBase_ctor_SavedPoseMatchingGenData(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_SavedPoseMatchingGenData

// @f4 0x14162ff50  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_SavedStateMachineData {
void BSTScatterTableBase_ctor_SavedStateMachineData(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_SavedStateMachineData(void* apThis)
{
	BSTScatterTableBase_ctor_SavedStateMachineData(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_SavedStateMachineData

// @f4 0x14162ff70  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_SavedSyncClipGenData {
void BSTScatterTableBase_ctor_SavedSyncClipGenData(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_SavedSyncClipGenData(void* apThis)
{
	BSTScatterTableBase_ctor_SavedSyncClipGenData(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_SavedSyncClipGenData

// @f4 0x14162ff90  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_ctor_SavedTweenerModifierData {
void BSTScatterTableBase_ctor_SavedTweenerModifierData(void* apThis);

void* BSTDefaultScrapScatterTable_ctor_SavedTweenerModifierData(void* apThis)
{
	BSTScatterTableBase_ctor_SavedTweenerModifierData(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_ctor_SavedTweenerModifierData

// @f4 0x14162ffb0  bscore/bstscraphashmap.h:63
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_bool_ctor_uint {
void BSTScatterTableBase_ctor_BSFixedString_bool_BSTScatterTableScrapAllocator_uint(void* apThis);

void* BSTDefaultScrapScatterTable_BSFixedString_bool_ctor_uint(void* apThis)
{
	BSTScatterTableBase_ctor_BSFixedString_bool_BSTScatterTableScrapAllocator_uint(apThis);
	return apThis;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_bool_ctor_uint

// @f4 0x14162ffd0  bscore/bstscraphashmap.h:61
namespace ns_BSTDefaultScrapScatterTable_BSFixedString_bool_ctor_BShkbAnimationGraph {
extern const char BSTScatterTableKernel_deadbeef_BSFixedString_bool_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTDefaultScrapScatterTable_BSFixedString_bool_ctor_BShkbAnimationGraph(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSFixedString_bool_BSTScatterTableScrapAllocator;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTDefaultScrapScatterTable_BSFixedString_bool_ctor_BShkbAnimationGraph

// @f4 0x141630030  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_ctor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
};
struct ArraySize
{
    uint32_t count;
};

ArrayStorage* BSTArrayHeapAllocator_ctor(ArrayStorage* storage);
ArraySize* BSTArrayBase_ctor(ArraySize* size);

struct GuardedArrayStorage
{
    ArrayStorage storage;
    ArraySize size;

    __forceinline GuardedArrayStorage()
    {
        BSTArrayHeapAllocator_ctor(&storage);
        BSTArrayBase_ctor(&size);
    }
};

union BSSpinLock
{
    struct
    {
        volatile uint32_t owner;
        volatile uint32_t depth;
    } parts;
    uint64_t combined;

    uint64_t Read() const volatile { return combined; }

    BSSpinLock()
    {
        parts.owner = 0;
        parts.depth = 0;
        (void)Read();
    }
};

struct GuardedArrays
{
    BSSpinLock lock;
    GuardedArrayStorage pending;
    GuardedArrayStorage active;
    GuardedArrayStorage completed;
    bool updating;

    __forceinline GuardedArrays() : updating(false) {}
    GuardedArrays* BSTEventSource_BSActiveGraphIfInactiveEvent_ctor();
};

GuardedArrays* GuardedArrays::BSTEventSource_BSActiveGraphIfInactiveEvent_ctor()
{
    this->GuardedArrays::GuardedArrays();
    return this;
}
}   // namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_ctor

// @f4 0x1416300a0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSAnimationGraphEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1416300A0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1416300A0();
};

// Starts unlocked with empty lists.
LockedLists1416300A0::LockedLists1416300A0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSAnimationGraphEvent_ctor

// @f4 0x141630110  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSMovementDataChangedEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists();
};

// Starts unlocked with empty lists.
LockedLists::LockedLists() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSMovementDataChangedEvent_ctor

// @f4 0x141630180  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSSubGraphActivationUpdate_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists();
};

// Starts unlocked with empty lists.
LockedLists::LockedLists() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSSubGraphActivationUpdate_ctor

// @f4 0x1416301f0  bscore/bstevent.h:126
namespace ns_BSTEventSource_BSTransformDeltaEvent_ctor {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists1416301F0 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists1416301F0();
};

// Starts unlocked with empty lists.
LockedLists1416301F0::LockedLists1416301F0() : flag(false)
{
}
}   // namespace ns_BSTEventSource_BSTransformDeltaEvent_ctor

// @f4 0x141630260  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_short_BSTDefaultScrapScatterTable {
void BSTScatterTableBase_ctor_short_BSTScatterTableScrapAllocator(void*);

void* BSTHashMapBase_ctor_short_BSTDefaultScrapScatterTable(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_short_BSTScatterTableScrapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_short_BSTDefaultScrapScatterTable

// @f4 0x141630280  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_short {
void BSTScatterTableBase_ctor_BSFixedString_short(void*);

void* BSTHashMapBase_ctor_BSFixedString_short(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_short(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_short

// @f4 0x1416302a0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_float {
void BSTScatterTableBase_ctor_BSFixedString_float(void*);

void* BSTHashMapBase_ctor_BSFixedString_float(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_float(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_float

// @f4 0x1416302c0  bscore/bsthashmap.h:153
void BSTScatterTableBase_ctor_ClipGeneratorSaveData(void*);

void* BSTHashMapBase_ctor_ClipGeneratorSaveData(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_ClipGeneratorSaveData(ptr);
    return apArg1;
}

// @f4 0x1416302e0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_SavedDirectAtModifierData {
// BSTHashMapBase_ctor_SavedDirectAtModifierData: sets up the member at +0x08 and returns the owner.

struct OwnedMember
{
    void BSTScatterTableBase_ctor_SavedDirectAtModifierData();
};

struct MemberOwner
{
    MemberOwner* BSTHashMapBase_ctor_SavedDirectAtModifierData();

    void* unk00;
    OwnedMember member;
};

MemberOwner* MemberOwner::BSTHashMapBase_ctor_SavedDirectAtModifierData()
{
    member.BSTScatterTableBase_ctor_SavedDirectAtModifierData();
    return this;
}
}   // namespace ns_BSTHashMapBase_ctor_SavedDirectAtModifierData

// @f4 0x141630300  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_SavedLayerGeneratorData {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_SavedLayerGeneratorData;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_SavedLayerGeneratorData(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_SavedLayerGeneratorData;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_SavedLayerGeneratorData

// @f4 0x141630360  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_SavedLookAtModifierData {
void BSTScatterTableBase_ctor_SavedLookAtModifierData(void*);

void* BSTHashMapBase_ctor_SavedLookAtModifierData(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_SavedLookAtModifierData(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_SavedLookAtModifierData

// @f4 0x141630380  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_SavedManualSelectorGeneratorData {
void BSTScatterTableBase_ctor_SavedManualSelectorGeneratorData(void*);

void* BSTHashMapBase_ctor_SavedManualSelectorGeneratorData(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_SavedManualSelectorGeneratorData(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_SavedManualSelectorGeneratorData

// @f4 0x1416303a0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_SavedPoseMatchingGenData {
void BSTScatterTableBase_ctor_SavedPoseMatchingGenData(void*);

void* BSTHashMapBase_ctor_SavedPoseMatchingGenData(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_SavedPoseMatchingGenData(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_SavedPoseMatchingGenData

// @f4 0x1416303c0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_SavedStateMachineData {
void BSTScatterTableBase_ctor_SavedStateMachineData(void*);

void* BSTHashMapBase_ctor_SavedStateMachineData(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_SavedStateMachineData(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_SavedStateMachineData

// @f4 0x1416303e0  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_SavedSyncClipGenData {
void BSTScatterTableBase_ctor_SavedSyncClipGenData(void*);

void* BSTHashMapBase_ctor_SavedSyncClipGenData(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_SavedSyncClipGenData(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_SavedSyncClipGenData

// @f4 0x141630400  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_SavedTweenerModifierData {
void BSTScatterTableBase_ctor_SavedTweenerModifierData(void*);

void* BSTHashMapBase_ctor_SavedTweenerModifierData(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_SavedTweenerModifierData(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_SavedTweenerModifierData

// @f4 0x141630420  bscore/bsthashmap.h:153
namespace ns_BSTHashMapBase_ctor_BSFixedString_bool_BSTDefaultScrapScatterTable_uint {
void BSTScatterTableBase_ctor_BSFixedString_bool_BSTScatterTableScrapAllocator_uint(void*);

void* BSTHashMapBase_ctor_BSFixedString_bool_BSTDefaultScrapScatterTable_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_bool_BSTScatterTableScrapAllocator_uint(ptr);
    return apArg1;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_bool_BSTDefaultScrapScatterTable_uint

// @f4 0x141630440  bscore/bsthashmap.h:151
namespace ns_BSTHashMapBase_ctor_BSFixedString_bool {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BSFixedString_bool_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTHashMapBase_ctor_BSFixedString_bool(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BSFixedString_bool_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTHashMapBase_ctor_BSFixedString_bool

// @f4 0x1416304a0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_short {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_short(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_short

// @f4 0x1416304e0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_ClipGeneratorSaveData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_ClipGeneratorSaveData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_ClipGeneratorSaveData

// @f4 0x141630520  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_SavedDirectAtModifierData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_SavedDirectAtModifierData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_SavedDirectAtModifierData

// @f4 0x141630560  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_SavedLayerGeneratorData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_SavedLayerGeneratorData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_SavedLayerGeneratorData

// @f4 0x1416305a0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_SavedLookAtModifierData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_SavedLookAtModifierData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_SavedLookAtModifierData

// @f4 0x1416305e0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_SavedManualSelectorGeneratorData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_SavedManualSelectorGeneratorData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_SavedManualSelectorGeneratorData

// @f4 0x141630620  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_SavedPoseMatchingGenData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_SavedPoseMatchingGenData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_SavedPoseMatchingGenData

// @f4 0x141630660  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_SavedStateMachineData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_SavedStateMachineData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_SavedStateMachineData

// @f4 0x1416306a0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_SavedSyncClipGenData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_SavedSyncClipGenData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_SavedSyncClipGenData

// @f4 0x1416306e0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_SavedTweenerModifierData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_SavedTweenerModifierData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_SavedTweenerModifierData

// @f4 0x141630720  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSTTuple_BSFixedString {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSTTuple_BSFixedString(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSTTuple_BSFixedString

// @f4 0x141630760  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_BSFixedString_bool {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_BSFixedString_bool(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_BSFixedString_bool

// @f4 0x1416307a0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_ctor {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_ctor

// @f4 0x1416307e0  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_SavedActiveTransitionInfo {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_SavedActiveTransitionInfo(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_SavedActiveTransitionInfo

// @f4 0x141630820  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_SavedIntervalTransitionInfo {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_SavedIntervalTransitionInfo(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_SavedIntervalTransitionInfo

// @f4 0x141630860  bscore/BSTObjectArena.h:145
namespace ns_BSTObjectArena_ctor_SavedLayerData {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor_SavedLayerData(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace ns_BSTObjectArena_ctor_SavedLayerData

// @f4 0x1416308a0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_short_BSTScatterTableScrapAllocator {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[1];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x10)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_short_BSTScatterTableScrapAllocator

// @f4 0x141630990  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_short {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_BSFixedString_short_BSTScatterTableScrapAllocator;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_BSFixedString_short_BSTScatterTableScrapAllocator),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_short

// @f4 0x141630a80  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_float {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_BSFixedString_float_BSTScatterTableScrapAllocator;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[2];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x18)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_BSFixedString_float_BSTScatterTableScrapAllocator),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_float

// @f4 0x141630b70  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_ClipGeneratorSaveData {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_ClipGeneratorSaveData;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[3];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_ClipGeneratorSaveData),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_ClipGeneratorSaveData

// @f4 0x141630c60  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_SavedDirectAtModifierData {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_SavedDirectAtModifierData;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[18];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x98)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_SavedDirectAtModifierData),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_SavedDirectAtModifierData

// @f4 0x141630d60  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_SavedLayerGeneratorData {
extern const char BSTScatterTableKernel_deadbeef_SavedLayerGeneratorData[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_SavedLayerGeneratorData(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_SavedLayerGeneratorData;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_SavedLayerGeneratorData

// @f4 0x141630dc0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_SavedLookAtModifierData {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_SavedLookAtModifierData;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[11];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x60)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_SavedLookAtModifierData),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_SavedLookAtModifierData

// @f4 0x141630eb0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_SavedManualSelectorGeneratorData {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_SavedManualSelectorGeneratorData;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[3];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x20)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_SavedManualSelectorGeneratorData),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_SavedManualSelectorGeneratorData

// @f4 0x141630fa0  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_SavedPoseMatchingGenData {
// Scatter table of saved pose-matching records in the animation graph.
// Real name: BSTScatterTableBase<BSTScatterTableTraits<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,...> >::BSTScatterTableBase  // src: PDB 1.10.155


// BSTScatterTableEntry<BSFixedString,BShkbUtils::SavedPoseMatchingGenData,BSTScatterTableDefaultKVStorage>  // src: PDB 1.10.155
struct ScatterEntry
{
    void* storage[4];       // key/value storage, 0x20 bytes
    ScatterEntry* pNext;    // 0x20
};

// Layout: gap@0, uiSize@4, uiFree@8, uiLastFree@C, pTerminator@10,
// pThreadScrapHeap@18, pTable@20  // src: PDB 1.10.155
struct ScatterTable
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    ScatterEntry* pTerminator;
    ScrapHeap* pThreadScrapHeap;
    ScatterEntry* pTable;
};

extern unsigned char BSTScatterTableKernel_deadbeef_SavedPoseMatchingGenData[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(unsigned char* pManager, unsigned int* pInitState);
ScrapHeap* MemoryManager_GetThreadScrapHeap(unsigned char* pManager);
void* ScrapHeap_Allocate(ScrapHeap* pHeap, unsigned __int64 uiBytes, unsigned int uiAlignment);

ScatterTable* BSTScatterTableBase_ctor_SavedPoseMatchingGenData(ScatterTable* pTableBase, unsigned int auiSize)
{
    unsigned int uiBucketCount;
    ScatterTable* thisPtr = pTableBase;
    if (auiSize)
    {
        uiBucketCount = 1;
        for (int i = 31; uiBucketCount < auiSize; uiBucketCount *= 2)
        {
            if (i-- == 0)
                break;
        }
    }
    else
        uiBucketCount = 0;

    thisPtr->uiSize = uiBucketCount;
    thisPtr->uiFree = uiBucketCount;
    thisPtr->pTerminator = (ScatterEntry*)BSTScatterTableKernel_deadbeef_SavedPoseMatchingGenData;
    thisPtr->uiLastFree = uiBucketCount;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    ScrapHeap* pHeap = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    thisPtr->pThreadScrapHeap = pHeap;

    ScatterEntry* pTable;
    if (auiSize != 0)
        pTable = (ScatterEntry*)ScrapHeap_Allocate(pHeap, (unsigned __int64)thisPtr->uiSize * 40, 0x10u);
    else
        pTable = nullptr;
    thisPtr->pTable = pTable;

    if (auiSize != 0 && pTable != nullptr)
    {
        unsigned int uiCount = thisPtr->uiSize;
        if (uiCount != 0)
        {
            ScatterEntry** ppNext = &pTable->pNext;
            do
            {
                *ppNext = nullptr;

                uiCount -= 1;
                ppNext += 5;
            } while (uiCount);
        }
    }
    return thisPtr;
}
}   // namespace ns_BSTScatterTableBase_ctor_SavedPoseMatchingGenData

// @f4 0x141631090  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_SavedStateMachineData {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_SavedStateMachineData;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[5];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x30)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_SavedStateMachineData),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_SavedStateMachineData

// @f4 0x141631180  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_SavedSyncClipGenData {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_SavedSyncClipGenData;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[20];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0xa8)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_SavedSyncClipGenData),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_SavedSyncClipGenData

// @f4 0x141631280  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_SavedTweenerModifierData {
struct MemoryManager {
    ScrapHeap* GetThreadScrapHeap();
};
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
extern uint32_t BSTScatterTableKernel_deadbeef_SavedTweenerModifierData;
extern void MemoryManager_UpdateInitState(MemoryManager* mgr, int32_t* initFlag);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, uint32_t align);

struct ScrapEntry {
    uint64_t payload[14];
    ScrapEntry* next;
};

struct ScrapStorage {
    ScrapHeap* heap;
    ScrapEntry* entries;

    ScrapStorage() {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        heap = MemoryManager_Instance_cbuffer.GetThreadScrapHeap();
    }
};

struct ScrapTable {
    uint32_t headerFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    void* sentinel;
    ScrapStorage storage;

    void ClearEntries() {
        ScrapEntry* e = storage.entries;
        if (e != 0) {
            for (uint32_t n = capacity; n != 0; --n, ++e) {
                e->next = 0;
            }
        }
    }

    // src: reasoned name (construct BSTScrapHashMap on thread scrap heap, entry stride 0x78)
    ScrapTable(uint32_t initialSize);
};

static inline uint32_t CalcPow2Cap(uint32_t initialSize) {
    uint32_t cap;
    if (initialSize != 0) {
        cap = 1;
        uint32_t shifts = 0x1f;
        while (cap < initialSize && shifts-- != 0) {
            cap += cap;
        }
    } else {
        cap = 0;
    }
    return cap;
}

ScrapTable::ScrapTable(uint32_t auiSize)
    : capacity(CalcPow2Cap(auiSize)),
      freeCount(capacity),
      sentinel(&BSTScatterTableKernel_deadbeef_SavedTweenerModifierData),
      lastFreeIndex(capacity)
{
    storage.entries = auiSize != 0
        ? static_cast<ScrapEntry*>(ScrapHeap_Allocate(storage.heap, static_cast<size_t>(capacity) * sizeof(ScrapEntry), 0x10))
        : 0;
    if (auiSize != 0) {
        ClearEntries();
    }
}
}   // namespace ns_BSTScatterTableBase_ctor_SavedTweenerModifierData

// @f4 0x141631370  bscore/BSTScatterTable.h:1012
namespace ns_BSTScatterTableBase_ctor_BSFixedString_bool_BSTScatterTableScrapAllocator_uint {
extern char MemoryManager_Instance_cbuffer;      // the memory manager
extern int MemoryManager_Instance_uiinitFence;       // its initialization state (2 = ready)
extern char BSTScatterTableKernel_deadbeef_BSFixedString_bool_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void* ScrapHeap_Allocate(void* heap, size_t size, uint32_t alignment);

struct Entry
{
    char pad00[0x10];
    void* next;
};

struct Table
{
    uint32_t pad0;
    uint32_t count;
    uint32_t freeCount;
    uint32_t freeIndex;
    void* sentinel;
    void* heap;
    Entry* entries;
};

Table* BSTScatterTableBase_ctor_BSFixedString_bool_BSTScatterTableScrapAllocator_uint(Table* self, uint32_t auiSize)
{
    uint32_t size;
    if (auiSize != 0)
    {
        size = 1;
        int i = 31;
        while (size < auiSize)
        {
            if (i-- == 0)
                break;
            size += size;
        }
    }
    else
        size = 0;
    self->count = size;
    self->freeCount = size;
    self->sentinel = &BSTScatterTableKernel_deadbeef_BSFixedString_bool_BSTScatterTableScrapAllocator;
    self->freeIndex = size;
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    void* heap = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    self->heap = heap;
    Entry* e = auiSize != 0 ? (Entry*)ScrapHeap_Allocate(heap, (size_t)self->count * 24, 0x10) : 0;
    self->entries = e;
    if (auiSize != 0 && e && self->count != 0)
    {
        for (uint32_t k = self->count; k != 0; --k, ++e)
            e->next = 0;
    }
    return self;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_bool_BSTScatterTableScrapAllocator_uint

// @f4 0x141631460  bscore/BSTScatterTable.h:1004
namespace ns_BSTScatterTableBase_ctor_BSFixedString_bool {
extern const char BSTScatterTableKernel_deadbeef_BSFixedString_bool_BSTScatterTableScrapAllocator[];
extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(char* storage, int* flag);
uint64_t MemoryManager_GetThreadScrapHeap(char* storage);

struct Handle {
    uint64_t value;
    uint64_t extra;
};

struct Entry {
    int field_00;
    uint32_t field_04;
    uint32_t field_08;
    uint32_t field_0c;
    const void* field_10;
    Handle handle;
};

Entry* BSTScatterTableBase_ctor_BSFixedString_bool(Entry* entry)
{
    entry->field_10 = BSTScatterTableKernel_deadbeef_BSFixedString_bool_BSTScatterTableScrapAllocator;
    entry->field_04 = 0;
    entry->field_08 = 0;
    entry->field_0c = 0;
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    Handle handle = {MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer), 0};
    entry->handle = handle;
    return entry;
}
}   // namespace ns_BSTScatterTableBase_ctor_BSFixedString_bool

// @f4 0x1416314f0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_short_ctor {
uint64_t BSFixedString_ctor_2();

uint64_t BSTScatterTableDefaultKVStorage_BSFixedString_short_ctor(uint64_t self, uint64_t aKey, uint64_t aValue)
{
    BSFixedString_ctor_2();
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(aValue);
    *reinterpret_cast<uint16_t*>(self + 0x8) = static_cast<uint16_t>(static_cast<uint32_t>(value2));
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_short_ctor

// @f4 0x141631520  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_float_ctor {
extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8(uint8_t* fields, const uintptr_t* aKey, const uint32_t* aValue) {
    BSFixedString_ctor_2(fields, aKey);
    *reinterpret_cast<uint32_t*>(fields + 8) = *aValue;
    return fields;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_float_ctor

// @f4 0x141631550  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSAnimationGraphLoadScrapper {
// Constructor of a name/value pair: builds the name from the given string and copies the value.

struct PairName
{
	void BSFixedString_ctor_2(const char* a_string);

	const char* data;  // 00
};

struct NamedValue
{
	NamedValue(const char* a_name, const uint64_t& a_value);

	PairName name;  // 00
	uint64_t value;          // 08
};

// src: reasoned name (constructor of the name/value pair)
NamedValue::NamedValue(const char* aKey, const uint64_t& aValue)
{
	name.BSFixedString_ctor_2(aKey);
	value = aValue;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_BSAnimationGraphLoadScrapper

// @f4 0x141631580  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_ClipGeneratorSaveData {
class BSFixedString
{
public:
    BSFixedString(const BSFixedString& other);
    void* pData;
};

namespace BShkbUtils {

struct ClipGeneratorSaveData
{
    BSFixedString sAnimationFileName;
    float fClipLocalTime;
};
}

template <typename TKey, typename TValue>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const TKey& aKey, const TValue& aValue);
    TKey Key;
    TValue Value;
};

// src: PC_PDB_2019 0x141631580
BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::ClipGeneratorSaveData>::BSTScatterTableDefaultKVStorage(const BSFixedString& aKey, const BShkbUtils::ClipGeneratorSaveData& aValue)
    : Key(aKey), Value(aValue)
{
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_ClipGeneratorSaveData

// @f4 0x1416315c0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedDirectAtModifierData {
struct LocalBSFixedString
{
    const char* data;
};

struct Data
{
    char bytes[0x88];
};

struct Entry
{
    LocalBSFixedString name;
    Data data;
};

// BSFixedString copy constructor
void BSFixedString_ctor_2(LocalBSFixedString* self, const LocalBSFixedString* other) throw();

Entry* BSTScatterTableDefaultKVStorage_ctor_SavedDirectAtModifierData(Entry* self, const LocalBSFixedString* aKey, const Data* aValue) throw()
{
    BSFixedString_ctor_2(&self->name, aKey);
    memcpy(&self->data, aValue, sizeof(self->data));
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedDirectAtModifierData

// @f4 0x141631680  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedLayerGeneratorData {
void BSFixedString_ctor_2(void*, void*, void*);

void* BSTScatterTableDefaultKVStorage_ctor_SavedLayerGeneratorData(void* apArg1, void* aKey, void* aValue)
{
    BSFixedString_ctor_2(apArg1, aKey, aValue);
    *(void**)((uint8_t*)apArg1 + 8) = *(void**)(aValue);
    return apArg1;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedLayerGeneratorData

// @f4 0x1416316b0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedLookAtModifierData {
// BSTScatterTableDefaultKVStorage_ctor_SavedLookAtModifierData: initialises an entry from a name and a settings block: sets the name, copies
// the flag bytes and value, then copies the two sub-blocks.

struct BSFixedString
{
    void* pData;
};

void BSFixedString_ctor_2(BSFixedString* a_name, const char* a_text);

struct SettingsSubBlock
{
    void BSTArray_ctor_BShkbAnimationGraph(const SettingsSubBlock* a_source);

    unsigned char data[0x20];
};

struct SavedLookAtModifierData
{
    unsigned char flagA;
    unsigned char flagB;
    unsigned char flagC;
    unsigned char pad03;
    unsigned int value;
    unsigned char flagD;
    unsigned char pad09[0x7];
    SettingsSubBlock first;
    SettingsSubBlock second;
};

struct NamedSettingsEntry
{
    NamedSettingsEntry* BSTScatterTableDefaultKVStorage_ctor_SavedLookAtModifierData(const char* a_name, const SavedLookAtModifierData* a_settings);

    BSFixedString name;
    unsigned char flagA;
    unsigned char flagB;
    unsigned char flagC;
    unsigned char pad0b;
    unsigned int value;
    unsigned char flagD;
    unsigned char pad11[0x7];
    SettingsSubBlock first;
    SettingsSubBlock second;
};

NamedSettingsEntry* NamedSettingsEntry::BSTScatterTableDefaultKVStorage_ctor_SavedLookAtModifierData(const char* aKey, const SavedLookAtModifierData* aValue)
{
    BSFixedString_ctor_2(&name, aKey);
    flagA = aValue->flagA;
    flagB = aValue->flagB;
    flagC = aValue->flagC;
    value = aValue->value;
    flagD = aValue->flagD;
    first.BSTArray_ctor_BShkbAnimationGraph(&aValue->first);
    second.BSTArray_ctor_BShkbAnimationGraph(&aValue->second);
    return this;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedLookAtModifierData

// @f4 0x141631710  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedManualSelectorGeneratorData {
class BSStringPool
{
public:
    class Entry;
};

class BSFixedString
{
public:
    BSFixedString(BSFixedString const& rOther);

    BSStringPool::Entry* pData;                             // +0x00
};

namespace BShkbUtils
{
struct SavedManualSelectorGeneratorData
{
    BSFixedString CurrentGeneratorName;                     // +0x00
    short CurrentGeneratorIndex;                            // +0x08
    unsigned short ActiveTransitionInfoArrayIndex;          // +0x0A
    unsigned short NumActiveTransitions;                    // +0x0C
};
}

template <class TKey, class TValue>
class BSTScatterTableDefaultKVStorage
{
public:
    BSTScatterTableDefaultKVStorage(TKey const& rKey, TValue const& rValue);

    TKey Key;                                               // +0x00
    TValue Value;                                           // +0x08
};

// src: PC_PDB_2019 0x141631710
BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData>::
BSTScatterTableDefaultKVStorage(BSFixedString const& rKey, BShkbUtils::SavedManualSelectorGeneratorData const& rValue)
    : Key(rKey)
    , Value(rValue)
{
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedManualSelectorGeneratorData

// @f4 0x141631770  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedPoseMatchingGenData {
extern "C" void BSFixedString_ctor_2(void* self, const void* other);


struct Struct {
    BSFixedString name;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
};

extern "C" Struct* BSTScatterTableDefaultKVStorage_ctor_SavedPoseMatchingGenData(Struct* self, const BSFixedString* aKey, const uint32_t* aValue)
{
    BSFixedString_ctor_2(&self->name, aKey);
    self->unk08 = aValue[0];
    self->unk0c = aValue[1];
    self->unk10 = aValue[2];
    self->unk14 = aValue[3];
    self->unk18 = aValue[4];
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedPoseMatchingGenData

// @f4 0x1416317b0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedStateMachineData {
// The engine's pooled string.  src: RTTI
class BSFixedString {
public:
    BSFixedString(const BSFixedString& arOther);
    const char* data;
};

namespace BShkbUtils {
struct SavedStateMachineData {
    BSFixedString Name;
    void* pData;
    uint32_t uiValue;
    uint16_t usA;
    uint16_t usB;
    uint16_t usC;
    uint16_t usD;
};
}

template <class A, class B>
struct BSTScatterTableDefaultKVStorage {
    A Key;
    B Value;
    BSTScatterTableDefaultKVStorage(const A& arKey, const B& arValue);
};

// src: PC_PDB_2019 0x1416317b0
template <class A, class B>
BSTScatterTableDefaultKVStorage<A, B>::BSTScatterTableDefaultKVStorage(const A& arKey, const B& arValue) : Key(arKey), Value(arValue) {}

template BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::SavedStateMachineData>::BSTScatterTableDefaultKVStorage(const BSFixedString&, const BShkbUtils::SavedStateMachineData&);
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedStateMachineData

// @f4 0x141631820  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedSyncClipGenData {
namespace BSStringPool
{
    struct Entry;
}

class BSFixedString
{
public:
    BSFixedString(const BSFixedString&);

private:
    BSStringPool::Entry* pData;
};

namespace BShkbUtils
{
    struct SavedHavokQsTransformData
    {
        // Inferred component names for the saved translation, quaternion and scale.
        float translation[4];
        float rotation[4];
        float scale[4];
    };

    struct SavedSyncClipGenData
    {
        SavedHavokQsTransformData StartWS;
        SavedHavokQsTransformData StartMS;
        SavedHavokQsTransformData EndWS;
        float fCurrentLerp;
        bool bLeadChar;
        bool bAtMark;
    };
}

template <class K, class V>
struct BSTScatterTableDefaultKVStorage
{
    BSTScatterTableDefaultKVStorage(const K& aKey, const V& aValue);

    K Key;
    V Value;
};

// src: PC_PDB_2019 0x141631820
template <>
BSTScatterTableDefaultKVStorage<BSFixedString, BShkbUtils::SavedSyncClipGenData>::
BSTScatterTableDefaultKVStorage(const BSFixedString& aKey,
    const BShkbUtils::SavedSyncClipGenData& aValue)
    : Key(aKey), Value(aValue)
{
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedSyncClipGenData

// @f4 0x1416318e0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedTweenerModifierData {
struct SavedTweenerModifierData {
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int fDuration;
    unsigned int fTime;
};
struct Object {
    unsigned __int64 unk00;
    unsigned int unk08;
    unsigned int unk0c;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1c;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2c;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3c;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4c;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5c;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6c;
    void BSFixedString_ctor_2(void*);
    Object* BSTScatterTableDefaultKVStorage_ctor_SavedTweenerModifierData(void*, SavedTweenerModifierData*);
};
Object* Object::BSTScatterTableDefaultKVStorage_ctor_SavedTweenerModifierData(void* aKey, SavedTweenerModifierData* aValue) {
    BSFixedString_ctor_2(aKey);
    unk08 = aValue->unk00;
    unk0c = aValue->unk04;
    unk10 = aValue->unk08;
    unk14 = aValue->unk0c;
    unk18 = aValue->unk10;
    unk1c = aValue->unk14;
    unk20 = aValue->unk18;
    unk24 = aValue->unk1c;
    unk28 = aValue->unk20;
    unk2c = aValue->unk24;
    unk30 = aValue->unk28;
    unk34 = aValue->unk2c;
    unk38 = aValue->unk30;
    unk3c = aValue->unk34;
    unk40 = aValue->unk38;
    unk44 = aValue->unk3c;
    unk48 = aValue->unk40;
    unk4c = aValue->unk44;
    unk50 = aValue->unk48;
    unk54 = aValue->unk4c;
    unk58 = aValue->unk50;
    unk5c = aValue->unk54;
    unk60 = aValue->unk58;
    unk64 = aValue->unk5c;
    unk68 = aValue->fDuration;
    unk6c = aValue->fTime;
    return this;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_ctor_SavedTweenerModifierData

// @f4 0x1416319a0  bscore/BSTScatterTable.h:1611
namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_bool_ctor {
extern "C" {
    void BSFixedString_ctor_2(void* this_ptr);
}

struct BSFixedString {
    uint64_t unk_field_0;
    uint8_t unk_field_8;
};

BSFixedString* BSTScatterTableDefaultKVStorage_BSFixedString_bool_ctor(BSFixedString* self, void* aKey, const BSFixedString* aValue) {
    BSFixedString_ctor_2(self);
    uint8_t val = static_cast<uint8_t>(aValue->unk_field_0 & 0xFF);
    self->unk_field_8 = val;
    return self;
}
}   // namespace ns_BSTScatterTableDefaultKVStorage_BSFixedString_bool_ctor

// @f4 0x1416319f0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_short {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t BSTScatterTableEntry_ctor_short(uint64_t self, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    BSFixedString_ctor_2(self, aKey);
    const uint16_t value2 = *reinterpret_cast<const uint16_t*>(aValue);
    *reinterpret_cast<uint16_t*>(self + 0x8) = static_cast<uint16_t>(static_cast<uint32_t>(value2));
    *reinterpret_cast<uint64_t*>(self + 0x10) = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_short

// @f4 0x141631a30  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSFixedString_float {
extern void* BSFixedString_ctor_2(void* dest, const uintptr_t* source);

// src: REASONED retains the source name and initializes the accompanying fields.
uint8_t* InitializeRetainedNameAndMetadataAt8WithOwner(uint8_t* fields, const void* apNext, const uintptr_t* aKey, const uint32_t* aValue) {
    BSFixedString_ctor_2(fields, aKey);
    *reinterpret_cast<uint32_t*>(fields + 8) = *aValue;
    *reinterpret_cast<const void**>(fields + 16) = apNext;
    return fields;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSFixedString_float

// @f4 0x141631a70  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSAnimationGraphLoadScrapper {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_BSAnimationGraphLoadScrapper(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_BSAnimationGraphLoadScrapper(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSAnimationGraphLoadScrapper

// @f4 0x141631ab0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_ClipGeneratorSaveData {
// src: PC_PDB_2019 0x141631ab0
// BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// Original source file: BSAnimation/BShkbAnimationGraph.cpp

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aCopy);

	void* pData;
};

namespace BShkbUtils
{
	struct ClipGeneratorSaveData
	{
		BSFixedString sAnimationFileName;
		float         fClipLocalTime;
	};
}


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

typedef BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage> ClipGeneratorEntry;

template BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BShkbUtils::ClipGeneratorSaveData, BSTScatterTableDefaultKVStorage>*,
	                     const BSFixedString&, const BShkbUtils::ClipGeneratorSaveData&);
}   // namespace ns_BSTScatterTableEntry_ctor_ClipGeneratorSaveData

// @f4 0x141631b10  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_SavedDirectAtModifierData {
struct Object;

struct Object
{
	char pad00[0x90];
	unsigned __int64 u90;
};

void BSTScatterTableDefaultKVStorage_ctor_SavedDirectAtModifierData(Object*, unsigned __int64, unsigned __int64);

Object* BSTScatterTableEntry_ctor_SavedDirectAtModifierData(Object* apThis, unsigned __int64 apNext, unsigned __int64 aKey, unsigned __int64 aValue)
{
	BSTScatterTableDefaultKVStorage_ctor_SavedDirectAtModifierData(apThis, aKey, aValue);
	apThis->u90 = apNext;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_ctor_SavedDirectAtModifierData

// @f4 0x141631b50  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_SavedLayerGeneratorData {
extern "C" {
void BSFixedString_ctor_2(void* dst, const void* src);
}

struct PairItem {
    const char* name;
    uint64_t val;
    uint64_t unk10;

    PairItem* BSTScatterTableEntry_ctor_SavedLayerGeneratorData(uint64_t a, const void* s, const uint64_t& v);
};

PairItem* PairItem::BSTScatterTableEntry_ctor_SavedLayerGeneratorData(uint64_t apNext, const void* aKey, const uint64_t& aValue) {
    BSFixedString_ctor_2(&name, aKey);
    val = aValue;
    unk10 = apNext;
    return this;
}
}   // namespace ns_BSTScatterTableEntry_ctor_SavedLayerGeneratorData

// @f4 0x141631b90  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_SavedLookAtModifierData {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);
uint64_t BSTArray_ctor_BShkbAnimationGraph(uint64_t, uint64_t);

uint64_t BSTScatterTableEntry_ctor_SavedLookAtModifierData(uint64_t self, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    BSFixedString_ctor_2(self, aKey);
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(aValue);
    *reinterpret_cast<uint8_t*>(self + 0x8) = static_cast<uint8_t>(static_cast<uint32_t>(value2));
    const uint8_t value4 = *reinterpret_cast<const uint8_t*>(aValue + 0x1);
    *reinterpret_cast<uint8_t*>(self + 0x9) = static_cast<uint8_t>(static_cast<uint32_t>(value4));
    const uint8_t value6 = *reinterpret_cast<const uint8_t*>(aValue + 0x2);
    *reinterpret_cast<uint8_t*>(self + 0xa) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(aValue + 0x4);
    *reinterpret_cast<uint32_t*>(self + 0xc) = value8;
    const uint8_t value10 = *reinterpret_cast<const uint8_t*>(aValue + 0x8);
    *reinterpret_cast<uint8_t*>(self + 0x10) = static_cast<uint8_t>(static_cast<uint32_t>(value10));
    BSTArray_ctor_BShkbAnimationGraph(self + 0x18, aValue + 0x10);
    BSTArray_ctor_BShkbAnimationGraph(self + 0x38, aValue + 0x30);
    *reinterpret_cast<uint64_t*>(self + 0x58) = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_SavedLookAtModifierData

// @f4 0x141631c10  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_SavedManualSelectorGeneratorData {
// src: PC_PDB_2019 0x141631c10
// BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData,
//                      BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// Original source file: BSAnimation/BShkbAnimationGraph.cpp
// The instantiation is a COMDAT, so it is emitted through an explicit instantiation of the
// template with the shared arguments; the members are built by the mem-initializer list, which
// is what makes the two BSFixedString copy-constructor calls appear.

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aCopy);

	void* pData;
};

namespace BShkbUtils
{
	struct SavedManualSelectorGeneratorData
	{
		BSFixedString CurrentGeneratorName;

		short          CurrentGeneratorIndex;
		unsigned short ActiveTransitionInfoArrayIndex;
		unsigned short NumActiveTransitions;
	};
}


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedManualSelectorGeneratorData, BSTScatterTableDefaultKVStorage>*,
	                     const BSFixedString&, const BShkbUtils::SavedManualSelectorGeneratorData&);
}   // namespace ns_BSTScatterTableEntry_ctor_SavedManualSelectorGeneratorData

// @f4 0x141631c80  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_SavedPoseMatchingGenData {
uint64_t BSFixedString_ctor_2(uint64_t, uint64_t);

uint64_t BSTScatterTableEntry_ctor_SavedPoseMatchingGenData(uint64_t self, uint64_t apNext, uint64_t aKey, uint64_t aValue)
{
    BSFixedString_ctor_2(self, aKey);
    const uint32_t value2 = *reinterpret_cast<const uint32_t*>(aValue);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value2;
    const uint32_t value4 = *reinterpret_cast<const uint32_t*>(aValue + 0x4);
    *reinterpret_cast<uint32_t*>(self + 0xc) = value4;
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(aValue + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x10) = value6;
    const uint32_t value8 = *reinterpret_cast<const uint32_t*>(aValue + 0xc);
    *reinterpret_cast<uint32_t*>(self + 0x14) = value8;
    const uint32_t value10 = *reinterpret_cast<const uint32_t*>(aValue + 0x10);
    *reinterpret_cast<uint32_t*>(self + 0x18) = value10;
    *reinterpret_cast<uint64_t*>(self + 0x20) = apNext;
    return self;
}
}   // namespace ns_BSTScatterTableEntry_ctor_SavedPoseMatchingGenData

// @f4 0x141631ce0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_SavedStateMachineData {
// src: PC_PDB_2019 0x141631ce0
// BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData,
//                      BSTScatterTableDefaultKVStorage>::BSTScatterTableEntry
// Original source file: BSAnimation/BShkbAnimationGraph.cpp

class BSFixedString
{
public:
	BSFixedString(const BSFixedString& aCopy);

	void* pData;
};

namespace BShkbUtils
{
	struct SubgraphIdentifier
	{
		unsigned int uiStateGraphID;
		unsigned int uiStateID;
	};

	struct SavedStateMachineData
	{
		BSFixedString      ActiveStateName;
		SubgraphIdentifier ActiveSubgraphIdentifier;

		int iActiveStateID;

		unsigned short usActiveTransitionInfoArrayIndex;
		unsigned short usNumActiveTransitions;
		unsigned short usIntervalTransitionInfoArrayIndex;
		unsigned short usNumIntervalTransitions;
	};
}


template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
	Key   key;
	Value value;

	BSTScatterTableEntry* pNext;

	BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue);
};

template <class Key, class Value, class Storage>
BSTScatterTableEntry<Key, Value, Storage>::BSTScatterTableEntry(BSTScatterTableEntry* apNext, const Key& aKey, const Value& aValue)
	: key(aKey), value(aValue), pNext(apNext)
{
}

template BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData, BSTScatterTableDefaultKVStorage>::
	BSTScatterTableEntry(BSTScatterTableEntry<BSFixedString, BShkbUtils::SavedStateMachineData, BSTScatterTableDefaultKVStorage>*,
	                     const BSFixedString&, const BShkbUtils::SavedStateMachineData&);
}   // namespace ns_BSTScatterTableEntry_ctor_SavedStateMachineData

// @f4 0x141631d60  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_SavedSyncClipGenData {
struct Object;

struct Object
{
	char pad00[0xa0];
	unsigned __int64 ua0;
};

void BSTScatterTableDefaultKVStorage_ctor_SavedSyncClipGenData(Object*, unsigned __int64, unsigned __int64);

Object* BSTScatterTableEntry_ctor_SavedSyncClipGenData(Object* apThis, unsigned __int64 apNext, unsigned __int64 aKey, unsigned __int64 aValue)
{
	BSTScatterTableDefaultKVStorage_ctor_SavedSyncClipGenData(apThis, aKey, aValue);
	apThis->ua0 = apNext;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_ctor_SavedSyncClipGenData

// @f4 0x141631da0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_SavedTweenerModifierData {
struct Object;

struct Object
{
	char pad00[0x70];
	unsigned __int64 u70;
};

void BSTScatterTableDefaultKVStorage_ctor_SavedTweenerModifierData(Object*, unsigned __int64, unsigned __int64);

Object* BSTScatterTableEntry_ctor_SavedTweenerModifierData(Object* apThis, unsigned __int64 apNext, unsigned __int64 aKey, unsigned __int64 aValue)
{
	BSTScatterTableDefaultKVStorage_ctor_SavedTweenerModifierData(apThis, aKey, aValue);
	apThis->u70 = apNext;
	return apThis;
}
}   // namespace ns_BSTScatterTableEntry_ctor_SavedTweenerModifierData

// @f4 0x141631dd0  bscore/BSTScatterTable.h:70
namespace ns_BSTScatterTableEntry_ctor_BSFixedString_bool {

struct Object
{
    BSFixedString first;
    uint8_t flag;
    uint8_t unknown009[0x7];
    uint64_t value;
};

void BSFixedString_ctor_2(BSFixedString* self, BSFixedString* source);

Object* BSTScatterTableEntry_ctor_bool(Object* object, uint64_t apNext, BSFixedString* aKey, const bool& aValue)
{
    BSFixedString_ctor_2(&object->first, aKey);
    object->flag = aValue;
    object->value = apNext;
    return object;
}
}   // namespace ns_BSTScatterTableEntry_ctor_BSFixedString_bool

// @f4 0x141632210  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_short {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_short(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_short

// @f4 0x141632250  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BSFixedString_short {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSFixedString_short(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSFixedString_short

// @f4 0x141632290  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BSFixedString_float {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSFixedString_float(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSFixedString_float

// @f4 0x1416322d0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_ClipGeneratorSaveData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_ClipGeneratorSaveData(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_ClipGeneratorSaveData

// @f4 0x141632310  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_SavedDirectAtModifierData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_SavedDirectAtModifierData(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_SavedDirectAtModifierData

// @f4 0x141632350  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_SavedLayerGeneratorData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_SavedLayerGeneratorData(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_SavedLayerGeneratorData

// @f4 0x141632390  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_SavedLookAtModifierData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_SavedLookAtModifierData(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_SavedLookAtModifierData

// @f4 0x1416323d0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_SavedManualSelectorGeneratorData {
// Constructor: makes sure the pooled heap is initialised and keeps the pointer its accessor returns.

struct HeapPool
{
	void MemoryManager_UpdateInitState(int32_t* a_initState);
	void* MemoryManager_GetThreadScrapHeap();
};

extern HeapPool MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;

struct HeapHandle
{
	HeapHandle();

	void* heap;  // 00
};

// src: reasoned name (constructor storing the heap pointer)
HeapHandle::HeapHandle()
{
	if (MemoryManager_Instance_uiinitFence != 2)
		MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);
	heap = MemoryManager_Instance_cbuffer.MemoryManager_GetThreadScrapHeap();
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_SavedManualSelectorGeneratorData

// @f4 0x141632410  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_SavedPoseMatchingGenData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_SavedPoseMatchingGenData(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_SavedPoseMatchingGenData

// @f4 0x141632450  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_SavedStateMachineData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_SavedStateMachineData(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_SavedStateMachineData

// @f4 0x141632490  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_SavedSyncClipGenData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_SavedSyncClipGenData(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_SavedSyncClipGenData

// @f4 0x1416324d0  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_SavedTweenerModifierData {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_SavedTweenerModifierData(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_SavedTweenerModifierData

// @f4 0x141632510  bscore/bstscraphashmap.h:32
namespace ns_BSTScatterTableScrapAllocator_ctor_BSFixedString_bool {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void* MemoryManager_GetThreadScrapHeap(void*);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTScatterTableScrapAllocator_ctor_BSFixedString_bool(void* apArg1)
{
    if (MemoryManager_Instance_uiinitFence != 2)
    {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    void* result = MemoryManager_GetThreadScrapHeap(MemoryManager_Instance_cbuffer);
    *reinterpret_cast<void**>(apArg1) = result;
    return apArg1;
}
}   // namespace ns_BSTScatterTableScrapAllocator_ctor_BSFixedString_bool

// @f4 0x141632550  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_short_short_ctor {
void BSTScatterTableBase_ctor_short_BSTScatterTableScrapAllocator(void*);

void* BSTScrapHashMap_short_short_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_short_BSTScatterTableScrapAllocator(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_short_short_ctor

// @f4 0x141632570  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_short_ctor {
void BSTScatterTableBase_ctor_BSFixedString_short(void*);

void* BSTScrapHashMap_BSFixedString_short_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_short(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_short_ctor

// @f4 0x141632590  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_float_ctor {
void BSTScatterTableBase_ctor_BSFixedString_float(void*);

void* BSTScrapHashMap_BSFixedString_float_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_float(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_float_ctor

// @f4 0x1416325b0  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor {
void BSTScatterTableBase_ctor_ClipGeneratorSaveData(void*);

void* BSTScrapHashMap_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_ClipGeneratorSaveData(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_ClipGeneratorSaveData_ctor

// @f4 0x1416325d0  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor {
void BSTScatterTableBase_ctor_SavedDirectAtModifierData(void*);

void* BSTScrapHashMap_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_SavedDirectAtModifierData(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedDirectAtModifierData_ctor

// @f4 0x1416325f0  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedLayerGeneratorData_ctor {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_SavedLayerGeneratorData;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_BShkbUtils_SavedLayerGeneratorData_ctor(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_SavedLayerGeneratorData;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedLayerGeneratorData_ctor

// @f4 0x141632650  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor {
void BSTScatterTableBase_ctor_SavedLookAtModifierData(void*);

void* BSTScrapHashMap_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_SavedLookAtModifierData(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedLookAtModifierData_ctor

// @f4 0x141632670  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_ctor_BShkbUtils {
void BSTScatterTableBase_ctor_SavedManualSelectorGeneratorData(void*);

void* BSTScrapHashMap_ctor_BShkbUtils(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_SavedManualSelectorGeneratorData(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_ctor_BShkbUtils

// @f4 0x141632690  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor {
void BSTScatterTableBase_ctor_SavedPoseMatchingGenData(void*);

void* BSTScrapHashMap_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_SavedPoseMatchingGenData(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedPoseMatchingGenData_ctor

// @f4 0x1416326b0  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedStateMachineData_ctor {
void BSTScatterTableBase_ctor_SavedStateMachineData(void*);

void* BSTScrapHashMap_BSFixedString_BShkbUtils_SavedStateMachineData_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_SavedStateMachineData(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedStateMachineData_ctor

// @f4 0x1416326d0  bscore/bstscraphashmap.h:83
void BSTScatterTableBase_ctor_SavedSyncClipGenData(void*);

void* BSTScrapHashMap_BSFixedString_BShkbUtils_SavedSyncClipGenData_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_SavedSyncClipGenData(ptr);
    return apArg1;
}

// @f4 0x1416326f0  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor {
void BSTScatterTableBase_ctor_SavedTweenerModifierData(void*);

void* BSTScrapHashMap_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_SavedTweenerModifierData(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_BShkbUtils_SavedTweenerModifierData_ctor

// @f4 0x141632710  bscore/bstscraphashmap.h:83
namespace ns_BSTScrapHashMap_BSFixedString_bool_ctor_uint {
void BSTScatterTableBase_ctor_BSFixedString_bool_BSTScatterTableScrapAllocator_uint(void*);

void* BSTScrapHashMap_BSFixedString_bool_ctor_uint(void* apArg1)
{
    void* ptr = reinterpret_cast<uint8_t*>(apArg1) + 8;
    BSTScatterTableBase_ctor_BSFixedString_bool_BSTScatterTableScrapAllocator_uint(ptr);
    return apArg1;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_bool_ctor_uint

// @f4 0x141632730  bscore/bstscraphashmap.h:81
namespace ns_BSTScrapHashMap_BSFixedString_bool_ctor_BShkbAnimationGraph {
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern uint8_t BSTScatterTableKernel_deadbeef_BSFixedString_bool_BSTScatterTableScrapAllocator;

void MemoryManager_UpdateInitState(void*, int*);
uint64_t MemoryManager_GetThreadScrapHeap(void*);

// Initializes the object and takes its database handle.
InitObject* BSTScrapHashMap_BSFixedString_bool_ctor_BShkbAnimationGraph(InitObject* self)
{
    self->vtable = &BSTScatterTableKernel_deadbeef_BSFixedString_bool_BSTScatterTableScrapAllocator;
    self->unk0c = 0;
    self->unk10 = 0;
    self->unk14 = 0;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    DatabaseHandles handles;
    handles.handle = MemoryManager_GetThreadScrapHeap(&MemoryManager_Instance_cbuffer);
    handles.unk08 = 0;
    self->handles = handles;
    return self;
}
}   // namespace ns_BSTScrapHashMap_BSFixedString_bool_ctor_BShkbAnimationGraph

// @f4 0x141632790  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BSTTuple_int_BShkbAnimationGraph_PushediStateInfo_1_ctor

// @f4 0x1416327c0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_BShkbAnimationGraph_PushedSpeedContourInfo_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_BShkbAnimationGraph_PushedSpeedContourInfo_1_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x20);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_BShkbAnimationGraph_PushedSpeedContourInfo_1_ctor

// @f4 0x1416327f0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_hkRefPtr_hkbEventPayload_1_ctor {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_hkRefPtr_hkbEventPayload_1_ctor(void* apArg1)
{
    *(int*)apArg1 = 0x80000000;
    BSTArrayBase_ctor((char*)apArg1 + 0x10);
    return apArg1;
}
}   // namespace ns_BSTSmallArray_hkRefPtr_hkbEventPayload_1_ctor

// @f4 0x141632ad0  Havok/common/base/container/localarray/hklocalarray.h:35
namespace ns_hkLocalArray_short_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
inline T* hkAllocateStack(int numElements)
{
    hkLifoAllocator& allocator = *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}


// Havok's dynamic array.  src: modding community (Buffout 4 PDB)
template <class T>
class hkArray {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

    hkArray() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// An hkArray whose first block comes from the thread's stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalArray : public hkArray<T> {
public:
    hkLocalArray(int capacity);

    T* m_localMemory;
    int m_initialCapacity;
};

// Reserves room for capacity items on the thread's Havok stack.  src: modding community (Buffout 4 PDB)
template <>
hkLocalArray<short>::hkLocalArray(int capacity)
{
    m_initialCapacity = capacity;
    m_data = capacity ? hkAllocateStack<short>(capacity) : 0;
    m_localMemory = m_data;
    m_capacityAndFlags = capacity | DONT_DEALLOCATE_FLAG;
}
}   // namespace ns_hkLocalArray_short_ctor

// @f4 0x141632b60  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_CachedBodyInitData_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);
extern unsigned long hkMemoryRouter_s_memoryRouter;

struct Alloc632b60
{
	void*  unk00;    // 00
	void*  unk08;    // 08
	int    m_limit;  // 10: largest allocation served from the current slab
	int    unk14;    // 14
	void*  m_top;    // 18: next free address in the current slab
	void*  m_floor;  // 20: end of the current slab
	void*  unk28;    // 28
};

extern "C" void* hkLifoAllocator_allocateFromNewSlab(Alloc632b60* a_allocator, int a_size);

struct Buffer632b60
{
	void* m_storage;  // 00
	int   m_capacity; // 08
};

// Reserves capacity 24-byte entries from the thread's lifo allocator.
Buffer632b60* hkLocalBuffer_CachedBodyInitData_ctor(Buffer632b60* a_this, int capacity, char const* what)
{
	Alloc632b60* alloc = static_cast<Alloc632b60*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
	int size = ((capacity * 3) << 5) + 0x7f;
	size &= ~0x7f;
	void* storage = alloc->m_top;
	void* new_top = static_cast<char*>(storage) + size;
	if (size > alloc->m_limit || new_top > alloc->m_floor) {
		storage = hkLifoAllocator_allocateFromNewSlab(alloc, size);
	} else {
		alloc->m_top = new_top;
	}
	a_this->m_storage = storage;
	a_this->m_capacity = capacity;
	return a_this;
}
}   // namespace ns_hkLocalBuffer_CachedBodyInitData_ctor

// @f4 0x141632bd0  Havok/common/base/container/localarray/hklocalbuffer.h:69
namespace ns_hkLocalBuffer_hkbGeneratorOutputUtils_TrackInfo_ctor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's per-thread last-in-first-out allocator for short-lived blocks.  src: modding community (Buffout 4 PDB)
class hkLifoAllocator {
public:
    // hkLifoAllocator::slowBlockAlloc  // src: modding community (Buffout 4 PDB)
    void* hkLifoAllocator_allocateFromNewSlab(int numBytes);
    // hkLifoAllocator::slowBlockFree  // src: modding community (Buffout 4 PDB)
    void hkLifoAllocator_slowBlockFree(void* block, int numBytes);

    // Takes a block from the top of the current slab, or asks for a new slab.  src: reasoned
    void* blockAlloc(int numBytes)
    {
        void* block = current;
        char* end = static_cast<char*>(block) + numBytes;
        if (numBytes <= slabSize && end <= slabEnd) {
            current = end;
            return block;
        }
        return hkLifoAllocator_allocateFromNewSlab(numBytes);
    }

    // Frees a block; the top block of the current slab just moves the top back.  src: reasoned
    void blockFree(void* block, int numBytes)
    {
        int alignedBytes = (numBytes + 15) & ~15;
        if (numBytes <= slabSize && static_cast<char*>(block) + alignedBytes == current && firstNonLifoEnd != block) {
            current = block;
        } else {
            hkLifoAllocator_slowBlockFree(block, alignedBytes);
        }
    }

    uint8_t pad00[0x10];
    // Field names: src: reasoned
    int slabSize;
    void* current;
    void* slabEnd;
    void* firstNonLifoEnd;
};

// The thread-local slot of the thread's memory router (its stack allocator comes first).  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;

inline hkLifoAllocator& hkStackAllocator()
{
    return *static_cast<hkLifoAllocator*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
}

// Takes numElements Ts from the thread's Havok stack allocator (blocks are 128-byte multiples).
// src: modding community (Buffout 4 PDB)
template <class T>
T* hkAllocateStack(int numElements, const char* what);

template <class T>
inline T* hkAllocateStackInline(int numElements)
{
    hkLifoAllocator& allocator = hkStackAllocator();
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    return static_cast<T*>(allocator.blockAlloc(numBytes));
}

// Frees numElements Ts taken from the thread's Havok stack allocator.  src: modding community (Buffout 4 PDB)
template <class T>
inline void hkDeallocateStackInline(T* elements, int numElements)
{
    int numBytes = (numElements * static_cast<int>(sizeof(T)) + 127) & ~127;
    hkStackAllocator().blockFree(elements, numBytes);
}

// class key unknown (no RTTI)
class hkbGeneratorOutputUtils {
public:
    // class key unknown (no RTTI)
    struct TrackInfo {
        uint8_t data[0x6];  // src: reasoned (the size the code uses)
    };
};

// A block of Ts on the thread's Havok stack for the lifetime of the object.  src: modding community (Buffout 4 PDB)
template <class T>
class hkLocalBuffer {
public:
    hkLocalBuffer(int numElements, const char* what);
    ~hkLocalBuffer();

    T* m_p;
    int m_size;
};

template <>
hkLocalBuffer<hkbGeneratorOutputUtils::TrackInfo>::hkLocalBuffer(int numElements, const char* what)
{
    m_p = hkAllocateStackInline<hkbGeneratorOutputUtils::TrackInfo>(numElements);
    m_size = numElements;
}
}   // namespace ns_hkLocalBuffer_hkbGeneratorOutputUtils_TrackInfo_ctor

// @f4 0x141632c80  Havok/common/base/container/queue/hkqueue.inl:16
extern "C" TargetStruct* hkQueue_hkbEvent_ctor(TargetStruct* self)
{
    self->unk00 = 0;
    self->unk08 = 0;
    self->unk10 = 0;

    return self;
}

// @f4 0x141632ca0  Havok/common/base/types/hkrefptr.inl:19
namespace ns_hkRefPtr_hkaSkeleton_ctor_BShkbAnimationGraph {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr(const LocalHkRefPtr& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy constructor: takes a reference)
LocalHkRefPtr::LocalHkRefPtr(const LocalHkRefPtr& rp)
{
    if (rp.object)
        rp.object->addReference();
    object = rp.object;
}
}   // namespace ns_hkRefPtr_hkaSkeleton_ctor_BShkbAnimationGraph

// @f4 0x141632ce0  Havok/common/base/types/hkrefptr.inl:49
namespace ns_hkRefPtr_hkaSkeleton_ctor_BShkbAnimationGraph_2 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: takes a reference)
LocalHkRefPtr::LocalHkRefPtr(hkReferencedObject* e)
{
    if (e)
        e->addReference();
    object = e;
}
}   // namespace ns_hkRefPtr_hkaSkeleton_ctor_BShkbAnimationGraph_2

// @f4 0x141632d30  Havok/common/base/types/hkrefptr.inl:11
namespace ns_hkRefPtr_hkbBehaviorGraph_ctor {
Pointer* hkRefPtr_hkbBehaviorGraph_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_hkRefPtr_hkbBehaviorGraph_ctor

// @f4 0x141632d40  Havok/common/base/types/hkrefptr.inl:19
namespace ns_hkRefPtr_hkbEventPayload_ctor_BShkbAnimationGraph {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr(const LocalHkRefPtr& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy constructor: takes a reference)
LocalHkRefPtr::LocalHkRefPtr(const LocalHkRefPtr& rp)
{
    if (rp.object)
        rp.object->addReference();
    object = rp.object;
}
}   // namespace ns_hkRefPtr_hkbEventPayload_ctor_BShkbAnimationGraph

// @f4 0x141632d80  Havok/common/base/types/hkrefptr.inl:11
namespace ns_hkRefPtr_hkbEventPayload_ctor_BShkbAnimationGraph_2 {
Pointer* hkRefPtr_hkbEventPayload_ctor(Pointer* ptr)
{
    ptr->ptr = nullptr;
    return ptr;
}
}   // namespace ns_hkRefPtr_hkbEventPayload_ctor_BShkbAnimationGraph_2

// @f4 0x141632d90  Havok/common/base/types/hkrefptr.inl:19
namespace ns_hkRefPtr_hkbFootIkDriverInfo_ctor_BShkbAnimationGraph {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr(const LocalHkRefPtr& other);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr copy constructor: takes a reference)
LocalHkRefPtr::LocalHkRefPtr(const LocalHkRefPtr& rp)
{
    if (rp.object)
        rp.object->addReference();
    object = rp.object;
}
}   // namespace ns_hkRefPtr_hkbFootIkDriverInfo_ctor_BShkbAnimationGraph

// @f4 0x141632dd0  Havok/common/base/types/hkrefptr.inl:49
namespace ns_hkRefPtr_hkbFootIkDriverInfo_ctor_BShkbAnimationGraph_2 {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr(hkReferencedObject* pointer);

    hkReferencedObject* object;
};

// src: reasoned (hkRefPtr constructor from a pointer: takes a reference)
LocalHkRefPtr::LocalHkRefPtr(hkReferencedObject* e)
{
    if (e)
        e->addReference();
    object = e;
}
}   // namespace ns_hkRefPtr_hkbFootIkDriverInfo_ctor_BShkbAnimationGraph_2

// @f4 0x141632e20  Havok/common/base/container/stringmap/hkstringmap.h:48
namespace ns_hkStringMap_int_hkContainerHeapAllocator_ctor {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag {
    bool value;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* object, Tag tag);

// src: reasoned; hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor with a value-initialized tag argument, returning the object. Name unknown.
void* hkStringMap_int_hkContainerHeapAllocator_ctor(void* object)
{
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(object, Tag());
    return object;
}
}   // namespace ns_hkStringMap_int_hkContainerHeapAllocator_ctor

// @f4 0x1416330f0
namespace ns_BShkbUtils_ClipGeneratorSaveData_ctor_BShkbAnimationGraph {
void BSFixedString_ctor_2(void*, void*);

void* BShkbUtils_ClipGeneratorSaveData_ctor_BShkbAnimationGraph(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_2(apArg1, apArg2);
    int32_t value = *(int32_t*)((uint8_t*)apArg2 + 8);
    *(int32_t*)((uint8_t*)apArg1 + 8) = value;
    return apArg1;
}
}   // namespace ns_BShkbUtils_ClipGeneratorSaveData_ctor_BShkbAnimationGraph

// @f4 0x141633120  bsanimation/BShkbSaveLoadUtils.h:79
namespace ns_BShkbUtils_ClipGeneratorSaveData_ctor_BShkbAnimationGraph_2 {
extern "C" {
    void BSFixedString_ctor(void* param);
}

struct TargetObject {
    uint64_t unk_field_1;
    uint32_t unk_field_2;
    uint32_t unk_field_3;
    uint64_t unk_field_4;
};

void* BShkbUtils_ClipGeneratorSaveData_ctor_BShkbAnimationGraph_2(void* self) {
    BSFixedString_ctor(self);
    ((TargetObject*)self)->unk_field_2 = 0;
    return self;
}
}   // namespace ns_BShkbUtils_ClipGeneratorSaveData_ctor_BShkbAnimationGraph_2

// @f4 0x141633160  bsanimation/BShkNonTransformController.h:74
namespace ns_BShkNonTransformController_ConstructionInfo_ctor {
// src: reasoned
struct Wrapper
{
    Wrapper(void* target);

    void* target; // 0x00
};

void BShkNonTransformController_ConstructionInfo_ParseName(Wrapper* wrapper); // registers the wrapper

// Constructor.
Wrapper::Wrapper(void* arName) : target(arName)
{
    BShkNonTransformController_ConstructionInfo_ParseName(this);
}
}   // namespace ns_BShkNonTransformController_ConstructionInfo_ctor

// @f4 0x141633230  bsanimation/BShkbSaveLoadUtils.h:318
namespace ns_BShkbUtils_DataToSave_ctor {
struct ContextSlot;
ContextSlot* BSTObjectArenaScrapAllocBase_ctor(ContextSlot* slot);
struct ContextSlot {
    void* context;
    ContextSlot() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct Bucket {
    ContextSlot slot;
    void* head;
    void** tail;
    uintptr_t first, second, third, fourth;
    uint32_t count;

    Bucket() : head(0), tail(&head), first(0), second(0), third(0), fourth(0), count(0) {}
};

struct BucketSet {
    Bucket bucket0;
    Bucket bucket1;
    Bucket bucket2;
    Bucket bucket3;
    Bucket bucket4;
    Bucket bucket5;
    Bucket bucket6;
    Bucket bucket7;
    Bucket bucket8;
    Bucket bucket9;
    Bucket bucket10;
    Bucket bucket11;
    Bucket bucket12;
    Bucket bucket13;
    Bucket bucket14;
    Bucket bucket15;
    Bucket bucket16;
    Bucket bucket17;
    BucketSet();
};

// src: initializes eighteen 64-byte buckets with a context, an empty list and zero counters.
BucketSet::BucketSet() {}
}   // namespace ns_BShkbUtils_DataToSave_ctor

// @f4 0x1416335b0  bsanimation/BShkbAnimationGraph.cpp:293
namespace ns_GraphPhysicsStepListener_ctor {
extern "C" const void* GraphPhysicsStepListener_vftable[];
extern "C" void BSTArrayHeapAllocator_ctor(void* allocator);
extern "C" void BSTArrayBase_ctor(void* base);

struct GraphArray { BSTArrayHeapAllocator allocator; BSTArrayBase elements; };
union GraphLock {
    BSSpinLock lock;
    struct { unsigned owningThread; volatile unsigned lockCount; };
    volatile unsigned __int64 pair;
};
struct GraphPhysicsStepListener {
    const void* vftable;
    void* pDeferredReleaseColObjs;
    unsigned uiCurrIndex;
    void* graphsToUpdate[30];
    GraphArray graphOverflow;
    GraphLock addGraphLock;
    GraphArray deferredMoves;
};

// GraphPhysicsStepListener constructor.  src: PDB 1.10.155
GraphPhysicsStepListener* GraphPhysicsStepListener_ctor(GraphPhysicsStepListener* self)
{
    self->vftable = GraphPhysicsStepListener_vftable;
    self->pDeferredReleaseColObjs = nullptr;
    self->uiCurrIndex = 0;

    for (unsigned i = 0; i < 30; ++i) {
        self->graphsToUpdate[i] = nullptr;
    }

    GraphArray* overflow = &self->graphOverflow;
    BSTArrayHeapAllocator_ctor(overflow);
    BSTArrayBase_ctor(&overflow->elements);
    self->addGraphLock.lock.owningThread = 0;
    self->addGraphLock.lockCount = 0;
    (void)self->addGraphLock.pair;
    BSTArrayHeapAllocator_ctor(&self->deferredMoves);
    BSTArrayBase_ctor(&self->deferredMoves.elements);
    return self;
}
}   // namespace ns_GraphPhysicsStepListener_ctor

// @f4 0x141633980
namespace ns_hkaSkeleton_LocalFrameOnBone_ctor {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    // Takes a reference.
    LocalHkRefPtr(const LocalHkRefPtr& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A reference-counted object with a 16-bit value.  src: reasoned
struct hkRefPtrWithValue {
    hkRefPtrWithValue(const hkRefPtrWithValue& other);

    LocalHkRefPtr object;
    uint16_t value;
};

// src: reasoned (copy constructor: takes a reference, copies the value)
hkRefPtrWithValue::hkRefPtrWithValue(const hkRefPtrWithValue& other) : object(other.object), value(other.value)
{
}
}   // namespace ns_hkaSkeleton_LocalFrameOnBone_ctor

// @f4 0x1416339d0  bsanimation/BShkbAnimationGraph.cpp:3337
void* NonTransControllerSyncFunctor_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x1416339e0  bsanimation/BShkbAnimationGraph.cpp:3399
namespace ns_NonTransControllerTargetFinder_ctor {
class hkaSkeleton
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void Destroy();

    union
    {
        volatile long state;    // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };
    char pad0c[0x60 - 0xc];
    uint32_t id;                // 0x60
};

static inline void AddRef(hkaSkeleton* p)
{
    if (p && p->extra)
    {
        long old, desired;
        do
        {
            old = p->state;
            desired = old ^ (((old + 1) ^ old) & 0xffff);
        } while (_InterlockedCompareExchange(&p->state, desired, old) != old);
    }
}
static inline void Release(hkaSkeleton* q)
{
    if (q && q->extra)
    {
        long old, desired;
        do
        {
            old = q->state;
            desired = old ^ (((old - 1) ^ old) & 0xffff);
        } while (_InterlockedCompareExchange(&q->state, desired, old) != old);
        if ((desired & 0xffff) == 0)
            q->Destroy();
    }
}
struct Ref
{
    hkaSkeleton* ptr;
};
struct Ptr
{
    hkaSkeleton* ptr;
    Ptr& operator=(const Ref& src) { AddRef(src.ptr); ptr = src.ptr; return *this; }
};
class NiAVObject;
struct NonTransControllerTargetFinder
{
    Ptr object;       // 0x00
    void* pRoot;                // 0x08
    uint32_t id;                // 0x10

    NonTransControllerTargetFinder* NonTransControllerTargetFinder_ctor(Ref* source, NiAVObject* extra);
};

NonTransControllerTargetFinder* NonTransControllerTargetFinder::NonTransControllerTargetFinder_ctor(Ref* apSkeleton, NiAVObject* apRoot)
{
    object = *apSkeleton;
    pRoot = apRoot;
    id = object.ptr ? object.ptr->id : 0;
    Release(apSkeleton->ptr);
    apSkeleton->ptr = 0;
    return this;
}
}   // namespace ns_NonTransControllerTargetFinder_ctor

// @f4 0x141633af0  Havok/animation/animation/rig/hkaSkeleton.h:74
namespace ns_hkaSkeleton_Partition_ctor_BShkbAnimationGraph {
extern "C" void hkStringPtr_ctor_2(void* self, void* other);

struct Partition {
    uint64_t m_name;
    uint16_t m_startBoneIndex;
    uint16_t m_numBones;
};

extern "C" Partition* hkaSkeleton_Partition_ctor_BShkbAnimationGraph(Partition* self, Partition* partition)
{
    hkStringPtr_ctor_2(self, partition);
    self->m_startBoneIndex = partition->m_startBoneIndex;
    self->m_numBones = partition->m_numBones;
    return self;
}
}   // namespace ns_hkaSkeleton_Partition_ctor_BShkbAnimationGraph

// @f4 0x141633b40  bsanimation/BShkbAnimationGraph.h:206
namespace ns_BShkbAnimationGraph_PushedSpeedContourInfo_ctor {
extern "C" void BSFixedString_ctor_2(void* self, void* src);

struct PushedSpeedContourInfo {
    void* unk00;
    uint64_t unk08;
    uint8_t unk10;
};

extern "C" PushedSpeedContourInfo* BShkbAnimationGraph_PushedSpeedContourInfo_ctor(PushedSpeedContourInfo* self, PushedSpeedContourInfo* arCopy)
{
    self->unk00 = arCopy->unk00;
    BSFixedString_ctor_2(&self->unk08, &arCopy->unk08);
    self->unk10 = arCopy->unk10;
    return self;
}
}   // namespace ns_BShkbAnimationGraph_PushedSpeedContourInfo_ctor

// @f4 0x141633b80  bsanimation/BShkbAnimationGraph.h:205
namespace ns_BShkbAnimationGraph_PushedSpeedContourInfo_ctor_2 {
struct BSFixedString
{
	char data[0x8];
};

struct PushedSpeedContourInfo
{
	char pad00[0x8];
	BSFixedString k8;
	unsigned char u10;
};
void SubgraphIdentifier_ctor_BSSubGraphDataTypes(PushedSpeedContourInfo* apThis);
void BSFixedString_ctor(void* apThis);

PushedSpeedContourInfo* BShkbAnimationGraph_PushedSpeedContourInfo_ctor_2(PushedSpeedContourInfo* apThis)
{
	SubgraphIdentifier_ctor_BSSubGraphDataTypes(apThis);
	BSFixedString_ctor(&apThis->k8);
	apThis->u10 = 1;
	return apThis;
}
}   // namespace ns_BShkbAnimationGraph_PushedSpeedContourInfo_ctor_2

// @f4 0x141633bd0  bsanimation/BShkbSaveLoadUtils.h:40
namespace ns_BShkbUtils_SavedActiveTransitionInfo_ctor_BShkbAnimationGraph {
struct StateMachineTransitionHeldIdentifier {
    uint64_t value;
};

extern "C" void SubgraphIdentifier_ctor_BSSubGraphDataTypes(void* id);
extern "C" void BSFixedString_ctor(void* str);

namespace BShkbUtils
{

struct SavedActiveTransitionInfo {
    SavedActiveTransitionInfo();

    StateMachineTransitionHeldIdentifier SubgraphIdentifier;
    BSFixedString FromStateName;
    StateMachineTransitionHeldIdentifier FromStateIdentifier;
    BSFixedString ToStateName;
    StateMachineTransitionHeldIdentifier ToStateIdentifier;
    BSFixedString StateMachineTransitionHeldName;
    BSFixedString EventName;
    int iToStateID;
    float TimeInTransition;
    short sStateMachineTransitionHeldID;
    unsigned short usTransitionIndex;
    short sFromStateIndex;
    bool bGlobalTransition;
    bool bApplySelfTransition;
};

}

// src: PC_PDB_2019 0x141633bd0
BShkbUtils::SavedActiveTransitionInfo::SavedActiveTransitionInfo()
{
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(&SubgraphIdentifier);
    BSFixedString_ctor(&FromStateName);
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(&FromStateIdentifier);
    BSFixedString_ctor(&ToStateName);
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(&ToStateIdentifier);
    BSFixedString_ctor(&StateMachineTransitionHeldName);
    BSFixedString_ctor(&EventName);

    iToStateID = -1;
    TimeInTransition = 0.0f;
    sStateMachineTransitionHeldID = -1;
    usTransitionIndex = 0xffff;
    sFromStateIndex = -1;
    bGlobalTransition = false;
    bApplySelfTransition = false;
}
}   // namespace ns_BShkbUtils_SavedActiveTransitionInfo_ctor_BShkbAnimationGraph

// @f4 0x141633ca0
namespace ns_BShkbUtils_SavedIntervalTransitionInfo_ctor_BShkbAnimationGraph {
// BShkbUtils_SavedIntervalTransitionInfo_ctor_BShkbAnimationGraph: runs BSFixedString_ctor on itself and BSFixedString_ctor on its part at +0x08; returns itself.
// src: reasoned (name unknown)
struct BSFixedString {
    uint64_t pData;  // 00

    void BSFixedString_ctor();
};

struct SavedIntervalTransitionInfo {
    uint64_t ToStateName;  // 00
    BSFixedString part;  // 08

    void BSFixedString_ctor();
    SavedIntervalTransitionInfo* BShkbUtils_SavedIntervalTransitionInfo_ctor_BShkbAnimationGraph();
};

SavedIntervalTransitionInfo* SavedIntervalTransitionInfo::BShkbUtils_SavedIntervalTransitionInfo_ctor_BShkbAnimationGraph()
{
    BSFixedString_ctor();
    part.BSFixedString_ctor();
    return this;
}
}   // namespace ns_BShkbUtils_SavedIntervalTransitionInfo_ctor_BShkbAnimationGraph

// @f4 0x141633cc0
namespace ns_BShkbUtils_SavedLayerData_ctor_BShkbAnimationGraph {
void BSFixedString_ctor_2(void*, void*);

void* BShkbUtils_SavedLayerData_ctor_BShkbAnimationGraph(void* apArg1, void* apArg2)
{
    BSFixedString_ctor_2(apArg1, apArg2);
    int value = *(int*)((uint8_t*)apArg2 + 8);
    *(int*)((uint8_t*)apArg1 + 8) = value;
    uint8_t flag = *(uint8_t*)((uint8_t*)apArg2 + 0xc);
    *(uint8_t*)((uint8_t*)apArg1 + 0xc) = flag;
    return apArg1;
}
}   // namespace ns_BShkbUtils_SavedLayerData_ctor_BShkbAnimationGraph

// @f4 0x141633cf0  bsanimation/BShkbSaveLoadUtils.h:273
namespace ns_BShkbUtils_SavedLayerData_ctor_BShkbAnimationGraph_2 {
extern "C" {
    void BSFixedString_ctor(void* param);
}

struct SavedLayerData {
    uint64_t LayersGeneratorName;
    uint32_t OnFraction;
    uint8_t FadingState;
};

SavedLayerData* BShkbUtils_SavedLayerData_ctor_BShkbAnimationGraph_2(SavedLayerData* self) {
    BSFixedString_ctor(self);
    self->OnFraction = 0;
    self->FadingState = 0;
    return self;
}
}   // namespace ns_BShkbUtils_SavedLayerData_ctor_BShkbAnimationGraph_2

// @f4 0x141633d30  bsanimation/BShkbSaveLoadUtils.h:142
namespace ns_BShkbUtils_SavedLookAtModifierBoneData_ctor_BShkbAnimationGraph {
// src: PC_PDB_2019 0x141633d30
// BShkbUtils::SavedLookAtModifierBoneData::SavedLookAtModifierBoneData()

extern __m128 g_vectorfConstants_32_m128_f32_0;   // Havok quad constant (0,0,0,1): identity quaternion
extern __m128 g_vectorfConstants_3_m128_f32_0;   // Havok quad constant (1,1,1,1)

struct hkVector4
{
	__m128 m_quad;

	void set(float x, float y, float z, float w) { m_quad = _mm_setr_ps(x, y, z, w); }
	void setZero() { m_quad = _mm_setzero_ps(); }
};

struct hkQuaternion
{
	hkVector4 m_vec;

	void setIdentity() { m_vec.m_quad = g_vectorfConstants_32_m128_f32_0; }
};

struct hkQsTransform
{
	hkVector4 m_translation;
	hkQuaternion m_rotation;
	hkVector4 m_scale;

	void setIdentity()
	{
		m_translation.setZero();
		m_rotation.setIdentity();
		m_scale.m_quad = g_vectorfConstants_3_m128_f32_0;
	}
};

namespace BShkbUtils
{
	struct SavedHavokVectorData
	{
		float data[4];

		void Set(const hkVector4& v) { memcpy_s(data, sizeof(data), &v, sizeof(v)); }
	};

	struct SavedHavokQuaternionData
	{
		float data[4];

		void Set(const hkQuaternion& q) { memcpy_s(data, sizeof(data), &q, sizeof(q)); }
	};

	struct SavedHavokQsTransformData
	{
		float data[12];

		void Set(const hkQsTransform& t) { memcpy_s(data, sizeof(data), &t, sizeof(t)); }
	};

	struct SavedLookAtModifierBoneData
	{
		SavedLookAtModifierBoneData();

		SavedHavokVectorData CurrentFwdAxisLS;          // 00
		SavedHavokQuaternionData CurrentRotMS;          // 10
		float fCurrentGain;                             // 20
		float fDefaultOffsetFwd;                        // 24
		float fDefaultOffsetVert;                       // 28
		SavedHavokQsTransformData CustomRefTransformMS; // 2C
		SavedHavokQsTransformData CustomRefTransformLS; // 5C
		float fCustomOffsetFwd;                         // 8C
		float fCustomOffsetVert;                        // 90
		SavedHavokQsTransformData CurrentRefTransformMS; // 94
		SavedHavokQsTransformData CurrentRefTransformLS; // C4
		float fCurrentOffsetFwd;                        // F4
		float fCurrentOffsetVert;                       // F8
	};
}

BShkbUtils::SavedLookAtModifierBoneData::SavedLookAtModifierBoneData()
	: fCurrentGain(0.0f)
	, fDefaultOffsetFwd(0.0f)
	, fDefaultOffsetVert(0.0f)
	, fCustomOffsetFwd(0.0f)
	, fCustomOffsetVert(0.0f)
	, fCurrentOffsetFwd(0.0f)
	, fCurrentOffsetVert(0.0f)
{
	hkVector4 fwd;
	fwd.set(0.0f, 1.0f, 0.0f, 0.0f);
	CurrentFwdAxisLS.Set(fwd);

	hkQuaternion quat;
	quat.setIdentity();
	CurrentRotMS.Set(quat);

	hkQsTransform identity;
	identity.setIdentity();
	CustomRefTransformMS.Set(identity);
	identity.setIdentity();
	CustomRefTransformLS.Set(identity);
	identity.setIdentity();
	CurrentRefTransformMS.Set(identity);
	identity.setIdentity();
	CurrentRefTransformLS.Set(identity);
}
}   // namespace ns_BShkbUtils_SavedLookAtModifierBoneData_ctor_BShkbAnimationGraph

// @f4 0x141633e90
namespace ns_BShkbUtils_SavedLookAtModifierData_ctor_BShkbAnimationGraph {
struct Arg1;
struct SavedLookAtModifierData;

struct Member10_Arg1
{
	char data[0x20];
};

struct Member30_Arg1
{
	char data[0x8];
};

struct Arg1
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Arg1 k10;
	Member30_Arg1 k30;
};

struct Member10_Object
{
	char data[0x20];
};

struct Member30_Object
{
	char data[0x8];
};

struct SavedLookAtModifierData
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	char pad03[0x1];
	unsigned int u4;
	unsigned char u8;
	char pad09[0x7];
	Member10_Object k10;
	Member30_Object k30;
};

void BSTArray_ctor_BShkbAnimationGraph(void*, void*);

SavedLookAtModifierData* BShkbUtils_SavedLookAtModifierData_ctor_BShkbAnimationGraph(SavedLookAtModifierData* apThis, Arg1* apArg1)
{
	apThis->u0 = (unsigned char)apArg1->u0;
	apThis->u1 = (unsigned char)apArg1->u1;
	apThis->u2 = (unsigned char)apArg1->u2;
	apThis->u4 = apArg1->u4;
	apThis->u8 = (unsigned char)apArg1->u8;
	BSTArray_ctor_BShkbAnimationGraph(&apThis->k10, &apArg1->k10);
	BSTArray_ctor_BShkbAnimationGraph(&apThis->k30, &apArg1->k30);
	return apThis;
}
}   // namespace ns_BShkbUtils_SavedLookAtModifierData_ctor_BShkbAnimationGraph

// @f4 0x141633ef0  bsanimation/BShkbSaveLoadUtils.h:171
namespace ns_BShkbUtils_SavedLookAtModifierData_ctor_BShkbAnimationGraph_2 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);



// BSScrapArrayAllocator: a BSTArray block taken from a scrap heap.  src: modding community (Buffout 4 PDB)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// An array whose block comes from a scrap heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSScrapArray {
    BSScrapArray() { BSTArrayBase_ctor(&base); }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

namespace BShkbUtils {
// The look-at settings saved from a behavior graph.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class SavedLookAtModifierData {
public:
    SavedLookAtModifierData();

    bool enabled;
    bool lookUp;
    bool lookDown;
    uint32_t bone;
    bool saved;
    BSScrapArray targets;
    BSScrapArray weights;
};

// src: modding community (Buffout 4 PDB)
SavedLookAtModifierData::SavedLookAtModifierData() : enabled(false), lookUp(false), lookDown(false), bone(0), saved(false)
{
}
}
}   // namespace ns_BShkbUtils_SavedLookAtModifierData_ctor_BShkbAnimationGraph_2

// @f4 0x141633f50
namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_ctor_BShkbAnimationGraph {
struct SavedManualSelectorGeneratorData
{
    char pad00[8];
    uint16_t CurrentGeneratorIndex;                 // 0x08
    uint16_t ActiveTransitionInfoArrayIndex;                 // 0x0A
    uint16_t NumActiveTransitions;                 // 0x0C
};

void* BSFixedString_ctor_2(void* self, const void* src);

SavedManualSelectorGeneratorData* BShkbUtils_SavedManualSelectorGeneratorData_ctor_BShkbAnimationGraph(SavedManualSelectorGeneratorData* self, const SavedManualSelectorGeneratorData* src)
{
    BSFixedString_ctor_2(self, src);
    self->CurrentGeneratorIndex = src->CurrentGeneratorIndex;
    self->ActiveTransitionInfoArrayIndex = src->ActiveTransitionInfoArrayIndex;
    self->NumActiveTransitions = src->NumActiveTransitions;
    return self;
}
}   // namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_ctor_BShkbAnimationGraph

// @f4 0x141633f90  bsanimation/BShkbSaveLoadUtils.h:300
namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_ctor_BShkbAnimationGraph_2 {
struct SavedManualSelectorGeneratorData
{
    uint8_t unknown000[8];
    int16_t CurrentGeneratorIndex;
    int16_t ActiveTransitionInfoArrayIndex;
    int16_t NumActiveTransitions;
};

void BSFixedString_ctor();

SavedManualSelectorGeneratorData* BShkbUtils_SavedManualSelectorGeneratorData_ctor_BShkbAnimationGraph_2(SavedManualSelectorGeneratorData* object)
{
    BSFixedString_ctor();
    object->CurrentGeneratorIndex = -1;
    object->ActiveTransitionInfoArrayIndex = 0;
    object->NumActiveTransitions = 0;
    return object;
}
}   // namespace ns_BShkbUtils_SavedManualSelectorGeneratorData_ctor_BShkbAnimationGraph_2

// @f4 0x141633fe0
namespace ns_BShkbUtils_SavedStateMachineData_ctor_BShkbAnimationGraph {
extern "C" void BSFixedString_ctor_2(void* self, void* other);

struct SavedStateMachineData {
    uint8_t unk00[8];
    uint64_t ActiveSubgraphIdentifier;
    uint32_t iActiveStateID;
    uint16_t usActiveTransitionInfoArrayIndex;
    uint16_t usNumActiveTransitions;
    uint16_t usIntervalTransitionInfoArrayIndex;
    uint16_t usNumIntervalTransitions;
};

extern "C" SavedStateMachineData* BShkbUtils_SavedStateMachineData_ctor_BShkbAnimationGraph(SavedStateMachineData* self, SavedStateMachineData* other)
{
    BSFixedString_ctor_2(self, other);
    self->ActiveSubgraphIdentifier = other->ActiveSubgraphIdentifier;
    self->iActiveStateID = other->iActiveStateID;
    self->usActiveTransitionInfoArrayIndex = other->usActiveTransitionInfoArrayIndex;
    self->usNumActiveTransitions = other->usNumActiveTransitions;
    self->usIntervalTransitionInfoArrayIndex = other->usIntervalTransitionInfoArrayIndex;
    self->usNumIntervalTransitions = other->usNumIntervalTransitions;
    return self;
}
}   // namespace ns_BShkbUtils_SavedStateMachineData_ctor_BShkbAnimationGraph

// @f4 0x141634040  bsanimation/BShkbSaveLoadUtils.h:67
namespace ns_BShkbUtils_SavedStateMachineData_ctor_BShkbAnimationGraph_2 {
struct BSFixedString {
    const char* pData;
};

struct SubgraphIdentifier {
    uint64_t ulIdentifier;
};

void BSFixedString_ctor(BSFixedString* name);
void SubgraphIdentifier_ctor_BSSubGraphDataTypes(SubgraphIdentifier* node);

struct SavedStateMachineData {
    BSFixedString ActiveStateName;
    SubgraphIdentifier ActiveSubgraphIdentifier;
    int32_t iActiveStateID;
    uint32_t count;
    uint32_t flags;
};

// Initialises the reference: empty name, empty node, index -1 and cleared counters.
SavedStateMachineData* BShkbUtils_SavedStateMachineData_ctor_BShkbAnimationGraph_2(SavedStateMachineData* ref) {
    BSFixedString_ctor(&ref->ActiveStateName);
    SubgraphIdentifier_ctor_BSSubGraphDataTypes(&ref->ActiveSubgraphIdentifier);
    ref->iActiveStateID = -1;
    ref->count = 0;
    ref->flags = 0;
    return ref;
}
}   // namespace ns_BShkbUtils_SavedStateMachineData_ctor_BShkbAnimationGraph_2

// @f4 0x141634150  Havok/animation/animation/rig/hkaBone.h:24
namespace ns_hkaBone_ctor_BShkbAnimationGraph {
extern "C" void hkStringPtr_ctor(void* self);
extern "C" void hkStringPtr_operator_assign(void* dst, void* src);

struct hkaBone {
    uint64_t m_name;
    uint8_t m_lockTranslation;
};

extern "C" hkaBone* hkaBone_ctor_BShkbAnimationGraph(hkaBone* self, hkaBone* other)
{
    hkStringPtr_ctor(self);
    if (self != other) {
        hkStringPtr_operator_assign(self, other);
        self->m_lockTranslation = other->m_lockTranslation;
    }
    return self;
}
}   // namespace ns_hkaBone_ctor_BShkbAnimationGraph

// @f4 0x141634a80  Havok/behavior/behavior/event/hkbEventPayload.h:100
namespace ns_hkbStringEventPayload_ctor_BShkbAnimationGraph {
struct hkStringPtr
{
	char data[0x8];
};

struct hkbStringEventPayload
{
	void** pVtable;
	unsigned int m_memSizeAndRefCount;
	char pad0c[0x4];
	hkStringPtr m_data;
};
extern void* hkbStringEventPayload_vftable[];
void hkStringPtr_ctor(void* apThis);

hkbStringEventPayload* hkbStringEventPayload_ctor(hkbStringEventPayload* apThis)
{
	apThis->m_memSizeAndRefCount = 0xffff0001;
	apThis->pVtable = hkbStringEventPayload_vftable;
	hkStringPtr_ctor(&apThis->m_data);
	return apThis;
}
}   // namespace ns_hkbStringEventPayload_ctor_BShkbAnimationGraph

// @f4 0x141634ab0  Havok/behavior/behavior/linker/hkbSymbolLinker.inl:10
namespace ns_hkbSymbolLinker_ctor_BShkbAnimationGraph {
// src: reasoned; a one-byte tag value passed by value (value-initialized, so false)
struct Tag {
    bool value;
};

void hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(void* object, Tag tag);

class hkStringPtr;
struct hkbSymbolLinker {
    hkStringPtr* m_idToNameMap_m_data;          // 00
    unsigned int m_idToNameMap_m_size;   // 08
    unsigned int m_idToNameMap_m_capacityAndFlags;  // 0c
    char member[8];      // 10
};

// src: reasoned; empties the object (flags 0x80000000) and initializes its +0x10 member; returns the object. Name unknown.
hkbSymbolLinker* hkbSymbolLinker_ctor_BShkbAnimationGraph(hkbSymbolLinker* object)
{
    object->m_idToNameMap_m_capacityAndFlags = 0x80000000;
    object->m_idToNameMap_m_data = 0;
    object->m_idToNameMap_m_size = 0;
    hkCachedHashMap_hkStringMapOperations_hkContainerHeapAllocator_ctor(object->member, Tag());
    return object;
}
}   // namespace ns_hkbSymbolLinker_ctor_BShkbAnimationGraph

// @f4 0x141634b10
namespace ns_BSScrapArray_BShkbUtils_SavedLayerData_dtor {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSFixedString_dtor(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSScrapArray_BShkbUtils_SavedLayerData_dtor(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSFixedString_dtor(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedLayerData_dtor

// @f4 0x141634b70
namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_dtor {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSScrapArray_BShkbUtils_SavedLookAtModifierBoneData_dtor

// @f4 0x141634ba0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSActiveGraphIfInactiveEvent {
struct BSTEventSinkBSActiveGraphIfInactiveEvent;  // BSTEventSink<BSActiveGraphIfInactiveEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSActiveGraphIfInactiveEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSActiveGraphIfInactiveEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSActiveGraphIfInactiveEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSActiveGraphIfInactiveEventPtrArray::BSTArray_dtor_BSActiveGraphIfInactiveEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSActiveGraphIfInactiveEvent

// @f4 0x141634be0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBSAnimationGraphEvent;  // BSTEventSink<BSAnimationGraphEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSAnimationGraphEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSAnimationGraphEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSAnimationGraphEventPtrArray::BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BSAnimationGraphEvent_BSTArrayHeapAllocator_dtor

// @f4 0x141634c20  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTEventSink_BSMovementDataChangedEvent {
struct BSTEventSinkBSMovementDataChangedEvent;  // BSTEventSink<BSMovementDataChangedEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSMovementDataChangedEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSMovementDataChangedEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSTEventSink_BSMovementDataChangedEvent();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSMovementDataChangedEventPtrArray::BSTArray_dtor_BSTEventSink_BSMovementDataChangedEvent()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSTEventSink_BSMovementDataChangedEvent

// @f4 0x141634c60  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSSubGraphActivationUpdate {
struct BSTEventSinkBSSubGraphActivationUpdate;  // BSTEventSink<BSSubGraphActivationUpdate>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSSubGraphActivationUpdate>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSSubGraphActivationUpdatePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_BSSubGraphActivationUpdate();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSSubGraphActivationUpdatePtrArray::BSTArray_dtor_BSSubGraphActivationUpdate()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_BSSubGraphActivationUpdate

// @f4 0x141634ca0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor {
struct BSTEventSinkBSTransformDeltaEvent;  // BSTEventSink<BSTransformDeltaEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<BSTransformDeltaEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkBSTransformDeltaEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkBSTransformDeltaEventPtrArray::BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSTEventSink_BSTransformDeltaEvent_BSTArrayHeapAllocator_dtor

// @f4 0x141634ce0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_dtor {
struct BShkNonTransformController;  // BShkNonTransformController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BShkNonTransformController*, BSTArrayHeapAllocator>
struct BShkNonTransformControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BShkNonTransformControllerPtrArray::BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BShkNonTransformController_BSTArrayHeapAllocator_dtor

// @f4 0x141634d20  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PushediStateInfo {
struct Tail20
{
	unsigned int m_value;
};

void BSTArrayBase_dtor(Tail20* a_tail);

// A buffer whose data is stored inline when the high bit of its header is set, otherwise behind a pointer.
struct InlineBuffer
{
	unsigned int m_header;
	unsigned int m_pad04;
	void* m_data;
	unsigned long long m_word10;
	unsigned long long m_word18;
	Tail20 m_tail;

	void* GetData()
	{
		return (m_header & 0x80000000) ? (void*)&m_data : m_data;
	}

	void BSTSmallArrayHeapAllocatorCore_Deallocate();
	void BSTArray_dtor_PushediStateInfo();
};

void InlineBuffer::BSTArray_dtor_PushediStateInfo()
{
	if (GetData())
	{
		BSTSmallArrayHeapAllocatorCore_Deallocate();
		m_tail.m_value = 0;
	}
	BSTArrayBase_dtor(&m_tail);
}
}   // namespace ns_BSTArray_dtor_PushediStateInfo

// @f4 0x141634d60  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_dtor {
struct BSBoneLODSetting;  // BSBoneLODSetting
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSBoneLODSetting, BSTArrayHeapAllocator>
struct BSBoneLODSettingArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSBoneLODSettingArray::BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BSBoneLODSetting_BSTArrayHeapAllocator_dtor

// @f4 0x141634da0  bscore/BSTArray.inl:155
namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_dtor {
struct BShkbAnimationGraph_DeferredMove;  // BShkbAnimationGraph::DeferredMove
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BShkbAnimationGraph::DeferredMove, BSTArrayHeapAllocator>
struct BShkbAnimationGraph_DeferredMoveArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BShkbAnimationGraph_DeferredMoveArray::BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_BShkbAnimationGraph_DeferredMove_BSTArrayHeapAllocator_dtor

// @f4 0x141634de0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_PushedSpeedContourInfo {
// src: PC_PDB_2019 0x141634de0
// BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >::~BSTArray()
// (BSAnimation/BShkbAnimationGraph.cpp): destroys the elements, frees the storage and the BSTArrayBase part.

// src: symbol map (~BSFixedString is bound)
class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

// BSTArrayBase destructor (not declared by the shared header yet).
void BSTArrayBase_dtor(BSTArrayBase* base);

class BShkbAnimationGraph
{
public:
    // src: PC_PDB_2019 (BShkbAnimationGraph::PushedSpeedContourInfo, 24 bytes)
    struct PushedSpeedContourInfo
    {
        void* pContour;               // 00
        BSFixedString kName;          // 08
        float fSpeed;                 // 10
    };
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
    ~BSTArray()
    {
        if (this->GetBuffer()) {
            unsigned int count = this->size;
            T* items = (T*)this->GetBuffer();
            for (unsigned int i = 0; i < count; ++i)
                items[i].~T();
            this->Deallocate();
            this->size = 0;
        }
        BSTArrayBase_dtor(this);
    }
};

template class BSTArray<BShkbAnimationGraph::PushedSpeedContourInfo, BSTSmallArrayHeapAllocator<24> >;
}   // namespace ns_BSTArray_dtor_PushedSpeedContourInfo

// @f4 0x141634f60  bscore/BSTArray.inl:155
namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_dtor {
struct Entry
{
    uint8_t unknown000[0x10];
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

void BSFixedString_dtor(Entry* entry);
void BSScrapArrayAllocator_Deallocate(Object* object);
void BSTArrayBase_dtor(uint32_t* count);

void BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_dtor(Object* object)
{
    Entry* entry = object->entries;
    if (entry != NULL)
    {
        uint32_t count = object->count;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSFixedString_dtor(entry);
                ++entry;
                --remaining;
            } while (remaining != 0);
        }
        BSScrapArrayAllocator_Deallocate(object);
        object->count = 0;
    }
    BSTArrayBase_dtor(&object->count);
}
}   // namespace ns_BSTArray_BShkbUtils_SavedLayerData_BSScrapArrayAllocator_dtor

// @f4 0x141634fc0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_SavedLookAtModifierBoneData {
struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor_SavedLookAtModifierBoneData();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor_SavedLookAtModifierBoneData()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace ns_BSTArray_dtor_SavedLookAtModifierBoneData

// @f4 0x141634ff0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_BSTSmartPointer_BShkbAnimationGraph {
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// An object kept alive by an intrusive reference count.
struct BShkbAnimationGraph {
    virtual ~BShkbAnimationGraph();

    long uiRefCount;  // 08
};

// A BSTArray of reference-counted pointers.
struct RefCountedItemArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
};

void BSTArray_dtor_BSTSmartPointer_BShkbAnimationGraph(RefCountedItemArray* array)
{
    BShkbAnimationGraph** items = static_cast<BShkbAnimationGraph**>(array->allocator.data);
    if (items) {
        uint32_t count = array->base.size;
        if (count) {
            for (uint64_t i = count; i != 0; --i) {
                BShkbAnimationGraph* item = *items;
                if (item && _InterlockedDecrement(&item->uiRefCount) == 0) {
                    delete item;
                }
                ++items;
            }
        }
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    BSTArrayBase_dtor(&array->base);
    BSTArrayHeapAllocator_dtor(&array->allocator);
}
}   // namespace ns_BSTArray_dtor_BSTSmartPointer_BShkbAnimationGraph

// @f4 0x141635070  bscore/BSTArray.inl:155
namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_dtor {
// src: reasoned layout: a member at +0x10 torn down after BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear
struct Object {
    void* unk00;    // 00
    void* unk08;    // 08
    char member[8]; // 10
};

void BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(Object* object, bool flag);
void BSTArrayBase_dtor(void* member);

// src: reasoned; BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(object, true), then BSTArrayBase_dtor on the +0x10 member (a destructor-like teardown). Name unknown.
void BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_dtor(Object* object)
{
    BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_Clear(object, true);
    BSTArrayBase_dtor(object->member);
}
}   // namespace ns_BSTArray_hkRefPtr_hkbEventPayload_BSTSmallArrayHeapAllocator_8_dtor

// @f4 0x141635090  bscore/BSTArray.inl:155
namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_dtor {
struct Elem { RefBase* obj; uint64_t unk08; };

struct ScrapArr {
    Elem* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_dtor();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr::BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_dtor() {
    Elem* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace ns_BSTArray_BSFlattenedBoneRef_BSTArrayHeapAllocator_dtor

// @f4 0x1416351a0  bscore/bstbtree.h:237
namespace ns_BSTBTreePolicy_dtor_hkbNode {
struct Node {
    uint8_t unk00[0x30];
    union {
        void* children[7];
        Node* next;
    };
    uint32_t count;
};

struct Tree;
extern "C" void BSTBTreePolicy_ClearNode_hkbNode(Tree* self, void** child, void* scratch, bool flag);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(Tree* self, void* node);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(Tree* self);

struct Tree {
    uint64_t unk00;
    uint32_t size;
    int32_t cap;
    Node* root;
    Node* freeList;

    void BSTBTreePolicy_dtor_hkbNode();
};

void Tree::BSTBTreePolicy_dtor_hkbNode() {
    Node* r = root;
    if (r != nullptr) {
        uint32_t n = r->count;
        if (n != 0) {
            void** p = r->children;
            uint32_t scratch;
            do {
                BSTBTreePolicy_ClearNode_hkbNode(this, p, &scratch, true);
                ++p;
            } while (--n != 0);
            BSTBTreePolicy_ClearNode_hkbNode(this, p, &scratch, true);
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, r);
        cap -= 6;
    }
    root = nullptr;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    for (Node* cur = freeList; cur != nullptr; ) {
        Node* p = cur;
        cur = cur->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, p);
    }
    size = 0;
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTBTreePolicy_dtor_hkbNode

// @f4 0x141635330
namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_dtor {
struct ArrayStorage
{
    void* entries;
    uint32_t capacity;
    uint32_t growth;
};

void BSTArrayHeapAllocator_Deallocate(ArrayStorage* storage);
void BSTArrayBase_dtor(uint32_t* count);
void BSTArrayHeapAllocator_dtor(ArrayStorage* storage);

struct Array
{
    ArrayStorage storage;
    uint32_t count;

    void Destroy()
    {
        if (storage.entries)
        {
            BSTArrayHeapAllocator_Deallocate(&storage);
            count = 0;
        }
        BSTArrayBase_dtor(&count);
        return BSTArrayHeapAllocator_dtor(&storage);
    }
};

struct ArrayCollection
{
    const void* dispatch;
    Array primary;
    Array secondary;
    Array scratch;

    void BSTEventSource_BSActiveGraphIfInactiveEvent_dtor();
};

void ArrayCollection::BSTEventSource_BSActiveGraphIfInactiveEvent_dtor()
{
    scratch.Destroy();
    secondary.Destroy();
    return primary.Destroy();
}
}   // namespace ns_BSTEventSource_BSActiveGraphIfInactiveEvent_dtor

// @f4 0x1416353d0
namespace ns_BSTEventSource_BSAnimationGraphEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSAnimationGraphEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSAnimationGraphEvent_dtor

// @f4 0x141635470
namespace ns_BSTEventSource_BSMovementDataChangedEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSMovementDataChangedEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSMovementDataChangedEvent_dtor

// @f4 0x141635510
namespace ns_BSTEventSource_BSSubGraphActivationUpdate_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSSubGraphActivationUpdate_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSSubGraphActivationUpdate_dtor

// @f4 0x1416355b0
namespace ns_BSTEventSource_BSTransformDeltaEvent_dtor {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_BSTransformDeltaEvent_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace ns_BSTEventSource_BSTransformDeltaEvent_dtor

// @f4 0x141635740  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor {
void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 32) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace ns_BSTObjectArena_hkbNode_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x141635860  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_short {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item { void* str; uint64_t val; ~Item() { BSFixedString_dtor(this); } };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_short

// @f4 0x141635980  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_ClipGeneratorSaveData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr a; FixedStr b; uint8_t pad1[8]; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_ClipGeneratorSaveData

// @f4 0x141635ab0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_SavedDirectAtModifierData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint64_t unk00[18];
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining BSFixedString items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_SavedDirectAtModifierData

// @f4 0x141635bd0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_SavedLayerGeneratorData {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* data;
};

struct Item {
    BSFixedString name;
    uint64_t unk08;
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining BSFixedString items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->name.~BSFixedString();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_SavedLayerGeneratorData

// @f4 0x141635e60  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_SavedManualSelectorGeneratorData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr { void* s; ~FixedStr() { BSFixedString_dtor(this); } };
struct Item { FixedStr a; FixedStr b; uint8_t pad1[8]; };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_SavedManualSelectorGeneratorData

// @f4 0x141635f90  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_SavedPoseMatchingGenData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint64_t unk00[4];
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining BSFixedString items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_SavedPoseMatchingGenData

// @f4 0x1416360b0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_SavedStateMachineData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint64_t a;
    uint64_t b;
    uint8_t pad10[0x18];

    ~Item() {
        BSFixedString_dtor(&b);
        BSFixedString_dtor(&a);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Releases queued string pair entries and frees all active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_SavedStateMachineData

// @f4 0x1416361e0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_SavedSyncClipGenData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    void* str;
    uint8_t data[0x98];
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining 160-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_SavedSyncClipGenData

// @f4 0x141636300  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_SavedTweenerModifierData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    void* str;
    uint8_t data[0x68];
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining 112-byte items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_SavedTweenerModifierData

// @f4 0x141636420  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSTTuple_BSFixedString {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct FixedStr {
    void* data;
    ~FixedStr() {
        BSFixedString_dtor(this);
    }
};

struct Item {
    FixedStr str1;
    FixedStr str2;
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining dual-string items and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSTTuple_BSFixedString

// @f4 0x141636550  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSFixedString_bool {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item { void* str; uint64_t val; ~Item() { BSFixedString_dtor(this); } };
struct Page { Item items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; Item* headPtr; Item* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~Item(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_BSFixedString_bool

// @f4 0x141636670  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_dtor {
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct hkReferencedObject {
    virtual void v0() {}
    virtual void v1() {}
    virtual void getClassType() {}
    virtual void ReleaseThis() = 0;
    union {
        long m_memSizeAndRefCount;
        struct {
            uint16_t lowRef;
            uint16_t highRef;
        };
    };
    void DecRef() {
        if (highRef == 0) return;
        long oldVal;
        long newVal;
        do {
            oldVal = m_memSizeAndRefCount;
            newVal = (oldVal & ~0xffffL) | ((oldVal - 1) & 0xffffL);
        } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, newVal, oldVal) != oldVal);
        if ((uint16_t)newVal == 0) {
            ReleaseThis();
        }
    }
};

struct SmartPtr {
    hkReferencedObject* ptr;
    ~SmartPtr() {
        if (ptr) ptr->DecRef();
    }
};
struct Page { SmartPtr items[32]; Page* next; };
struct ChunkQueue {
    uint64_t unk00; Page* head; Page** tailNext; Page* tail;
    Page* freeList; SmartPtr* headPtr; SmartPtr* curItem; uint32_t count;
    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) { headPtr = NULL; curItem = NULL; tailNext = &head; tail = NULL; }
        else { curItem = next->items; }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur); head = next;
    }
    ~ChunkQueue();
};

// Releases remaining smart pointers and frees active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) { curItem->~SmartPtr(); Page* cur = head; ++curItem; if (curItem >= &cur->items[32]) PopFrontPage(cur, cur->next); --count; }
    while (head != NULL) { PopFrontPage(head, head->next); }
    tail = NULL; headPtr = NULL; curItem = NULL; tailNext = &head;
    while (freeList != NULL) { Page* next = freeList->next; BSTObjectArenaScrapAlloc_Deallocate(this, freeList); freeList = next; }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_LoadedBehavior_BSTObjectArenaScrapAlloc_32_dtor

// @f4 0x141636920  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_SavedIntervalTransitionInfo {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    uint64_t a;
    uint64_t b;
    uint64_t pad10;

    ~Item() {
        BSFixedString_dtor(&b);
        BSFixedString_dtor(&a);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys queued string pairs and releases all active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_SavedIntervalTransitionInfo

// @f4 0x141636a50  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_SavedLayerData {
extern "C" void BSFixedString_dtor(void* str);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);
extern "C" void BSTObjectArenaScrapAllocBase_dtor(void* q);

struct Item {
    void* str;
    uint64_t val;
    ~Item() {
        BSFixedString_dtor(this);
    }
};

struct Page {
    Item items[32];
    Page* next;
};

struct ChunkQueue {
    uint64_t unk00;
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;

    void PopFrontPage(Page* cur, Page* next) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        head = next;
    }

    ~ChunkQueue();
};

// Destroys remaining items and releases active and free-list pages.
// src: reasoned name
ChunkQueue::~ChunkQueue() {
    while (count != 0) {
        curItem->~Item();
        Page* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    while (freeList != NULL) {
        Page* next = freeList->next;
        BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
        freeList = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(this);
}
}   // namespace ns_BSTObjectArena_dtor_SavedLayerData

// @f4 0x141636b70  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator {
// src: reasoned name unknown; kept as the placeholder.
// Clears a scrap-heap table: releases every used entry, frees the block and resets the counts.

class ScrapHeap
{
public:
    void ScrapHeap_Deallocate(void* p);
};

struct Entry
{
    uint16_t unk00;
    uint16_t unk02;
    uint32_t unk04;
    void* data;
};

void BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_short(Entry* entry, uint16_t* key);

struct Table
{
    uint32_t unk00;
    uint32_t count;
    uint32_t unk08;
    uint32_t unk0c;
    void* unk10;
    ScrapHeap* heap;
    Entry* entries;

    void BSTScatterTableBase_dtor_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator();
};

void Table::BSTScatterTableBase_dtor_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator()
{
    Entry* entry = entries;
    if (entry)
    {
        uint32_t remaining = count;
        while (remaining--)
        {
            if (entry->data)
            {
                BSTScatterTableKernel_NoOpFunctor_BSTScatterTableTraits_short(entry, &entry->unk02);
                entry->data = 0;
            }
            ++entry;
        }
        heap->ScrapHeap_Deallocate(entries);
        count = 0;
        unk08 = 0;
        entries = 0;
    }
    else
    {
        count = 0;
        unk08 = 0;
    }
    unk0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_short_BSTScatterTableDefaultKVStorage_BSTScatterTableScrapAllocator

// @f4 0x141636c10  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_short_BSTScatterTableScrapAllocator {
struct BSFixedString {
    ~BSFixedString();
    const char* data;
};

struct Entry {
    BSFixedString key;
    uint64_t field_08;
    void* field_10;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* heap;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_short_BSTScatterTableScrapAllocator(Entry* entry, uint64_t* value);
void ScrapHeap_Deallocate(void* heap, void* memory);

// Destroys every live entry, frees the entry block and resets the container.
void BSTScatterTableBase_dtor_BSFixedString_short_BSTScatterTableScrapAllocator(Container* container) {
    Entry* entry = container->entries;
    if (entry) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->field_10) {
                    BSTScatterTableKernel_NoOpFunctor_BSFixedString_short_BSTScatterTableScrapAllocator(entry, &entry->field_08);
                    entry->field_10 = 0;
                    entry->key.~BSFixedString();
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(container->heap, container->entries);
        container->count = 0;
        container->field_08 = 0;
        container->entries = 0;
    } else {
        container->count = 0;
        container->field_08 = 0;
    }
    container->field_0c = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_short_BSTScatterTableScrapAllocator

// @f4 0x141636cb0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_BSFixedString_float_BSTScatterTableScrapAllocator {
struct ScatterValue
{
    void* object;
};

struct ScatterEntry
{
    BSFixedString key;
    ScatterValue value;
    ScatterEntry* next;
};

struct MemoryHeap
{
    void ScrapHeap_Deallocate(void* memory);
};

void BSTScatterTableKernel_NoOpFunctor_BSFixedString_float_BSTScatterTableScrapAllocator(ScatterEntry* entry, ScatterValue* value);
void BSFixedString_dtor(BSFixedString* string);

struct ScatterTable
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    ScatterEntry* sentinel;
    MemoryHeap* heap;
    ScatterEntry* entries;

    void BSTScatterTableBase_dtor_BSFixedString_float_BSTScatterTableScrapAllocator();
};

// Clears the table: destroys every used entry, frees the entry block and resets the counts.
void ScatterTable::BSTScatterTableBase_dtor_BSFixedString_float_BSTScatterTableScrapAllocator()
{
    ScatterEntry* entry = entries;
    if (entry)
    {
        uint32_t remaining = capacity;
        while (remaining)
        {
            --remaining;
            if (entry->next)
            {
                BSTScatterTableKernel_NoOpFunctor_BSFixedString_float_BSTScatterTableScrapAllocator(entry, &entry->value);
                entry->next = 0;
                BSFixedString_dtor(&entry->key);
            }
            ++entry;
        }
        heap->ScrapHeap_Deallocate(entries);
        capacity = 0;
        free = 0;
        entries = 0;
    }
    else
    {
        capacity = 0;
        free = 0;
    }
    lastFree = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_BSFixedString_float_BSTScatterTableScrapAllocator

// @f4 0x141636d50  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_ClipGeneratorSaveData {
struct ValueHandle;

// One chained hash-map slot.  src: reasoned name
struct MapEntry
{
    uint64_t key;                   // 0x00
    uint64_t value;                 // 0x08
    uint64_t unk10;                 // 0x10
    MapEntry* next;       // 0x18
};

// src: reasoned name
struct HashMap
{
    uint32_t unk00;                 // 0x00
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;                 // 0x10
    uint32_t unk14;                 // 0x14
    void* allocator;                // 0x18
    MapEntry* buckets;    // 0x20
};

void BSFixedString_dtor(ValueHandle* value);
void ScrapHeap_Deallocate(void* allocator, void* memory);
void BSFixedString_dtor(MapEntry* entry);
void BSTScatterTableKernel_NoOpFunctor_ClipGeneratorSaveData(MapEntry* entry, uint64_t* value);

void BSTScatterTableBase_dtor_ClipGeneratorSaveData(HashMap* map)
{
    MapEntry* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    BSTScatterTableKernel_NoOpFunctor_ClipGeneratorSaveData(entry, &entry->value);
                    entry->next = 0;
                    BSFixedString_dtor((ValueHandle*)&entry->value);
                    BSFixedString_dtor(entry);
                }
                ++entry;
            } while (remaining != 0);
        }
        ScrapHeap_Deallocate(map->allocator, map->buckets);
        map->count = 0;
        map->unk08 = 0;
        map->buckets = 0;
        map->unk0c = 0;
    } else {
        map->count = 0;
        map->unk08 = 0;
        map->unk0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_ClipGeneratorSaveData
