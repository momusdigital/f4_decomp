// Functions of shared/facegen/BSFaceGenManager in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <stdint.h>
#include <atomic>
#include <string.h>
#include "MemoryManager.h"
#include "NiRefObject.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include "shared/Bucket.h"
#include "shared/DispatchSink.h"
#include "shared/Dispatcher.h"
#include "shared/Form.h"
#include "shared/FormEntry.h"
#include "shared/FormTypeCollector.h"
#include "shared/Group.h"
#include "shared/HandleEntry.h"
#include "shared/HandleRefObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnerStandIn.h"
#include "shared/PolymorphicObject.h"
#include "shared/QueuedFile.h"
#include "shared/TraversalChildren.h"
#include "shared/TraversalNode.h"
#include "Setting.h"
#include "TESForm.h"
#include "shared/BGSChangeFlags.h"
#include "NiAVObject.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "shared/TargetHandle.h"
#include "shared/NiColorA.h"
#include "fields/TESNPC.h"
#include "types/BSFaceGenPendingHeadData.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "types/BSFaceGenNiNode.h"
#include "NiPointer.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"

// @f4 0x1406784e0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenManager_lambda_3917b636_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenManager_lambda_3917b636_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_NiNode(&BSTSingletonSDMBase_pinstanceS_BSModelDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenManager_lambda_3917b636_operator_call

// @f4 0x140678530  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenManager_lambda_4b841932_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BSModelDB;

void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(DispatchSink* sink, Record* record);

bool BSFaceGenManager_lambda_4b841932_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenManager_lambda_4b841932_operator_call

// @f4 0x140678780  shared/facegen/BSFaceGenManager.cpp:288
namespace ns_BSFaceGenManager_dtor {
struct BSFaceGenManager;
struct FaceGenData;

struct BSFaceGenManager
{
    uint8_t pad0[0x80];
    void* m80; // +0x80
    uint8_t pad88[0x3078];
    void* PendingCustomizationQueue_pLLQueue; // +0x3100
    uint8_t pad3108[0x78];
    unsigned char m3180; // +0x3180
    uint8_t pad3181[0x37];
    unsigned char m31b8; // +0x31b8
    uint8_t pad31b9[0x37];
    unsigned char m31f0; // +0x31f0
    uint8_t pad31f1[0x3f];
    void* pCustomizationBuffer; // +0x3230
    int OwnCustomizationData_uiRefCount; // +0x3238
    uint8_t pad323c[0x23c];
    FaceGenData* spCachedFaceGenData_pPtr; // +0x3478
    void* CachedNPCsA_pBuffer; // +0x3480
    uint8_t pad3488[0x8];
    int CachedNPCsA_iSize; // +0x3490
    uint8_t pad3494[0x1c];
    unsigned char m34b0; // +0x34b0
};

struct FaceGenData
{
    int uiRefCount; // +0x0
};


extern int MemoryManager_Instance_uiinitFence;
extern unsigned char BSTMessageQueue_BSFaceGenManager_PendingCustomizationData_vftable[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
void* BSFaceGenManager_PendingCustomizationData_dtor(void*);
void* BSTObjectArena_dtor_BSFaceGenManager(void*);
void* BSFaceGenUtils_FaceGenData_dtor(void*);
void* BSFaceGenModelMap_dtor(void*);
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* BSFaceGenManager_dtor(BSFaceGenManager* apThis)
{
    void* value5 = apThis->pCustomizationBuffer;
    if (apThis->pCustomizationBuffer != 0)
    {
        void* value3 = apThis->pCustomizationBuffer;
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            void* value = apThis->pCustomizationBuffer;
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            value3 = value;
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value3, 1);
        value5 = value3;
    }
    _InterlockedDecrement((long*)&apThis->OwnCustomizationData_uiRefCount);
    BSFaceGenModelMap_dtor(&apThis->m34b0);
    if (apThis->CachedNPCsA_pBuffer != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apThis->CachedNPCsA_pBuffer);
        apThis->CachedNPCsA_iSize = 0;
    }
    BSTArrayBase_dtor(&apThis->CachedNPCsA_iSize);
    BSTArrayHeapAllocator_dtor(&apThis->CachedNPCsA_pBuffer);
    void* value14 = apThis->spCachedFaceGenData_pPtr;
    if (apThis->spCachedFaceGenData_pPtr != 0)
    {
        void* value10 = apThis->spCachedFaceGenData_pPtr;
        if (_InterlockedDecrement((long*)&apThis->spCachedFaceGenData_pPtr->uiRefCount) == 0)
        {
            BSFaceGenUtils_FaceGenData_dtor(value10);
            if (MemoryManager_Instance_uiinitFence != 2)
            {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, value10, 0);
        }
        value14 = value10;
    }
    BSFaceGenUtils_FaceGenData_dtor(&apThis->OwnCustomizationData_uiRefCount);
    BSFaceGenManager_PendingCustomizationData_dtor(&apThis->m31f0);
    BSFaceGenManager_PendingCustomizationData_dtor(&apThis->m31b8);
    BSTObjectArena_dtor_BSFaceGenManager(&apThis->m3180);
    apThis->PendingCustomizationQueue_pLLQueue = 0;
    apThis->m80 = BSTMessageQueue_BSFaceGenManager_PendingCustomizationData_vftable;
    BSTSingletonSDMBase_pinstanceS_BSFaceGenManager = 0;
    return BSTMessageQueue_BSFaceGenManager_PendingCustomizationData_vftable;
}
}   // namespace ns_BSFaceGenManager_dtor

// @f4 0x140678a70  shared/facegen/BSFaceGenManager.cpp:339
namespace ns_BSFaceGenManager_ClearModelCache {
struct CellPool;
struct CellSlots;
void BSResource_EntryBucketQueue_Process_lambda_6a6bb7de(CellSlots* slots, CellPool** pool);

struct CellPoolBlock {
    uint8_t unk00[0x11600];
    CellSlots* slots;
};

struct CellManager {
    uint8_t unk00[0x100];
    CellPoolBlock block;
};

extern CellManager* BSTSingletonSDMBase_pinstanceS_TRI;

struct BSFaceGenModelMap {
    void BSFaceGenModelMap_RemoveAllUnusedModels();
};

struct BSFaceGenManager {
    void BSFaceGenManager_ClearModelCache();

    uint8_t unk00[0x34b0];
    BSFaceGenModelMap queue;
};

// Resets the queue and fills 32 slots from the global pool.
void BSFaceGenManager::BSFaceGenManager_ClearModelCache() {
    queue.BSFaceGenModelMap_RemoveAllUnusedModels();
    CellPoolBlock* block = &BSTSingletonSDMBase_pinstanceS_TRI->block;
    CellPool* pool = reinterpret_cast<CellPool*>(block);
    CellSlots* slots = reinterpret_cast<CellSlots*>(&block->slots);
    for (int32_t i = 0; i < 0x20; ++i) {
        BSResource_EntryBucketQueue_Process_lambda_6a6bb7de(slots, &pool);
    }
}
}   // namespace ns_BSFaceGenManager_ClearModelCache

// @f4 0x140678ae0  shared/facegen/BSFaceGenManager.cpp:347
namespace ns_BSFaceGenManager_UnloadAllCachedFaceGenData {
extern void BSFaceGenDB_FlushReleases(bool flag);
void BSFaceGenManager_UnloadAllCachedFaceGenData()
{
    BSFaceGenDB_FlushReleases(true);
}
}   // namespace ns_BSFaceGenManager_UnloadAllCachedFaceGenData

// @f4 0x140678af0  shared/facegen/BSFaceGenManager.cpp:353
namespace ns_BSFaceGenManager_UnloadAllCachedModelMeshData {
class BSFaceGenManager;
extern "C" void BSFaceGenModelMap_UnloadAllMeshData(void* arg1);
extern "C" void BSFaceGenDB_FlushReleases(uint8_t arg1);

extern "C" void BSFaceGenManager_UnloadAllCachedModelMeshData(BSFaceGenManager* self)
{
    BSFaceGenModelMap_UnloadAllMeshData((uint8_t*)self + 0x34b0);
    BSFaceGenDB_FlushReleases(1);
}
}   // namespace ns_BSFaceGenManager_UnloadAllCachedModelMeshData

// @f4 0x140678b20  shared/facegen/BSFaceGenManager.cpp:944
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_BSFaceGenManager_PreLoadPresetsTextures {
#define BSTARRAY_SPECIAL_MEMBERS

class TESNPC;
struct BSTSmartPointerIntrusiveRefCount;
template<class T, class Policy> class BSTSmartPointer {
public:
    const BSTSmartPointer &operator=(const BSTSmartPointer &);
    T *ptr;
};
namespace BSFaceGenUtils { class FaceGenData; }
typedef BSTSmartPointer<BSFaceGenUtils::FaceGenData,BSTSmartPointerIntrusiveRefCount> FaceDataPtr;
template<class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct iterator {
        T *current;
        iterator(T *entry) : current(entry) {}
        T &operator*() const { return *current; }
        iterator &operator++() { ++current; return *this; }
        bool operator!=(const iterator &rhs) const { return current != rhs.current; }
    };
    iterator begin() const {
        T *p = static_cast<T *>(this->data);
        unsigned n = size;
        return !n ? 0 : p;
    }
    iterator end() const {
        T *p = static_cast<T *>(this->data);
        unsigned n = size;
        return !n ? 0 : p + n;
    }
    BSTArray() { size = 0; }
    ~BSTArray() { Clear(); }
    void Clear() {
        if (this->data) {
            this->Deallocate();
            size = 0;
        }
    }
    void Push(const T &value) {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        unsigned index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != static_cast<unsigned>(-1)) {
            T *slot = static_cast<T *>(this->data) + index;
            if (slot) new (slot) T(value);
        }
    }
};
typedef BSTArray<TESNPC *,BSTArrayHeapAllocator> NPCArray;
namespace BGSCharacterTint {
class Entry { public: virtual ~Entry(); };
namespace Template {class Groups;}
class Entries : public BSTArray<Entry *,BSTArrayHeapAllocator> {
public:
    __forceinline ~Entries() {
        for (Entry *entry : *this) delete entry;
        Clear();
    }
    void MakeContiguous(const Template::Groups *);
};
}
class TESNPC {
public:
    char actorBaseData[0x300];
    BGSCharacterTint::Entries *pTintingData;
    const BGSCharacterTint::Template::Groups *GetTintingTemplate() const;
};
class Actor {
public:
    TESNPC *GetNPC() const;
};
class PlayerCharacter : public Actor {
public:
    char playerState[0xd00];
    BGSCharacterTint::Entries *pTintingData;
};
class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        TESNPC *pNPC;
        void *spGeom;
        BSFaceGenPendingHeadData *spPendingHeadData;
        void (*pOnFinish)(void *);
        void *pOnFinishData;
        bool bUpdateBodyTint, bInitialize, bBlocking;
        FaceDataPtr spFaceGenData;
    };
    char pendingQueues[0x31b8];
    PendingCustomizationData CurrentPendingCustomization, NextPendingCustomization;
    BSSpinLock PendingCustomizationTextureUpdateLock;
    void *pCustomizationBuffer;
    char OwnCustomizationData[0x238];
    TESNPC *pCachedNPC;
    FaceDataPtr spCachedFaceGenData;
    NPCArray CachedNPCsA;
    unsigned uiCurrentPresetPreloading, uiPresetPreloadingPivot;
    enum PendingTextureState { Loading = 3 } ePendingState;

    void PreLoadPresetsTextures(const FaceDataPtr &, TESNPC *, const NPCArray *, unsigned) throw(); // Q14: nonthrowing preload
};
extern bool BSTArray_AppendTo_TESNPC(const NPCArray *, NPCArray &);
extern bool BSFaceGenUtils_PollFaceCustomizationLoads(const BSFaceGenUtils::FaceGenData &);
extern void BGSCharacterTint_Entries_CopyFrom(BGSCharacterTint::Entries *, const BGSCharacterTint::Entries *);
extern bool BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(TESNPC &, const BGSCharacterTint::Entries &, BSFaceGenUtils::FaceGenData &, void *, unsigned, bool);
extern PlayerCharacter *pPlayer_2;
extern __declspec(thread) unsigned etMemContextS;

struct MemoryContext {
    unsigned previous;
    explicit MemoryContext(unsigned context) : previous(etMemContextS) {
        etMemContextS = context;
    }
    ~MemoryContext() { etMemContextS = previous; }
};
// src: PC_PDB_2019 0x140678b20
void BSFaceGenManager::PreLoadPresetsTextures(const FaceDataPtr &aspFaceGenData, TESNPC *apNPC,
    const NPCArray *pCharacterPresetsA, unsigned uiPivotIndex) throw() {
    MemoryContext context(78);
    if (CurrentPendingCustomization.spPendingHeadData)
        CurrentPendingCustomization.spPendingHeadData->bCustomizationPending = false;
    if (CurrentPendingCustomization.pOnFinish)
        CurrentPendingCustomization.pOnFinish(CurrentPendingCustomization.pOnFinishData);
    pCachedNPC = apNPC;
    spCachedFaceGenData = aspFaceGenData;
    if (pCharacterPresetsA)
        BSTArray_AppendTo_TESNPC(pCharacterPresetsA, CachedNPCsA);
    else
        CachedNPCsA.Push(apNPC);
    uiPresetPreloadingPivot = uiPivotIndex < CachedNPCsA.size ? uiPivotIndex : 0;
    if (!BSFaceGenUtils_PollFaceCustomizationLoads(*spCachedFaceGenData.ptr)) ePendingState = Loading;
    if (ePendingState != Loading) {
        TESNPC *preset = static_cast<TESNPC **>(CachedNPCsA.data)[uiPresetPreloadingPivot];
        BGSCharacterTint::Entries tintingArray;
        const BGSCharacterTint::Entries *tints = preset == pPlayer_2->GetNPC() ?
            pPlayer_2->pTintingData : preset->pTintingData;
        if (tints) BGSCharacterTint_Entries_CopyFrom(&tintingArray, tints);
        tintingArray.MakeContiguous(preset->GetTintingTemplate());
        BSFaceGenUtils_StartFaceCustomizationGenerationForNPC(*preset, tintingArray, *spCachedFaceGenData.ptr, pCustomizationBuffer, 0, true);
        uiCurrentPresetPreloading = uiPresetPreloadingPivot;
        ePendingState = Loading;
    } else {
        uiCurrentPresetPreloading = static_cast<unsigned>(-2);
    }
}
}   // namespace ns_BSFaceGenManager_PreLoadPresetsTextures
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140678db0  shared/facegen/BSFaceGenManager.cpp:996
namespace ns_BSFaceGenManager_UnloadPresetsTextures {
// addr: 0x140678db0
// src: reasoned; PC_PDB_2019 0x140678db0 (BSFaceGenManager::UnloadPresetsTextures)

extern "C" int MemoryManager_Instance_uiinitFence;
extern "C" unsigned char MemoryManager_Instance_cbuffer[];
extern "C" void MemoryManager_UpdateInitState(void* mgr, int* state);
extern "C" void MemoryManager_Deallocate(void* mgr, void* p, bool a);

struct FaceGenData {
    long refCount;
};

extern "C" void BSFaceGenUtils_FaceGenData_dtor(FaceGenData* self);

struct FaceGenDataPtr {
    FaceGenData* ptr;
};

class TESNPC;
struct BSFaceGenManager {
    char pad[0x3470];
    TESNPC* pCachedNPC;
    FaceGenDataPtr spCachedFaceGenData;
    void* CachedNPCsA_pBuffer;
    unsigned int CachedNPCsA_iAllocSize;
    unsigned int pad348c;
    unsigned int CachedNPCsA_iSize;
    unsigned int pad3494;
    unsigned int uiCurrentPresetPreloading;
    void UnloadPresetsTextures();
};

void BSFaceGenManager::UnloadPresetsTextures() {
    if (CachedNPCsA_pBuffer) {
        CachedNPCsA_iSize = 0;
    }
    uiCurrentPresetPreloading = 0xFFFFFFFF;
    pCachedNPC = 0;

    FaceGenDataPtr* holder = &spCachedFaceGenData;
    FaceGenData* p = holder->ptr;
    if (p) {
        holder->ptr = 0;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            BSFaceGenUtils_FaceGenData_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, p, false);
        }
    }
}
}   // namespace ns_BSFaceGenManager_UnloadPresetsTextures

// @f4 0x140678fa0  shared/facegen/BSFaceGenManager.cpp:471
namespace ns_BSFaceGenManager_ApplyHairMorph {
struct Obj;
struct Handler;

Handler* BSFaceGenUtils_GetFaceGenMorphDataHair(Obj* obj);
void BSFaceGenManager_RefreshMeshFromBaseMorphExtraData(void* self, Obj* obj);
void BSFaceGenMorphDataHair_ApplyMorph(Handler* h, Obj* obj, float t);

struct BSFaceGenManager
{
    void BSFaceGenManager_ApplyHairMorph(Obj* obj, float t);
};

void BSFaceGenManager::BSFaceGenManager_ApplyHairMorph(Obj* apGeom, float afModifierValue)
{
    if (apGeom && afModifierValue >= 0.0f)
    {
        Handler* h = BSFaceGenUtils_GetFaceGenMorphDataHair(apGeom);
        if (h)
        {
            BSFaceGenManager_RefreshMeshFromBaseMorphExtraData(this, apGeom);
            BSFaceGenMorphDataHair_ApplyMorph(h, apGeom, afModifierValue);
        }
    }
}
}   // namespace ns_BSFaceGenManager_ApplyHairMorph

// @f4 0x140679010  shared/facegen/BSFaceGenManager.cpp:419
namespace ns_BSFaceGenManager_ApplyCharGenMorphToHead {
class BSFaceGenManager;
class BSFaceGenNiNode;
extern "C" bool TESNPC_QUsingAlternateHeadPartList(void* self);
extern "C" void* TESNPC_GetAlternateHeadPartList(void* self);
extern "C" uint32_t TESNPC_GetAlternateHeadPartListSize(void* self);
extern "C" void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* a, void* b, void* c, void* d, float e);
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

struct TESNPC {
    uint8_t unk00[0x2d0];
    void** pHeadPartsA;
    uint8_t unk2d8[0x10];
    uint8_t uiNumHeadParts;
};

extern "C" void BSFaceGenManager_ApplyCharGenMorphToHead(BSFaceGenManager* a, BSFaceGenNiNode* apHeadNode, TESNPC* apNPC, void* arsMorphName, float afModifierValue)
{
    void** rbx = apNPC->pHeadPartsA;
    uint64_t rdi = apNPC->uiNumHeadParts;
    void* rbp = arsMorphName;
    void* r14 = apHeadNode;
    if (TESNPC_QUsingAlternateHeadPartList(apNPC)) {
        rbx = static_cast<void**>(TESNPC_GetAlternateHeadPartList(apNPC));
        rdi = TESNPC_GetAlternateHeadPartListSize(apNPC);
    }
    if ((uint32_t)rdi != 0) {
        do {
            void* r8 = *rbx;
            if (r8 != nullptr) {
                BSFaceGenManager_ApplyCharGenMorphToHeadPart(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager, r14, r8, rbp, afModifierValue);
            }
            ++rbx;
            --rdi;
        } while (rdi != 0);
    }
}
}   // namespace ns_BSFaceGenManager_ApplyCharGenMorphToHead

// @f4 0x1406790d0  shared/facegen/BSFaceGenManager.cpp:426
namespace ns_BSFaceGenManager_ApplyCharGenMorphToHead_BSScrapArray {
class BSFaceGenNiNode;
class TESNPC;

struct ItemArray : BSTArrayHeapAllocator, BSTArrayBase
{
    TESForm** begin()
    {
        TESForm** first = 0;
        if (size)
            first = static_cast<TESForm**>(data);
        return first;
    }

    TESForm** end()
    {
        TESForm** last = 0;
        if (size)
            last = static_cast<TESForm**>(data) + size;
        return last;
    }
};

struct ItemList
{
    const void* const* vtable;
    ItemArray items;
};

struct ItemManager
{
    void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* target, TESForm* item, void* context, float value);
};

extern ItemManager* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;

struct BSFaceGenManager
{
    void BSFaceGenManager_ApplyCharGenMorphToHead_BSScrapArray(ItemList* list, BSFaceGenNiNode* target, const TESNPC* unused, void* context, float value);
};

void BSFaceGenManager::BSFaceGenManager_ApplyCharGenMorphToHead_BSScrapArray(ItemList* arHeadPartA, BSFaceGenNiNode* apHeadNode, const TESNPC* apNPC, void* arsMorphName, float afModifierValue)
{
    for (TESForm* item : arHeadPartA->items)
    {
        if (item)
            BSTSingletonSDMBase_pinstanceS_BSFaceGenManager->BSFaceGenManager_ApplyCharGenMorphToHeadPart(apHeadNode, item, arsMorphName, afModifierValue);
    }
}
}   // namespace ns_BSFaceGenManager_ApplyCharGenMorphToHead_BSScrapArray

// @f4 0x140679160  shared/facegen/BSFaceGenManager.cpp:433
namespace ns_BSFaceGenManager_ApplyCharGenMorphToHeadPart {
class BSFaceGenManager;
struct RefObject {
    void** vtbl;
    long refCount;
};

static inline void AddRef(RefObject* object)
{
    if (object)
        _InterlockedIncrement(&object->refCount);
}

static inline void ReleaseRef(RefObject* object)
{
    if (object) {
        long remaining = _InterlockedDecrement(&object->refCount);
        if (remaining == 0)
            ((void (*)(RefObject*))object->vtbl[1])(object);
    }
}

struct Provider {
    void** vtbl;
};

typedef RefObject* (*GetRefFn)(void* self);

struct RefSource {
    void** vtbl;
};

struct Nested {
    uint8_t unk00[8];
    uint64_t lock130;
};

struct BGSHeadPart {
    uint8_t unk00[0x30];
    RefSource refSource;
    uint64_t cModel;
    uint8_t unk40[0xe8];
    Nested nested128;
    uint8_t unk138[0x38];
    uint64_t cFormEditorID;
};

struct BSFaceGenNiNode {
    void** vtbl;
};

typedef Provider* (*GetProviderFn)(BSFaceGenNiNode* self, void* arg);

struct Locals {
    RefObject* local;
    RefObject* ref2;
};

int BSFixedString_QLength(void* state);
void BSFaceGenManager_GetFaceGenModel(void* controller, RefObject* ref, int mode,
                   RefObject** out, bool flag1, bool flag2, bool flag3, void* extra);
void BSFaceGenModel_ApplyMorphToExistingMesh(RefObject* effect, void* argument, Nested* nested,
                   RefObject** ref, float value, bool flag);

void BSFaceGenManager_ApplyCharGenMorphToHeadPart(BSFaceGenManager* controller, BSFaceGenNiNode* apHeadNode, BGSHeadPart* apHeadPart,
                   void* arsMorphName, float afModifierValue)
{
    if (apHeadPart == 0)
        return;

    if (!BSFixedString_QLength(&apHeadPart->cModel))
        return;

    if (apHeadNode == 0)
        return;

    Provider* provider = ((GetProviderFn)apHeadNode->vtbl[0x2e])(apHeadNode, &apHeadPart->cFormEditorID);
    if (provider == 0)
        return;

    Locals pmodelFG;
    pmodelFG.ref2 = ((GetRefFn)provider->vtbl[0x0a])(provider);
    AddRef(pmodelFG.ref2);

    pmodelFG.local = 0;
    RefObject* ref1 = ((GetRefFn)apHeadPart->refSource.vtbl[0x07])(&apHeadPart->refSource);
    BSFaceGenManager_GetFaceGenModel(controller, ref1, 0, &pmodelFG.local, true, false, false, 0);

    if (pmodelFG.local != 0) {
        Nested* nested = &apHeadPart->nested128;
        if (nested == 0)
            goto cleanup;
        if (BSFixedString_QLength(&nested->lock130))
            BSFaceGenModel_ApplyMorphToExistingMesh(pmodelFG.local, arsMorphName, nested, &pmodelFG.ref2, afModifierValue, true);
    }

cleanup:
    ReleaseRef(pmodelFG.local);
    ReleaseRef(pmodelFG.ref2);
}
}   // namespace ns_BSFaceGenManager_ApplyCharGenMorphToHeadPart

// @f4 0x1406792a0  shared/facegen/BSFaceGenManager.cpp:488
namespace ns_BSFaceGenManager_GetCameraPosition {
extern NiPoint3 NiPoint3_ZERO;

// The part's member at +0xa0.  src: reasoned name
struct NiCamera {
    char unknown000[0xa0];
    NiPoint3 member;
};

// An object with an optional part at +0x34a8.  src: reasoned name
struct BSFaceGenManager {
    char unknown000[0x34a8];
    NiCamera* part;

    NiPoint3* BSFaceGenManager_GetCameraPosition() const;
};

// The part's member, or the default when there is no part.
NiPoint3* BSFaceGenManager::BSFaceGenManager_GetCameraPosition() const
{
    return part ? &part->member : &NiPoint3_ZERO;
}
}   // namespace ns_BSFaceGenManager_GetCameraPosition

// @f4 0x140679b20  shared/facegen/BSFaceGenManager.cpp:579
namespace ns_BSFaceGenManager_CheckNPCUsesPreCalcFace {
class TESFile {
public:
    bool GetMaster() const;
    unsigned char GetCompileIndex();
    char padToFilename[0x70];
    char cFilename[260];
};

class TESForm {
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);
    char padToFormID[0x14 - sizeof(void*)];
    unsigned int formID;
    char padToKeywords[0x160 - 0x18];
};

class BGSKeywordForm {
public:
    virtual ~BGSKeywordForm();
    virtual bool HasKeyword(const BGSKeyword*, const TBO_InstanceData*) const;
};

class TESNPC : public TESForm, public BGSKeywordForm {
public:
    char padToFaceNPC[0x270 - 0x168];
    TESNPC* pFaceNPC;
};

class BGSSaveLoadGame {
public:
    bool GetChange(TESForm*, BGSChangeFlags);
};
class BSGameDataSystemUtility {
public:
    static bool IsDLCMasterOrCCFile(const char*);
};

extern TESNPC* PlayerSpouseFemale_pForm;
extern TESNPC* PlayerSpouseMale_pForm;
extern BGSKeyword* PlayerChildKeyword_pForm;
extern BGSSaveLoadGame* pSaveLoadGame;

class BSFaceGenManager {
public:
    static bool CheckNPCUsesPreCalcFace(TESNPC* apNPC);
};

// src: PC_PDB_2019 0x140679b20
bool BSFaceGenManager::CheckNPCUsesPreCalcFace(TESNPC* apNPC)
{
    const BGSChangeFlags appearanceChange = { 0x800 };
    while (apNPC && apNPC->pFaceNPC)
        apNPC = apNPC->pFaceNPC;

    bool usePreCalc = apNPC && apNPC->formID != 7 && apNPC != PlayerSpouseFemale_pForm &&
        apNPC != PlayerSpouseMale_pForm && !apNPC->HasKeyword(PlayerChildKeyword_pForm, 0) &&
        !pSaveLoadGame->GetChange(apNPC, appearanceChange);

    TESFile* file = apNPC ? apNPC->GetFile(-1) : 0;
    if (usePreCalc && file)
        usePreCalc = file->GetMaster() && (!file->GetCompileIndex() ||
            BSGameDataSystemUtility::IsDLCMasterOrCCFile(file->cFilename));
    return usePreCalc;
}
}   // namespace ns_BSFaceGenManager_CheckNPCUsesPreCalcFace

// @f4 0x14067a350  shared/facegen/BSFaceGenManager.cpp:799
namespace ns_BSFaceGenManager_PendingCustomizationData_ctor {
struct InterlockedWord4At0 {
    volatile long value;
};
struct InterlockedWord4At30 {
    uint8_t precedingFields[48];
    volatile long value;
};
struct InterlockedWord4At8 {
    uint8_t precedingFields[8];
    volatile long value;
};

uint64_t BSFaceGenManager_PendingCustomizationData_ctor(uint64_t self, uint64_t arRhs)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arRhs);
    *reinterpret_cast<uint64_t*>(self) = value1;
    const uint64_t value61 = *reinterpret_cast<const uint64_t*>(arRhs + 0x8);
    *reinterpret_cast<uint64_t*>(self + 0x8) = value61;
    const uint64_t value141 = *reinterpret_cast<const uint64_t*>(arRhs + 0x8);
    if (!(value141 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At8*>(value141)->value);
    }
    *reinterpret_cast<uint64_t*>(self + 0x8) = value141;
    const uint64_t value311 = *reinterpret_cast<const uint64_t*>(arRhs + 0x10);
    *reinterpret_cast<uint64_t*>(self + 0x10) = value311;
    const uint64_t value391 = *reinterpret_cast<const uint64_t*>(arRhs + 0x10);
    if (!(value391 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At30*>(value391)->value);
    }
    *reinterpret_cast<uint64_t*>(self + 0x10) = value391;
    const uint64_t value561 = *reinterpret_cast<const uint64_t*>(arRhs + 0x18);
    *reinterpret_cast<uint64_t*>(self + 0x18) = value561;
    const uint64_t value641 = *reinterpret_cast<const uint64_t*>(arRhs + 0x20);
    *reinterpret_cast<uint64_t*>(self + 0x20) = value641;
    const uint8_t value721 = *reinterpret_cast<const uint8_t*>(arRhs + 0x28);
    *reinterpret_cast<uint8_t*>(self + 0x28) = static_cast<uint8_t>(static_cast<uint32_t>(value721));
    const uint8_t value791 = *reinterpret_cast<const uint8_t*>(arRhs + 0x29);
    *reinterpret_cast<uint8_t*>(self + 0x29) = static_cast<uint8_t>(static_cast<uint32_t>(value791));
    const uint8_t value861 = *reinterpret_cast<const uint8_t*>(arRhs + 0x2a);
    *reinterpret_cast<uint8_t*>(self + 0x2a) = static_cast<uint8_t>(static_cast<uint32_t>(value861));
    const uint64_t value931 = *reinterpret_cast<const uint64_t*>(arRhs + 0x30);
    *reinterpret_cast<uint64_t*>(self + 0x30) = value931;
    const uint64_t value1011 = *reinterpret_cast<const uint64_t*>(arRhs + 0x30);
    if (!(value1011 == 0)) {
        _InterlockedIncrement(&reinterpret_cast<InterlockedWord4At0*>(value1011)->value);
    }
    return self;
}
}   // namespace ns_BSFaceGenManager_PendingCustomizationData_ctor

// @f4 0x14067a3d0  shared/facegen/BSFaceGenManager.cpp:802
namespace ns_BSFaceGenManager_PendingCustomizationData_dtor {
// src: PC_PDB_2019 0x14067a3d0
extern "C" void BSFaceGenUtils_FaceGenData_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* buffer, void* fence);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool free);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern void* MemoryManager_Instance_cbuffer;
struct FaceGenData { volatile long refcount; };
struct IOTask {
    uint8_t pad[0x28];
    volatile long refcount;   // +0x30
    virtual void Destroy(uint32_t forced) {}
};
struct ObjB { void* vtable; volatile long refcount; };
struct PendingCustomizationData { uint8_t pad[8]; ObjB* b; IOTask* a; uint8_t pad2[0x18]; FaceGenData* face; };
void BSFaceGenManager_PendingCustomizationData_dtor(PendingCustomizationData* self)
{
    FaceGenData* f = self->face;
    if (f) {
        uint32_t left = (uint32_t)_InterlockedDecrement(&f->refcount);
        if (left == 0) {
            BSFaceGenUtils_FaceGenData_dtor(f);
            if (MemoryManager_Instance_uiinitFence != 2) MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, f, false);
        }
    }
    IOTask* a = self->a;
    if (a) {
        uint32_t left = (uint32_t)_InterlockedDecrement(&a->refcount);
        if (left == 0) a->Destroy(1);
    }
    ObjB* b = self->b;
    if (b) {
        uint32_t left = (uint32_t)_InterlockedDecrement(&b->refcount);
        if (left == 0) {
            void** vt = *(void***)b;
            ((void(__cdecl*)(ObjB*))vt[1])(b);
        }
    }
}
}   // namespace ns_BSFaceGenManager_PendingCustomizationData_dtor

// @f4 0x14067a470  shared/facegen/BSFaceGenManager.cpp:806
namespace ns_BSFaceGenManager_PendingCustomizationData_operator_assign {
struct NiRefObject {
    virtual ~NiRefObject() {}
    virtual void DeleteThis() {}
    uint32_t m_uiRefCount; // +8
};

struct IOTask {
    virtual ~IOTask() {}
    uint8_t pad[0x28];
    uint32_t iRefCount; // +0x30
};

struct CopyPart {
    uint8_t data[8];
};

struct CopyRecord {
    uint64_t key;     // +0
    NiRefObject* refA;   // +8
    IOTask* refB;   // +0x10
    uint64_t value18; // +0x18
    uint64_t value20; // +0x20
    uint8_t flag28;
    uint8_t flag29;
    uint8_t flag2a;
    uint8_t pad2b[5];
    CopyPart part;    // +0x30
};

extern void BSTSmartPointer_operator_assign_BSFaceGenManager(CopyPart* dst, const CopyPart* src);

CopyRecord* BSFaceGenManager_PendingCustomizationData_operator_assign(CopyRecord* self, const CopyRecord* arRhs)
{
    self->key = arRhs->key;
    NiRefObject* oldA = self->refA;
    NiRefObject* newA = arRhs->refA;
    if (oldA != newA) {
        if (newA) _InterlockedIncrement((long*)&newA->m_uiRefCount);
        self->refA = newA;
        if (oldA) {
            uint32_t remaining = _InterlockedDecrement((long*)&oldA->m_uiRefCount);
            if (remaining == 0) oldA->DeleteThis();
        }
    }
    IOTask* oldB = self->refB;
    IOTask* newB = arRhs->refB;
    if (oldB != newB) {
        if (newB) _InterlockedIncrement((long*)&newB->iRefCount);
        self->refB = newB;
        if (oldB) {
            uint32_t remaining = _InterlockedDecrement((long*)&oldB->iRefCount);
            if (remaining == 0) delete oldB;
        }
    }
    self->value18 = arRhs->value18;
    self->value20 = arRhs->value20;
    self->flag28 = arRhs->flag28;
    self->flag29 = arRhs->flag29;
    self->flag2a = arRhs->flag2a;
    BSTSmartPointer_operator_assign_BSFaceGenManager(&self->part, &arRhs->part);
    return self;
}
}   // namespace ns_BSFaceGenManager_PendingCustomizationData_operator_assign

// @f4 0x14067a530  shared/facegen/BSFaceGenManager.cpp:852
namespace ns_BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData {
class BSFaceGenManager;
class BSFaceGenPendingHeadData;
class NiAVObject;
class TESNPC;
// Forwards a pending-entry record to BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData_2: three register-held
// references pass through, while six trailing values are laid down as stack
// arguments (flag, value, three zeroed fields and an entry reference).
void BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData_2(void* manager, void* key, void* ref, bool flag,
                   unsigned char inFlag, void* inValue, void* unusedA,
                   void* unusedB, void* unusedC, void* inTracker);

void BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData(BSFaceGenManager* manager, TESNPC* apNPC, NiAVObject* ap3D, bool abUpdateBodyTint,
                   bool abInitialize, BSFaceGenPendingHeadData* apPendingHeadData, void* aspFaceGenData)
{
    BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData_2(manager, apNPC, ap3D, abUpdateBodyTint, abInitialize, apPendingHeadData, 0, 0, 0, aspFaceGenData);
}
}   // namespace ns_BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData

// @f4 0x14067a580  shared/facegen/BSFaceGenManager.cpp:862
namespace ns_BSFaceGenManager_QueueCustomizationTexturesForNPC {
void BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData_2(unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned char, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64, unsigned __int64);

void BSFaceGenManager_QueueCustomizationTexturesForNPC(unsigned __int64 auiArg0, unsigned __int64 apNPC, unsigned __int64 ap3D, unsigned __int64 abUpdateBodyTint, bool abInitialize, unsigned __int64 aspFaceGenData)
{
	BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData_2(auiArg0, apNPC, ap3D, abUpdateBodyTint, (unsigned char)((unsigned char)abInitialize), 0, 0, 0, 0, aspFaceGenData);
}
}   // namespace ns_BSFaceGenManager_QueueCustomizationTexturesForNPC

// @f4 0x14067a5d0  shared/facegen/BSFaceGenManager.cpp:857
namespace ns_BSFaceGenManager_QueueCustomizationTexturesForNPC_2 {
class BSFaceGenManager;
class NiAVObject;
class TESNPC;
void* BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData_2(void* target, void* arg1, void* arg2, void* arg3, bool flag, void* extra, void* arg5, void* arg6,
                    void* arg7, void* arg8);

// Forwards every argument, with a null sixth argument inserted.
void* BSFaceGenManager_QueueCustomizationTexturesForNPC_2(BSFaceGenManager* target, TESNPC* apNPC, NiAVObject* ap3D, void* abUpdateBodyTint, bool abInitialize, void* apOnQueued, void* apOnFinish, void* apData,
                    void* aspFaceGenData)
{
    return BSFaceGenManager_QueueCustomizationTexturesForNPC_BSFaceGenPendingHeadData_2(target, apNPC, ap3D, abUpdateBodyTint, abInitialize, 0, apOnQueued, apOnFinish, apData, aspFaceGenData);
}
}   // namespace ns_BSFaceGenManager_QueueCustomizationTexturesForNPC_2

// @f4 0x14067a7e0  shared/facegen/BSFaceGenManager.cpp:1033
namespace ns_BSFaceGenManager_HasNextPendingCustomization {
class TESNPC;
namespace BSFaceGenUtils { class FaceGenData; }
template <class T> class NiPointer {
public:
    T* ptr;
};
struct BSTSmartPointerIntrusiveRefCount;
template <class T, class Policy> class BSTSmartPointer { T* ptr; };

namespace BSTLocklessQueue {
struct Cursor { __declspec(align(128)) volatile uint32_t position; };

template <class T, unsigned Capacity, unsigned Policy> class PtrMultiProdCons {
    T* slots[Capacity];
    Cursor readClaim, readCommit, writeCommit, writeClaim;
public:
    unsigned Count() const {
        const uint32_t committed = writeCommit.position;
        const uint32_t claimed = readClaim.position;
        const int read = claimed % Capacity;
        const int write = committed % Capacity;
        return write >= read ? write - read : Capacity + write - read;
    }
};
template <class Queue, class T, unsigned Capacity, unsigned Policy> class ObjQueueBase {
    T objects[Capacity];
public:
    Queue pending, available;
};
}

template <class T, unsigned Capacity> class BSTCommonStaticMessageQueue {
    typedef BSTLocklessQueue::PtrMultiProdCons<T, 2 * Capacity, 0> Ring;
    typedef BSTLocklessQueue::ObjQueueBase<Ring, T, Capacity, 0> Pool;
    Pool storage;
public:
    virtual ~BSTCommonStaticMessageQueue();
    Pool* pool;
};

template <class T, class Allocator, unsigned Capacity> class BSTObjectArena {
    struct Page { T records[Capacity]; Page* next; };
    Page* head;
    Page** tailLink;
    Page* current;
    Page* freePages;
    T* write;
    T* read;
public:
    unsigned count;
};

class BSFaceGenManager {
    struct PendingCustomizationData {
        TESNPC* npc;
        NiPointer<NiAVObject> object;
        NiPointer<BSFaceGenPendingHeadData> head;
        void (*completion)(void*);
        void* context;
        bool updateDiffuse, updateNormal, fromMainThread;
        BSTSmartPointer<BSFaceGenUtils::FaceGenData, BSTSmartPointerIntrusiveRefCount> data;
    };
    bool disableCustomFaceGeneration;
    unsigned numActorsAllowedToMorph;
    long pendingLock;
    BSTCommonStaticMessageQueue<PendingCustomizationData, 128> queue;
    BSTObjectArena<PendingCustomizationData, BSTObjectArenaHeapAlloc, 128> overflow;
    PendingCustomizationData current, next;
    bool HasNextPendingCustomization();
};

// src: PC_PDB_2019 0x14067a7e0
bool BSFaceGenManager::HasNextPendingCustomization() {
    return (next.npc && next.object.ptr) || queue.pool->pending.Count() || overflow.count;
}
}   // namespace ns_BSFaceGenManager_HasNextPendingCustomization

// @f4 0x14067aaf0  shared/facegen/BSFaceGenManager.cpp:909
namespace ns_BSFaceGenManager_OnFinishUpdateCustomization {
// src: PC_PDB_2019 0x14067aaf0


class NiColorA {
public:
    NiColorA(float afR, float afG, float afB, float afA) : r(afR), g(afG), b(afB), a(afA) {}
    float r;
    float g;
    float b;
    float a;
};

class BGSCharacterTint {
public:
    class Entry;
};

class TESNPC {
public:
    void CalculateBodyTintColor(NiColorA& arColor, BGSCharacterTint::Entry* apEntry, bool abA, bool abB);
};

namespace BSFaceGenUtils {
void UpdateFaceCustomizationTexturesOnScene(NiAVObject* apRoot, TESNPC* apNPC, bool abA, bool abB);
void UpdateBodyTintColorsOnScene(NiAVObject* apRoot, const NiColorA& arColor);
}

// Marks the geometry of a scene for a later update.
struct UpdateVisitor {
    bool bChanged;
};

void BSVisit_TraverseScenegraphGeometries_lambda_32f222b5(NiAVObject* apRoot, UpdateVisitor& arVisitor);

struct FaceGenOwner {
    uint8_t unk00[0x83];
    bool bPending;
};

class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        TESNPC* pNPC;
        NiAVObject* p3D;
        FaceGenOwner* pOwner;
        void (*pfnCallback)(void*);
        void* pCallbackData;
        bool bUpdateBodyTint;
        bool bUpdateFaceA;
    };

private:
    void OnFinishUpdateCustomization(const PendingCustomizationData& arData);
};

// Finishes a face customization: applies the textures, runs the callback and refreshes the body tint when asked.
void BSFaceGenManager::OnFinishUpdateCustomization(const PendingCustomizationData& arData)
{
    BSFaceGenUtils::UpdateFaceCustomizationTexturesOnScene(arData.p3D, arData.pNPC, arData.bUpdateFaceA, false);
    if (arData.pOwner)
        arData.pOwner->bPending = false;
    if (arData.pfnCallback)
        arData.pfnCallback(arData.pCallbackData);
    if (arData.bUpdateBodyTint) {
        NiAVObject* p3D = arData.p3D;
        NiColorA kColor(0.0f, 0.0f, 0.0f, 0.0f);
        arData.pNPC->CalculateBodyTintColor(kColor, 0, true, false);
        BSFaceGenUtils::UpdateBodyTintColorsOnScene(p3D, kColor);
        UpdateVisitor kVisitor = UpdateVisitor();
        BSVisit_TraverseScenegraphGeometries_lambda_32f222b5(p3D, kVisitor);
    }
}
}   // namespace ns_BSFaceGenManager_OnFinishUpdateCustomization

// @f4 0x14067aba0  shared/facegen/BSFaceGenManager.cpp:1007
namespace ns_BSFaceGenManager_GetNextPreloadingIndex {
struct BSFaceGenManager {
    char pad[0x3490];
    uint32_t CachedNPCsA_iSize;
    int pad2;
    int uiCurrentPresetPreloading;
    uint32_t uiPresetPreloadingPivot;

    uint32_t BSFaceGenManager_GetNextPreloadingIndex(uint32_t index);
};

uint32_t BSFaceGenManager::BSFaceGenManager_GetNextPreloadingIndex(uint32_t aCurrent)
{
    if (uiCurrentPresetPreloading == -2)
        return uiPresetPreloadingPivot;
    if (uiPresetPreloadingPivot != 0 && aCurrent > uiPresetPreloadingPivot && aCurrent != 0)
        return aCurrent - 1;
    uiPresetPreloadingPivot = 0;
    if (aCurrent < CachedNPCsA_iSize - 1)
        return aCurrent + 1;
    return 0xffffffff;
}
}   // namespace ns_BSFaceGenManager_GetNextPreloadingIndex

// @f4 0x14067abf0  shared/facegen/BSFaceGenManager.cpp:1236
namespace ns_BSFaceGenPendingHeadData_ctor {
// addr: 0x14067abf0
// src: public symbol name, PC_PDB_2019 0x14067abf0
// BSFaceGenPendingHeadData::BSFaceGenPendingHeadData(apNPC, ahActor, abChargen, abPrepareForShaders, abUpdateBodyTint, aePriority, apParent)

enum LocalIO_TASK_PRIORITY {
    IO_TASK_PRIORITY_DEFAULT = 0
};

class TESNPC;

extern void* BSFaceGenPendingHeadData_vftable[];             // BSFaceGenPendingHeadData vftable

// QueuedFile::QueuedFile(IO_TASK_PRIORITY, QueuedFile*, bool)
void QueuedFile_ctor(void* apThis, LocalIO_TASK_PRIORITY aePriority, void* apParent, bool abFlag);

class LocalQueuedFile {
public:
    LocalQueuedFile(LocalIO_TASK_PRIORITY aePriority, LocalQueuedFile* apParent, bool abFlag)
    {
        QueuedFile_ctor(this, aePriority, apParent, abFlag);
    }

    void* vftable;
    uint8_t pad08[0x58];
};

// Base construction followed by the vftable install for the derived class.
class QueuedFileVtbl : public LocalQueuedFile {
public:
    QueuedFileVtbl(LocalIO_TASK_PRIORITY aePriority, LocalQueuedFile* apParent)
        : LocalQueuedFile(aePriority, apParent, true)
    {
        vftable = BSFaceGenPendingHeadData_vftable;
    }
};

class BSPointerHandle {
public:
    uint32_t iBits;
    BSPointerHandle(const BSPointerHandle& other) : iBits(other.iBits) {}
};

class RHandleType {
public:
    void* pEntry;
    RHandleType() : pEntry(0) {}
};


class LocalBSFaceGenPendingHeadData : public QueuedFileVtbl {
public:
    LocalBSFaceGenPendingHeadData(TESNPC* apNPC, BSPointerHandle ahActor, bool abChargen, bool abPrepareForShaders, bool abUpdateBodyTint, LocalIO_TASK_PRIORITY aePriority, LocalQueuedFile* apParent);

    TESNPC* pNPC;
    BSPointerHandle hActor;
    RHandleType rhHeadData;
    NiPointer<BSFaceGenNiNode> spFaceNode;
    bool bChargen;
    bool bPrepareForShaders;
    bool bCreated;
    bool bCustomizationPending;
    bool bFlag84;
    bool bUpdateBodyTint;
};

LocalBSFaceGenPendingHeadData::LocalBSFaceGenPendingHeadData(TESNPC* apNPC, BSPointerHandle ahActor, bool abChargen, bool abPrepareForShaders, bool abUpdateBodyTint, LocalIO_TASK_PRIORITY aePriority, LocalQueuedFile* apParent)
    : QueuedFileVtbl(aePriority, apParent),
      pNPC(apNPC),
      hActor(ahActor)
{
    bChargen = abChargen;
    bPrepareForShaders = abPrepareForShaders;
    bCreated = false;
    bCustomizationPending = false;
    bFlag84 = false;
    bUpdateBodyTint = abUpdateBodyTint;
}
}   // namespace ns_BSFaceGenPendingHeadData_ctor

// @f4 0x14067aca0  shared/facegen/BSFaceGenManager.cpp:1473
namespace ns_BSFaceGenPendingHeadData_GetDescription {
// The reference header every form carries at +0x20: the deleting virtual and
// the reference count.  src: reasoned name (shared release code)
struct NiRefObject {
    virtual void Unknown00();
    virtual void DeleteThis();
    long m_uiRefCount;  // +0x08

    inline void Release()
    {
        if ((_InterlockedDecrement(&m_uiRefCount) & 0x3FF) == 0)
            DeleteThis();
    }
};

// A form as the handle resolver returns it.  src: reasoned name
struct FormRef {
    char pad00[0x20];
    NiRefObject header;  // +0x20
};

// The form component that holds a form's display name.  src: reasoned name
struct TESFullName {
    virtual void Unknown00();
    virtual void GetFormComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void Unknown05();
    virtual void Unknown06();
    virtual void GetFullNameLength();
    virtual const char* GetName();  // slot 8
};

// An NPC form: its full-name component sits at +0x120.  src: reasoned name
struct TESNPC {
    char pad00[0x120];
    TESFullName fullName;  // +0x120
};

// The queued head data base: the NPC it belongs to and the form handle it was
// created from.  src: RTTI (BSFaceGenPendingHeadData)
struct BSFaceGenPendingHeadData {
    char pad00[0x60];
    TESNPC* npc;      // +0x60
    uint32_t formID;  // +0x68
};

// Holds the form resolved from a handle and releases it when done.  src: reasoned name
struct FormRefHolder {
    FormRef* form;

    void Release()
    {
        if (form)
            form->header.Release();
    }
};

extern "C" bool BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(uint32_t* handle, FormRef** out);
extern "C" void BSsprintf_char_uint64(char* buffer, size_t size, const char* format, ...);

// Writes a description of the queued head into the caller's buffer.
// src: reasoned name
bool BSFaceGenPendingHeadData_Describe(BSFaceGenPendingHeadData* self, char* apDescription, uint32_t auiBufferSize)
{
    FormRefHolder holder;
    holder.form = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(&self->formID, &holder.form);

    if (self->npc)
        BSsprintf_char_uint64(apDescription, auiBufferSize, "Queued head for NPC %s", self->npc->fullName.GetName());
    else
        BSsprintf_char_uint64(apDescription, auiBufferSize, "Invalid QueuedHead");

    holder.Release();

    return true;
}
}   // namespace ns_BSFaceGenPendingHeadData_GetDescription

// @f4 0x14067ad50  shared/facegen/BSFaceGenManager.cpp:1464
namespace ns_BSFaceGenPendingHeadData_Attach_BSFaceGenManager {
struct NiRefObject
{
    virtual void Reserved();
    virtual void ReleaseObject();

    volatile long references;

    void Release()
    {
        if (!(_InterlockedDecrement(&references) & 0x3ff))
        {
            ReleaseObject();
        }
    }
};

struct TESObjectREFR
{
    uint64_t objectState[4];
    NiRefObject reference;
};

struct TargetReference
{
    TESObjectREFR* object;

    void Release()
    {
        if (object)
        {
            object->reference.Release();
        }
    }
};


struct BSFaceGenPendingHeadData
{
    uint64_t actionState[13];
    TargetHandle target;

    void BSFaceGenPendingHeadData_Attach_BSFaceGenManager();
};

void BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(TargetHandle* handle, TESObjectREFR** result);
void BSFaceGenPendingHeadData_Attach_TESObjectREFR(BSFaceGenPendingHeadData* action, TESObjectREFR* target);

void BSFaceGenPendingHeadData::BSFaceGenPendingHeadData_Attach_BSFaceGenManager()
{
    TargetReference spref = {0};
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive(&target, &spref.object);
    TargetReference object = spref;
    BSFaceGenPendingHeadData_Attach_TESObjectREFR(this, object.object);
    object.Release();
}
}   // namespace ns_BSFaceGenPendingHeadData_Attach_BSFaceGenManager

// @f4 0x14067b390  shared/facegen/BSFaceGenManager.cpp:1348
void BSFaceGenPendingHeadData_UpdateLoadState();

void BSFaceGenPendingHeadData_TryCompleteTask(void)
{
    BSFaceGenPendingHeadData_UpdateLoadState();
    return;
}

// @f4 0x14067b4a0  shared/facegen/BSFaceGenManager.cpp:1269
extern "C" {
    extern void* pIOManager_2;
    extern void IOManager_AddTask(void* rcx, void* rdx);
}

struct BSFaceGenPendingHeadData_DoOnChildrenFinished_Object
{
    uint8_t unk00[0x34];
    uint32_t unk34;
};

extern "C" void BSFaceGenPendingHeadData_DoOnChildrenFinished(BSFaceGenPendingHeadData_DoOnChildrenFinished_Object* self)
{
    if (self->unk34 == 0)
    {
        void* arg_rcx = pIOManager_2;
        void* arg_rdx = self;
        IOManager_AddTask(arg_rcx, arg_rdx);
    }
}

// @f4 0x14067b4c0  shared/facegen/BSFaceGenManager.cpp:1275
namespace ns_BSFaceGenPendingHeadData_DoOnTaskFinished {
class BSFaceGenPendingHeadData;

// The face generation manager; it queues pending head data.
class BSFaceGenManager {
public:
    void IOManager_AddPostProcessTask(BSFaceGenPendingHeadData* data);  // queues the head data
};

extern BSFaceGenManager* pIOManager_2;  // the face generation manager

// src: RTTI .?AVBSFaceGenPendingHeadData@@; slot 12 of its vtable (inherited unchanged by derived tasks such as
// ReplaceHeadTask) hands the head data to the face generation manager. Its real name is not known yet.
class BSFaceGenPendingHeadData {
public:
    virtual void DoOnTaskFinished();  // vtable slot 12
};

// Queues this head data with the face generation manager.
void BSFaceGenPendingHeadData::DoOnTaskFinished()
{
    pIOManager_2->IOManager_AddPostProcessTask(this);
}
}   // namespace ns_BSFaceGenPendingHeadData_DoOnTaskFinished

// @f4 0x14067b4e0  game/ai/AIProcess.h:1380
void* BSFaceGenManager_lambda_8a583364_ctor(void** self, void* value) { *self = value; return self; }

// @f4 0x14067b4f0  game/ai/AIProcess.h:1380
namespace ns_BSFaceGenManager_lambda_8a583364_operator_call {
struct Target;
void BSTArray_EquippedItem_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSFaceGenManager_lambda_8a583364_operator_call(Target** slot)
{
    BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_8a583364_operator_call

// @f4 0x14067b520  game/ai/AIProcess.h:1395
namespace ns_BSFaceGenManager_lambda_5c82d53b_operator_call {
struct Target;
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int BSFaceGenManager_lambda_5c82d53b_operator_call(Target** slot)
{
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(*slot);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_5c82d53b_operator_call

// @f4 0x14067b540  shared/facegen/BSFaceGenManager.cpp:139
namespace ns_UpdateBodyTintHelper {
// src: PDB 1.10.155
struct TESNPC;
// src: PDB 1.10.155


// Geometry visitor that does nothing; it carries no state.
struct TintVisitor
{
    unsigned char ucUnused;
};

void TESNPC_CalculateBodyTintColor(TESNPC* apNPC, NiColorA* apColor, NiColorA* apInColor, bool abCanUseCache, bool abUnk);
void BSFaceGenUtils_UpdateBodyTintColorsOnScene(NiAVObject* apRoot, NiColorA* apColor);
void BSVisit_TraverseScenegraphGeometries_lambda_32f222b5(NiAVObject* apRoot, TintVisitor* apVisitor);

// src: PC_PDB_2019 0x14067b540
void UpdateBodyTintHelper(TESNPC* apNPC, NiAVObject* apRoot)
{
    NiColorA kbodyTint;
    kbodyTint.r = 0.0f;
    kbodyTint.g = 0.0f;
    kbodyTint.b = 0.0f;
    kbodyTint.a = 0.0f;
    TESNPC_CalculateBodyTintColor(apNPC, &kbodyTint, 0, true, false);
    BSFaceGenUtils_UpdateBodyTintColorsOnScene(apRoot, &kbodyTint);
    TintVisitor visitor = {};
    BSVisit_TraverseScenegraphGeometries_lambda_32f222b5(apRoot, &visitor);
}
}   // namespace ns_UpdateBodyTintHelper

// @f4 0x14067b5a0  shared/facegen/BSFaceGenManager.cpp:145
namespace ns_BSFaceGenManager_lambda_32f222b5_operator_call {
struct RuntimeType;
extern const RuntimeType BSLightingShaderProperty_ms_RTTI;

struct BSLightingShaderMaterialBase
{
    virtual void Destroy();
    virtual void Release();
    virtual void Load();
    virtual void Save();
    virtual void Update();
    virtual uint32_t GetKind();
};

struct RenderProperty
{
    virtual void Destroy();
    virtual void Release();
    virtual const RuntimeType* GetRuntimeType() const;

    uint8_t propertyData[0x50];
    BSLightingShaderMaterialBase* material;
};

struct RenderObject
{
    uint8_t objectData[0x138];
    RenderProperty* property;
};

void BSShaderUtil_ClearRenderPasses(RenderObject* object);

struct RenderVisitor
{
    int32_t BSFaceGenManager_lambda_32f222b5_operator_call(RenderObject* object);
};

int32_t RenderVisitor::BSFaceGenManager_lambda_32f222b5_operator_call(RenderObject* apGeom)
{
    if (apGeom)
    {
        RenderProperty* property = apGeom->property;
        if (property && property->GetRuntimeType() == &BSLightingShaderProperty_ms_RTTI)
        {
            BSLightingShaderMaterialBase* material = property->material;
            if (material && (material->GetKind() == 5 || material->GetKind() == 4))
                BSShaderUtil_ClearRenderPasses(apGeom);
        }
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_32f222b5_operator_call

// @f4 0x14067b7b0  shared/facegen/BSFaceGenManager.cpp:871
namespace ns_PrepareTintingArrayForNPC {
template <class T> class BSTArray;

// A character's tint layers.  src: RTTI
class BGSCharacterTint {
public:
    struct Entry;
};

typedef BSTArray<BGSCharacterTint::Entry*> TintArray;

void CopyCharacterTints(TintArray* destination, TintArray* source);

class Actor;
class TESNPC;

struct PlayerTints {
    uint8_t unk00[0xd00];
    TintArray* tints;
};

extern PlayerTints* pPlayer_2;

struct ActorTints {
    uint8_t unk00[0x300];
    TintArray* tints;
};

ActorTints* Actor_GetNPC(PlayerTints* player);
TESNPC* TESNPC_GetTintingTemplate(ActorTints* actor);
void BGSCharacterTint_Entries_MakeContiguous(TintArray* tints, TESNPC* npc);

// Copies the actor's tint layers (the player's own list for the player) and then its base form's.
void PrepareTintingArrayForNPC(TintArray* arOutTintingArray, ActorTints* apNPC) {
    TintArray* source = apNPC == Actor_GetNPC(pPlayer_2) ? pPlayer_2->tints : apNPC->tints;
    if (source) {
        CopyCharacterTints(arOutTintingArray, source);
    }
    BGSCharacterTint_Entries_MakeContiguous(arOutTintingArray, TESNPC_GetTintingTemplate(apNPC));
}
}   // namespace ns_PrepareTintingArrayForNPC

// @f4 0x14067b830  shared/facegen/BSFaceGenManager.cpp:1059
namespace ns_BSFaceGenManager_lambda_dbaf74d6_operator_call {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct SimpleLock {
    void Lock()
    {
        uint32_t spins = 0;
        while (_InterlockedCompareExchange(&value, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
    }

    void Unlock()
    {
        _mm_mfence();
        _InterlockedExchange(&value, 0);
    }

    volatile long value;
};

struct Guard {
    SimpleLock* pLock;
    Guard(SimpleLock& lock) { lock.Lock(); pLock = &lock; }
    ~Guard() { if (pLock) pLock->Unlock(); }
};

struct Source {
    virtual void Method0();
    virtual void Push();
    virtual void TryPush();
    virtual bool Pop();
};

class BSFaceGenManager {
public:
    struct PendingCustomizationData {
        const PendingCustomizationData& operator=(const PendingCustomizationData& other) throw();
        ~PendingCustomizationData() throw();

        char data[0x38];
    };
};

template <class T, int N>
struct LocalQueue {
    struct Page {
        char items[N * sizeof(T)];
        Page* next;
    };

    Page* head;
    Page** tailLink;
    Page* tail;
    Page* freePages;
    T* tailItem;
    T* headItem;
    uint32_t size;
};

struct Manager {
    char pad0000[8];
    SimpleLock lock;
    char pad000C[0x80 - 0xC];
    Source source;
    char pad0088[0x3180 - 0x88];
    LocalQueue<BSFaceGenManager::PendingCustomizationData, 128> queue;
};

struct Lambda {
    Manager* manager;
};

// src: PC_PDB_2019 0x14067b830
bool BSFaceGenManager_lambda_dbaf74d6_operator_call(Lambda* self, BSFaceGenManager::PendingCustomizationData& arData)
{
    bool result = self->manager->source.Pop();
    if (!result) {
        Guard guard(self->manager->lock);
        if (self->manager->queue.size != 0) {
            arData = *self->manager->queue.headItem;
            typedef BSFaceGenManager::PendingCustomizationData Item;
            typedef LocalQueue<Item, 128> Queue;
            Queue& queue = self->manager->queue;
            queue.headItem->~Item();
            ++queue.headItem;
            Item* pageEnd = reinterpret_cast<Item*>(queue.head->items) + 128;
            if (queue.headItem >= pageEnd) {
                Queue::Page* next = queue.head->next;
                if (queue.head == queue.tail) {
                    queue.tailItem = 0;
                    queue.headItem = 0;
                    queue.tailLink = &queue.head;
                    queue.tail = 0;
                } else {
                    queue.headItem = reinterpret_cast<Item*>(next);
                }
                queue.head->next = queue.freePages;
                Queue::Page* old = queue.head;
                queue.head = next;
                queue.freePages = old;
            }
            --queue.size;
            result = true;
        }
    }
    return result;
}
}   // namespace ns_BSFaceGenManager_lambda_dbaf74d6_operator_call

// @f4 0x14067b970  shared/facegen/BSFaceGenManager.cpp:1288
namespace ns_CreateHeadHelper {
struct TESRace {
    uint8_t unk000[0x1A0];
    uint32_t Data_iFlags;
};

struct TESNPC {
    uint8_t unk000[0x1B8];
    TESRace* pFormRace;
};

struct BSFaceGenNiNode {
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct RefPtr {
    BSFaceGenNiNode* object;
};

static inline void ReleaseRef(BSFaceGenNiNode* object)
{
    long count0 = _InterlockedDecrement(&object->m_uiRefCount);
    if (count0 == 0)
        object->DeleteThis();
}

extern bool BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;

TESNPC* TESNPC_GetRootFaceNPC(TESNPC* object);
uint64_t TESNPC_GetAlternateHeadPartListSize(uint64_t);
bool BSFaceGenManager_CheckNPCUsesPreCalcFace(TESNPC* object);
bool BSFaceGenUtils_BuildHeadNodeForNPC(TESNPC* object, RefPtr* slot, void* arg);
void NiObjectGarbage_Add(BSFaceGenNiNode** object);
void BSFaceGenUtils_CreateHeadForNPC(TESNPC* object, RefPtr* slot, uint8_t flag1, uint8_t flag2, void* arg);

void CreateHeadHelper(TESNPC* apNPC, RefPtr* arspFaceNode, void* arOutHandle, uint8_t abChargen, uint8_t abPrepareForShaders, void* apPendingHeadData)
{
    TESRace* settings = apNPC->pFormRace;
    uint32_t flags = settings->Data_iFlags;
    if (((uint8_t)(flags >> 1) & 1) == 0)
        return;

    bool enabled = BSFaceGenManager_bUseFaceGenPreprocessedHeads_uValue_str;
    TESNPC* object = TESNPC_GetRootFaceNPC(apNPC);
    int32_t state = reinterpret_cast<int32_t (*)(TESNPC*)>(&TESNPC_GetAlternateHeadPartListSize)(object);

    if (enabled)
    {
        if (BSFaceGenManager_CheckNPCUsesPreCalcFace(object) && state == 0)
        {
            if (BSFaceGenUtils_BuildHeadNodeForNPC(object, arspFaceNode, arOutHandle))
                return;
        }
        if (BSFaceGenManager_CheckNPCUsesPreCalcFace(object) && state == 0)
        {
            BSFaceGenNiNode* temp = arspFaceNode->object;
            if (temp != 0)
                _InterlockedIncrement(&temp->m_uiRefCount);
            NiObjectGarbage_Add(&temp);
            if (temp != 0)
                ReleaseRef(temp);
            BSFaceGenNiNode* next = arspFaceNode->object;
            if (next != 0)
            {
                arspFaceNode->object = 0;
                ReleaseRef(next);
            }
            return;
        }
    }
    BSFaceGenUtils_CreateHeadForNPC(object, arspFaceNode, abChargen, abPrepareForShaders, apPendingHeadData);
}
}   // namespace ns_CreateHeadHelper

// @f4 0x14067baa0  shared/facegen/BSFaceGenManager.cpp:1414
namespace ns_BSFaceGenManager_lambda_b137e7bb_operator_call {
extern unsigned char nodeName[];
extern uint32_t S2_BSFaceGenManager;
extern unsigned char BSClothExtraData_ExtraDataStr[];

void BSFixedString_ctor_char(void*, const char*);
void* NiObjectNET_GetExtraData(void*, void*);
void BSClothExtraData_TeleportToMatchBoneTransform(void*, void*);
void atexit_atonexit(void (*)());
void atexit_lambda_b137e7bb_operator_nodeName();

int BSFaceGenManager_lambda_b137e7bb_operator_call(void*, void* apObj)
{
    void* result = NiObjectNET_GetExtraData(apObj, BSClothExtraData_ExtraDataStr);
    if (result != 0) {
        if ((S2_BSFaceGenManager & 1) == 0) {
            S2_BSFaceGenManager |= 1;
            BSFixedString_ctor_char(nodeName, "head_skin");
            atexit_atonexit(atexit_lambda_b137e7bb_operator_nodeName);
        }
        BSClothExtraData_TeleportToMatchBoneTransform(result, nodeName);
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_b137e7bb_operator_call

// @f4 0x14067bb10  shared/facegen/BSFaceGenManager.cpp:1422
namespace ns_BSFaceGenManager_lambda_b137e7bb_helper_func_cdecl {
// The lazily built head-skin bone name and its initialisation guard.  src: reasoned name
extern "C" char nodeName[];
extern "C" uint32_t S2_BSFaceGenManager;

// The exit handler registered for that name.  src: reasoned name
extern "C" void atexit_lambda_b137e7bb_operator_nodeName_address();

// The name of the source table holding the data.  src: reasoned name
extern "C" char BSClothExtraData_ExtraDataStr[];

// Ownership-checked string; its character constructor stores a reference.  src: reasoned name
class BSFixedString {
public:
    BSFixedString(const char* value) throw();
};

extern "C" int atexit_atonexit(void (*handler)());
extern "C" void* NiObjectNET_GetExtraData(void* self, const char* table);
extern "C" void BSClothExtraData_TeleportToMatchBoneTransform(void* self, BSFixedString* name);

// Binds the head-skin transform name to the loaded skin file.  src: reasoned name
int BSFaceGenManager_lambda_b137e7bb_helper_func_cdecl(void* apObj)
{
    void* found = NiObjectNET_GetExtraData(apObj, BSClothExtraData_ExtraDataStr);
    if (found != NULL) {
        if ((S2_BSFaceGenManager & 1) == 0) {
            S2_BSFaceGenManager |= 1;
            new (nodeName) BSFixedString("head_skin");
            atexit_atonexit(atexit_lambda_b137e7bb_operator_nodeName_address);
        }
        BSClothExtraData_TeleportToMatchBoneTransform(found, (BSFixedString*)nodeName);
    }
    return BSVisit::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_b137e7bb_helper_func_cdecl

// @f4 0x14067bba0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenManager_lambda_55eaf776_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenManager_lambda_55eaf776_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSAnimationDBData(&BSTSingletonSDMBase_pinstanceS_BShkbHkxDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenManager_lambda_55eaf776_operator_call

// @f4 0x14067bc20  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenManager_lambda_ed73199a_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenManager_lambda_ed73199a_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(&BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenManager_lambda_ed73199a_operator_call

// @f4 0x14067bca0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_BSFaceGenManager_lambda_43311f41_operator_call {
extern OwnerStandIn* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool BSFaceGenManager_lambda_43311f41_operator_call(uint32_t* key, uint64_t* aHandle) {
    if (*aHandle != 0) {
        BSResource_Streamer_RescheduleEntry_BSTSmartPointer(&BSTSingletonSDMBase_pinstanceS_TRI->field_0200, *aHandle, *key);
    }
    return false;
}
}   // namespace ns_BSFaceGenManager_lambda_43311f41_operator_call

// @f4 0x14067bd50  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenManager_lambda_57a542ab_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(DispatchSink* sink, Record* record);

bool BSFaceGenManager_lambda_57a542ab_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenManager_lambda_57a542ab_operator_call

// @f4 0x14067bda0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenManager_lambda_57a542ab_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSFaceGenManager_lambda_57a542ab_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_BSFaceGenManager_lambda_57a542ab_helper_func_cdecl

// @f4 0x14067be20  bsmain/BSQueuedResourceCollection.h:251
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* context, void* entry);

bool BSFaceGenManager_lambda_5003b07f_operator_call(void*, void* entry)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, entry);
    return true;
}

// @f4 0x14067be40  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenManager_lambda_5003b07f_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool BSFaceGenManager_lambda_5003b07f_helper_func_cdecl(void* const& aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_BSFaceGenManager_lambda_5003b07f_helper_func_cdecl

// @f4 0x14067bed0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenManager_lambda_77ea9c85_operator_call {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

extern Dispatcher* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(DispatchSink* sink, Record* record);

bool BSFaceGenManager_lambda_77ea9c85_operator_call(void* unused, Record** aHandle) {
    Record* record = *aHandle;
    Dispatcher* dispatcher = BSTSingletonSDMBase_pinstanceS_TRI;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace ns_BSFaceGenManager_lambda_77ea9c85_operator_call

// @f4 0x14067bf20  bsmain/BSQueuedResourceCollection.h:251
namespace ns_BSFaceGenManager_lambda_77ea9c85_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool BSFaceGenManager_lambda_77ea9c85_helper_func_cdecl(ManagedObject* const& aHandle)
{
    char* manager = static_cast<char*>(BSTSingletonSDMBase_pinstanceS_TRI);
    ManagedObject* item = aHandle;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace ns_BSFaceGenManager_lambda_77ea9c85_helper_func_cdecl

// @f4 0x14067bfc0  game/ai/AIProcess.h:1441
namespace ns_BSFaceGenManager_lambda_a9e2ff44_operator_call {
uint32_t BSTArray_EquippedItem_BSScrapArrayAllocator_Add(FormEntryArray* output, const FormEntry* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType(FormTypeCollector* collector, const FormEntry& arEquippedItem)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(arEquippedItem.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_EquippedItem_BSScrapArrayAllocator_Add(*collector->output, &arEquippedItem);
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_a9e2ff44_operator_call

// @f4 0x14067c000  game/ai/AIProcess.h:1453
namespace ns_BSFaceGenManager_lambda_b6b08283_operator_call {
void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(void* apArg1);

int BSFaceGenManager_lambda_b6b08283_operator_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(apArg1);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_b6b08283_operator_call

// @f4 0x14067c040  game/ai/AIProcess.h:1441
namespace ns_BSFaceGenManager_lambda_69a7574c_operator_call {
struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int BSFaceGenManager_lambda_69a7574c_operator_call(TypeMatcher* matcher, Form** arEquippedItem)
{
    if ((*arEquippedItem)->formType == *matcher->type)
        BSTArray_EquippedWeapon_BSScrapArrayAllocator_Add(**matcher->target, arEquippedItem);
    return BSContainer::Continue;
}
}   // namespace ns_BSFaceGenManager_lambda_69a7574c_operator_call

// @f4 0x14067c190  bscore/BSTArray.h:688
namespace ns_BSTArray_ForEach_ApplyCharGenMorphFunctor {
struct Target;
struct ApplyCharGenMorphFunctor {
    void* pHeadNode;
    uint64_t pNPC;
    void* sMorphName;
    float fModifierValue;
};
struct TargetArray {
    Target** data;
    uint64_t pad08;
    uint32_t size;
    Target** begin() { Target** p = 0; if (size) p = data; return p; }
    Target** end() { Target** p = 0; if (size) p = data + size; return p; }
};
struct Holder {
    uint64_t pad00;
    TargetArray targets;
};
extern void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* mgr, void* source, Target* t, void* extra, float strength);

int BSTArray_ForEach_ApplyCharGenMorphFunctor(Holder* self, ApplyCharGenMorphFunctor* functor)
{
    Target** it = self->targets.begin();
    Target** last = self->targets.end();
    for (; it != last; ++it) {
        if (*it) {
            BSFaceGenManager_ApplyCharGenMorphToHeadPart(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager, functor->pHeadNode, *it, functor->sMorphName, functor->fModifierValue);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_BSTArray_ForEach_ApplyCharGenMorphFunctor

// @f4 0x14067c210  shared/tesforms/character/TESNPC.h:507
namespace ns_TESNPC_ForEachHeadPart_ApplyCharGenMorphFunctor {
extern uint64_t BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
uint64_t TESNPC_QUsingAlternateHeadPartList(uint64_t);
uint64_t TESNPC_GetAlternateHeadPartList(uint64_t);
uint64_t TESNPC_GetAlternateHeadPartListSize(uint64_t);
void BSFaceGenManager_ApplyCharGenMorphToHeadPart(uint64_t, uint64_t, uint64_t, uint64_t, float);

void TESNPC_ForEachHeadPart_ApplyCharGenMorphFunctor(int64_t self,uint64_t *t)
{
  uint32_t alternateHeadPartListSize;
  uint64_t usingAlternateHeadPartList;
  int64_t *value3;
  uint64_t value4;

  value3 = *(int64_t * *)&((fields::TESNPC *)self)->pHeadPartsA;
  value4 = (uint64_t)((fields::TESNPC *)self)->uiNumHeadParts;
  usingAlternateHeadPartList = TESNPC_QUsingAlternateHeadPartList((uint64_t)(self));
  if ((char)usingAlternateHeadPartList != 0) {
    value3 = (int64_t *)TESNPC_GetAlternateHeadPartList((uint64_t)(self));
    alternateHeadPartListSize = (uint32_t)(TESNPC_GetAlternateHeadPartListSize((uint64_t)(self)));
    value4 = (uint64_t)alternateHeadPartListSize;
  }
  if ((int)value4 != 0) {
    do {
      if (*value3 != 0) {
        BSFaceGenManager_ApplyCharGenMorphToHeadPart((uint64_t)(BSTSingletonSDMBase_pinstanceS_BSFaceGenManager), (uint64_t)(*t), (uint64_t)(*value3), (uint64_t)(t[2]), *(float *)(t + 3));
      }
      value3 = value3 + 1;
      value4 = value4 - 1;
    } while (value4 != 0);
  }
  return;
}
}   // namespace ns_TESNPC_ForEachHeadPart_ApplyCharGenMorphFunctor

// @f4 0x14067c310  bsresource/bsresourceentryqueue.h:275
namespace ns_BSResource_EntryBucketQueue_Process_lambda_6a6bb7de {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

struct QueueNode {
    uint8_t field_00[0x18];
    QueueNode* next;
};

struct QueueSlot {
    long lock;
    QueueNode* head;
    QueueNode** tail;
};

struct SlotRing {
    QueueSlot slots[32];
    long cursor;
};

struct NodeSink {
    void* target;
};

void BSResource_EntryDBBase_ReleaseEntry_TRI(void* target, QueueNode* node, uint32_t index);

// Takes the next slot of a ring, pops one node under that slot's lock and hands it on; repeats while nodes remain.
void BSResource_EntryBucketQueue_Process_lambda_6a6bb7de(SlotRing* ring, NodeSink* aFunctor)
{
    long oldValue;
    do {
        oldValue = ring->cursor;
    } while (_InterlockedCompareExchange(&ring->cursor, (oldValue + 1) & 0x1f, oldValue) != oldValue);

    uint32_t index = oldValue;
    QueueSlot* slot = &ring->slots[index];
    QueueNode* node = 0;
    for (;;) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&slot->lock, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();
        QueueNode* first = slot->head;
        bool found;
        if (first) {
            node = first;
            slot->head = first->next;
            first->next = 0;
            found = true;
            if (!slot->head)
                slot->tail = &slot->head;
        } else {
            found = false;
        }
        _mm_mfence();
        _InterlockedExchange(&slot->lock, 0);
        if (!found)
            break;
        BSResource_EntryDBBase_ReleaseEntry_TRI(aFunctor->target, node, index);
    }
}
}   // namespace ns_BSResource_EntryBucketQueue_Process_lambda_6a6bb7de

// @f4 0x14067c4a0  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_43311f41 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry_BSTSmartPointer(void*, void*, uint32_t);
}
extern void* BSTSingletonSDMBase_pinstanceS_TRI;

struct Element {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item {
    char pad[0xc];
    uint32_t state;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_lambda_43311f41(Group* self, uint32_t* aFunctor)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element* d1 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d2 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry_BSTSmartPointer((char*)BSTSingletonSDMBase_pinstanceS_TRI + 0x200, item2, *aFunctor);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element* d3 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element* d4 = (self->flags & 0x80000000u) ? (Element*)&self->array : (Element*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_43311f41

// @f4 0x14067c5c0  bsmain/BSQueuedResourceCollection.h:192
namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_77ea9c85 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* BSTSingletonSDMBase_pinstanceS_TRI;
void BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles_lambda_77ea9c85(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = BSTSingletonSDMBase_pinstanceS_TRI;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry_ModelLoader(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace ns_BSQueuedResourceCollection_ProcessBusyHandles_lambda_77ea9c85

// @f4 0x14067c6e0  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_b137e7bb {
struct TraversalVisitor;

int BSFaceGenManager_lambda_b137e7bb_operator_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects_lambda_b137e7bb(TraversalNode* apAVObject, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        result = BSFaceGenManager_lambda_b137e7bb_operator_call(visitor, apAVObject);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = apAVObject->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects_lambda_b137e7bb(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_b137e7bb

// @f4 0x14067c7b0  bsmain/bsnodevisitation.h:165
namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_32f222b5 {
struct Node;
struct Leaf;

// A scene object: either a leaf the visitor handles, or a node whose children are visited in turn.
class NiAVObject {
public:
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual Node* AsNode();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual Leaf* AsLeaf();
};

struct Node {
    uint8_t unk00[0x128];
    NiAVObject** children;    // 0x128
    uint16_t capacity;              // 0x130
    uint16_t count;                 // 0x132
};

// Visits one leaf; 1 stops the walk.
int BSFaceGenManager_lambda_32f222b5_operator_call(void* visitor, Leaf* leaf);

// Walks the object and its children depth first, handing every leaf to the visitor until it answers 1.
int BSVisit_TraverseScenegraphGeometries_lambda_32f222b5(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject) {
        if (Leaf* leaf = apAVObject->AsLeaf()) {
            result = BSFaceGenManager_lambda_32f222b5_operator_call(visitor, leaf);
        } else if (Node* node = apAVObject->AsNode()) {
            uint32_t count = node->count;
            for (uint32_t i = 0; i < count; ++i) {
                if (result == 1)
                    break;
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphGeometries_lambda_32f222b5(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphGeometries_lambda_32f222b5

// @f4 0x14067c890  bsmain/BSQueuedResourceCollection.h:134
namespace ns_BSQueuedResourceCollection_ctor_BSFaceGenDB {
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>: queued resource collection (primary vtable
// at +0, BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct BSQueuedResourceCollection_BSFaceGenDB_TRI {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    uint32_t unk88;
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection and of its PostFlushNotify subobject (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_IEntryDB[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(BSQueuedResourceCollection_BSFaceGenDB_TRI* collection);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>
BSQueuedResourceCollection_BSFaceGenDB_TRI* ConstructBSQueuedResourceCollection_BSFaceGenDB_TRI(BSQueuedResourceCollection_BSFaceGenDB_TRI* collection)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(collection);
    collection->vtable = BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_QueuedFile;
    collection->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_IEntryDB;
    collection->unk88 = 0x80000000;
    BSTArrayBase_ctor(&collection->queueSize);
    collection->unkc8 = -1;
    return collection;
}
}   // namespace ns_BSQueuedResourceCollection_ctor_BSFaceGenDB

// @f4 0x14067c8e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_BSFaceGenDB {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTArray_ctor_BSFaceGenDB(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTArray_ctor_BSFaceGenDB

// @f4 0x14067c920  bssystem/BSTMessageQueue.h:237
namespace ns_BSTCommonStaticMessageQueue_ctor_BSFaceGenManager {
// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>::`vftable'  // src: PDB 1.10.155
extern const unsigned char BSTCommonStaticMessageQueue_vftable_BSFaceGenManager[];

// BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<BSFaceGenManager::PendingCustomizationData,256,0>,BSFaceGenManager::PendingCustomizationData,128,0>::ObjQueueBase  // src: PDB 1.10.155
void BSTLocklessQueue_ObjQueueBase_ctor_BSFaceGenManager(void* queueBuffer);

// BSTCommonStaticMessageQueue<BSFaceGenManager::PendingCustomizationData,128>  // src: PDB 1.10.155
struct BSTCommonStaticMessageQueue_ctor_BSFaceGenManager
{
    const void* vftable;                 // +0x00
    char gap0[0x78];                     // +0x08
    unsigned char QueueBuffer[0x3000];   // +0x80
    void* pLLQueue;                      // +0x3080

    BSTCommonStaticMessageQueue_ctor_BSFaceGenManager();
};

BSTCommonStaticMessageQueue_ctor_BSFaceGenManager::BSTCommonStaticMessageQueue_ctor_BSFaceGenManager()
{
    unsigned char* queueBuffer = QueueBuffer;
    vftable = BSTCommonStaticMessageQueue_vftable_BSFaceGenManager;
    if (queueBuffer != nullptr)
    {
        BSTLocklessQueue_ObjQueueBase_ctor_BSFaceGenManager(queueBuffer);
        pLLQueue = queueBuffer;
    }
    else
    {
        pLLQueue = nullptr;
    }
}
}   // namespace ns_BSTCommonStaticMessageQueue_ctor_BSFaceGenManager

// @f4 0x14067c9e0  bscore/BSTSmallArray.inl:129
namespace ns_BSTSmallArray_ctor_BSFaceGenDB {
void BSTArrayBase_ctor(uint32_t*);

struct Object {
    uint32_t flags;
};

void* BSTSmallArray_ctor_BSFaceGenDB(Object* obj)
{
    obj->flags = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + 0x38));
    return obj;
}
}   // namespace ns_BSTSmallArray_ctor_BSFaceGenDB

// @f4 0x14067cad0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSFaceGenManager {
void BSTLocklessQueue_ObjQueueBase_ctor_BSFaceGenManager(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSFaceGenManager(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSFaceGenManager(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSFaceGenManager

// @f4 0x14067caf0  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSFaceGenManager {
struct PendingCustomizationData {
  void *actor, *head, *face, *geometry, *material;
  unsigned short index;
  bool pending;
  void *task;
  PendingCustomizationData()
      : actor(0), head(0), face(0), geometry(0), material(0), index(0),
        pending(false), task(0) {}
};

struct CustomizationQueue {
  PendingCustomizationData *entries[256];
  __declspec(align(128)) volatile unsigned start;
  __declspec(align(128)) volatile unsigned fetched;
  __declspec(align(128)) volatile unsigned end;
  __declspec(align(128)) volatile unsigned allocated;

  CustomizationQueue &initialize() {
    memset(entries, 0, sizeof(entries));
    start = 0;
    end = 0;
    fetched = 0;
    allocated = 0;
    return *this;
  }
};
extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(CustomizationQueue *, PendingCustomizationData *);

struct PendingCustomizationPool {
  PendingCustomizationData records[128];
  CustomizationQueue queued, free;
  PendingCustomizationPool();
};

// src: reasoned from the FaceGen static message queue and its free-entry ring.
PendingCustomizationPool::PendingCustomizationPool() {
  queued.initialize();
  free.initialize();
  for (unsigned i = 0; i < 128; ++i)
    BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(&free, &records[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSFaceGenManager

// @f4 0x14067cd00  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x800];
    uint32_t count800;
    char unknown804[0x7c];
    uint32_t count880;
    char unknown884[0x7c];
    uint32_t count900;
    char unknown904[0x7c];
    uint32_t count980;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BSFaceGenManager();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BSFaceGenManager()
{
    memset(data, 0, sizeof(data));
    count800 = 0;
    count900 = 0;
    count880 = 0;
    count980 = 0;
    return this;
}

// @f4 0x14067cda0  shared/facegen/BSFaceGenDB.h:125
namespace ns_BSFaceGenDB_TRI_QueuedHandles_ctor {
class QueuedFile;
// BSFaceGenDB::TRI::QueuedHandles: a BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2> (primary vtable at +0,
// BSResource::IEntryDB::PostFlushNotify vtable at +0x60).  src: RTTI
struct QueuedHandles {
    const void* const* vtable;
    uint8_t unk08[0x58];
    const void* const* postFlushNotifyVtable;
    uint8_t unk68[0x20];
    volatile uint32_t queueState;  // shared with the loader threads
    uint8_t unk8c[0x34];
    uint32_t queueSize;
    uint32_t unkc4;
    int32_t unkc8;
};

// vtables of the collection base and of BSFaceGenDB::TRI::QueuedHandles (primary, PostFlushNotify) (src: RTTI)
extern const void* const BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_QueuedFile[];
extern const void* const BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_IEntryDB[];
extern const void* const BSFaceGenDB_TRI_QueuedHandles_vftable_QueuedFile[];
extern const void* const BSFaceGenDB_TRI_QueuedHandles_vftable_BSResource[];
// base-class constructor
void BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(QueuedHandles* collection, void* arg1, void* arg2, bool arg3);
// BSTArrayBase constructor
void BSTArrayBase_ctor(uint32_t* arrayBase);

// src: RTTI: constructor of BSFaceGenDB::TRI::QueuedHandles (BSQueuedResourceCollection constructor inlined)
QueuedHandles* ConstructBSFaceGenDB_TRI_QueuedHandles(QueuedHandles* handles, void* aePriority, QueuedFile* apParent)
{
    BSQueuedResourceCollectionBase_ctor_IO_TASK_PRIORITY(handles, aePriority, apParent, true);
    handles->vtable = BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_QueuedFile;
    handles->postFlushNotifyVtable = BSQueuedResourceCollection_vftable_BSFaceGenDB_TRI_IEntryDB;
    handles->queueState = 0x80000000;
    BSTArrayBase_ctor(&handles->queueSize);
    handles->unkc8 = -1;
    handles->vtable = BSFaceGenDB_TRI_QueuedHandles_vftable_QueuedFile;
    handles->postFlushNotifyVtable = BSFaceGenDB_TRI_QueuedHandles_vftable_BSResource;
    return handles;
}
}   // namespace ns_BSFaceGenDB_TRI_QueuedHandles_ctor

// @f4 0x14067ce10  bsmain/BSQueuedResourceCollection.h:310
namespace ns_BSAutoQueuedResourceCollection_BSFaceGenDB_TRI_QueuedHandles_dtor {
namespace BSFaceGenDB
{
namespace TRI
{
class QueuedHandles
{
public:
    virtual ~QueuedHandles() throw();

    uint64_t queueState08;
    uint64_t queueState10;
    uint64_t queueState18;
    uint64_t queueState20;
    uint64_t queueState28;
    long references;
};
}
}

void QueuedFile_QueueMe(BSFaceGenDB::TRI::QueuedHandles* handles) throw();

template <class Handles>
struct QueuedResourcePtr
{
    Handles* handles;

    ~QueuedResourcePtr() throw()
    {
        Handles* current = handles;
        if (current && _InterlockedDecrement(&current->references) == 0)
            delete current;
    }
};

template <class Handles>
class BSAutoQueuedResourceCollection
{
public:
    __forceinline virtual ~BSAutoQueuedResourceCollection() throw()
    {
        if (queue.handles)
            QueuedFile_QueueMe(queue.handles);
    }

    QueuedResourcePtr<Handles> queue;
    void BSAutoQueuedResourceCollection_BSFaceGenDB_TRI_QueuedHandles_dtor();
};

template <>
void BSAutoQueuedResourceCollection<BSFaceGenDB::TRI::QueuedHandles>::BSAutoQueuedResourceCollection_BSFaceGenDB_TRI_QueuedHandles_dtor()
{
    this->BSAutoQueuedResourceCollection::~BSAutoQueuedResourceCollection();
}
}   // namespace ns_BSAutoQueuedResourceCollection_BSFaceGenDB_TRI_QueuedHandles_dtor

// @f4 0x14067ce60
namespace ns_BSQueuedResourceCollection_dtor_BSFaceGenDB {
void QueuedFile_dtor(QueuedFile* a_file);

// The member at +0x60 (0x28 bytes), torn down by BSResource_IEntryDB_PostFlushNotify_dtor.
struct QueuedFileMember60
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
};

// The member at +0x88 (0x38 bytes), cleared by BSTArray_Clear_BSFaceGenDB.
struct QueuedFileMember88
{
	void* m_unk00;
	void* m_unk08;
	void* m_unk10;
	void* m_unk18;
	void* m_unk20;
	void* m_unk28;
	void* m_unk30;
};

// The member at +0xc0, whose teardown BSTArrayBase_dtor does nothing.
struct QueuedFileMemberC0
{
	void* m_unk00;
};

void BSTArray_Clear_BSFaceGenDB(QueuedFileMember88* a_member, bool a_release);
void BSTArrayBase_dtor(QueuedFileMemberC0* a_member);
void BSResource_IEntryDB_PostFlushNotify_dtor(QueuedFileMember60* a_member);

// The block at +0x60: three members, cleared and torn down together.
struct QueuedFileParts
{
	QueuedFileMember60 m_member60;   // 00
	QueuedFileMember88 m_member88;   // 28
	QueuedFileMemberC0 m_memberC0;   // 60

	void Teardown()
	{
		BSTArray_Clear_BSFaceGenDB(&m_member88, true);
		BSTArrayBase_dtor(&m_memberC0);
		BSResource_IEntryDB_PostFlushNotify_dtor(&m_member60);
	}
};

class LocalQueuedFile : public QueuedFile
{
public:
	QueuedFileParts m_parts;   // 60

	void BSQueuedResourceCollection_dtor_BSFaceGenDB();
};

// Teardown: clears the member at +0x88, tears down the members at +0xc0 and +0x60, then the QueuedFile base.
void LocalQueuedFile::BSQueuedResourceCollection_dtor_BSFaceGenDB()
{
	m_parts.Teardown();
	QueuedFile_dtor(this);
}
}   // namespace ns_BSQueuedResourceCollection_dtor_BSFaceGenDB

// @f4 0x14067ceb0  bscore/BSTArray.inl:155
void BSTArray_Clear_BSFaceGenDB(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTArray_dtor_BSFaceGenDB(void* apArg1)
{
    BSTArray_Clear_BSFaceGenDB(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}

// @f4 0x14067cf10  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSFaceGenManager {
struct QueueElem;
extern void BSFaceGenManager_PendingCustomizationData_dtor(QueueElem* elem);
struct QueueElem {
    uint64_t payload[7];
    ~QueueElem() {
        BSFaceGenManager_PendingCustomizationData_dtor(this);
    }
};

struct QueuePage {
    QueueElem items[128];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (destroy object-destructed paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 128) {
            q->ReleaseHeadPage(true);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(true);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    while (q->freePages != 0) {
        QueuePage* next = q->freePages->next;
        BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
        q->freePages = next;
    }
}
}   // namespace ns_BSTObjectArena_dtor_BSFaceGenManager

// @f4 0x14067d040
namespace ns_BSTSmallArray_dtor_BSFaceGenDB {
void BSTArray_Clear_BSFaceGenDB(void*, unsigned char);
void BSTArrayBase_dtor(void*);

void BSTSmallArray_dtor_BSFaceGenDB(void* apArg1)
{
    BSTArray_Clear_BSFaceGenDB(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<void*>(reinterpret_cast<uintptr_t>(apArg1) + 0x38));
}
}   // namespace ns_BSTSmallArray_dtor_BSFaceGenDB

// @f4 0x14067d060  bssystem/BSTSmartPointer.h:165
namespace ns_BSTSmartPointer_dtor_BSFaceGenUtils {
struct MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct FaceGenData
{
    long uiRefCount;
};

void BSFaceGenUtils_FaceGenData_dtor(FaceGenData* state);

struct StatePointer
{
    FaceGenData* state;

    void BSTSmartPointer_dtor_BSFaceGenUtils();
};

void StatePointer::BSTSmartPointer_dtor_BSFaceGenUtils()
{
    FaceGenData* shared = state;
    if (shared && !_InterlockedDecrement(&shared->uiRefCount))
    {
        BSFaceGenUtils_FaceGenData_dtor(shared);
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, shared, false);
    }
}
}   // namespace ns_BSTSmartPointer_dtor_BSFaceGenUtils

// @f4 0x14067d120
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSFaceGenManager {
typedef uint8_t SlotStorage38[0x38];
extern void BSFaceGenManager_PendingCustomizationData_dtor(SlotStorage38*);

// src: REASONED invokes the per-slot cleanup in reverse order over the fixed-stride storage.
void Destroy128SlotsInReverse(SlotStorage38* slots) {
    SlotStorage38* end = slots + 128;
    for (int remaining = 127; remaining >= 0; --remaining) {
        BSFaceGenManager_PendingCustomizationData_dtor(--end);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSFaceGenManager

// @f4 0x14067d1f0  shared/facegen/BSFaceGenDB.h:127
namespace ns_BSFaceGenDB_TRI_QueuedHandles_dtor {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSFaceGenDB::TRI::QueuedHandles
extern void* BSFaceGenDB_TRI_QueuedHandles_vftable_QueuedFile[];
extern void* BSFaceGenDB_TRI_QueuedHandles_vftable_BSResource[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear_BSFaceGenDB(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {

    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear_BSFaceGenDB(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSFaceGenDB::TRI::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = BSFaceGenDB_TRI_QueuedHandles_vftable_QueuedFile;
        LockBase::vtable = BSFaceGenDB_TRI_QueuedHandles_vftable_BSResource;
    }
    HandleArray handles;
};

void BSFaceGenDB_TRI_QueuedHandles_dtor(QueuedHandles* self)
{
    self->~QueuedHandles();
}
}   // namespace ns_BSFaceGenDB_TRI_QueuedHandles_dtor

// @f4 0x14067d260  bssystem/BSTSmartPointer.h:194
namespace ns_BSTSmartPointer_operator_assign_BSFaceGenManager {
struct Counted {
    uint32_t refCount;
};

struct Handle {
    Counted* pointer;
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void BSFaceGenUtils_FaceGenData_dtor(Counted* object);
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Reference-counted handle assignment: shares the other handle's object and releases the old one.
Handle* BSTSmartPointer_operator_assign_BSFaceGenManager(Handle* handle, Handle* aRhs)
{
    Counted* incoming = aRhs->pointer;
    Counted* previous = handle->pointer;
    if (incoming != previous) {
        if (incoming)
            _InterlockedIncrement(reinterpret_cast<long*>(&incoming->refCount));
        handle->pointer = incoming;
        if (previous && _InterlockedDecrement(reinterpret_cast<long*>(&previous->refCount)) == 0) {
            BSFaceGenUtils_FaceGenData_dtor(previous);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Instance_cbuffer.Deallocate(previous, false);
        }
    }
    return handle;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSFaceGenManager

// @f4 0x14067d2e0  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_BSFaceGenManager_2 {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void BSFaceGenUtils_FaceGenData_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void** BSTSmartPointer_operator_assign_BSFaceGenManager_2(void** self, long* apRhs) {
    long* old = static_cast<long*>(*self);
    if (apRhs != old) {
        if (apRhs != nullptr) {
            _InterlockedIncrement(apRhs);
        }
        *self = apRhs;
        if (old != nullptr && _InterlockedDecrement(old) == 0) {
            BSFaceGenUtils_FaceGenData_dtor(old);
            HeapFree(old);
        }
    }
    return self;
}
}   // namespace ns_BSTSmartPointer_operator_assign_BSFaceGenManager_2

// @f4 0x14067d350  bssystem/BSTSmartPointer.h:175
namespace ns_BSTSmartPointer_operator_assign_TRI_QueuedHandles {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct IOTask {
    virtual ~IOTask();
    char unknown008[0x28];
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    IOTask* object;

    RefPtr* BSTSmartPointer_operator_assign_TRI_QueuedHandles(IOTask* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_operator_assign_TRI_QueuedHandles(IOTask* apRhs)
{
    IOTask* old = object;
    if (apRhs != old) {
        if (apRhs)
            _InterlockedIncrement(&apRhs->refCount);
        object = apRhs;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace ns_BSTSmartPointer_operator_assign_TRI_QueuedHandles

// @f4 0x14067d390  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSFaceGenModel_operator_assign_BSFaceGenManager {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSFaceGenModel_operator_assign_BSFaceGenManager(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSFaceGenModel_operator_assign_BSFaceGenManager

// @f4 0x14067d3d0  gamebryo/corelibs/nimain/nismartpointer.h:155
namespace ns_NiPointer_BSFaceGenNiNode_operator_assign {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct NiRefObject {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long m_uiRefCount;                       // 0x08
};

struct RefCell42a {
    NiRefObject* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_BSFaceGenNiNode_operator_assign(RefCell42a* self, NiRefObject* apObject)
{
    NiRefObject* prev = self->held;

    if (prev != apObject) {
        if (apObject != NULL) {
            _InterlockedIncrement(&apObject->m_uiRefCount);
        }
        self->held = apObject;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->m_uiRefCount) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(apObject));
            }
        }
    }

    return self;
}
}   // namespace ns_NiPointer_BSFaceGenNiNode_operator_assign

// @f4 0x14067d410  gamebryo/corelibs/nimain/nismartpointer.h:143
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_BSFaceGenPendingHeadData_operator_assign(RefCounted** apThis, RefCounted* const* apOther)
{
	RefCounted* pNew = *apOther;
	RefCounted* pOld = *apThis;
	if (pOld != pNew)
	{
		if (pNew)
			_InterlockedIncrement(&pNew->iRefCount);
		*apThis = pNew;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}

// @f4 0x14067d4d0  bsmain/BSQueuedResourceCollection.h:291
namespace ns_BSAutoQueuedResourceCollection_operator_arrow_BSFaceGenDB {
template <class T>
class NiPointer
{
public:
	void Release()
	{
		if (m_object) {
			m_object->DecRefCount();
		}
	}

	T* m_object;
};

// A reference-counted object with its count at +0x30 that deletes itself through its first virtual (the deleting
// destructor, flag 1 = free the memory) when the count reaches zero; DecRefCount returns the new count.
class IOTask
{
public:
	virtual void* DeletingDestructor(unsigned int a_flags);

	long DecRefCount()
	{
		long count = _InterlockedDecrement(&m_refCount);
		if (count == 0) {
			DeletingDestructor(1);
		}
		return count;
	}

	void*         iKey;       // 08
	void*         pLeft;       // 10
	void*         pRight;       // 18
	void*         ppRoot;       // 20
	void*         uiParentAndBlack;       // 28
	volatile long m_refCount;  // 30
};

extern int MemoryManager_Instance_uiinitFence;
extern MemoryManager MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(MemoryManager* a_manager, int* a_state);

// The constructor of the object created here (0xd0 bytes): takes the owner's word at +0x18 and pointer at +0x10.
IOTask* BSFaceGenDB_TRI_QueuedHandles_ctor(void* a_memory, unsigned int a_value, void* a_pointer);

// An owner of a lazily created reference-counted object: the object pointer at +8, then the two values its
// constructor is given.
struct LazyObjectOwner67d4d0
{
	void*                         unk00;     // 00
	NiPointer<IOTask> m_object;  // 08
	void*                         m_pointer; // 10
	unsigned int                  m_value;   // 18

	NiPointer<IOTask>& BSAutoQueuedResourceCollection_operator_arrow_BSFaceGenDB();
};

// Returns the object, creating it on first use from the game's memory manager (set up first if needed).
NiPointer<IOTask>& LazyObjectOwner67d4d0::BSAutoQueuedResourceCollection_operator_arrow_BSFaceGenDB()
{
	if (!m_object.m_object) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		void* memory = MemoryManager_Instance_cbuffer.Allocate(0xd0, 0, false);
		IOTask* object = memory ? BSFaceGenDB_TRI_QueuedHandles_ctor(memory, m_value, m_pointer) : 0;
		IOTask* old = m_object.m_object;
		if (object != old) {
			if (object) {
				_InterlockedIncrement(&object->m_refCount);
			}
			m_object.m_object = object;
			if (old) {
				old->DecRefCount();
			}
		}
	}
	return m_object;
}
}   // namespace ns_BSAutoQueuedResourceCollection_operator_arrow_BSFaceGenDB

// @f4 0x14067d5e0  shared/facegen/BSFaceGenManager.cpp:401
namespace ns_ApplyCharGenMorphFunctor_operator_call {
extern "C" void* BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
extern "C" void BSFaceGenManager_ApplyCharGenMorphToHeadPart(void* a, void* b, void* c, void* d, float e);

struct ApplyCharGenMorphFunctor_operator_call_Struct {
    void* unk00;
    uint64_t unk08;
    void* unk10;
    float unk18;
};

extern "C" int ApplyCharGenMorphFunctor_operator_call(ApplyCharGenMorphFunctor_operator_call_Struct* self, void* apPart)
{
    if (apPart != nullptr) {
        float f = self->unk18;
        void* r9 = self->unk10;
        void* r8 = apPart;
        void* rdx = self->unk00;
        void* rcx = BSTSingletonSDMBase_pinstanceS_BSFaceGenManager;
        BSFaceGenManager_ApplyCharGenMorphToHeadPart(rcx, rdx, r8, r9, f);
    }
    return BSContainer::Continue;
}
}   // namespace ns_ApplyCharGenMorphFunctor_operator_call

// @f4 0x14067d614
namespace ns_BSQueuedResourceCollection_vector_deleting_dtor_BSFaceGenDB {
// src: RTTI for the collection, database and notification interface.
namespace BSFaceGenDB {
    namespace TRI {
        struct DBTraits;
    }
}

namespace BSResource {
    template <class Traits> class EntryDB;

    class IEntryDB {
    public:
        class PostFlushNotify {
        public:
            virtual ~PostFlushNotify();
        };
    };
}

// src: PC_PDB_2019 0x141ca7bd0
enum IO_TASK_PRIORITY : int;


static_assert(sizeof(QueuedFile) == 0x60, "QueuedFile base size");

// src: PC_PDB_2019 0x141ca8880
class BSQueuedResourceCollectionBase : public QueuedFile, public BSResource::IEntryDB::PostFlushNotify {
public:
    BSQueuedResourceCollectionBase(IO_TASK_PRIORITY priority, QueuedFile* parent, bool queueing);
    virtual ~BSQueuedResourceCollectionBase();
};

// src: RTTI, both base interfaces dispatch to the collection destructor.
template <class Database, int InlineCount>
class BSQueuedResourceCollection : public BSQueuedResourceCollectionBase {
public:
    BSQueuedResourceCollection(IO_TASK_PRIORITY priority, QueuedFile* parent, bool queueing)
        : BSQueuedResourceCollectionBase(priority, parent, queueing) {}
    virtual ~BSQueuedResourceCollection();
};

// src: PC_PDB_2019 0x14067d6c0
template BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::BSQueuedResourceCollection(
    IO_TASK_PRIORITY, QueuedFile*, bool);
}   // namespace ns_BSQueuedResourceCollection_vector_deleting_dtor_BSFaceGenDB

// @f4 0x14067d620
namespace ns_BSFaceGenDB_TRI_QueuedHandles_vector_deleting_dtor {
namespace BSFaceGenDB {
namespace TRI {

struct QueuedHandlesPrimaryBase {
    virtual ~QueuedHandlesPrimaryBase();
    char pad[0x58];
};

struct QueuedHandlesSecondaryBase {
    virtual ~QueuedHandlesSecondaryBase();
};

class QueuedHandles : public QueuedHandlesPrimaryBase, public QueuedHandlesSecondaryBase {
public:
    // src: RTTI 0x14067d620
    virtual ~QueuedHandles();
};

} // namespace TRI
} // namespace BSFaceGenDB

template <class T>
void InstantiateVtable() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable<BSFaceGenDB::TRI::QueuedHandles>();
}   // namespace ns_BSFaceGenDB_TRI_QueuedHandles_vector_deleting_dtor

// @f4 0x14067d630
namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_BSFaceGenDB {
extern "C" void* BSAutoQueuedResourceCollection_BSFaceGenDB_TRI_QueuedHandles_vftable[];
extern "C" uint8_t MemoryManager_Instance_cbuffer;
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void MemoryManager_UpdateInitState(void* mgr, uint32_t* state);
extern "C" void MemoryManager_Deallocate(void* mgr, void* ptr, bool zero);
extern "C" void QueuedFile_QueueMe(void* handles);

// Reference-counted handle block owned by a queued resource collection.
struct IOTask {
    virtual void DeleteThis(uint32_t freeMem);
    uint8_t pad08[0x28];
    volatile long refCount;
};

// Queued resource collection (QueuedHandles of TRI of BSFaceGenDB): vtable at 0, handle block at 8.
struct QueuedCollection {
    void* vtbl;
    IOTask* handles;

    void* DeletingDtor(uint32_t flags);
};

static inline void* GetMemMgr() {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return &MemoryManager_Instance_cbuffer;
}

// Releases the queued handles, drops the handle block reference and
// optionally frees the collection itself.
// src: reasoned name
void* QueuedCollection::DeletingDtor(uint32_t flags)
{
    vtbl = BSAutoQueuedResourceCollection_BSFaceGenDB_TRI_QueuedHandles_vftable;
    if (handles) {
        QueuedFile_QueueMe(handles);
    }
    IOTask* block = handles;
    if (block && _InterlockedDecrement(&block->refCount) == 0) {
        block->DeleteThis(1);
    }
    if (flags & 1) {
        MemoryManager_Deallocate(GetMemMgr(), this, false);
    }
    return this;
}
}   // namespace ns_BSAutoQueuedResourceCollection_scalar_deleting_dtor_BSFaceGenDB

// @f4 0x14067d6c0
namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSFaceGenDB {
// src: PC_PDB_2019 0x14067d6c0
// BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>::scalar deleting destructor

extern uint8_t MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* allocator, int* lockState) throw();
void MemoryManager_Deallocate(void* allocator, void* block, bool aligned) throw();
void BSTArray_Clear_BSFaceGenDB(void* state, bool flag) throw();
void BSTArrayBase_dtor(void* array) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(void* subObject) throw();
void QueuedFile_dtor(void* object) throw();

// src: RTTI QueuedFile
struct QueuedFile {
    ~QueuedFile() throw() { QueuedFile_dtor(this); }
    void* vtable;
    uint64_t iKey;
    uint64_t pLeft;
    uint64_t pRight;
    uint64_t ppRoot;
    uint64_t uiParentAndBlack;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t spParent_m_pObject;
    uint64_t pChildren;
    uint64_t unk58;
};

// src: RTTI BSResource::IEntryDB::PostFlushNotify
struct PostFlushNotify {
    ~PostFlushNotify() throw() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void* vtable;
    uint64_t unk08;
    uint64_t pNext;
    uint64_t unk18;
    uint64_t unk20;
};

// src: PC_PDB_2019 HandlesA, a two-slot small array of handle entries
struct HandleArray {
    ~HandleArray() throw() {
        BSTArray_Clear_BSFaceGenDB(this, true);
        BSTArrayBase_dtor(&count);
    }
    uint64_t slot00;
    uint64_t HandleA_pBuffer;
    uint64_t slot10;
    uint64_t slot18;
    uint64_t slot20;
    uint64_t slot28;
    uint64_t slot30;
    uint32_t count;
};

// src: PC_PDB_2019 BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>,2>
struct FaceQueuedCollection : QueuedFile, PostFlushNotify {
    __forceinline ~FaceQueuedCollection() throw() {}
    HandleArray handles;
    uint32_t busyList;
};

static inline void HeapFree(void* block) {
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
}

// Destroys the queued face collection and, when asked, returns its memory to the heap.
FaceQueuedCollection* BSQueuedResourceCollection_scalar_deleting_dtor_BSFaceGenDB(FaceQueuedCollection* self, unsigned int flags) {
    self->~FaceQueuedCollection();
    if (flags & 1)
        HeapFree(self);
    return self;
}
}   // namespace ns_BSQueuedResourceCollection_scalar_deleting_dtor_BSFaceGenDB

// @f4 0x14067d750
namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_BSFaceGenManager {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
extern uint8_t BSTMessageQueue_BSFaceGenManager_PendingCustomizationData_vftable[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTCommonStaticMessageQueue_scalar_deleting_dtor_BSFaceGenManager(void** self, uint32_t flags) {
    self[1552] = nullptr;
    self[0] = BSTMessageQueue_BSFaceGenManager_PendingCustomizationData_vftable;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTCommonStaticMessageQueue_scalar_deleting_dtor_BSFaceGenManager

// @f4 0x14067d7b0
namespace ns_BSTMessageQueue_scalar_deleting_dtor_BSFaceGenManager {
// Heap singleton and its initialisation state.
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;
extern char BSTMessageQueue_BSFaceGenManager_PendingCustomizationData_vftable;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTMessageQueue_scalar_deleting_dtor_BSFaceGenManager(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &BSTMessageQueue_BSFaceGenManager_PendingCustomizationData_vftable;

    if ((flags & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }

        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }

    return object;
}
}   // namespace ns_BSTMessageQueue_scalar_deleting_dtor_BSFaceGenManager

// @f4 0x14067d800
namespace ns_BSFaceGenPendingHeadData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFaceGenPendingHeadData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSFaceGenPendingHeadData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSFaceGenPendingHeadData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSFaceGenPendingHeadData_scalar_deleting_dtor

// @f4 0x14067d860
namespace ns_BSFaceGenUtils_FaceGenData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFaceGenUtils_FaceGenData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSFaceGenUtils_FaceGenData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSFaceGenUtils_FaceGenData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSFaceGenUtils_FaceGenData_scalar_deleting_dtor

// @f4 0x14067d8c0
namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSFaceGenDB {
namespace BSFaceGenDB
{
    namespace TRI
    {
        struct DBTraits;
        class TriData;
    }
}

struct BSTSmartPointerIntrusiveRefCount;

template <class T, class Policy> class BSTSmartPointer
{
};

namespace BSResource
{
    struct EntryBase
    {
    };

    template <class Traits> class EntryDB;

    template <class Traits, class DB> struct EntryDBTraits
    {
        struct CArgs
        {
        };
    };

    template <class T, class CArgs> class Entry : public EntryBase
    {
    };

    template <class EntryT> struct EntryQueue
    {
        void Push(EntryT* apEntry);

        unsigned int Lock;
        EntryT* pHead;
        EntryT** ppTail;
    };

    template <class EntryT, unsigned int BUCKETS> struct EntryBucketQueue
    {
        EntryQueue<EntryT> Buckets[BUCKETS];
        volatile unsigned int uiStep;

        void Push(EntryT* apEntry)
        {
            unsigned int s = uiStep + (BUCKETS - 1U);
            Buckets[static_cast<size_t>(s) & (BUCKETS - 1U)].Push(apEntry);
        }
    };

    struct EntryDBBaseUtil
    {
        static bool ReleaseEntryAction(EntryBase* pEntry);
    };

    typedef Entry<BSTSmartPointer<BSFaceGenDB::TRI::TriData, BSTSmartPointerIntrusiveRefCount>, EntryDBTraits<BSFaceGenDB::TRI::DBTraits, EntryDB<BSFaceGenDB::TRI::DBTraits> >::CArgs> TriEntry;

    template <class Traits> class EntryDB
    {
    public:
        unsigned long long unk0000[0x22e0];

        EntryBucketQueue<TriEntry, 32> ReleaseQueue;
    };
}

class MemoryManager;
extern MemoryManager MemoryManager_Instance_cbuffer;
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void Deallocate(void* apObject, bool abFlag);

    static void Free(void* apObject, bool abFlag)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(apObject, abFlag);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* auiInitFence);
};

extern BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* BSTSingletonSDMBase_pinstanceS_TRI;

namespace
{
    class HandleEntry
    {
    public:
        void* pUnk00;
        uint64_t name;

        void* BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSFaceGenDB(unsigned int uiFlags);
    };
}

// src: PC_PDB_2019 0x14067d8c0
void* HandleEntry::BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSFaceGenDB(unsigned int uiFlags)
{
    extern void BSFixedString_dtor(void*);
    BSFixedString_dtor(reinterpret_cast<uint8_t*>(this) + 8);

    BSResource::TriEntry* pResource = reinterpret_cast<BSResource::TriEntry*>(pUnk00);
    if (pResource)
    {
        BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>* pDatabase = BSTSingletonSDMBase_pinstanceS_TRI;
        if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(pResource))
        {
            pDatabase->ReleaseQueue.Push(pResource);
        }
    }

    if (uiFlags & 1)
    {
        MemoryManager::Free(this, false);
    }

    return this;
}
}   // namespace ns_BSQueuedResourceCollection_HandleEntry_scalar_deleting_dtor_BSFaceGenDB

// @f4 0x14067d970
namespace ns_BSFaceGenManager_PendingCustomizationData_scalar_deleting_dtor {
// Engine globals for the heap hooks and the shared heap state.
extern int MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer;

void BSFaceGenManager_PendingCustomizationData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSFaceGenManager_PendingCustomizationData_scalar_deleting_dtor(void* object, uint32_t flags)
{
    BSFaceGenManager_PendingCustomizationData_dtor(object);
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSFaceGenManager_PendingCustomizationData_scalar_deleting_dtor

// @f4 0x14067d9d0
namespace ns_BSFaceGenDB_TRI_QueuedHandles_scalar_deleting_dtor {
// The queue's vtables (primary, then the lock base's).  src: RTTI BSFaceGenDB::TRI::QueuedHandles
extern void* BSFaceGenDB_TRI_QueuedHandles_vftable_QueuedFile[];
extern void* BSFaceGenDB_TRI_QueuedHandles_vftable_BSResource[];

struct QueueBase;
struct LockBase;
struct HandleArray;
struct ArrayBase;
void QueuedFile_dtor(QueueBase* base) throw();
void BSResource_IEntryDB_PostFlushNotify_dtor(LockBase* lock) throw();
void BSTArray_Clear_BSFaceGenDB(HandleArray* array, bool freeMemory) throw();
void BSTArrayBase_dtor(ArrayBase* base) throw();


extern MemoryManager MemoryManager_Instance_cbuffer;
extern int32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state) throw();
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned) throw();

// src: RTTI QueuedFile
struct QueueBase {
    ~QueueBase() { QueuedFile_dtor(this); }
    void** vtable;
    char unknown008[0x58];
};

// src: reasoned name
struct LockBase {
    ~LockBase() { BSResource_IEntryDB_PostFlushNotify_dtor(this); }
    void** vtable;
    char unknown008[0x20];
};

// The count half of an array.  src: BSTArray.h note
struct ArrayBase {
    ~ArrayBase() { BSTArrayBase_dtor(this); }
    uint32_t size;
    char unknown004[4];
};

// The inline-storage half.  src: reasoned name
struct SmallAllocator {
    char unknown000[0x38];
};

// A small array of handles.  src: reasoned name
struct HandleArray {
    ~HandleArray() { BSTArray_Clear_BSFaceGenDB(this, true); }
    SmallAllocator allocator;
    ArrayBase base;
};

// src: RTTI BSFaceGenDB::TRI::QueuedHandles
struct QueuedHandles : QueueBase, LockBase {
    __forceinline ~QueuedHandles()
    {
        QueueBase::vtable = BSFaceGenDB_TRI_QueuedHandles_vftable_QueuedFile;
        LockBase::vtable = BSFaceGenDB_TRI_QueuedHandles_vftable_BSResource;
    }
    HandleArray handles;
};

// Destroys the queue and, when asked, frees its memory.
QueuedHandles* BSFaceGenDB_TRI_QueuedHandles_scalar_deleting_dtor(QueuedHandles* self, uint32_t flags)
{
    self->~QueuedHandles();
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, false);
    }
    return self;
}
}   // namespace ns_BSFaceGenDB_TRI_QueuedHandles_scalar_deleting_dtor

// @f4 0x14067dab0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BSFaceGenManager {
extern "C" void* BSTObjectArena_Reserve_BSFaceGenManager(void* self);
extern "C" void BSFaceGenManager_PendingCustomizationData_ctor(void* self, void* arg);

struct Cls {
    uint8_t unk00[0x30];
    uint32_t count;
};

extern "C" uint32_t BSTObjectArena_Add_BSFaceGenManager(Cls* self, void* arElem)
{
    void* p = BSTObjectArena_Reserve_BSFaceGenManager(self);
    if (p != nullptr) {
        BSFaceGenManager_PendingCustomizationData_ctor(p, arElem);
    }
    return self->count - 1;
}
}   // namespace ns_BSTObjectArena_Add_BSFaceGenManager

// @f4 0x14067daf0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

// Lock-free ring of 256 pointers with separate reserve and publish cursors.
struct LockFreePointerRing {
    void* slots[256];
    char pad800[0x80];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
    char pad904[0x7c];
    volatile long reserveIndex;
};

// src: reasoned name (reserves a slot, stores the item, then advances the publish cursor over filled slots)
void PushPointer(LockFreePointerRing* ring, void* apElement)
{
    long reserved = ring->reserveIndex;
    for (;;) {
        if (((ring->readIndex ^ (reserved + 1)) & 0xff) == 0) {
            Sleep(0);
            reserved = ring->reserveIndex;
            continue;
        }
        if (_InterlockedCompareExchange(&ring->reserveIndex, reserved + 1, reserved) == reserved) {
            break;
        }
        reserved = ring->reserveIndex;
    }
    ring->slots[reserved & 0xff] = apElement;
    long published = ring->publishIndex;
    while (ring->slots[published & 0xff]) {
        if (ring->publishIndex == ring->reserveIndex) {
            break;
        }
        if (_InterlockedCompareExchange(&ring->publishIndex, published + 1, published) != published) {
            break;
        }
        published = ring->publishIndex;
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager

// @f4 0x14067dc90  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSFaceGenManager {
struct QueueElem;
extern void BSFaceGenManager_PendingCustomizationData_dtor(QueueElem* elem);
struct QueueElem {
    uint64_t payload[7];
    ~QueueElem() {
        BSFaceGenManager_PendingCustomizationData_dtor(this);
    }
};

struct QueuePage {
    QueueElem items[128];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    QueueElem* writePtr;
    QueueElem* readPtr;
    uint32_t count;

    void ReleaseHeadPage(bool freeMem);
};

extern void BSTObjectArenaHeapAlloc_Deallocate(PagedQueue* queue, QueuePage* page);

inline void PagedQueue::ReleaseHeadPage(bool freeMem) {
    QueuePage* next = headPage->next;
    if (headPage == tailPage) {
        writePtr = 0;
        readPtr = 0;
        tailNextPtr = &headPage;
        tailPage = 0;
    } else {
        readPtr = next->items;
    }
    if (freeMem) {
        BSTObjectArenaHeapAlloc_Deallocate(this, headPage);
    } else {
        headPage->next = freePages;
        freePages = headPage;
    }
    headPage = next;
}

// src: reasoned name (clear object-destructed paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 128) {
            q->ReleaseHeadPage(abFreeMemory);
        }
        --q->count;
    }
    while (q->headPage != 0) {
        q->ReleaseHeadPage(abFreeMemory);
    }
    q->tailPage = 0;
    q->writePtr = 0;
    q->readPtr = 0;
    q->tailNextPtr = &q->headPage;
    if (abFreeMemory) {
        while (q->freePages != 0) {
            QueuePage* next = q->freePages->next;
            BSTObjectArenaHeapAlloc_Deallocate(q, q->freePages);
            q->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BSFaceGenManager

// @f4 0x14067ddd0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSFaceGenManager {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BSFaceGenManager: clears the object's 2 KB table and empties its four 128-byte buckets (their counts at +0x800,
// +0x880, +0x900 and +0x980).
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BSFaceGenManager();

    uint64_t         table[0x100];  // 000
    Bucket buckets[4];    // 800
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BSFaceGenManager()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSFaceGenManager

// @f4 0x14067de10  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSFaceGenManager {
extern "C" void BSFaceGenManager_PendingCustomizationData_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage_BSFaceGenManager(void* self, uint8_t flag);

struct BSTObjectArena_ClearFront_BSFaceGenManager_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" void BSTObjectArena_ClearFront_BSFaceGenManager(BSTObjectArena_ClearFront_BSFaceGenManager_Struct* self, uint8_t abFreeMemory)
{
    BSFaceGenManager_PendingCustomizationData_dtor(reinterpret_cast<void*>(self->unk28));
    uint64_t limit = self->unk00 + 0x1C00;
    self->unk28 += 0x38;
    if (self->unk28 >= limit) {
        BSTObjectArena_RemoveHeadPage_BSFaceGenManager(self, abFreeMemory);
    }
    --self->unk30;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSFaceGenManager

// @f4 0x14067df10  bsmain/BSQueuedResourceCollection.h:237
void BSTArray_Clear_BSFaceGenDB(void*, bool);

void BSQueuedResourceCollection_DoClearHandles_BSFaceGenDB(void* apArg1)
{
    BSTArray_Clear_BSFaceGenDB((uint8_t*)apArg1 + 0x88, true);
}

// @f4 0x14067df20  bsmain/BSQueuedResourceCollection.h:260
namespace ns_BSQueuedResourceCollection_DoForceLoad_BSFaceGenDB {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_77ea9c85(void* apThis, void* apOut);

void BSQueuedResourceCollection_DoForceLoad_BSFaceGenDB(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_77ea9c85(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace ns_BSQueuedResourceCollection_DoForceLoad_BSFaceGenDB

// @f4 0x14067df40  bsmain/BSQueuedResourceCollection.h:234
struct UnkTarget
{
    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    volatile unsigned int flags;  // 0x0C, state in bits 28-30
};

struct UnkSlot
{
    UnkTarget* target;  // 0x00
    void* data;         // 0x08
    unsigned int next;  // 0x10, 0xFFFFFFFF ends the chain
};

// Small array: bit 31 of capacity set means the slots are stored in place.
struct UnkSlotArray
{
    unsigned int capacity;  // 0x00
    UnkSlot* heapSlots;     // 0x08

    UnkSlot* Slots()
    {
        return (capacity & 0x80000000) ? reinterpret_cast<UnkSlot*>(&heapSlots) : heapSlots;
    }
};

struct UnkSlotList
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    unsigned long long unk28;
    unsigned long long unk30;
    unsigned long long unk38;
    unsigned long long unk40;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
    unsigned long long unk60;
    unsigned long long unk68;
    unsigned long long unk70;
    int count;                // 0x78
    unsigned int unk7C;
    unsigned long long unk80;
    UnkSlotArray slots;       // 0x88
    unsigned long long unk98;
    unsigned long long unkA0;
    unsigned long long unkA8;
    unsigned long long unkB0;
    unsigned long long unkB8;
    unsigned long long unkC0;
    unsigned int head;        // 0xC8
};

// Unlinks every slot whose target is missing or not in state 1 or 2; returns the remaining count.
int BSQueuedResourceCollection_DoGetBusyHandleCount_BSFaceGenDB(UnkSlotList* list)
{
    unsigned int* link = &list->head;
    for (unsigned int index = list->head; index != 0xFFFFFFFF; index = *link)
    {
        UnkTarget* target = list->slots.Slots()[index].target;
        if (target)
        {
            unsigned int state = target->flags & 0x70000000;
            if (state == 0x10000000 || state == 0x20000000)
            {
                link = &list->slots.Slots()[index].next;
                continue;
            }
        }
        *link = list->slots.Slots()[index].next;
        --list->count;
    }
    return list->count;
}

// @f4 0x14067dfe0  bsmain/BSQueuedResourceCollection.h:213
namespace ns_BSQueuedResourceCollection_DoOnRequeue_BSFaceGenDB {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_43311f41(void* apThis, int* apValue);

void BSQueuedResourceCollection_DoOnRequeue_BSFaceGenDB(void* apThis, void* aeOldPriority, int aiValue)
{
	int iValue = aiValue;
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_43311f41(apThis, &iValue);
}
}   // namespace ns_BSQueuedResourceCollection_DoOnRequeue_BSFaceGenDB

// @f4 0x14067e000  bsmain/BSQueuedResourceCollection.h:230
namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSFaceGenDB {
struct Object
{
    uint8_t unknown000[0xf];
    uint8_t unknown00f;
    uint8_t unknown010[0x50];
    uint8_t unknown060;
};

extern void* BSTSingletonSDMBase_pinstanceS_TRI;

void BSResource_IEntryDB_RegisterPostFlushNotify(void* manager, void* field, uint8_t flag);

void BSQueuedResourceCollection_DoRegisterPostFlush_BSFaceGenDB(Object* object)
{
    void* field = object ? &object->unknown060 : nullptr;
    BSResource_IEntryDB_RegisterPostFlushNotify(BSTSingletonSDMBase_pinstanceS_TRI, field, object->unknown00f);
}
}   // namespace ns_BSQueuedResourceCollection_DoRegisterPostFlush_BSFaceGenDB

// @f4 0x14067e020  bsmain/BSQueuedResourceCollection.h:249
namespace ns_BSQueuedResourceCollection_ForceLoad_BSFaceGenDB {
void BSQueuedResourceCollection_ProcessBusyHandles_lambda_77ea9c85(void* apThis, void* apOut);

void BSQueuedResourceCollection_ForceLoad_BSFaceGenDB(char* apThis)
{
	char acBuffer[8];
	BSQueuedResourceCollection_ProcessBusyHandles_lambda_77ea9c85(apThis, acBuffer);
	*reinterpret_cast<int*>(apThis + 0x78) = 0;
}
}   // namespace ns_BSQueuedResourceCollection_ForceLoad_BSFaceGenDB

// @f4 0x14067e050  bsmain/BSQueuedResourceCollection.h:182
namespace ns_BSQueuedResourceCollection_GenerateKey_BSFaceGenDB {
extern volatile long IOTask_iStaticCounter;
extern volatile long IOTask_iStaticOffset;

union QueueKey {
    uint64_t value;
    struct { uint16_t sequence; uint16_t serialLow; uint16_t serialHigh; uint8_t type; uint8_t priority; } parts;
};

namespace BSResource { template<class Traits> class EntryDB; }
namespace BSFaceGenDB { namespace TRI { struct DBTraits; } }
template<class Database, unsigned Capacity>
class BSQueuedResourceCollection {
public:
    virtual void GenerateKey();
    QueueKey key;
};

// src: PC_PDB_2019 0x14067e050
template<>
void BSQueuedResourceCollection<BSResource::EntryDB<BSFaceGenDB::TRI::DBTraits>, 2>::GenerateKey() {
    const unsigned int sequence = _InterlockedIncrement(&IOTask_iStaticCounter);
    const unsigned char priority = key.parts.priority;
    const unsigned int serial = _InterlockedIncrement(&IOTask_iStaticOffset);
    key.value = static_cast<unsigned short>(sequence) + ((uint64_t(4) << 48) + ((int64_t(serial) << 16) + (uint64_t(priority) << 56)));
}
}   // namespace ns_BSQueuedResourceCollection_GenerateKey_BSFaceGenDB

// @f4 0x14067e0a0  gamebryo/corelibs/nimain/nigeometrydataiterators.h:424
// src: reasoned name
struct NiGeometryDataIteratorNiPoint3 {
    const NiPoint3* m_pvCurrentPosition;

    void NiGeometryDataIteratorNiPoint3_Get_BSFaceGenManager(NiPoint3* out) const;
};

// Copies the held point out.
void NiGeometryDataIteratorNiPoint3::NiGeometryDataIteratorNiPoint3_Get_BSFaceGenManager(NiPoint3* out) const
{
    *out = *m_pvCurrentPosition;
}

// @f4 0x14067e0c0  gamebryo/corelibs/nimain/nigeometrydataiterators.h:359
struct TargetData
{
    uint32_t val00;
    uint32_t val04;
    uint32_t val08;
};

struct Context
{
    uint64_t base;
    uint64_t array_ptr;
};

extern "C" void NiGeometryDataIteratorNiPoint3_Get_int64(Context* self, uint64_t index, TargetData* out)
{
    uint64_t* array = (uint64_t*)self->array_ptr;
    uint64_t target_addr = self->base + (index * self->array_ptr);

    uint32_t* src = (uint32_t*)target_addr;

    out->val00 = src[0];
    out->val04 = src[1];
    out->val08 = src[2];
}

// @f4 0x14067e0f0  shared/facegen/BSFaceGenModel.h:144
struct BSFaceGenModel {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
    void* GetModelMeshData();
};

void* BSFaceGenModel::GetModelMeshData() {
    return &unk10;
}

// @f4 0x14067e100  bscore/bstlocklessqueue.h:211
// Reasoned: a 256-entry ring; the number of entries between the read (0x800) and write (0x900) positions.
struct BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSFaceGenManager_Ring
{
    int32_t BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSFaceGenManager() const;

    uint8_t  unk00[0x800];
    volatile uint32_t readPos;  // 0x800
    uint8_t  unkPad[0xfc];
    volatile uint32_t writePos; // 0x900
};

int32_t BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSFaceGenManager_Ring::BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSFaceGenManager() const
{
    uint32_t write = writePos;
    uint32_t read = readPos;
    int32_t r = (uint8_t)read;
    int32_t w = (uint8_t)write;
    if (w >= r)
        return w - r;
    return w - r + 0x100;
}

// @f4 0x14067e130  bscore/bstlocklessqueue.h:373
// Reasoned: a 256-entry ring; the number of entries between the read (0x2400) and write (0x2500) positions.
struct BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSFaceGenManager_Ring
{
    int32_t BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSFaceGenManager() const;

    uint8_t  unk00[0x2400];
    volatile uint32_t readPos;  // 0x2400
    uint8_t  unkPad[0xfc];
    volatile uint32_t writePos; // 0x2500
};

int32_t BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSFaceGenManager_Ring::BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSFaceGenManager() const
{
    uint32_t write = writePos;
    uint32_t read = readPos;
    int32_t r = (uint8_t)read;
    int32_t w = (uint8_t)write;
    if (w >= r)
        return w - r;
    return w - r + 0x100;
}

// @f4 0x14067e160  shared/tesforms/character/TESRace.h:788
namespace ns_TESRace_GetWrinkleMapPath {

struct FaceRelatedData {
    char unknown000[0x60];
    BSFixedString WrinkleMapPath;
};

void* BSFixedString_QString(BSFixedString* member);

// src: reasoned name
struct TESRace {
    char unknown000[0x698];
    FaceRelatedData* parts[1];

    void* TESRace_GetWrinkleMapPath(int index);
};

// The value of the indexed part's member, or null when the part is missing.
void* TESRace::TESRace_GetWrinkleMapPath(int aSex)
{
    FaceRelatedData* part = parts[aSex];
    if (part)
        return BSFixedString_QString(&part->WrinkleMapPath);
    return 0;
}
}   // namespace ns_TESRace_GetWrinkleMapPath

// @f4 0x14067e180  gamebryo/corelibs/nimain/BSGeometry.h:231
bool BSGeometry_HasVertexAttribute(uint64_t auiVertexDesc, uint32_t param_edx)
{
    uint64_t mask = 0x40100000000000ULL;
    uint64_t shifted_mask = mask << param_edx;

    return (auiVertexDesc & shifted_mask) != 0;
}

// @f4 0x14067e1a0  bscore/bstlocklessqueue.h:57
// Reasoned: the distance from a to b around a ring of the given (power-of-two) size.
int32_t BSTLocklessQueue_LocklessQueueSize(int32_t a, int32_t b, int32_t size)
{
    int32_t mask = size - 1;
    int32_t from = a & mask;
    int32_t to = b & mask;
    if (to >= from)
        return to - from;
    return to - from + size;
}

// @f4 0x14067e1c0  gamebryo/corelibs/nimain/nitconvertingstrideiterator.h:170
struct ObjectWithValues {
  uint64_t value0;
  uint64_t value8;
};

uint64_t NiTConvertingStrideIterator_NiPoint3_Next(ObjectWithValues *object) {
  uint64_t value = object->value8;
  object->value0 += value;
  return value;
}

// @f4 0x14067e1d0  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager {
// Lock-free ring of 256 pointers: reader reserve and publish cursors, writer publish cursor.  src: reasoned (layout from use; push side 0x140186f80)
struct LockFreePointerRing {
    void* slots[256];
    volatile long readReserveIndex;
    char pad804[0x7c];
    volatile long readIndex;
    char pad884[0x7c];
    volatile long publishIndex;
};

// src: reasoned name (reserves the next published slot, takes and clears its item, then advances the read cursor over cleared slots)
void* PopPointer(LockFreePointerRing* ring)
{
    long reserved = ring->readReserveIndex;
    for (;;) {
        if (reserved == ring->publishIndex)
            return 0;
        if (_InterlockedCompareExchange(&ring->readReserveIndex, reserved + 1, reserved) == reserved)
            break;
        reserved = ring->readReserveIndex;
    }
    void* item = ring->slots[reserved & 0xff];
    ring->slots[reserved & 0xff] = 0;
    long read = ring->readIndex;
    while (!ring->slots[ring->readIndex & 0xff]) {
        if (ring->readIndex == ring->readReserveIndex)
            break;
        if (_InterlockedCompareExchange(&ring->readIndex, read + 1, read) != read)
            break;
        read = ring->readIndex;
    }
    return item;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager

// @f4 0x14067e280  bsmain/BSQueuedResourceCollection.h:244
// Does nothing (an empty override or callback).
void BSQueuedResourceCollection_OnErrorImpl_BSFaceGenDB()
{
}

// @f4 0x14067e290  bscore/BSTObjectArena.h:66
namespace ns_BSTObjectArena_PageEnd_BSFaceGenManager {
struct Obj { char m_pad[1]; };
Obj* BSTObjectArena_PageEnd_BSFaceGenManager(Obj* apPage) { return (Obj*)(apPage + 0x1c00); }
}   // namespace ns_BSTObjectArena_PageEnd_BSFaceGenManager

// @f4 0x14067e2a0  bssystem/BSTMessageQueue.h:298
namespace ns_BSTCommonStaticMessageQueue_Pop_BSFaceGenManager {
void BSTCommonStaticMessageQueue_TryPop_BSFaceGenManager();

void BSTCommonStaticMessageQueue_Pop_BSFaceGenManager(void)
{
    BSTCommonStaticMessageQueue_TryPop_BSFaceGenManager();
    return;
}
}   // namespace ns_BSTCommonStaticMessageQueue_Pop_BSFaceGenManager

// @f4 0x14067e2b0  bscore/bstlocklessqueue.h:354
namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSFaceGenManager {
struct Object;

struct Object
{
    uint8_t pad0[0x1c00];
    unsigned char m8; // +0x8
};

void BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(void*);

void BSTLocklessQueue_ObjQueueBase_Produce_BSFaceGenManager(Object* apArg1)
{
    BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(&apArg1->m8);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_Produce_BSFaceGenManager

// @f4 0x14067e2c0  bssystem/BSTMessageQueue.h:270
namespace ns_BSTCommonStaticMessageQueue_Push_BSFaceGenManager {
// BSFaceGenManager::PendingCustomizationData  // src: PDB 1.10.155
struct PendingCustomizationData;

// BSTLocklessQueue::PtrMultiProdCons<...>::Next  // src: PDB 1.10.155
extern "C" PendingCustomizationData* BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager(unsigned char* arQueue);

// BSFaceGenManager::PendingCustomizationData::PendingCustomizationData  // src: PDB 1.10.155
extern "C" PendingCustomizationData* BSFaceGenManager_PendingCustomizationData_ctor(PendingCustomizationData* apDest, const PendingCustomizationData* apSrc);

// BSTLocklessQueue::PtrMultiProdCons<...>::Add  // src: PDB 1.10.155
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(unsigned char* arQueue, PendingCustomizationData* apNode);

// BSTCommonStaticMessageQueue<PendingCustomizationData,128>  // src: PDB 1.10.155
struct StaticMessageQueue
{
    unsigned char pad[0x3080];
    unsigned char* pLLQueue;
};

// BSTCommonStaticMessageQueue<...>::Push  // src: PDB 1.10.155
extern "C" bool BSTCommonStaticMessageQueue_Push_BSFaceGenManager(StaticMessageQueue* this_, const PendingCustomizationData* aMessage)
{
    unsigned char* queues = this_->pLLQueue;
    PendingCustomizationData* node = BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager(queues + 0x2600);
    bool pushed = node != nullptr;
    if (pushed)
    {
        PendingCustomizationData* placed = node ? BSFaceGenManager_PendingCustomizationData_ctor(node, aMessage) : node;
        BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(this_->pLLQueue + 0x1c00, placed);
    }
    return pushed;
}
}   // namespace ns_BSTCommonStaticMessageQueue_Push_BSFaceGenManager

// @f4 0x14067e340  bssystem/BSTMessageQueue.h:212
struct Inner
{
    unsigned char pad00[0x2400];
    volatile unsigned int f2400;
    unsigned char pad01[0x2500 - 0x2404];
    volatile unsigned int f2500;
};

struct Outer
{
    unsigned char pad00[0x3080];
    Inner* inner;
};

// Wrap-around byte distance from f2400 to f2500 (result in 0..255).
int BSTCommonStaticMessageQueue_QCount(Outer* self)
{
    Inner* p = self->inner;
    int a = p->f2500;
    int b = p->f2400;
    b &= 0xFF;
    a &= 0xFF;
    if (a >= b)
        return a - b;
    return a - b + 256;
}

// @f4 0x14067e370  bscore/BSTObjectArena.h:157
namespace ns_BSTObjectArena_QEmpty_BSFaceGenManager {
// BSTObjectArena_QEmpty_BSFaceGenManager: whether the 32-bit value at +0x30 is zero.
// src: reasoned (name unknown)
struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint32_t value;  // 30

    bool BSTObjectArena_QEmpty_BSFaceGenManager();
};

bool Object::BSTObjectArena_QEmpty_BSFaceGenManager()
{
    return value == 0;
}
}   // namespace ns_BSTObjectArena_QEmpty_BSFaceGenManager

// @f4 0x14067e380  shared/tesforms/character/TESNPC.h:458
namespace ns_TESNPC_QFaceDetails {
class BGSTextureSet;
struct TESNPC {
    char m_pad_0x0[0x248];
    char* pHeadRelatedData;
    void* QFaceDetails();
};

void* TESNPC::QFaceDetails() { return pHeadRelatedData ? *(void**)(pHeadRelatedData + 0x10) : 0; }
}   // namespace ns_TESNPC_QFaceDetails

// @f4 0x14067e3a0  bscore/BSTObjectArena.h:562
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* BSTObjectArena_QFront(UnkObject* self) {
    return self->unk28;
}

// @f4 0x14067e3b0  bscore/BSTObjectArena.h:154
// Stand-in for the pointed-to type until include/ defines it.
struct Owner {
    uint8_t unknown0[48];
    int value;
};

// Reads the value through argument 1.
int BSTObjectArena_QSize_BSFaceGenManager(Owner* p) { return p->value; }

// @f4 0x14067e3c0  shared/tesforms/character/BGSHeadPart.h:131
// Reasoned: bit 5 of the signed flag byte at 0x70.
struct BGSHeadPart_QUseBodyTexture_Object
{
    uint32_t BGSHeadPart_QUseBodyTexture() const;

    uint8_t unk00[0x70];
    char    flags; // 0x70
};

uint32_t BGSHeadPart_QUseBodyTexture_Object::BGSHeadPart_QUseBodyTexture() const
{
    return ((uint32_t)flags & 0x20) >> 5;
}

// @f4 0x14067e3d0  bssystem/BSTSmartPointer.h:468
namespace ns_BSTSmartPointerGamebryoRefCount_BSFaceGenDB_TRI_QueuedHandles_Release {
// A reference-counted object with a virtual destructor; the count lives at +0x30.  src: modding community (BSIntrusiveRefCounted)
struct QueuedHandles {
    virtual ~QueuedHandles();
    char unknown008[0x28];
    volatile long refCount;
};

// Drops one reference to the object.
void BSTSmartPointerGamebryoRefCount_BSFaceGenDB_TRI_QueuedHandles_Release(QueuedHandles* apPtr)
{
    if (apPtr && _InterlockedDecrement(&apPtr->refCount) == 0)
        delete apPtr;
}
}   // namespace ns_BSTSmartPointerGamebryoRefCount_BSFaceGenDB_TRI_QueuedHandles_Release

// @f4 0x14067e3f0  bssystem/BSTSmartPointer.h:428
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;

void BSFaceGenUtils_FaceGenData_dtor();
void MemoryManager_Deallocate(__int64, __int64, int);
void MemoryManager_UpdateInitState(__int64, __int64);

// BSTSmartPointerIntrusiveRefCount<BSFaceGenUtils::FaceGenData>::Release  // src: PDB 1.10.155
void BSTSmartPointerIntrusiveRefCount_BSFaceGenUtils_FaceGenData_Release(long* apPtr)
{
    if (apPtr != nullptr && _InterlockedDecrement(apPtr) == 0)
    {
        BSFaceGenUtils_FaceGenData_dtor();
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState((__int64)&MemoryManager_Instance_cbuffer, (__int64)&MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate((__int64)&MemoryManager_Instance_cbuffer, (__int64)apPtr, 0);
    }
}

// @f4 0x14067e480  bscore/BSTObjectArena.h:105
namespace ns_BSTObjectArena_RemoveHeadPage_BSFaceGenManager {
// BSTObjectArena<BSFaceGenManager::PendingCustomizationData,BSTObjectArenaHeapAlloc,128>::RemoveHeadPage  // src: PDB 1.10.155

void Deallocate(__int64, __int64);  // BSTObjectArenaHeapAlloc::Deallocate


// Arena of 128 PendingCustomizationData objects per page; the page links its next page after the buffer.
struct BSTObjectArena : public BSTObjectArenaHeapAlloc
{
    struct Page
    {
        char cBuffer[0x1c00];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30

    void RemoveHeadPage(bool abFreeMemory);
};

void BSTObjectArena::RemoveHeadPage(bool abFreeMemory)
{
    Page* pHead = this->pHead;
    Page* pNext = pHead->pNext;
    if (pHead == this->pCurr)
    {
        this->ppTail = (Page**)this;
        this->pCurrAddPos = nullptr;
        this->pCurrHeadPos = nullptr;
        this->pCurr = nullptr;
    }
    else
    {
        this->pCurrHeadPos = (char*)pNext;
    }
    if (abFreeMemory)
    {
        this->Deallocate(pHead);
        this->pHead = pNext;
    }
    else
    {
        pHead->pNext = this->pAvail;
        Page* oldHead = this->pHead;
        this->pHead = pNext;
        this->pAvail = oldHead;
    }
}
}   // namespace ns_BSTObjectArena_RemoveHeadPage_BSFaceGenManager

// @f4 0x14067e500  bscore/BSTObjectArena.h:72
namespace ns_BSTObjectArena_Reserve_BSFaceGenManager {
// Arena block: next link stored at +0x1c00 (total 0x1c08 bytes).
struct Blk132 {
    char pad1[0x1C00];      // Q4 debt
    Blk132* next;           // +0x1c00
};

extern void* BSTObjectArenaHeapAlloc_Allocate(void*, size_t);

// Stand-in (Q5 flagged until include/ has the class).
class Cls {
public:
    char pad1[8];           // Q4 debt (0x00-0x07)
    Blk132** f08;           // +0x08 tail-link pointer
    Blk132* f10;            // +0x10 current block
    Blk132* f18;            // +0x18 freelist head
    void* f20;              // +0x20 cursor
    void* f28;              // +0x28 first block
    uint32_t f30;           // +0x30 count

    void* BSTObjectArena_Reserve_BSFaceGenManager();
};

void* Cls::BSTObjectArena_Reserve_BSFaceGenManager()
{
    if (f10 == 0 || f20 == (void*)((char*)f10 + 0x1c00)) {
        Blk132* b = f18;
        if (b) {
            f18 = b->next;
        } else {
            b = (Blk132*)BSTObjectArenaHeapAlloc_Allocate(this, sizeof(Blk132));
        }
        if (b) {
            b->next = 0;
            *f08 = b;
            f08 = &b->next;
        }
        f10 = b;
        f20 = b;
        if (f28 == 0) {
            f28 = b;
        }
    }
    void* cur = f20;
    f30++;
    f20 = (char*)cur + 0x38;
    return cur;
}
}   // namespace ns_BSTObjectArena_Reserve_BSFaceGenManager

// @f4 0x14067e640  bssystem/BSTMessageQueue.h:279
namespace ns_BSTCommonStaticMessageQueue_TryPop_BSFaceGenManager {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager(void* ring);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(void* ring, void* ptr);
extern "C" void BSFaceGenManager_PendingCustomizationData_operator_assign(void* a, void* b);
extern "C" void BSFaceGenManager_PendingCustomizationData_dtor(void* a);

struct Cls {
    uint8_t unk00[0x3080];
    uint8_t* unk3080;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPop_BSFaceGenManager(Cls* self, void* aMessage)
{
    void* rbx;
    if (self->unk3080 != nullptr) {
        rbx = BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager(self->unk3080 + 0x1c00);
    } else {
        rbx = nullptr;
    }
    bool dil = rbx != nullptr;
    if (dil) {
        BSFaceGenManager_PendingCustomizationData_operator_assign(aMessage, rbx);
        BSFaceGenManager_PendingCustomizationData_dtor(rbx);
        BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(self->unk3080 + 0x2600, rbx);
    }
    return dil;
}
}   // namespace ns_BSTCommonStaticMessageQueue_TryPop_BSFaceGenManager

// @f4 0x14067e6d0  bssystem/BSTMessageQueue.h:253
namespace ns_BSTCommonStaticMessageQueue_TryPush_BSFaceGenManager {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager(void* self);
extern "C" void* BSFaceGenManager_PendingCustomizationData_ctor(void* self, void* arg);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(void* self, void* arg);

struct Cls {
    uint8_t unk00[0x3080];
    uint8_t* unk3080;
};

extern "C" bool BSTCommonStaticMessageQueue_TryPush_BSFaceGenManager(Cls* self, void* aMessage)
{
    void* rax = BSTLocklessQueue_PtrMultiProdCons_Next_BSFaceGenManager(self->unk3080 + 0x2600);
    bool bl = rax != nullptr;
    if (bl) {
        if (rax != nullptr) {
            rax = BSFaceGenManager_PendingCustomizationData_ctor(rax, aMessage);
        }
        BSTLocklessQueue_PtrMultiProdCons_Add_BSFaceGenManager(self->unk3080 + 0x1c00, rax);
    }
    return bl;
}
}   // namespace ns_BSTCommonStaticMessageQueue_TryPush_BSFaceGenManager

// @f4 0x142a532c0  bsmain/bspointerhandlemanager.h:615
namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager {
extern unsigned char BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[];
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager();
int atexit_atonexit(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_atonexit(atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager);
}
}   // namespace ns_init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager

// @f4 0x142a532f0  bsmain/bspointerhandlemanager.h:614
extern uint8_t BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock_BSFaceGenManager(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleManagerLock);
}

// @f4 0x142a53300  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager

// @f4 0x142a53310  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSFaceGenManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSFaceGenManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSFaceGenManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSFaceGenManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSFaceGenManager

// @f4 0x142a53320  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager

// @f4 0x142a53330  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager

// @f4 0x142a53340  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager

// @f4 0x142a53350  bsresource/bsresourcestreamer.h:162
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenManager);
}

// @f4 0x142a53360  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager

// @f4 0x142a53370  bsresource/bsresourcestreamer.h:162
namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager {
extern uint8_t atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager;
void* atexit_atonexit(void*);

void* init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager(void) {
    return atexit_atonexit(&atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager);
}
}   // namespace ns_init_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager

// @f4 0x142a53380  shared/facegen/BSFaceGenManager.cpp:80
namespace ns_init_BSFaceGenManager_bApplyWrinkles {
extern __declspec(thread) uint32_t etMemContextS; // per-thread memory context id

class StaticObjectRegistry
{
public:
    virtual ~StaticObjectRegistry();
    virtual void Register(void* object);
};

extern StaticObjectRegistry* SettingT_INISettingCollection_pCollection;
extern char BSFaceGenManager_bApplyWrinkles[];

void SettingT_INISettingCollection_InitCollection();
void atexit_BSFaceGenManager_bApplyWrinkles();
int atexit_atonexit(void (*function)());

// Static initializer: registers a global object under memory context 0x63, then schedules its exit-time cleanup.
void init_BSFaceGenManager_bApplyWrinkles()
{
    uint32_t savedContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(BSFaceGenManager_bApplyWrinkles);
    etMemContextS = savedContext;
    atexit_atonexit(atexit_BSFaceGenManager_bApplyWrinkles);
}
}   // namespace ns_init_BSFaceGenManager_bApplyWrinkles

// @f4 0x142a533e0  shared/facegen/BSFaceGenManager.cpp:73
namespace ns_init_BSFaceGenManager_bDisableCustomFaceGeneration {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bDisableCustomFaceGeneration;   // INISetting "bDisableCustomFaceGeneration:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFaceGenManager_bDisableCustomFaceGeneration();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bDisableCustomFaceGeneration:General": registers it with the INISettingCollection.
// src: STRING "bDisableCustomFaceGeneration:General" (the key of the setting at BSFaceGenManager_bDisableCustomFaceGeneration)
void InitINISetting_bDisableCustomFaceGeneration_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_bDisableCustomFaceGeneration);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFaceGenManager_bDisableCustomFaceGeneration);
}
}   // namespace ns_init_BSFaceGenManager_bDisableCustomFaceGeneration

// @f4 0x142a53440  shared/facegen/BSFaceGenManager.cpp:92
namespace ns_init_BSFaceGenManager_bLoadBackgroundFaceGen {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bLoadBackgroundFaceGen;   // INISetting "bLoadBackgroundFaceGen:BackgroundLoad"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFaceGenManager_bLoadBackgroundFaceGen();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bLoadBackgroundFaceGen:BackgroundLoad": registers it with the INISettingCollection.
// src: STRING "bLoadBackgroundFaceGen:BackgroundLoad" (the key of the setting at BSFaceGenManager_bLoadBackgroundFaceGen)
void InitINISetting_bLoadBackgroundFaceGen_BackgroundLoad()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_bLoadBackgroundFaceGen);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFaceGenManager_bLoadBackgroundFaceGen);
}
}   // namespace ns_init_BSFaceGenManager_bLoadBackgroundFaceGen

// @f4 0x142a534a0  shared/facegen/BSFaceGenManager.cpp:79
namespace ns_init_BSFaceGenManager_bUseCustomizationMorphs {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseCustomizationMorphs;   // INISetting "bUseCustomizationMorphs:FaceGen"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFaceGenManager_bUseCustomizationMorphs();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseCustomizationMorphs:FaceGen": registers it with the INISettingCollection.
// src: STRING "bUseCustomizationMorphs:FaceGen" (the key of the setting at BSFaceGenManager_bUseCustomizationMorphs)
void InitINISetting_bUseCustomizationMorphs_FaceGen()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_bUseCustomizationMorphs);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFaceGenManager_bUseCustomizationMorphs);
}
}   // namespace ns_init_BSFaceGenManager_bUseCustomizationMorphs

// @f4 0x142a53500  shared/facegen/BSFaceGenManager.cpp:77
namespace ns_init_BSFaceGenManager_bUseEyeEnvMapping {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseEyeEnvMapping;   // INISetting "bUseEyeEnvMapping:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFaceGenManager_bUseEyeEnvMapping();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseEyeEnvMapping:General": registers it with the INISettingCollection.
// src: STRING "bUseEyeEnvMapping:General" (the key of the setting at BSFaceGenManager_bUseEyeEnvMapping)
void InitINISetting_bUseEyeEnvMapping_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_bUseEyeEnvMapping);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFaceGenManager_bUseEyeEnvMapping);
}
}   // namespace ns_init_BSFaceGenManager_bUseEyeEnvMapping

// @f4 0x142a53560  shared/facegen/BSFaceGenManager.cpp:72
namespace ns_init_BSFaceGenManager_bUseFaceGenPreprocessedHeads {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseFaceGenPreprocessedHeads;   // INISetting "bUseFaceGenPreprocessedHeads:General"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFaceGenManager_bUseFaceGenPreprocessedHeads();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseFaceGenPreprocessedHeads:General": registers it with the INISettingCollection.
// src: STRING "bUseFaceGenPreprocessedHeads:General" (the key of the setting at BSFaceGenManager_bUseFaceGenPreprocessedHeads)
void InitINISetting_bUseFaceGenPreprocessedHeads_General()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_bUseFaceGenPreprocessedHeads);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFaceGenManager_bUseFaceGenPreprocessedHeads);
}
}   // namespace ns_init_BSFaceGenManager_bUseFaceGenPreprocessedHeads

// @f4 0x142a535c0  shared/facegen/BSFaceGenManager.cpp:76


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseMultiThreadedFaceGen;   // INISetting "bUseMultiThreadedFaceGen:BackgroundLoad"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFaceGenManager_bUseMultiThreadedFaceGen();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseMultiThreadedFaceGen:BackgroundLoad": registers it with the INISettingCollection.
// src: STRING "bUseMultiThreadedFaceGen:BackgroundLoad" (the key of the setting at BSFaceGenManager_bUseMultiThreadedFaceGen)
void InitINISetting_bUseMultiThreadedFaceGen_BackgroundLoad()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_bUseMultiThreadedFaceGen);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFaceGenManager_bUseMultiThreadedFaceGen);
}

// @f4 0x142a53620  shared/facegen/BSFaceGenManager.cpp:78
namespace ns_init_BSFaceGenManager_bUseRaceMorph {


extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_INISettingCollection_pCollection;   // the INISettingCollection singleton
extern Setting BSFaceGenManager_bUseRaceMorph;   // INISetting "bUseRaceMorph:FaceGen"
void SettingT_INISettingCollection_InitCollection();   // creates the INISettingCollection singleton on first use
void atexit_BSFaceGenManager_bUseRaceMorph();   // the setting's atexit destructor
int atexit_atonexit(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bUseRaceMorph:FaceGen": registers it with the INISettingCollection.
// src: STRING "bUseRaceMorph:FaceGen" (the key of the setting at BSFaceGenManager_bUseRaceMorph)
void InitINISetting_bUseRaceMorph_FaceGen()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Add(&BSFaceGenManager_bUseRaceMorph);
    etMemContextS = uiSaved;
    atexit_atonexit(atexit_BSFaceGenManager_bUseRaceMorph);
}
}   // namespace ns_init_BSFaceGenManager_bUseRaceMorph

// @f4 0x142a53760  shared/facegen/BSFaceGenManager.cpp:85
namespace ns_init_BSFaceGenManager_uiNumActorsAllowedToMorph {
struct Registration;
struct Registry
{
    virtual void Clear();
    virtual void Register(Registration* entry);
};

extern Registry* SettingT_INISettingCollection_pCollection;
extern Registration BSFaceGenManager_uiNumActorsAllowedToMorph;
extern __declspec(thread) int32_t etMemContextS;

void SettingT_INISettingCollection_InitCollection();
void atexit_BSFaceGenManager_uiNumActorsAllowedToMorph();
void atexit_atonexit(void (*cleanup)());

void init_BSFaceGenManager_uiNumActorsAllowedToMorph()
{
    const int32_t previousContext = etMemContextS;
    etMemContextS = 0x63;
    SettingT_INISettingCollection_InitCollection();
    SettingT_INISettingCollection_pCollection->Register(&BSFaceGenManager_uiNumActorsAllowedToMorph);
    etMemContextS = previousContext;
    atexit_atonexit(atexit_BSFaceGenManager_uiNumActorsAllowedToMorph);
}
}   // namespace ns_init_BSFaceGenManager_uiNumActorsAllowedToMorph

// @f4 0x142a537c0  bscore/bscoremath.h:47
namespace ns_init_DEG_15_BSFaceGenManager {
extern float DEG_1_BSFaceGenManager;
extern float real_41700000;
extern float DEG_15_BSFaceGenManager;

void init_DEG_15_BSFaceGenManager()
{
	DEG_15_BSFaceGenManager = real_41700000 * DEG_1_BSFaceGenManager;
}
}   // namespace ns_init_DEG_15_BSFaceGenManager

// @f4 0x142a537e0  bscore/bscoremath.h:44
namespace ns_init_DEG_1_BSFaceGenManager {
extern float DEG_TO_RAD_BSFaceGenManager;
extern float DEG_1_BSFaceGenManager;

void init_DEG_1_BSFaceGenManager()
{
    DEG_1_BSFaceGenManager = DEG_TO_RAD_BSFaceGenManager;
}
}   // namespace ns_init_DEG_1_BSFaceGenManager

// @f4 0x142a53800  bsanimation/BSSubGraphDataTypes.h:71
extern unsigned char EmptyIdentifierSC_BSFaceGenManager[];
void SubgraphIdentifier_ctor_uint64(void* apData, int aiValue);

void init_SubgraphDataUtils_EmptyIdentifierSC_BSFaceGenManager()
{
	SubgraphIdentifier_ctor_uint64(EmptyIdentifierSC_BSFaceGenManager, 0);
}

// @f4 0x142a53810  shared/facegen/BSFaceGenManager.cpp:566
namespace ns_init_HeadModelArgs {
extern unsigned char HeadModelArgs_bPrepareAfterLoad;
void atexit_atonexit(void (*)());
void atexit_HeadModelArgs();

void init_HeadModelArgs()
{
    HeadModelArgs_bPrepareAfterLoad = (HeadModelArgs_bPrepareAfterLoad & 0xea) | 0x2a;
    atexit_atonexit(atexit_HeadModelArgs);
}
}   // namespace ns_init_HeadModelArgs

// @f4 0x142a53830  shared/facegen/BSFaceGenManager.cpp:1039
namespace ns_init_UpdateLock_BSFaceGenManager {
extern uint8_t atexit_UpdateLock;
void* atexit_atonexit(void*);

void* init_UpdateLock_BSFaceGenManager(void) {
    return atexit_atonexit(&atexit_UpdateLock);
}
}   // namespace ns_init_UpdateLock_BSFaceGenManager

// @f4 0x142a53960  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_BSFaceGenManager {
extern float fHk2BSScaleSC_BSFaceGenManager;
extern float fBS2HkScaleSC_BSFaceGenManager;

float init_bhkConvert_fBS2HkScaleSC_BSFaceGenManager()
{
    fBS2HkScaleSC_BSFaceGenManager = 1.0f / fHk2BSScaleSC_BSFaceGenManager;
    return 1.0f / fHk2BSScaleSC_BSFaceGenManager;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_BSFaceGenManager

// @f4 0x142a53980  bspathfinding/MovementDefines.h:247
extern float DEG_15_BSFaceGenManager;
extern float fMaxAngleToConsiderForwardC_BSFaceGenManager;

void init_Movement_Constants_fMaxAngleToConsiderForwardC_BSFaceGenManager()
{
    fMaxAngleToConsiderForwardC_BSFaceGenManager = DEG_15_BSFaceGenManager;
}

// @f4 0x142a539a0  bsanimation/AnimationSpeedInformation.h:148
namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenManager {
extern float DEG_15_BSFaceGenManager;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenManager;

void init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenManager()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenManager = DEG_15_BSFaceGenManager;
}
}   // namespace ns_init_AnimationSpeedInformationConstants_fMaxDirectionAngleDifferenceToDetermineAlignedSC_BSFaceGenManager

// @f4 0x142a539c0  bspathfinding/MovementDefines.h:205
namespace ns_init_Movement_Constants_fSmallAngleS_BSFaceGenManager {
extern float DEG_1_BSFaceGenManager;
extern float fSmallAngleS_BSFaceGenManager;

void init_Movement_Constants_fSmallAngleS_BSFaceGenManager()
{
    fSmallAngleS_BSFaceGenManager = DEG_1_BSFaceGenManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleS_BSFaceGenManager

// @f4 0x142a539e0  bspathfinding/MovementDefines.h:208
namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSFaceGenManager {
extern float DEG_1_BSFaceGenManager;
extern float fSmallAngleSpeedS_BSFaceGenManager;

void init_Movement_Constants_fSmallAngleSpeedS_BSFaceGenManager()
{
    fSmallAngleSpeedS_BSFaceGenManager = DEG_1_BSFaceGenManager;
}
}   // namespace ns_init_Movement_Constants_fSmallAngleSpeedS_BSFaceGenManager

// @f4 0x142a53a00  bshavok/bhkconvert.h:61
namespace ns_init_bhkConvert_vBS2HkScaleSC_BSFaceGenManager {
extern float fBS2HkScaleSC_BSFaceGenManager;
extern float vBS2HkScaleSC_BSFaceGenManager;
extern float vBS2HkScaleSC_m128_f32_1_BSFaceGenManager;
extern float vBS2HkScaleSC_m128_f32_2_BSFaceGenManager;

void init_bhkConvert_vBS2HkScaleSC_BSFaceGenManager()
{
	vBS2HkScaleSC_BSFaceGenManager = fBS2HkScaleSC_BSFaceGenManager;
	vBS2HkScaleSC_m128_f32_1_BSFaceGenManager = fBS2HkScaleSC_BSFaceGenManager;
	vBS2HkScaleSC_m128_f32_2_BSFaceGenManager = fBS2HkScaleSC_BSFaceGenManager;
}
}   // namespace ns_init_bhkConvert_vBS2HkScaleSC_BSFaceGenManager

// @f4 0x142a53a30  bshavok/bhkconvert.h:55
namespace ns_init_bhkConvert_vHk2BSScaleSC_BSFaceGenManager {
extern float fHk2BSScaleSC_BSFaceGenManager;
extern float vHk2BSScaleSC_BSFaceGenManager;
extern float vHk2BSScaleSC_m128_f32_1_BSFaceGenManager;
extern float vHk2BSScaleSC_m128_f32_2_BSFaceGenManager;

void init_bhkConvert_vHk2BSScaleSC_BSFaceGenManager()
{
	vHk2BSScaleSC_BSFaceGenManager = fHk2BSScaleSC_BSFaceGenManager;
	vHk2BSScaleSC_m128_f32_1_BSFaceGenManager = fHk2BSScaleSC_BSFaceGenManager;
	vHk2BSScaleSC_m128_f32_2_BSFaceGenManager = fHk2BSScaleSC_BSFaceGenManager;
}
}   // namespace ns_init_bhkConvert_vHk2BSScaleSC_BSFaceGenManager

// @f4 0x142bb6f70
namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager {
// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_0_spPointer_m_pObject[0x200000];

// At exit: release every entry of the handle table, last to first.
void atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager()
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
}   // namespace ns_atexit_BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries_BSFaceGenManager

// @f4 0x142bb6fd0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSStaticTriShapeDB_BSFaceGenManager

// @f4 0x142bb6fe0
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BGSTerrainVisibilityData_BSFaceGenManager()
{
}

// @f4 0x142bb6ff0
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSAnimationDBData_BSFaceGenManager

// @f4 0x142bb7000
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_LipSynchAnim_BSFaceGenManager

// @f4 0x142bb7010
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSPrecomputedVisibility_BSFaceGenManager

// @f4 0x142bb7020
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_FG_BSFaceGenManager

// @f4 0x142bb7030
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_BSTSmartPointer_BSFaceGenDB_TRI_BSFaceGenManager

// @f4 0x142bb7040
namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager()
{
}
}   // namespace ns_atexit_BSResource_StreamerTraits_MaxKeyValue_NiPointer_BSFaceGenManager

// @f4 0x142bb7050
namespace ns_atexit_BSFaceGenManager_bApplyWrinkles {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bApplyWrinkles:FaceGen".
extern SettingT<INISettingCollection> BSFaceGenManager_bApplyWrinkles;

// Exit-time destructor of the INI setting "bApplyWrinkles:FaceGen".  src: STRING "bApplyWrinkles:FaceGen" (the setting's key)
void DestroyINISetting_bApplyWrinkles_FaceGen()
{
    BSFaceGenManager_bApplyWrinkles.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bApplyWrinkles

// @f4 0x142bb7090
namespace ns_atexit_BSFaceGenManager_bDisableCustomFaceGeneration {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bDisableCustomFaceGeneration:General".
extern SettingT<INISettingCollection> BSFaceGenManager_bDisableCustomFaceGeneration;

// Exit-time destructor of the INI setting "bDisableCustomFaceGeneration:General".  src: STRING "bDisableCustomFaceGeneration:General" (the setting's key)
void DestroyINISetting_bDisableCustomFaceGeneration_General()
{
    BSFaceGenManager_bDisableCustomFaceGeneration.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bDisableCustomFaceGeneration

// @f4 0x142bb70d0
namespace ns_atexit_BSFaceGenManager_bLoadBackgroundFaceGen {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bLoadBackgroundFaceGen:BackgroundLoad".
extern SettingT<INISettingCollection> BSFaceGenManager_bLoadBackgroundFaceGen;

// Exit-time destructor of the INI setting "bLoadBackgroundFaceGen:BackgroundLoad".  src: STRING "bLoadBackgroundFaceGen:BackgroundLoad" (the setting's key)
void DestroyINISetting_bLoadBackgroundFaceGen_BackgroundLoad()
{
    BSFaceGenManager_bLoadBackgroundFaceGen.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bLoadBackgroundFaceGen

// @f4 0x142bb7110
namespace ns_atexit_BSFaceGenManager_bUseCustomizationMorphs {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseCustomizationMorphs:FaceGen".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseCustomizationMorphs;

// Exit-time destructor of the INI setting "bUseCustomizationMorphs:FaceGen".  src: STRING "bUseCustomizationMorphs:FaceGen" (the setting's key)
void DestroyINISetting_bUseCustomizationMorphs_FaceGen()
{
    BSFaceGenManager_bUseCustomizationMorphs.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bUseCustomizationMorphs

// @f4 0x142bb7150
namespace ns_atexit_BSFaceGenManager_bUseEyeEnvMapping {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseEyeEnvMapping:General".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseEyeEnvMapping;

// Exit-time destructor of the INI setting "bUseEyeEnvMapping:General".  src: STRING "bUseEyeEnvMapping:General" (the setting's key)
void DestroyINISetting_bUseEyeEnvMapping_General()
{
    BSFaceGenManager_bUseEyeEnvMapping.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bUseEyeEnvMapping

// @f4 0x142bb7190
namespace ns_atexit_BSFaceGenManager_bUseFaceGenPreprocessedHeads {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseFaceGenPreprocessedHeads:General".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseFaceGenPreprocessedHeads;

// Exit-time destructor of the INI setting "bUseFaceGenPreprocessedHeads:General".  src: STRING "bUseFaceGenPreprocessedHeads:General" (the setting's key)
void DestroyINISetting_bUseFaceGenPreprocessedHeads_General()
{
    BSFaceGenManager_bUseFaceGenPreprocessedHeads.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bUseFaceGenPreprocessedHeads

// @f4 0x142bb71d0
namespace ns_atexit_BSFaceGenManager_bUseMultiThreadedFaceGen {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseMultiThreadedFaceGen:BackgroundLoad".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseMultiThreadedFaceGen;

// Exit-time destructor of the INI setting "bUseMultiThreadedFaceGen:BackgroundLoad".  src: STRING "bUseMultiThreadedFaceGen:BackgroundLoad" (the setting's key)
void DestroyINISetting_bUseMultiThreadedFaceGen_BackgroundLoad()
{
    BSFaceGenManager_bUseMultiThreadedFaceGen.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bUseMultiThreadedFaceGen

// @f4 0x142bb7210
namespace ns_atexit_BSFaceGenManager_bUseRaceMorph {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "bUseRaceMorph:FaceGen".
extern SettingT<INISettingCollection> BSFaceGenManager_bUseRaceMorph;

// Exit-time destructor of the INI setting "bUseRaceMorph:FaceGen".  src: STRING "bUseRaceMorph:FaceGen" (the setting's key)
void DestroyINISetting_bUseRaceMorph_FaceGen()
{
    BSFaceGenManager_bUseRaceMorph.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_bUseRaceMorph

// @f4 0x142bb7250
namespace ns_atexit_BSFaceGenManager_fLodDistance {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fLodDistance:LOD".
extern SettingT<INISettingCollection> BSFaceGenManager_fLodDistance;

// Exit-time destructor of the INI setting "fLodDistance:LOD".  src: STRING "fLodDistance:LOD" (the setting's key)
void DestroyINISetting_fLodDistance_LOD()
{
    BSFaceGenManager_fLodDistance.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_fLodDistance

// @f4 0x142bb7290
namespace ns_atexit_BSFaceGenManager_fTalkingDistance {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "fTalkingDistance:LOD".
extern SettingT<INISettingCollection> BSFaceGenManager_fTalkingDistance;

// Exit-time destructor of the INI setting "fTalkingDistance:LOD".  src: STRING "fTalkingDistance:LOD" (the setting's key)
void DestroyINISetting_fTalkingDistance_LOD()
{
    BSFaceGenManager_fTalkingDistance.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_fTalkingDistance

// @f4 0x142bb72d0
namespace ns_atexit_BSFaceGenManager_uiNumActorsAllowedToMorph {
class Setting;

void SettingT_INISettingCollection_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection INI settings register with.  src: RTTI; virtual order: modding community
class INISettingCollection {
public:
    virtual ~INISettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern INISettingCollection* SettingT_INISettingCollection_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_INISettingCollection_InitCollection();
        SettingT_INISettingCollection_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The INI setting "uiNumActorsAllowedToMorph:FaceGen".
extern SettingT<INISettingCollection> BSFaceGenManager_uiNumActorsAllowedToMorph;

// Exit-time destructor of the INI setting "uiNumActorsAllowedToMorph:FaceGen".  src: STRING "uiNumActorsAllowedToMorph:FaceGen" (the setting's key)
void DestroyINISetting_uiNumActorsAllowedToMorph_FaceGen()
{
    BSFaceGenManager_uiNumActorsAllowedToMorph.~SettingT();
}
}   // namespace ns_atexit_BSFaceGenManager_uiNumActorsAllowedToMorph

// @f4 0x142bb7310
namespace ns_atexit_HeadModelArgs {
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_HeadModelArgs()
{
}
}   // namespace ns_atexit_HeadModelArgs

// @f4 0x142bb7320
// Same code as 0x140043a30 (matched). Original name unknown.

void atexit_UpdateLock()
{
}

// @f4 0x142bb73f0
namespace ns_atexit_lambda_b137e7bb_operator_nodeName {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char nodeName;
void BSFixedString_dtor(void *object);

void atexit_lambda_b137e7bb_operator_nodeName() { BSFixedString_dtor(&nodeName); }
}   // namespace ns_atexit_lambda_b137e7bb_operator_nodeName
