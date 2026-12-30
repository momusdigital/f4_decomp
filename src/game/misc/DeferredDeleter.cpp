// Functions of game/misc/DeferredDeleter in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "NiRefObject.h"
#include <type_traits>
#include <intrin.h>
#include "BSSpinLock.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <string.h>
#include <stdint.h>
#include <cstdint>
#include <Windows.h>
#include "MemoryManager.h"
#include "shared/Bucket.h"
#include "shared/ConstructedObject.h"
#include "shared/ManagedObject.h"
#include "shared/OwnedRef.h"
#include "shared/RefCounted.h"
#include "shared/SavedContext.h"
#include "shared/IGCQueue.h"
#include "shared/Part.h"
#include "shared/Sink.h"
#include "BSTSingletonImplicit.h"
#include "BSTSingletonSDM.h"
#include "TESObjectREFR.h"
#include "types/BINKTEXTURESET.h"
#include "types/MovieResource.h"
#include "shared/BSPrecisionTimer.h"
#include "types/MuzzleFlash.h"
#include "types/BSTempEffect.h"
#include "types/PositionPlayerEvent.h"
#include "shared/BSTObjectArenaHeapAlloc.h"
#include "types/BSAnimationGraphManager.h"

// @f4 0x140d24120  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DeferredDeleter_lambda_3917b636_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_Streamer_RescheduleEntry_NiNode(void* apList, void* apObject, unsigned int auiValue);

bool DeferredDeleter_lambda_3917b636_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_NiNode(BSTSingletonSDMBase_pinstanceS_BSModelDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DeferredDeleter_lambda_3917b636_operator_call

// @f4 0x140d24170  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DeferredDeleter_lambda_4b841932_operator_call {
struct Asset
{
    void* vtable;
    uint32_t resourceMetadata;
    volatile uint32_t referenceState;
};

struct AssetRegistry
{
    void* registryState;
};

struct AssetManager
{
    std::aligned_storage<0x100, 8>::type managerState;
    AssetRegistry registry;
};

extern AssetManager* BSTSingletonSDMBase_pinstanceS_BSModelDB;
void BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(AssetRegistry* registry, Asset* asset);

bool DeferredDeleter_lambda_4b841932_operator_call(const void*, Asset* const& aHandle)
{
    Asset* asset = aHandle;
    AssetManager* manager = BSTSingletonSDMBase_pinstanceS_BSModelDB;
    const uint32_t kind = asset->referenceState & 0x70000000u;
    if (kind == 0x10000000u || kind == 0x20000000u)
    {
        BSResource_EntryDBBase_ForceLoadEntry_BSModelDB(&manager->registry, asset);
        (void)asset->referenceState;
    }
    return true;
}
}   // namespace ns_DeferredDeleter_lambda_4b841932_operator_call

// @f4 0x140d241c0  game/misc/DeferredDeleter.cpp:713
namespace ns_DeferredDeleter_Add_BSPointerHandle {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct NiRefObject;

struct Object
{
    uint8_t pad0[0x14];
    int m14; // +0x14
    uint8_t pad18[0xe8];
    void* m100; // +0x100
};

struct Object2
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
    virtual void* SetFormID(int, unsigned char);
    uint8_t pad8[0x8];
    unsigned int iFormFlags; // +0x10
    int iFormID; // +0x14
    unsigned char m18; // +0x18
    uint8_t pad19[0x1];
    unsigned char cFormType; // +0x1a
    uint8_t pad1b[0xd5];
    void* mf0; // +0xf0
};

struct Object3
{
    int m0; // +0x0
};

struct Object4
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object5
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


extern Object4* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
extern void* BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy;
void* BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(void*, void*);
void* ExtraDataList_CleanUpLinkedRefs(void*, void*, unsigned char);
void* BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(void*);
void* TESForm_RemoveFromDataStructures(void*);
Object3* TESObjectREFR_GetHandle(void*, void*);
void* TESObjectREFR_Events_SendFormDeleteEvent(int);
void* TESObjectREFR_CleanUpNewSpecialRef(void*);
void* TESNPC_ClearUniqueActor(void*);
void* IDDQueueCollection_AddToQueue_BSPointerHandle(void*, Object3*, void*);
unsigned char Actor_IsUnique(void*);
void* BSPreCulledObjects_UpdateIDto3DMap(int, int);

void DeferredDeleter_Add_BSPointerHandle(void* ahRef)
{
    Object* spref;
    int tmp2;
    spref = 0;
    BSPointerHandleManagerInterface_GetSmartPointer_BGSAIWorldLocationPrimitive_2(ahRef, &spref);
    void* value22 = 0;
    void* value23 = spref;
    if (spref != 0)
    {
        void* value17 = 0;
        Object5* value18 = (Object5*)spref;
        if (spref->m14 != 0)
        {
            Object2* value2 = (Object2*)spref;
            ExtraDataList_CleanUpLinkedRefs(spref->m100, spref, 1);
            TESObjectREFR_CleanUpNewSpecialRef(value2);
            if (value2->mf0 != 0)
            {
                if ((((uint8_t)(value2->iFormFlags >> 14) & 1)) == 0)
                {
                    BSPreCulledObjects_UpdateIDto3DMap(value2->iFormID, 0);
                }
            }
            void* value9 = (value2->cFormType == 0x41 ? value2 : 0);
            if ((value2->cFormType == 0x41 ? value2 : 0) != 0)
            {
                void* value6 = (value2->cFormType == 0x41 ? value2 : 0);
                unsigned char result5 = Actor_IsUnique((value2->cFormType == 0x41 ? value2 : 0));
                if (result5 != 0)
                {
                    TESNPC_ClearUniqueActor(value6);
                }
                value9 = value6;
            }
            if ((((uint8_t)(value2->iFormFlags >> 14) & 1)) == 0 && (value2->m18 & 1) != 0)
            {
                TESObjectREFR_Events_SendFormDeleteEvent(value2->iFormID);
            }
            BSPointerHandleManagerInterface_TESObjectREFR_HandleManager_Destroy_TESDataHandler(ahRef);
            TESForm_RemoveFromDataStructures(value2);
            value2->SetFormID(0, 1);
            Object4* value14 = BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
            Object3* result11 = (Object3*)(TESObjectREFR_GetHandle(value2, &tmp2));
            if (result11->m0 != 0)
            {
                IDDQueueCollection_AddToQueue_BSPointerHandle(&value14->m8, result11, BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy);
            }
            value17 = value14;
            value18 = (Object5*)value2;
        }
        NiRefObject* sub = (NiRefObject*)&value18->m20;
        long result13 = _InterlockedExchangeAdd((long*)&sub->m_uiRefCount, -1);
        if (((result13 - 1) & 0x3ff) == 0)
        {
            sub->DeleteThis();
        }
        value22 = value17;
        value23 = value18;
    }
}
}   // namespace ns_DeferredDeleter_Add_BSPointerHandle

// @f4 0x140d242f0  game/misc/DeferredDeleter.cpp:771
namespace ns_DeferredDeleter_Add_TESBoundObject {
class TESBoundObject;
extern void* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
void DDQueueCollection_Add_TESBoundObject(void*, void*);

void DeferredDeleter_Add_TESBoundObject(TESBoundObject* apObject)
{
    DDQueueCollection_Add_TESBoundObject(BSTSingletonSDMBase_pinstanceS_DDQueueCollection, apObject);
}
}   // namespace ns_DeferredDeleter_Add_TESBoundObject

// @f4 0x140d24310  game/misc/DeferredDeleter.cpp:779
namespace ns_DeferredDeleter_Add_BSAnimationGraphManager {
struct Object
{
    uint64_t unknown000;
};

struct GlobalObject
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

extern GlobalObject* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
extern uint64_t BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy;

void IDDQueueCollection_AddToQueue_BSAnimationGraphManager(uint8_t* field, Object* object, uint64_t value);

void DeferredDeleter_Add_BSAnimationGraphManager(Object* aspAnimGraph)
{
    if (aspAnimGraph->unknown000 == 0)
        return;
    IDDQueueCollection_AddToQueue_BSAnimationGraphManager(&BSTSingletonSDMBase_pinstanceS_DDQueueCollection->unknown008, aspAnimGraph, BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy);
}
}   // namespace ns_DeferredDeleter_Add_BSAnimationGraphManager

// @f4 0x140d24340  game/misc/DeferredDeleter.cpp:787
namespace ns_DeferredDeleter_Add_NiAVObject {
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
    extern uint64_t BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy;
    extern void IDDQueueCollection_AddToQueue_NiAVObject(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_NiAVObject(void* aspActor3D) {
    if (*(uint64_t*)aspActor3D != 0) {
        uint64_t base = BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
        uint64_t r8 = BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_NiAVObject(target_rcx, (uint64_t)aspActor3D, r8);
    }
}
}   // namespace ns_DeferredDeleter_Add_NiAVObject

// @f4 0x140d24370  game/misc/DeferredDeleter.cpp:795
namespace ns_DeferredDeleter_Add_BSTempEffect {
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
    extern uint64_t BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;
    extern void IDDQueueCollection_AddToQueue_BSTempEffect(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_BSTempEffect(void* aspEffect) {
    if (*(uint64_t*)aspEffect != 0) {
        uint64_t base = BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
        uint64_t r8 = BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_BSTempEffect(target_rcx, (uint64_t)aspEffect, r8);
    }
}
}   // namespace ns_DeferredDeleter_Add_BSTempEffect

// @f4 0x140d243a0  game/misc/DeferredDeleter.cpp:803
namespace ns_DeferredDeleter_Add_BipedAnim {
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
    extern uint64_t BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy;
    extern void IDDQueueCollection_AddToQueue_BipedAnim(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_BipedAnim(void* aspBiped) {
    if (*(uint64_t*)aspBiped != 0) {
        uint64_t base = BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
        uint64_t r8 = BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_BipedAnim(target_rcx, (uint64_t)aspBiped, r8);
    }
}
}   // namespace ns_DeferredDeleter_Add_BipedAnim

// @f4 0x140d243d0  game/misc/DeferredDeleter.cpp:811
namespace ns_DeferredDeleter_Add_QueuedFile {
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
    extern uint64_t BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy;
    extern void IDDQueueCollection_AddToQueue_QueuedFile(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_QueuedFile(void* aspQueuedFile) {
    if (*(uint64_t*)aspQueuedFile != 0) {
        uint64_t base = BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
        uint64_t r8 = BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_QueuedFile(target_rcx, (uint64_t)aspQueuedFile, r8);
    }
}
}   // namespace ns_DeferredDeleter_Add_QueuedFile

// @f4 0x140d24400  game/misc/DeferredDeleter.cpp:819
namespace ns_DeferredDeleter_Add_BSCloneReserver {
extern "C" {
    extern uint64_t BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
    extern uint64_t BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy;
    extern void IDDQueueCollection_AddToQueue_BSCloneReserver(uint64_t rcx, uint64_t rdx, uint64_t r8);
}

void DeferredDeleter_Add_BSCloneReserver(void* aspCloneReserver) {
    if (*(uint64_t*)aspCloneReserver != 0) {
        uint64_t base = BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
        uint64_t r8 = BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy;
        uint64_t target_rcx = base + 8;

        IDDQueueCollection_AddToQueue_BSCloneReserver(target_rcx, (uint64_t)aspCloneReserver, r8);
    }
}
}   // namespace ns_DeferredDeleter_Add_BSCloneReserver

// @f4 0x140d24430  game/misc/DeferredDeleter.cpp:827
namespace ns_DeferredDeleter_Add_MuzzleFlash {
struct DeferredDeleter_Add_MuzzleFlash_Target;
struct DeferredDeleter_Add_MuzzleFlash_Manager;

void DDQueueCollection_Add_MuzzleFlash(DeferredDeleter_Add_MuzzleFlash_Manager* manager, DeferredDeleter_Add_MuzzleFlash_Target* target);

extern DeferredDeleter_Add_MuzzleFlash_Manager* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;

// Forwards the target to the global manager.
void DeferredDeleter_Add_MuzzleFlash(DeferredDeleter_Add_MuzzleFlash_Target* apFlash)
{
    DDQueueCollection_Add_MuzzleFlash(BSTSingletonSDMBase_pinstanceS_DDQueueCollection, apFlash);
}
}   // namespace ns_DeferredDeleter_Add_MuzzleFlash

// @f4 0x140d24450  game/misc/DeferredDeleter.cpp:835
namespace ns_DeferredDeleter_Add_MovieResource {
struct HandleList;

// Owner of a handle list stored after its first pointer-sized member.
struct HandleOwner
{
    void* header;
    HandleList* list;
};

extern HandleOwner* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
extern void* BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy;

void IDDQueueCollection_AddToQueue_MovieResource(HandleList** list, void** entry, void* context);

// Hands a non-empty entry over to the global owner's list.
void DeferredDeleter_Add_MovieResource(void** arResource)
{
    if (*arResource)
        IDDQueueCollection_AddToQueue_MovieResource(&BSTSingletonSDMBase_pinstanceS_DDQueueCollection->list, arResource, BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy);
}
}   // namespace ns_DeferredDeleter_Add_MovieResource

// @f4 0x140d24480  game/misc/DeferredDeleter.cpp:841
namespace ns_DeferredDeleter_Update {
// src: PC_PDB_2019 0x140d24480
extern float fDDUpdateBudgetMS_uValue_str;       // per-frame deferred delete budget (ms)
extern const float real_40000000; // 2.0f
extern float BSPrecisionTimer_fFrequencyMS;       // timer ticks per ms

class MemoryLevelManager
{
public:
    char pad00[0x11];
    bool bLowMemory; // +0x11
};



class IGCQueue
{
public:
    virtual ~IGCQueue();
    virtual bool Process();   // slot 1
    virtual void GetName(); virtual void HasItems(); virtual void ItemCount(); virtual void QueueSize();
    virtual void Flush();     // slot 6
};

template <class T> class LocalBSTArray
{
public:
    T* begin() const { return uiSize == 0 ? NULL : pData; }
    T* end() const { return uiSize == 0 ? NULL : pData + uiSize; }
    T* pData;
    unsigned int uiCapacity;
    unsigned int pad0c;
    unsigned int uiSize;
};

struct LocalDDQueueCollection
{
    void DDQueueCollection_SendQueueUpdates(); // `anonymous namespace'::DDQueueCollection::SendQueueUpdates
    char pad00[0x10];
    LocalBSTArray<IGCQueue*> QueuesA; // +0x10
};
extern LocalDDQueueCollection* BSTSingletonSDMBase_pinstanceS_DDQueueCollection; // DDQueueCollection::pinstanceS

namespace DeferredDeleter {

void Update()
{
    float fBudget = fDDUpdateBudgetMS_uValue_str;
    if (BSTSingletonImplicit<MemoryLevelManager>::QInstance().bLowMemory)
        fBudget *= real_40000000;
    LocalDDQueueCollection* pCollection = BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
    pCollection->DDQueueCollection_SendQueueUpdates();
    __int64 iStart = BSPrecisionTimer::GetTimer();
    __int64 iBudget = (__int64)(BSPrecisionTimer_fFrequencyMS * fBudget);
    do
    {
        bool bMore = false;
        for (IGCQueue* pQueue : pCollection->QueuesA)
            bMore = pQueue->Process() || bMore;
        if (!bMore)
            break;
    } while (BSPrecisionTimer::GetTimer() - iStart <= iBudget);
    for (IGCQueue* pQueue : pCollection->QueuesA)
        pQueue->Flush();
}

}
}   // namespace ns_DeferredDeleter_Update

// @f4 0x140d245a0  game/misc/DeferredDeleter.cpp:870
namespace ns_DeferredDeleter_DeleteTempEffects {
extern char* BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DeferredDeleter_DeleteTempEffects()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;
    for (;;) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(value1))[1](value1);
        if (result3 == 0) {
            break;
        }
        continue;
    }
}
}   // namespace ns_DeferredDeleter_DeleteTempEffects

// @f4 0x140d245d0  game/misc/DeferredDeleter.cpp:876
namespace ns_DeferredDeleter_DeleteAll {
extern void* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
void DDQueueCollection_DeleteAll(void*);

void DeferredDeleter_DeleteAll()
{
    DDQueueCollection_DeleteAll(BSTSingletonSDMBase_pinstanceS_DDQueueCollection);
}
}   // namespace ns_DeferredDeleter_DeleteAll

// @f4 0x140d245f0  game/misc/DeferredDeleter.cpp:883
namespace ns_DeferredDeleter_EnableDeferredDeleter {
extern char* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void DeferredDeleter_EnableDeferredDeleter(bool abFlagSet)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
    *((value1 + 0x88)) = abFlagSet;
}
}   // namespace ns_DeferredDeleter_EnableDeferredDeleter

// @f4 0x140d24610  game/misc/DeferredDeleter.cpp:892
namespace ns_DeferredDeleter_HasItemsToDelete {
// True when any object registered with the global manager (BSTSingletonSDMBase_pinstanceS_DDQueueCollection, array at +0x10) answers true from its
// virtual slot 3. Real name unknown.

class IGCQueue
{
public:
    virtual void Unk00();
    virtual void PumpQueue();
    virtual void GetName();
    virtual bool IsActive();
};

struct Manager
{
    IGCQueue** begin() { IGCQueue** p = 0; if (size) p = items; return p; }
    IGCQueue** end() { IGCQueue** p = 0; if (size) p = items + size; return p; }

    char unk00[0x10];
    IGCQueue** items;   // 10
    uint32_t capacity;             // 18
    uint32_t pad1c;                // 1c
    uint32_t size;                 // 20
};

extern Manager* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;

bool DeferredDeleter_HasItemsToDelete()
{
    Manager* manager = BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
    bool active = false;
    for (IGCQueue** it = manager->begin(), **last = manager->end(); it != last; ++it) {
        active = (*it)->IsActive();
        if (active)
            break;
    }
    return active;
}
}   // namespace ns_DeferredDeleter_HasItemsToDelete

// @f4 0x140d246c0  game/misc/DeferredDeleter.cpp:912
namespace ns_DeferredDeleter_Initialize {
char* DDQueueCollection_ctor(char*);
char* CleanupQueue_ctor_AnimationQueuePolicy(char*);
char* CleanupQueue_ctor_BaseObjectQueuePolicy(char*);
char* CleanupQueue_ctor_ReferenceQueuePolicy(char*);
char* CleanupQueue_ctor_Actor3DQueuePolicy(char*);
char* CleanupQueue_ctor_BipedAnimQueuePolicy(char*);
char* CleanupQueue_ctor_TempEffectQueuePolicy(char*);
char* CleanupQueue_ctor_QueuedFileQueuePolicy(char*);
char* CleanupQueue_ctor_CloneReserverQueuePolicy(char*);
char* CleanupQueue_ctor_MuzzleFlashQueuePolicy(char*);
char* CleanupQueue_ctor_MovieResourceQueuePolicy(char*);
extern char BSTSingletonSDMOpStaticBuffer_DDQueueCollection_QBuffer_cBuffer[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationQueuePolicy[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BaseObjectQueuePolicy[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_ReferenceQueuePolicy[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_Actor3DQueuePolicy[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_BipedAnimQueuePolicy[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_TempEffectQueuePolicy[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_QueuedFileQueuePolicy[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_CloneReserverQueuePolicy[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_MuzzleFlashQueuePolicy[];
extern char BSTSingletonSDMOpStaticBuffer_cBuffer_MovieResourceQueuePolicy[];
extern char* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
extern char* BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DeferredDeleter_Initialize()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
    if (value1 == 0) {
        char* result2 = DDQueueCollection_ctor(BSTSingletonSDMOpStaticBuffer_DDQueueCollection_QBuffer_cBuffer);
        BSTSingletonSDMBase_pinstanceS_DDQueueCollection = result2;
    }
    char* value3 = BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy;
    if (value3 == 0) {
        char* result4 = CleanupQueue_ctor_AnimationQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationQueuePolicy);
        BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy = result4;
    }
    char* value5 = BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy;
    if (value5 == 0) {
        char* result6 = CleanupQueue_ctor_BaseObjectQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_BaseObjectQueuePolicy);
        BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy = result6;
    }
    char* value7 = BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy;
    if (value7 == 0) {
        char* result8 = CleanupQueue_ctor_ReferenceQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_ReferenceQueuePolicy);
        BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy = result8;
    }
    char* value9 = BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy;
    if (value9 == 0) {
        char* result10 = CleanupQueue_ctor_Actor3DQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_Actor3DQueuePolicy);
        BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy = result10;
    }
    char* value11 = BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy;
    if (value11 == 0) {
        char* result12 = CleanupQueue_ctor_BipedAnimQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_BipedAnimQueuePolicy);
        BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy = result12;
    }
    char* value13 = BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;
    if (value13 == 0) {
        char* result14 = CleanupQueue_ctor_TempEffectQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_TempEffectQueuePolicy);
        BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy = result14;
    }
    char* value15 = BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy;
    if (value15 == 0) {
        char* result16 = CleanupQueue_ctor_QueuedFileQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_QueuedFileQueuePolicy);
        BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy = result16;
    }
    char* value17 = BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy;
    if (value17 == 0) {
        char* result18 = CleanupQueue_ctor_CloneReserverQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_CloneReserverQueuePolicy);
        BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy = result18;
    }
    char* value19 = BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy;
    if (value19 == 0) {
        char* result20 = CleanupQueue_ctor_MuzzleFlashQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_MuzzleFlashQueuePolicy);
        BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy = result20;
    }
    char* value21 = BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy;
    if (value21 == 0) {
        char* result22 = CleanupQueue_ctor_MovieResourceQueuePolicy(BSTSingletonSDMOpStaticBuffer_cBuffer_MovieResourceQueuePolicy);
        BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy = result22;
    }
}
}   // namespace ns_DeferredDeleter_Initialize

// @f4 0x140d24810  game/misc/DeferredDeleter.cpp:928
namespace ns_DeferredDeleter_Shutdown {
extern char* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
extern char* BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy;
extern char* BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DeferredDeleter_Shutdown()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy;
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>(value1);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value1))[0](value1, 0);
        BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy = 0;
    }
    char* value4 = BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy;
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 0);
        BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy = 0;
    }
    char* value7 = BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy;
    if (value7 != 0) {
        char* value8 = *reinterpret_cast<char**>(value7);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value7))[0](value7, 0);
        BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy = 0;
    }
    char* value10 = BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy;
    if (value10 != 0) {
        char* value11 = *reinterpret_cast<char**>(value10);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value10))[0](value10, 0);
        BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy = 0;
    }
    char* value13 = BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy;
    if (value13 != 0) {
        char* value14 = *reinterpret_cast<char**>(value13);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value13))[0](value13, 0);
        BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy = 0;
    }
    char* value16 = BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;
    if (value16 != 0) {
        char* value17 = *reinterpret_cast<char**>(value16);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value16))[0](value16, 0);
        BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy = 0;
    }
    char* value19 = BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy;
    if (value19 != 0) {
        char* value20 = *reinterpret_cast<char**>(value19);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value19))[0](value19, 0);
        BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy = 0;
    }
    char* value22 = BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy;
    if (value22 != 0) {
        char* value23 = *reinterpret_cast<char**>(value22);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value22))[0](value22, 0);
        BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy = 0;
    }
    char* value25 = BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy;
    if (value25 != 0) {
        char* value26 = *reinterpret_cast<char**>(value25);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value25))[0](value25, 0);
        BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy = 0;
    }
    char* value28 = BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy;
    if (value28 != 0) {
        char* value29 = *reinterpret_cast<char**>(value28);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value28))[0](value28, 0);
        BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy = 0;
    }
    char* value31 = BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
    if (value31 != 0) {
        char* value32 = *reinterpret_cast<char**>(value31);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value31))[0](value31, 0);
        BSTSingletonSDMBase_pinstanceS_DDQueueCollection = 0;
    }
}
}   // namespace ns_DeferredDeleter_Shutdown

// @f4 0x140d24950  game/misc/DeferredDeleter.cpp:945
namespace ns_DeferredDeleter_RegisterForPositionPlayer {
extern void* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
void BSTEventSource_PositionPlayerEvent_RegisterSink(void*, void*);

void DeferredDeleter_RegisterForPositionPlayer(void* arSource)
{
    BSTEventSource_PositionPlayerEvent_RegisterSink(arSource, BSTSingletonSDMBase_pinstanceS_DDQueueCollection);
}
}   // namespace ns_DeferredDeleter_RegisterForPositionPlayer

// @f4 0x140d24970  game/misc/DeferredDeleter.cpp:291
namespace ns_ReferenceIsPersistent {
struct Type;

struct Type
{
	char pad00[0x100d];
	unsigned char u100d;
};

extern Type* BSTSingletonSDMBase_pinstanceS_TESDataHandler;
unsigned char TESObjectREFR_GetRefPersists();

unsigned char ReferenceIsPersistent()
{
	unsigned char refPersists = TESObjectREFR_GetRefPersists();
	if ((unsigned char)refPersists)
	{
	Type* v0 = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
	if (v0)
	{
	if (!v0->u100d)
	{
	return 1;
	}
	}
	}
	return 0;
}
}   // namespace ns_ReferenceIsPersistent

// @f4 0x140d249d0  game/misc/DeferredDeleter.cpp:558
namespace ns_DDQueueCollection_Add_TESBoundObject {
extern __declspec(thread) int32_t etMemContextS;

class TESBoundObject : public TESForm
{
};

class TESDataHandler
{
public:
    void ReleaseForm(TESForm* apForm);
};

extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

struct MemoryContextGuard
{
    int32_t iPrevious;

    void Enter(int32_t aiContext)
    {
        iPrevious = etMemContextS;
        etMemContextS = aiContext;
    }

    void Leave()
    {
        etMemContextS = iPrevious;
    }
};

namespace BSTLocklessQueue
{
    template <class T, uint32_t SIZE, uint32_t UNKNOWN>
    class PtrMultiProdCons
    {
    public:
        void Add(T* apItem);
        T* Pop();
        uint64_t aStorage[SIZE * 2];
    };
}

template <class T>
class OverflowList
{
public:
    T* PushFront();
};

template <class T, int SIZE>
class QueueWithOverflow
{
public:
    void Push(const T& arItem)
    {
        T* pSlot = FreeQueue.Pop();
        if (pSlot)
        {
            *pSlot = arItem;
            ActiveQueue.Add(pSlot);
            return;
        }
        BSAutoLock<BSSpinLock> lock(OverflowLock);
        T* pOverflow = Overflow.PushFront();
        if (pOverflow)
        {
            *pOverflow = arItem;
        }
    }

    T aItems[SIZE];
    BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0> ActiveQueue;
    BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0> FreeQueue;
    BSSpinLock OverflowLock;
    OverflowList<T> Overflow;
};

class CleanupQueueBaseObject
{
public:
    void* pVftable;
    void* pSingletonBase;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    QueueWithOverflow<TESBoundObject*, 64> ItemQueue;
};

extern CleanupQueueBaseObject* BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy;

class IDDQueueCollection
{
public:
    virtual bool QueueingEnabled() const = 0;
};

class PositionPlayerEventSink
{
public:
    virtual ~PositionPlayerEventSink();
};

namespace
{
    class DDQueueCollection : public PositionPlayerEventSink, public IDDQueueCollection
    {
    public:
        void Add(TESBoundObject* apObject);
    };
}

// src: PC_PDB_2019 0x140d249d0
void DDQueueCollection::Add(TESBoundObject* apObject)
{
    if (apObject)
    {
        CleanupQueueBaseObject* pQueue = BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy;
        if (QueueingEnabled())
        {
            MemoryContextGuard guard;
            guard.Enter(0x56);
            pQueue->ItemQueue.Push(apObject);
            guard.Leave();
        }
        else
        {
            MemoryContextGuard guard;
            guard.Enter(0x56);
            BSTSingletonSDMBase_pinstanceS_TESDataHandler->ReleaseForm(apObject);
            delete apObject;
            guard.Leave();
        }
    }
}
}   // namespace ns_DDQueueCollection_Add_TESBoundObject

// @f4 0x140d24c50  game/misc/DeferredDeleter.cpp:630
namespace ns_DDQueueCollection_PumpAllQueues {
class IGCQueue
{
public:
    virtual bool unknown000();
    virtual bool PumpQueue();
};

class DDQueueCollection
{
public:
    bool DDQueueCollection_PumpAllQueues();

    uint8_t unknown000[0x10];
    IGCQueue** items;
    uint8_t unknown018[0x8];
    uint32_t count;
    uint8_t unknown024[0x4];
};

bool DDQueueCollection::DDQueueCollection_PumpAllQueues()
{
    bool result = false;
    IGCQueue** begin = count == 0 ? 0 : items;
    IGCQueue** end = count == 0 ? 0 : items + count;
    for (IGCQueue** element = begin; element != end; ++element)
    {
        IGCQueue* item = *element;
        if (item->PumpQueue() || result)
            result = true;
    }
    return result;
}
}   // namespace ns_DDQueueCollection_PumpAllQueues

// @f4 0x140d24cc0  game/misc/DeferredDeleter.cpp:658
namespace ns_DDQueueCollection_DeleteAll {
class IGCQueue
{
public:
    virtual void Slot0();
    virtual bool Process();     // 0x08
    virtual void GetName();
    virtual void HasItems();
    virtual void ItemCount();
    virtual void QueueSize();
    virtual void Delete();      // 0x30
};

namespace {

class DDQueueCollection
{
public:
    void DeleteAll();

    char pad00[0x10];
    IGCQueue** data;       // 0x10
    uint32_t capacity;          // 0x18
    uint32_t pad1c;
    uint32_t size;              // 0x20
};

// src: PC_PDB_2019 0x140d24cc0
void DDQueueCollection::DeleteAll()
{
    bool pending;
    do
    {
        pending = false;
        IGCQueue** it = size == 0 ? 0 : data;
        IGCQueue** last = size == 0 ? 0 : data + size;
        for (; it != last; ++it)
        {
            pending = (*it)->Process() || pending;
        }
    } while (pending);

    IGCQueue** it = size == 0 ? 0 : data;
    IGCQueue** last = size == 0 ? 0 : data + size;
    for (; it != last; ++it)
        (*it)->Delete();
}

}
}   // namespace ns_DDQueueCollection_DeleteAll

// @f4 0x140d24d80  game/misc/DeferredDeleter.cpp:669
namespace ns_DDQueueCollection_DeleteAllTempEffects {
extern char* BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void DDQueueCollection_DeleteAllTempEffects()
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;
    for (;;) {
        char* value2 = *reinterpret_cast<char**>(value1);
        uint8_t result3 = (*reinterpret_cast<uint8_t (***)(char*)>(value1))[1](value1);
        if (result3 == 0) {
            break;
        }
        continue;
    }
}
}   // namespace ns_DDQueueCollection_DeleteAllTempEffects

// @f4 0x140d24db0  game/misc/DeferredDeleter.cpp:677
namespace ns_DDQueueCollection_HasItemsToDelete {
// src: PDB 1.10.155
class IGCQueue
{
public:
	virtual ~IGCQueue();
	virtual bool PumpQueue();
	virtual const char* GetName();
	virtual bool HasItems();
};

// src: PDB 1.10.155
template <class T, class Allocator = BSTArrayHeapAllocator>
struct BSTArray : Allocator, BSTArrayBase
{
	T* data() const { return static_cast<T*>(Allocator::data); }
	uint32_t size() const { return BSTArrayBase::size; }
	bool empty() const { return size() == 0; }
	T* begin() const { return empty() ? nullptr : data(); }
	T* end() const { return empty() ? nullptr : data() + size(); }
};

// src: PDB 1.10.155
struct IDDQueueCollection
{
	void* vftable;
	BSTArray<IGCQueue*> QueuesToPumpA;
};

// src: PDB 1.10.155
struct DDQueueCollection
{
	void* pStatusEventSource;           // 0x00  BSTEventSource<DeferredDeleter::QueueStatusEvent>
	IDDQueueCollection queueCollection; // 0x08
	bool bDefferedDeleteEnabled;        // 0x28

	bool HasItemsToDelete() const;      // src: PC_PDB_2019 0x140d24db0
};

// True when any queue the collection pumps still holds work.
bool DDQueueCollection::HasItemsToDelete() const
{
	const BSTArray<IGCQueue*>& queues = queueCollection.QueuesToPumpA;
	IGCQueue** pBuffer = queues.begin();
	IGCQueue** pEnd = queues.end();

	bool bHasItems = false;
	while (pBuffer != pEnd)
	{
		bHasItems = (*pBuffer)->HasItems();
		if (bHasItems)
			break;
		++pBuffer;
	}

	return bHasItems;
}
}   // namespace ns_DDQueueCollection_HasItemsToDelete

// @f4 0x140d24e20  game/misc/DeferredDeleter.cpp:638
namespace ns_DDQueueCollection_PostCleanupAllQueues {
class IGCQueue
{
public:
    virtual void unknown000();
    virtual void PumpQueue();
    virtual void GetName();
    virtual void HasItems();
    virtual void ItemCount();
    virtual void QueueSize();
    virtual void PostCleanup();
};

class DDQueueCollection
{
public:
    uint8_t unknown000[0x10];
    IGCQueue** elements;
    uint8_t HasItems[0x8];
    uint32_t count;
public:
    void PostCleanupAllQueues();
};

void DDQueueCollection::PostCleanupAllQueues()
{
    IGCQueue** current = count == 0 ? 0 : elements;
    IGCQueue** end = count == 0 ? 0 : elements + count;
    for (; current != end; ++current)
        (*current)->PostCleanup();
}
}   // namespace ns_DDQueueCollection_PostCleanupAllQueues

// @f4 0x140d24f80  game/misc/DeferredDeleter.cpp:696
void DDQueueCollection_DeleteAll();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t DDQueueCollection_ProcessEvent(char* self, char* arEvent)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>(arEvent);
    if (value1 == 3) {
        DDQueueCollection_DeleteAll();
    }
    return 0;
}

// @f4 0x140d24fb0  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DeferredDeleter_lambda_aa039f3f_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;
void BSResource_Streamer_RescheduleEntry_BSAnimationDBData(void* apList, void* apObject, unsigned int auiValue);

bool DeferredDeleter_lambda_aa039f3f_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSAnimationDBData(BSTSingletonSDMBase_pinstanceS_BShkbHkxDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DeferredDeleter_lambda_aa039f3f_operator_call

// @f4 0x140d25030  bsmain/BSQueuedResourceCollection.h:216
namespace ns_DeferredDeleter_lambda_e8cc98c1_operator_call {
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
void BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(void* apList, void* apObject, unsigned int auiValue);

bool DeferredDeleter_lambda_e8cc98c1_operator_call(unsigned int* apValue, void** aHandle)
{
	if (*aHandle)
		BSResource_Streamer_RescheduleEntry_BSStaticTriShapeDB(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB + 0x200, *aHandle, *apValue);
	return false;
}
}   // namespace ns_DeferredDeleter_lambda_e8cc98c1_operator_call

// @f4 0x140d250c0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DeferredDeleter_lambda_97444ade_operator_call {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DeferredDeleter_lambda_97444ade_operator_call(void* context, ManagedObject* const& aHandle)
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
}   // namespace ns_DeferredDeleter_lambda_97444ade_operator_call

// @f4 0x140d25110  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DeferredDeleter_lambda_97444ade_helper_func_cdecl {
extern void* BSTSingletonSDMBase_pinstanceS_BShkbHkxDB;

void BSResource_EntryDBBase_ForceLoadEntry_BShkbHkxDB(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool DeferredDeleter_lambda_97444ade_helper_func_cdecl(ManagedObject* const& aHandle)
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
}   // namespace ns_DeferredDeleter_lambda_97444ade_helper_func_cdecl

// @f4 0x140d25190  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DeferredDeleter_lambda_a92efc63_operator_call {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;
extern void BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(void* database, void** handle);

bool DeferredDeleter_lambda_a92efc63_operator_call(void*, void** aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DeferredDeleter_lambda_a92efc63_operator_call

// @f4 0x140d251b0  bsmain/BSQueuedResourceCollection.h:251
namespace ns_DeferredDeleter_lambda_a92efc63_helper_func_cdecl {
struct Registry;
struct EntryHandle;

extern Registry* BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB;

bool BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(Registry* registry, EntryHandle* entry);

// Passes the entry to the global registry and always reports success.
bool DeferredDeleter_lambda_a92efc63_helper_func_cdecl(EntryHandle* aHandle)
{
    BSResource_EntryDB_BSStaticTriShapeDB_DBTraits_Force(BSTSingletonSDMBase_pinstanceS_EntryDB_BSStaticTriShapeDB, aHandle);
    return true;
}
}   // namespace ns_DeferredDeleter_lambda_a92efc63_helper_func_cdecl

// @f4 0x140d25240  bssystem/IDeferredDeleter.h:479
namespace ns_IDDQueueCollection_AddToQueue_TESBoundObject {
void CleanupQueue_CleanupNow_BaseObjectQueuePolicy(char*, char*);
void QueueWithOverflow_TESBoundObject_64_Push(char*, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue_TESBoundObject(char* self, char* aObject, char* aQueue)
{
    char* value1 = *reinterpret_cast<char**>(self);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(self))[0](self);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS;
        etMemContextS = 0x56;
        QueueWithOverflow_TESBoundObject_64_Push((aQueue + 0x80), aObject);
        etMemContextS = value3;
        return;
    }
    CleanupQueue_CleanupNow_BaseObjectQueuePolicy(aQueue, aObject);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_TESBoundObject

// @f4 0x140d252d0  bssystem/IDeferredDeleter.h:479
namespace ns_IDDQueueCollection_AddToQueue_MuzzleFlash {
void CleanupQueue_CleanupNow_MuzzleFlashQueuePolicy(char*, char*);
void QueueWithOverflow_MuzzleFlash_32_Push(char*, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue_MuzzleFlash(char* self, char* aObject, char* aQueue)
{
    char* value1 = *reinterpret_cast<char**>(self);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(self))[0](self);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS;
        etMemContextS = 0x56;
        QueueWithOverflow_MuzzleFlash_32_Push((aQueue + 0x80), aObject);
        etMemContextS = value3;
        return;
    }
    CleanupQueue_CleanupNow_MuzzleFlashQueuePolicy(aQueue, aObject);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_MuzzleFlash

// @f4 0x140d25360  bssystem/IDeferredDeleter.h:479
namespace ns_IDDQueueCollection_AddToQueue_MovieResource {
void CleanupQueue_CleanupNow_MovieResourceQueuePolicy(char*, char*);
void QueueWithOverflow_MovieResource_4_Push(char*, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue_MovieResource(char* self, char* aObject, char* aQueue)
{
    char* value1 = *reinterpret_cast<char**>(self);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(self))[0](self);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS;
        etMemContextS = 0x46;
        QueueWithOverflow_MovieResource_4_Push((aQueue + 0x80), aObject);
        etMemContextS = value3;
        return;
    }
    CleanupQueue_CleanupNow_MovieResourceQueuePolicy(aQueue, aObject);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_MovieResource

// @f4 0x140d253f0  bssystem/IDeferredDeleter.h:479
namespace ns_IDDQueueCollection_AddToQueue_BSPointerHandle {
void CleanupQueue_CleanupNow_ReferenceQueuePolicy(char*, char*);
void QueueWithOverflow_Push_BSPointerHandle_2048(char*, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue_BSPointerHandle(char* self, char* aObject, char* aQueue)
{
    char* value1 = *reinterpret_cast<char**>(self);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(self))[0](self);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS;
        etMemContextS = 0x56;
        QueueWithOverflow_Push_BSPointerHandle_2048((aQueue + 0xF00), aObject);
        etMemContextS = value3;
        return;
    }
    CleanupQueue_CleanupNow_ReferenceQueuePolicy(aQueue, aObject);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_BSPointerHandle

// @f4 0x140d25520  bssystem/IDeferredDeleter.h:479
namespace ns_IDDQueueCollection_AddToQueue_BipedAnim {
void CleanupQueue_CleanupNow_BipedAnimQueuePolicy(char*, char*);
void QueueWithOverflow_Push_BipedAnim(char*, char*);
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_AddToQueue_BipedAnim(char* self, char* aObject, char* aQueue)
{
    char* value1 = *reinterpret_cast<char**>(self);
    uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(self))[0](self);
    if (result2 != 0) {
        uint32_t value3 = etMemContextS;
        etMemContextS = 0x56;
        QueueWithOverflow_Push_BipedAnim((aQueue + 0x80), aObject);
        etMemContextS = value3;
        return;
    }
    CleanupQueue_CleanupNow_BipedAnimQueuePolicy(aQueue, aObject);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_BipedAnim

// @f4 0x140d25650  bssystem/IDeferredDeleter.h:479
namespace ns_IDDQueueCollection_AddToQueue_BSTempEffect {
// The per-thread flag this routine briefly raises (TLS offset 0x9C0).  src: reasoned name
extern "C" __declspec(thread) uint32_t etMemContextS_global;

extern "C" void QueueWithOverflow_NiPointer_BSTempEffect_2048_Push(void* pSlot, void* pValue);
extern "C" void CleanupQueue_CleanupNow_TempEffectQueuePolicy(void* pTarget, void* pValue);

// The object whose virtual check gates the dispatch.  src: reasoned name
class IDDQueueCollection
{
public:
    virtual bool Check();  // 0x00
};

// The dispatch target: the payload slot sits at +0x880.  src: reasoned name
struct DispatchTarget
{
    uint8_t m_uiUnk000[0x880];
    uint8_t m_uiSlot880[0x10];
};

// Checks the object; when it passes, hands the value to the target's slot with the
// per-thread flag raised, otherwise hands it over through the fallback routine.
// src: reasoned name
void DispatchValue(IDDQueueCollection* pChecked, void* aObject, DispatchTarget* aQueue)
{
    if (pChecked->Check())
    {
        uint32_t uiSaved = etMemContextS_global;
        etMemContextS_global = 0x56;
        QueueWithOverflow_NiPointer_BSTempEffect_2048_Push(&aQueue->m_uiSlot880, aObject);
        etMemContextS_global = uiSaved;
        return;
    }

    CleanupQueue_CleanupNow_TempEffectQueuePolicy(aQueue, aObject);
}
}   // namespace ns_IDDQueueCollection_AddToQueue_BSTempEffect

// @f4 0x140d25850  bssystem/IDeferredDeleter.h:492
namespace ns_IDDQueueCollection_DeleteAllFromQueue {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void IDDQueueCollection_DeleteAllFromQueue(char* self, char* aQueue)
{
    for (;;) {
        char* value1 = *reinterpret_cast<char**>(aQueue);
        uint8_t result2 = (*reinterpret_cast<uint8_t (***)(char*)>(aQueue))[1](aQueue);
        if (result2 == 0) {
            break;
        }
        continue;
    }
}
}   // namespace ns_IDDQueueCollection_DeleteAllFromQueue

// @f4 0x140d25880  bscore/bstarrayalg.h:197
namespace ns_Find_DeferredDeleter_QueueStatusEvent_ArrayEqualFunctor {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Find_DeferredDeleter_QueueStatusEvent_ArrayEqualFunctor(void* const& item, uint32_t start) const;
};

// Returns the index of the first slot at or after start that holds item, or -1.
uint32_t PointerArray::Find_DeferredDeleter_QueueStatusEvent_ArrayEqualFunctor(void* const& arValue, uint32_t aiStartIndex) const
{
    uint32_t index = 0xFFFFFFFF;
    for (uint32_t i = aiStartIndex; i < size && index == 0xFFFFFFFF; ++i) {
        if (static_cast<void* const*>(data)[i] == arValue)
            index = i;
    }
    return index;
}
}   // namespace ns_Find_DeferredDeleter_QueueStatusEvent_ArrayEqualFunctor

// @f4 0x140d258d0  bscore/bstarrayalg.h:220
namespace ns_Find_BSTEventSink_DeferredDeleter_QueueStatusEvent {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_BSTEventSink_DeferredDeleter_QueueStatusEvent(PointerArray* arArray, void* const& arValue)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < arArray->size && index == -1; ++i) {
        if (arArray->elements[i] == arValue) {
            index = i;
        }
    }
    return index;
}
}   // namespace ns_Find_BSTEventSink_DeferredDeleter_QueueStatusEvent

// @f4 0x140d25920  bscore/bstarrayalg.h:305
namespace ns_IsInArray_DeferredDeleter_QueueStatusEvent_ArrayEqualFunctor {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// ArrayEqualFunctor<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTEventSink<DeferredDeleter::QueueStatusEvent>*>: tells whether two items are the same.
struct BSTEventSinkDeferredDeleter_QueueStatusEventEqualFunctor {
    bool operator()(const BSTEventSinkDeferredDeleter_QueueStatusEvent* a, const BSTEventSinkDeferredDeleter_QueueStatusEvent* b) const { return a == b; }
};

// IsInArray<T, Functor, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether equal() matches any item with key.
bool IsInArray(BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray& arArray, BSTEventSinkDeferredDeleter_QueueStatusEvent*& arValue, BSTEventSinkDeferredDeleter_QueueStatusEventEqualFunctor& arFunctor)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (arFunctor(static_cast<BSTEventSinkDeferredDeleter_QueueStatusEvent**>(arArray.data)[i], arValue)) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_DeferredDeleter_QueueStatusEvent_ArrayEqualFunctor

// @f4 0x140d25980  bscore/bstarrayalg.h:310
namespace ns_IsInArray_BSTEventSink_DeferredDeleter_QueueStatusEvent {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
};

// IsInArray<T, Allocator, Key>  // src: modding community (Buffout 4 PDB)
// Tells whether any item equals key.
bool IsInArray(BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray& arArray, BSTEventSinkDeferredDeleter_QueueStatusEvent*& arValue)
{
    uint32_t index = (uint32_t)-1;
    for (uint32_t i = 0; i < arArray.size && index == (uint32_t)-1; ++i) {
        if (static_cast<BSTEventSinkDeferredDeleter_QueueStatusEvent**>(arArray.data)[i] == arValue) {
            index = i;
        }
    }
    return index != (uint32_t)-1;
}
}   // namespace ns_IsInArray_BSTEventSink_DeferredDeleter_QueueStatusEvent

// @f4 0x140d259e0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_DeferredDeleter {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_DeferredDeleter(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_ctor_DeferredDeleter

// @f4 0x140d25a00  bscore/BSTArray.inl:43
namespace ns_BSTArray_IGCQueue_BSTArrayHeapAllocator_ctor {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_IGCQueue_BSTArrayHeapAllocator_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace ns_BSTArray_IGCQueue_BSTArrayHeapAllocator_ctor

// @f4 0x140d25a60  bscore/bstevent.h:126
namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_ctor {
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
struct LockedLists140D25A60 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140D25A60();
};

// Starts unlocked with empty lists.
LockedLists140D25A60::LockedLists140D25A60() : flag(false)
{
}
}   // namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_ctor

// @f4 0x140d26110  bssystem/IDeferredDeleter.h:513
namespace ns_CleanupQueue_ctor_Actor3DQueuePolicy {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_Actor3DQueuePolicy;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_NiPointer_NiAVObject(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_NiPointer_NiAVObject(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct LocalCleanupQueue
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    LocalCleanupQueue* CleanupQueue_ctor_Actor3DQueuePolicy();
};

LocalCleanupQueue* LocalCleanupQueue::CleanupQueue_ctor_Actor3DQueuePolicy()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy = base ? (LocalCleanupQueue*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_Actor3DQueuePolicy;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_Actor3DQueuePolicy

// @f4 0x140d261c0  bssystem/IDeferredDeleter.h:513
namespace ns_CleanupQueue_ctor_AnimationQueuePolicy {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_AnimationQueuePolicy;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_BSAnimationGraphManager(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_BSAnimationGraphManager(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct LocalCleanupQueue
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    LocalCleanupQueue* CleanupQueue_ctor_AnimationQueuePolicy();
};

LocalCleanupQueue* LocalCleanupQueue::CleanupQueue_ctor_AnimationQueuePolicy()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy = base ? (LocalCleanupQueue*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_AnimationQueuePolicy;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_AnimationQueuePolicy

// @f4 0x140d26270  bssystem/IDeferredDeleter.h:513
namespace ns_CleanupQueue_ctor_BaseObjectQueuePolicy {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_BaseObjectQueuePolicy;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_TESBoundObject(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_TESBoundObject(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct LocalCleanupQueue
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    LocalCleanupQueue* CleanupQueue_ctor_BaseObjectQueuePolicy();
};

LocalCleanupQueue* LocalCleanupQueue::CleanupQueue_ctor_BaseObjectQueuePolicy()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy = base ? (LocalCleanupQueue*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_BaseObjectQueuePolicy;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_BaseObjectQueuePolicy

// @f4 0x140d26320  bssystem/IDeferredDeleter.h:513
namespace ns_CleanupQueue_ctor_BipedAnimQueuePolicy {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_BipedAnimQueuePolicy;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_BipedAnim(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_BipedAnim(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct LocalCleanupQueue
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    LocalCleanupQueue* CleanupQueue_ctor_BipedAnimQueuePolicy();
};

LocalCleanupQueue* LocalCleanupQueue::CleanupQueue_ctor_BipedAnimQueuePolicy()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy = base ? (LocalCleanupQueue*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_BipedAnimQueuePolicy;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_BipedAnimQueuePolicy

// @f4 0x140d263d0  bssystem/IDeferredDeleter.h:513
namespace ns_CleanupQueue_ctor_CloneReserverQueuePolicy {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_CloneReserverQueuePolicy;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_BSCloneReserver(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_BSCloneReserver(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct LocalCleanupQueue
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    LocalCleanupQueue* CleanupQueue_ctor_CloneReserverQueuePolicy();
};

LocalCleanupQueue* LocalCleanupQueue::CleanupQueue_ctor_CloneReserverQueuePolicy()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy = base ? (LocalCleanupQueue*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_CloneReserverQueuePolicy;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_CloneReserverQueuePolicy

// @f4 0x140d26480  bssystem/IDeferredDeleter.h:513
namespace ns_CleanupQueue_ctor_MovieResourceQueuePolicy {
// CleanupQueue<MovieResourceQueuePolicy, MovieResourceCleanupPolicy, DoNothingProcessPolicy,
// QueuePostCleanupPolicy>::CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

class IDDQueueCollection;

extern void* BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy;                       // BSTSingletonSDM<CleanupQueue<MovieResource...>>::pinstanceS
extern IDDQueueCollection* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;         // IDDQueueCollection::pInstanceS

void IDDQueueCollection_RegisterQueue(IDDQueueCollection* collection, void* queue);   // IDDQueueCollection::RegisterQueue

template <class T, int SIZE>
class QueueWithOverflow;

namespace BSTLocklessQueue
{
    template <class T, int SIZE, int FLAGS>
    class PtrMultiProdCons;

    template <class Q, class T, int SIZE, int FLAGS>
    class __declspec(align(128)) ObjQueueBase
    {
    private:
        ObjQueueBase();
        friend class QueueWithOverflow<T, SIZE>;

        uint8_t storage[0x580];
    };
}

struct OverflowList
{
    OverflowList() :
        pHead(0),
        pTail(this),
        unk10(0),
        unk18(0),
        unk20(0),
        unk28(0),
        unk30(0)
    {
    }

    void* pHead;
    void* pTail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

struct QueueCounts
{
    QueueCounts()
    {
        uiProcessed = 0;
        uiQueued = 0;
        uint64_t snapshot = uiCounts;
        (void)snapshot;
    }

    union
    {
        struct
        {
            volatile uint32_t uiProcessed;
            volatile uint32_t uiQueued;
        };
        volatile uint64_t uiCounts;
    };
};

template <class T, int SIZE>
class QueueWithOverflow :
    public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0>, T, SIZE, 0>
{
public:
    QueueWithOverflow() {}

    QueueCounts kCounts;
    OverflowList kOverflow;
};

class IGCQueue
{
public:
    IGCQueue() {}

    virtual void ProcessQueue() = 0;
};


template <class T, template <class> class OP>
struct BSTSingletonSDM
{
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy = static_cast<T*>(this); }
};

namespace
{
    struct MovieResourceQueuePolicy
    {
        typedef MovieResource ItemType;
    };

    template <class POLICY>
    class MovieResourceCleanupPolicy
    {
    };

    // Items whose cleanup must wait are parked in a second queue.
    template <class POLICY>
    class QueuePostCleanupPolicy
    {
    public:
        QueueWithOverflow<typename POLICY::ItemType, 4> PendingQueue;
    };
}

template <class POLICY>
class DoNothingProcessPolicy
{
};

template <class POLICY, template <class> class CLEANUP, template <class> class PROCESS,
          template <class> class POSTCLEANUP>
class CleanupQueue :
    public IGCQueue,
    public BSTSingletonSDM<CleanupQueue<POLICY, CLEANUP, PROCESS, POSTCLEANUP>, BSTSingletonSDMOpStaticBuffer>
{
public:
    CleanupQueue();

    virtual void ProcessQueue();

    QueueWithOverflow<typename POLICY::ItemType, 4> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d26480
template <>
CleanupQueue<MovieResourceQueuePolicy, MovieResourceCleanupPolicy, DoNothingProcessPolicy,
             QueuePostCleanupPolicy>::CleanupQueue()
{
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
}
}   // namespace ns_CleanupQueue_ctor_MovieResourceQueuePolicy

// @f4 0x140d26570  bssystem/IDeferredDeleter.h:513
namespace ns_CleanupQueue_ctor_MuzzleFlashQueuePolicy {

// CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy,
// DoNothingPostCleanupPolicy>::CleanupQueue() -- Game/Misc/DeferredDeleter.cpp

class IDDQueueCollection;

extern void* BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy;                       // BSTSingletonSDM<CleanupQueue<MuzzleFlash...>>::pinstanceS
extern IDDQueueCollection* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;         // IDDQueueCollection::pInstanceS

void IDDQueueCollection_RegisterQueue(IDDQueueCollection* collection, void* queue);   // IDDQueueCollection::RegisterQueue

template <class T, int SIZE>
class QueueWithOverflow;

namespace BSTLocklessQueue
{
    template <class T, int SIZE, int FLAGS>
    class PtrMultiProdCons;

    template <class Q, class T, int SIZE, int FLAGS>
    class __declspec(align(128)) ObjQueueBase
    {
    private:
        ObjQueueBase();
        friend class QueueWithOverflow<T, SIZE>;

        uint8_t storage[0x900];
    };
}

struct OverflowList
{
    OverflowList() :
        pHead(0),
        pTail(this),
        unk10(0),
        unk18(0),
        unk20(0),
        unk28(0),
        unk30(0)
    {
    }

    void* pHead;
    void* pTail;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    uint32_t unk30;
};

struct QueueCounts
{
    QueueCounts()
    {
        uiProcessed = 0;
        uiQueued = 0;
        uint64_t snapshot = uiCounts;
        (void)snapshot;
    }

    union
    {
        struct
        {
            volatile uint32_t uiProcessed;
            volatile uint32_t uiQueued;
        };
        volatile uint64_t uiCounts;
    };
};

template <class T, int SIZE>
class QueueWithOverflow :
    public BSTLocklessQueue::ObjQueueBase<BSTLocklessQueue::PtrMultiProdCons<T, SIZE * 2, 0>, T, SIZE, 0>
{
public:
    QueueWithOverflow() {}

    QueueCounts kCounts;
    OverflowList kOverflow;
};

class IGCQueue
{
public:
    IGCQueue() {}

    virtual void ProcessQueue() = 0;
};


template <class T, template <class> class OP>
struct BSTSingletonSDM
{
    BSTSingletonSDM() { BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy = static_cast<T*>(this); }
};

namespace
{
    struct MuzzleFlashQueuePolicy
    {
        typedef const MuzzleFlash* ItemType;
    };

    template <class POLICY>
    class PointerCleanupPolicy
    {
    };
}

template <class POLICY>
class DoNothingProcessPolicy
{
};

template <class POLICY>
class DoNothingPostCleanupPolicy
{
};

template <class POLICY, template <class> class CLEANUP, template <class> class PROCESS,
          template <class> class POSTCLEANUP>
class CleanupQueue :
    public IGCQueue,
    public BSTSingletonSDM<CleanupQueue<POLICY, CLEANUP, PROCESS, POSTCLEANUP>, BSTSingletonSDMOpStaticBuffer>
{
public:
    CleanupQueue();

    virtual void ProcessQueue();

    QueueWithOverflow<typename POLICY::ItemType, 32> ItemQueue;
    CLEANUP<POLICY> ItemCleanupPolicy;
    PROCESS<POLICY> ItemProcessPolicy;
    POSTCLEANUP<POLICY> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d26570
template <>
CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, DoNothingProcessPolicy,
             DoNothingPostCleanupPolicy>::CleanupQueue()
{
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
}
}   // namespace ns_CleanupQueue_ctor_MuzzleFlashQueuePolicy

// @f4 0x140d26620  bssystem/IDeferredDeleter.h:513
namespace ns_CleanupQueue_ctor_QueuedFileQueuePolicy {
// addr: 0x140d261c0
// src: PC_PDB_2019 0x140d261c0
// src: public symbol name, PC_PDB_2019 0x140d261c0
// CleanupQueue<AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::CleanupQueue

extern const void* const IGCQueue_vftable;   // IGCQueue vftable
extern const void* const CleanupQueue_vftable_QueuedFileQueuePolicy;   // CleanupQueue vftable
extern void* BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy;               // singleton instance
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;               // queue collection

struct ItemQueue { char data[0xe00]; };
void BSTLocklessQueue_ObjQueueBase_ctor_QueuedFile(ItemQueue* queue);
void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

struct SingletonBase { char pad[0x78]; };

struct OverflowList
{
    void* head;
    void* tail;
    uint64_t a;
    uint64_t b;
    uint64_t c;
    uint64_t d;
    uint32_t count;

    void Init()
    {
        head = 0;
        tail = this;
        a = 0;
        b = 0;
        c = 0;
        d = 0;
        count = 0;
    }
};

struct QueueWithOverflow
{
    ItemQueue itemQueue;
    union
    {
        struct
        {
            volatile uint32_t lockA;
            volatile uint32_t lockB;
        };
        volatile uint64_t lockAll;
    };
    OverflowList overflow;

    void Init()
    {
        BSTLocklessQueue_ObjQueueBase_ctor_QueuedFile(&itemQueue);
        lockA = 0;
        lockB = 0;
        lockAll;
        overflow.Init();
    }
};

struct LocalCleanupQueue
{
    const void* vtable;
    SingletonBase singleton;
    QueueWithOverflow queue;

    LocalCleanupQueue* CleanupQueue_ctor_QueuedFileQueuePolicy();
};

LocalCleanupQueue* LocalCleanupQueue::CleanupQueue_ctor_QueuedFileQueuePolicy()
{
    vtable = &IGCQueue_vftable;
    SingletonBase* base = &singleton;
    BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy = base ? (LocalCleanupQueue*)((char*)base - 8) : 0;
    vtable = &CleanupQueue_vftable_QueuedFileQueuePolicy;
    queue.Init();
    if (BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS)
        IDDQueueCollection_RegisterQueue(BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS, this);
    return this;
}
}   // namespace ns_CleanupQueue_ctor_QueuedFileQueuePolicy

// @f4 0x140d266d0  bssystem/IDeferredDeleter.h:513
namespace ns_CleanupQueue_ctor_ReferenceQueuePolicy {
// src: PC_PDB_2019 0x140d266d0
extern char IGCQueue_vftable;
extern char CleanupQueue_vftable_ReferenceQueuePolicy;
extern char ReferenceHandleProcessPolicy_ReferenceQueuePolicy_vftable;
extern void* BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy;
extern void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;

extern "C" void* BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(void* self);
extern "C" void ProcessQueuePolicyBase_ReferenceQueuePolicy_ctor(void* self);
extern "C" void IDDQueueCollection_RegisterQueue(void* collection, void* queue);

// The two-word header of a queue policy. The count is published to other
// threads, so the pair is also read as a single word.
typedef volatile uint64_t QueueHeaderBits;

struct QueueHeader {
    uint32_t owner;
    volatile uint32_t count;
};

// The head node kept by each policy: the item link points at itself while the
// queue is empty, and the slots behind it start cleared.
struct QueueNode {
    void* item;
    void* next;
    void* reserved0;
    void* reserved1;
    void* reserved2;
    void* reserved3;
    uint32_t count;
};

// Fields of the cleanup queue that this constructor initialises. src: PC_PDB_2019
struct CleanupQueue {
    void* vptr;
    void* singletonBase;
    char pad[0x70];
    char itemQueue[0xd00];
    QueueHeader cleanupHeader;
    QueueNode cleanupNode;
    char gap[0xe80 - 0xd88 - sizeof(QueueNode)];
    void* processVptr;
    char gap2[0x13380 - 0xe88];
    char postQueue[0xd00];
    QueueHeader postHeader;
    QueueNode postNode;
};

void* CleanupQueue_ctor_ReferenceQueuePolicy(void* self)
{
    int zero = 0;
    *(void**)self = &IGCQueue_vftable;

    void* p = (char*)self + 8;
    if (p) {
        BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy = (char*)p - 8;
    } else {
        BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy = (void*)zero;
    }

    void* rcx = (char*)self - (-0x80);
    *(void**)((char*)rcx - 0x80) = &CleanupQueue_vftable_ReferenceQueuePolicy;

    BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(rcx);

    QueueHeader* header = (QueueHeader*)((char*)self + 0xd80);
    header->owner = zero;
    header->count = zero;
    uint64_t bits = *(QueueHeaderBits*)header;
    (void)bits;

    void* node = (char*)self + 0xd88;
    *(void**)node = (void*)zero;
    *(void**)((char*)node + 8) = node;
    *(void**)((char*)node + 0x10) = (void*)zero;
    *(void**)((char*)node + 0x18) = (void*)zero;
    *(void**)((char*)node + 0x20) = (void*)zero;
    *(void**)((char*)node + 0x28) = (void*)zero;
    *(int*)((char*)node + 0x30) = zero;

    ProcessQueuePolicyBase_ReferenceQueuePolicy_ctor((char*)self + 0xe80);
    *(void**)((char*)self + 0xe80) = &ReferenceHandleProcessPolicy_ReferenceQueuePolicy_vftable;

    BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128((char*)self + 0x13380);

    QueueHeader* postHeader = (QueueHeader*)((char*)self + 0x14080);
    postHeader->owner = zero;
    postHeader->count = zero;
    bits = *(QueueHeaderBits*)postHeader;
    (void)bits;

    void* node2 = (char*)self + 0x14088;
    *(void**)node2 = (void*)zero;
    *(void**)((char*)node2 + 8) = node2;
    *(void**)((char*)node2 + 0x10) = (void*)zero;
    *(void**)((char*)node2 + 0x18) = (void*)zero;
    *(void**)((char*)node2 + 0x20) = (void*)zero;
    *(void**)((char*)node2 + 0x28) = (void*)zero;
    *(int*)((char*)node2 + 0x30) = zero;

    void* collection = BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
    if (collection) {
        IDDQueueCollection_RegisterQueue(collection, self);
    }
    return self;
}
}   // namespace ns_CleanupQueue_ctor_ReferenceQueuePolicy

// @f4 0x140d26900
namespace ns_BSTLocklessQueue_ObjMultiProdCons_TESBoundObject_64_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_TESBoundObject(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_TESBoundObject_64_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_TESBoundObject(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_TESBoundObject_64_0_ctor

// @f4 0x140d26920
namespace ns_BSTLocklessQueue_ObjMultiProdCons_MuzzleFlash_32_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_MuzzleFlash(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_MuzzleFlash_32_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_MuzzleFlash(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_MuzzleFlash_32_0_ctor

// @f4 0x140d26940
namespace ns_BSTLocklessQueue_ObjMultiProdCons_MovieResource_4_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_MovieResource(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_MovieResource_4_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_MovieResource(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_MovieResource_4_0_ctor

// @f4 0x140d26960
void BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSPointerHandle_TESObjectREFR(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(apThis);
	return apThis;
}

// @f4 0x140d26980
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_TESObjectREFR_2048 {
void BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_TESObjectREFR_2048(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_TESObjectREFR_2048

// @f4 0x140d269a0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSAnimationGraphManager {
void BSTLocklessQueue_ObjQueueBase_ctor_BSAnimationGraphManager(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BSAnimationGraphManager(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSAnimationGraphManager(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BSAnimationGraphManager

// @f4 0x140d269c0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BipedAnim {
void BSTLocklessQueue_ObjQueueBase_ctor_BipedAnim(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_ctor_BipedAnim(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BipedAnim(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_ctor_BipedAnim

// @f4 0x140d269e0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_BSCloneReserver(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSCloneReserver(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_ctor

// @f4 0x140d26a00
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_BSTempEffect_16(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSTempEffect_16(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_ctor

// @f4 0x140d26a20
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_BSTempEffect_4096(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_BSTempEffect_4096(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_ctor

// @f4 0x140d26a40
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_NiPointer_NiAVObject(void* apThis);

void* BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_ctor(void* apThis)
{
	BSTLocklessQueue_ObjQueueBase_ctor_NiPointer_NiAVObject(apThis);
	return apThis;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_ctor

// @f4 0x140d26a60
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_ctor {
void BSTLocklessQueue_ObjQueueBase_ctor_QueuedFile();

void *BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_ctor(void *object) {
  BSTLocklessQueue_ObjQueueBase_ctor_QueuedFile();
  return object;
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_ctor

// @f4 0x140d26a80  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_TESBoundObject {
class TESBoundObject;
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d26a80
template <>
ObjQueueBase<
    PtrMultiProdCons<TESBoundObject*, 128, 0>,
    TESBoundObject*,
    64,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 64; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_TESBoundObject

// @f4 0x140d26c60  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_MuzzleFlash {
class MuzzleFlash;
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d26c60
template <>
ObjQueueBase<
    PtrMultiProdCons<const MuzzleFlash*, 64, 0>,
    const MuzzleFlash*,
    32,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 32; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_MuzzleFlash

// @f4 0x140d26e40  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_MovieResource {
struct CleanupEntry {
    void* resource;
    unsigned state;
    CleanupEntry() : resource(0), state(0) {}
};
// The four queue positions occupy separate 128-byte regions.
struct CleanupPointerRing {
    __declspec(align(128)) CleanupEntry* items[8];
    __declspec(align(128)) volatile unsigned start;
    __declspec(align(128)) volatile unsigned fetched;
    __declspec(align(128)) volatile unsigned end;
    __declspec(align(128)) volatile unsigned allocated;

    CleanupPointerRing() {
        memset(items, 0, sizeof(items));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};
struct CleanupEntryQueue {
    CleanupEntry entries[4];
    CleanupPointerRing queued, free;
    CleanupEntryQueue();
};
extern void BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add(CleanupPointerRing*, CleanupEntry*);
CleanupEntryQueue::CleanupEntryQueue() {
    for (unsigned i = 0; i < 4; ++i)
        BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add(&free, &entries[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_MovieResource

// @f4 0x140d27050  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096 {
template <int FREE_LIST_BITS, int AGE_SHIFT>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle() : m_uiBits(0) {}
    uint32_t m_uiBits;
};
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle {
public:
    BSPointerHandle() : Handle() {}
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27050
template <>
ObjQueueBase<
    PtrMultiProdCons<BSPointerHandle<TESObjectREFR>, 4096, 0>,
    BSPointerHandle<TESObjectREFR>,
    2048,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2048; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096

// @f4 0x140d27220  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128 {
struct ReferenceQueueItem {
    unsigned int handle;

    ReferenceQueueItem() : handle(0) {}
};

struct ReferencePointerQueue {
    ReferenceQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    ReferencePointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(ReferencePointerQueue* queue, ReferenceQueueItem* item);

// src: Reasoned from the ReferenceQueuePolicy caller and the BSTLocklessQueue object layout.
struct ReferenceObjectQueue {
    ReferenceQueueItem data[64];
    ReferencePointerQueue queued;
    ReferencePointerQueue free;

    ReferenceObjectQueue();
};

ReferenceObjectQueue::ReferenceObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128

// @f4 0x140d27430  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSAnimationGraphManager {
class BSAnimationGraphManager;
struct BSTSmartPointerIntrusiveRefCount {};
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : _p(0) {}
    T* _p;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27430
template <>
ObjQueueBase<
    PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager>, 128, 0>,
    BSTSmartPointer<BSAnimationGraphManager>,
    64,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 64; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSAnimationGraphManager

// @f4 0x140d27640  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BipedAnim {
struct BipedAnimQueueItem {
    void* object;

    BipedAnimQueueItem() : object(0) {}
};

struct BipedAnimPointerQueue {
    BipedAnimQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    BipedAnimPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_Add_BipedAnim(BipedAnimPointerQueue* queue, BipedAnimQueueItem* item);

// src: Reasoned from the BipedAnimQueuePolicy caller and the BSTLocklessQueue object layout.
struct BipedAnimObjectQueue {
    BipedAnimQueueItem data[64];
    BipedAnimPointerQueue queued;
    BipedAnimPointerQueue free;

    BipedAnimObjectQueue();
};

BipedAnimObjectQueue::BipedAnimObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_Add_BipedAnim(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BipedAnim

// @f4 0x140d27850  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSCloneReserver {
struct CloneReserverQueueItem {
    void* object;

    CloneReserverQueueItem() : object(0) {}
};

struct CloneReserverPointerQueue {
    CloneReserverQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    CloneReserverPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add(CloneReserverPointerQueue* queue, CloneReserverQueueItem* item);

// src: Reasoned from the CloneReserverQueuePolicy caller and the BSTLocklessQueue object layout.
struct CloneReserverObjectQueue {
    CloneReserverQueueItem data[64];
    CloneReserverPointerQueue queued;
    CloneReserverPointerQueue free;

    CloneReserverObjectQueue();
};

CloneReserverObjectQueue::CloneReserverObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSCloneReserver

// @f4 0x140d27a60  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSTempEffect_4096 {
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27a60
template <>
ObjQueueBase<
    PtrMultiProdCons<NiPointer<BSTempEffect>, 4096, 0>,
    NiPointer<BSTempEffect>,
    2048,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 2048; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSTempEffect_4096

// @f4 0x140d27c30  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSTempEffect_16 {
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    T* m_pObject;
};
namespace BSTLocklessQueue {

template <class T, uint32_t CAPACITY, uint32_t UNKNOWN>
class PtrMultiProdCons {
public:
    PtrMultiProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
        uiQueueFetched = 0;
        uiQueueAlloced = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueFetched;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
    __declspec(align(128)) volatile uint32_t uiQueueAlloced;
};

template <class T, uint32_t CAPACITY>
class PtrSingleProdCons {
public:
    PtrSingleProdCons() {
        memset(QueueA, 0, sizeof(QueueA));
        uiQueueStart = 0;
        uiQueueEnd = 0;
    }
    void Add(T* apObj);

    T* QueueA[CAPACITY];
    __declspec(align(128)) volatile uint32_t uiQueueStart;
    __declspec(align(128)) volatile uint32_t uiQueueEnd;
};

template <class QueueContainer, class T, uint32_t COUNT, uint32_t UNKNOWN>
class ObjQueueBase {
private:
    ObjQueueBase();

public:
    T ObjectA[COUNT];
    QueueContainer Queued;
    QueueContainer Free;
};

// src: PC_PDB_2019 0x140d27c30
template <>
ObjQueueBase<
    PtrMultiProdCons<NiPointer<BSTempEffect>, 32, 0>,
    NiPointer<BSTempEffect>,
    16,
    0>::ObjQueueBase() {
    for (uint32_t i = 0; i < 16; ++i) {
        Free.Add(&ObjectA[i]);
    }
}

}  // namespace BSTLocklessQueue
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_BSTempEffect_16

// @f4 0x140d27e20  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_NiPointer_NiAVObject {
struct Actor3DQueueItem {
    void* object;

    Actor3DQueueItem() : object(0) {}
};

struct Actor3DPointerQueue {
    Actor3DQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    Actor3DPointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add(Actor3DPointerQueue* queue, Actor3DQueueItem* item);

// src: Reasoned from the Actor3DQueuePolicy caller and the BSTLocklessQueue object layout.
struct Actor3DObjectQueue {
    Actor3DQueueItem data[64];
    Actor3DPointerQueue queued;
    Actor3DPointerQueue free;

    Actor3DObjectQueue();
};

Actor3DObjectQueue::Actor3DObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_NiPointer_NiAVObject

// @f4 0x140d28030  bscore/bstlocklessqueue.h:386
namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_QueuedFile {
struct QueuedFileQueueItem {
    void* object;

    QueuedFileQueueItem() : object(0) {}
};

struct QueuedFilePointerQueue {
    QueuedFileQueueItem* entries[128];
    __declspec(align(128)) volatile unsigned int start;
    __declspec(align(128)) volatile unsigned int fetched;
    __declspec(align(128)) volatile unsigned int end;
    __declspec(align(128)) volatile unsigned int allocated;

    QueuedFilePointerQueue() {
        memset(entries, 0, sizeof(entries));
        start = 0;
        end = 0;
        fetched = 0;
        allocated = 0;
    }
};

extern void BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add(QueuedFilePointerQueue* queue, QueuedFileQueueItem* item);

// src: Reasoned from the QueuedFileQueuePolicy caller and the BSTLocklessQueue object layout.
struct QueuedFileObjectQueue {
    QueuedFileQueueItem data[64];
    QueuedFilePointerQueue queued;
    QueuedFilePointerQueue free;

    QueuedFileObjectQueue();
};

QueuedFileObjectQueue::QueuedFileObjectQueue() {
    for (unsigned int i = 0; i != 64; ++i)
        BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add(&free, &data[i]);
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_ctor_QueuedFile

// @f4 0x140d28240  game/misc/DeferredDeleter.cpp:100
namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_ctor {
// src: PC_PDB_2019 0x140d28240

extern "C" const void* const ProcessQueuePolicyBase_ReferenceQueuePolicy_vftable;
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096(void*) throw();

struct QueueLock : public BSSpinLock {
    QueueLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct Arena {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    unsigned int count;
    Arena() : p1(0), p2(this), p3(0), p4(0), p5(0), p6(0), count(0) {}
};

struct ObjQueueBase {
    char pad[0x12400];
    ObjQueueBase() throw() {
        BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096(this);
    }
};

struct QueueWithOverflow : public ObjQueueBase {
    QueueLock overflowLock;
    Arena overflowQueue;
    QueueWithOverflow() throw() {}
};

struct ReferenceQueuePolicy {};

template <class T>
struct ProcessQueuePolicyBase {
    const void* vtable;
    char pad[0x78];
    QueueWithOverflow q;
    ProcessQueuePolicyBase() throw();
};

template <class T>
ProcessQueuePolicyBase<T>::ProcessQueuePolicyBase() throw() : vtable(&ProcessQueuePolicyBase_ReferenceQueuePolicy_vftable) {}

template ProcessQueuePolicyBase<ReferenceQueuePolicy>::ProcessQueuePolicyBase() throw();
}   // namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_ctor

// @f4 0x140d282b0  game/misc/DeferredDeleter.cpp:100
namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_ctor {
// src: PC_PDB_2019 0x140d282b0

extern "C" const void* const ProcessQueuePolicyBase_TempEffectQueuePolicy_vftable;
extern "C" void BSTLocklessQueue_ObjQueueBase_ctor_BSTempEffect_4096(void*) throw();

struct QueueLock : public BSSpinLock {
    QueueLock() {
        owningThread = 0;
        lockCount = 0;
    }
};

struct Arena {
    void* p1;
    void* p2;
    void* p3;
    void* p4;
    void* p5;
    void* p6;
    unsigned int count;
    Arena() : p1(0), p2(this), p3(0), p4(0), p5(0), p6(0), count(0) {}
};

struct ObjQueueBase {
    char pad[0x14400];
    ObjQueueBase() throw() {
        BSTLocklessQueue_ObjQueueBase_ctor_BSTempEffect_4096(this);
    }
};

struct QueueWithOverflow : public ObjQueueBase {
    QueueLock overflowLock;
    Arena overflowQueue;
    QueueWithOverflow() throw() {}
};

struct TempEffectQueuePolicy {};

template <class T>
struct ProcessQueuePolicyBase {
    const void* vtable;
    char pad[0x78];
    QueueWithOverflow q;
    ProcessQueuePolicyBase() throw();
};

template <class T>
ProcessQueuePolicyBase<T>::ProcessQueuePolicyBase() throw() : vtable(&ProcessQueuePolicyBase_TempEffectQueuePolicy_vftable) {}

template ProcessQueuePolicyBase<TempEffectQueuePolicy>::ProcessQueuePolicyBase() throw();
}   // namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_ctor

// @f4 0x140d28320  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_ctor {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_ctor(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_ctor

// @f4 0x140d28360  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_ctor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x200];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;
    char unknown284[0x7c];
    uint32_t count300;
    char unknown304[0x7c];
    uint32_t count380;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_ctor()
{
    memset(data, 0, sizeof(data));
    count200 = 0;
    count300 = 0;
    count280 = 0;
    count380 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_ctor

// @f4 0x140d283e0  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096 {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096

// @f4 0x140d28420  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128

// @f4 0x140d28460  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSAnimationGraphManager {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_ctor_BSAnimationGraphManager(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BSAnimationGraphManager

// @f4 0x140d284a0  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BipedAnim {
struct CounterBlock
{
    uint32_t count;
    uint32_t slots[31];
};

struct CounterTable
{
    uint32_t values[256];
    CounterBlock pending;
    CounterBlock available;
    CounterBlock completed;
    CounterBlock recycled;

    CounterTable* BSTLocklessQueue_PtrMultiProdCons_ctor_BipedAnim();
};

CounterTable* CounterTable::BSTLocklessQueue_PtrMultiProdCons_ctor_BipedAnim()
{
    memset(values, 0, sizeof(values));
    pending.count = 0;
    completed.count = 0;
    available.count = 0;
    recycled.count = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_ctor_BipedAnim

// @f4 0x140d284e0  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_ctor {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_ctor(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_ctor

// @f4 0x140d28520  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_ctor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_ctor()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_ctor

// @f4 0x140d28560  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_ctor {
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x100];
    uint32_t count100;
    char unknown104[0x7c];
    uint32_t count180;
    char unknown184[0x7c];
    uint32_t count200;
    char unknown204[0x7c];
    uint32_t count280;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_ctor()
{
    memset(data, 0, sizeof(data));
    count100 = 0;
    count200 = 0;
    count180 = 0;
    count280 = 0;
    return this;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_ctor

// @f4 0x140d285a0  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_ctor {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_ctor(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_ctor

// @f4 0x140d285e0  bscore/bstlocklessqueue.h:193
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_ctor {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_ctor(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
    return apArg1;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_ctor

// @f4 0x140d28620  game/misc/DeferredDeleter.cpp:469
namespace ns_QueuePostCleanupPolicy_MovieResourceQueuePolicy_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_MovieResource(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_MovieResource(this); }
    uint8_t pad[0x580];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueuePostCleanupPolicy_MovieResourceQueuePolicy_ctor

// @f4 0x140d28670  game/misc/DeferredDeleter.cpp:469
namespace ns_QueuePostCleanupPolicy_ReferenceQueuePolicy_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(this); }
    uint8_t pad[0xd00];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueuePostCleanupPolicy_ReferenceQueuePolicy_ctor

// @f4 0x140d286c0  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_TESBoundObject_64_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_TESBoundObject(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_TESBoundObject(this); }
    uint8_t pad[0xe00];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_TESBoundObject_64_ctor

// @f4 0x140d28710  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_MuzzleFlash_32_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_MuzzleFlash(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_MuzzleFlash(this); }
    uint8_t pad[0x900];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_MuzzleFlash_32_ctor

// @f4 0x140d28760  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_MovieResource_4_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_MovieResource(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_MovieResource(this); }
    uint8_t pad[0x580];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_MovieResource_4_ctor

// @f4 0x140d287b0  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_ctor_BSPointerHandle_TESObjectREFR {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(this); }
    uint8_t pad[0xd00];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_ctor_BSPointerHandle_TESObjectREFR

// @f4 0x140d28800  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_ctor_BSPointerHandle_2048 {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_PtrMultiProdCons_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096(this); }
    uint8_t pad[0x12400];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_ctor_BSPointerHandle_2048

// @f4 0x140d28850  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_ctor_BSAnimationGraphManager {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_BSAnimationGraphManager(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_BSAnimationGraphManager(this); }
    uint8_t pad[0xe00];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_ctor_BSAnimationGraphManager

// @f4 0x140d288a0  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_ctor_BipedAnim {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_BipedAnim(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_BipedAnim(this); }
    uint8_t pad[0xe00];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_ctor_BipedAnim

// @f4 0x140d288f0  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_BSCloneReserver(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_BSCloneReserver(this); }
    uint8_t pad[0xe00];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_ctor

// @f4 0x140d28940  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_BSTempEffect_16(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_BSTempEffect_16(this); }
    uint8_t pad[0x680];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_ctor

// @f4 0x140d28990  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_2048_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_BSTempEffect_4096(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_BSTempEffect_4096(this); }
    uint8_t pad[0x14400];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_2048_ctor

// @f4 0x140d289e0  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_NiPointer_NiAVObject(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_NiPointer_NiAVObject(this); }
    uint8_t pad[0xe00];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_ctor

// @f4 0x140d28a30  bssystem/IDeferredDeleter.h:261
namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_ctor {
extern "C" void __fastcall BSTLocklessQueue_ObjQueueBase_ctor_QueuedFile(void* self);

struct Base {
    Base() { BSTLocklessQueue_ObjQueueBase_ctor_QueuedFile(this); }
    uint8_t pad[0xe00];
};

struct Lock {
    volatile uint32_t threadId;
    volatile uint32_t lockCount;
    Lock() : threadId(0), lockCount(0) {}
};

struct Sub {
    uint64_t f0;
    void* f8;
    uint64_t f10;
    uint64_t f18;
    uint64_t f20;
    uint64_t f28;
    uint32_t f30;
    Sub() : f0(0), f8(this), f10(0), f18(0), f20(0), f28(0), f30(0) {}
};


class Cls : public Base {
public:
    // src: reasoned name
    Cls();
private:
    Lock lock_;
    Sub sub_;
};


// Initializes base state, lock header, and intrusive sub-table.
Cls::Cls() : Base(), lock_(), sub_() {}
}   // namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_ctor

// @f4 0x140d28a80  game/misc/DeferredDeleter.cpp:356
namespace ns_ReferenceHandleProcessPolicy_ReferenceQueuePolicy_ctor {
// Base constructor of the object.
void ProcessQueuePolicyBase_ReferenceQueuePolicy_ctor(ConstructedObject* object);

extern const char ReferenceHandleProcessPolicy_ReferenceQueuePolicy_vftable;

// Constructor: builds the base part, then installs this class's vtable.
ConstructedObject* ReferenceHandleProcessPolicy_ReferenceQueuePolicy_ctor(ConstructedObject* object)
{
    ProcessQueuePolicyBase_ReferenceQueuePolicy_ctor(object);
    object->vtable = &ReferenceHandleProcessPolicy_ReferenceQueuePolicy_vftable;
    return object;
}
}   // namespace ns_ReferenceHandleProcessPolicy_ReferenceQueuePolicy_ctor

// @f4 0x140d28ab0  game/misc/DeferredDeleter.cpp:442
// vftable of CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze>.  src: RTTI
extern const void* const TempEffectProcessPolicy_TempEffectQueuePolicy_vftable[];

struct CombatInventoryItem {
    const void* const* vftable;

    CombatInventoryItem* TempEffectProcessPolicy_TempEffectQueuePolicy_ctor();
};
// Base class constructor.
void ProcessQueuePolicyBase_TempEffectQueuePolicy_ctor(CombatInventoryItem* item);

// src: RTTI - CombatInventoryItemMagicT<CombatInventoryItemScroll, CombatMagicCasterParalyze> constructor.
CombatInventoryItem* CombatInventoryItem::TempEffectProcessPolicy_TempEffectQueuePolicy_ctor()
{
    ProcessQueuePolicyBase_TempEffectQueuePolicy_ctor(this);
    vftable = TempEffectProcessPolicy_TempEffectQueuePolicy_vftable;
    return this;
}

// @f4 0x140d28ae0  game/misc/DeferredDeleter.cpp:504
namespace ns_DDQueueCollection_ctor {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* array) throw();

extern const void* const BSTEventSink_PositionPlayerEvent_vftable[];
extern const void* const IDDQueueCollection_vftable[];
extern const void* const DDQueueCollection_vftable_BSTEventSink[];
extern const void* const DDQueueCollection_vftable_IDDQueueCollection[];

template <class Item, class Allocator = BSTArrayHeapAllocator>
struct BSTArray {  // src: RTTI
    Allocator allocator;
    BSTArrayBase elements;

    void Initialize() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&elements);
    }
};


template <class Event>
struct BSTEventSink {  // src: RTTI
    const void* const* eventSinkVtable;
};

template <class Event>
struct BSTEventSource {  // src: RTTI
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegisters;
    BSTArray<BSTEventSink<Event>*> pendingUnregisters;
    bool notifying;

    void InitializeLock() {
        lock.owningThread = 0;
        lock.lockCount = 0;
        static_cast<void>(lock);
    }
};

class IDDQueueCollection;  // src: RTTI
extern IDDQueueCollection* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;

template <class T>
struct BSTSingletonExplicit {  // src: RTTI
    void Publish() { BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS = static_cast<T*>(this); }
};

struct DDQueueInterface {  // src: reasoned name for the interface dispatch pointer
    const void* const* queueCollectionVtable;
};

class IDDQueueCollection : public DDQueueInterface, public BSTSingletonExplicit<IDDQueueCollection> {
public:
    BSTArray<IGCQueue*> queues;

    void Initialize() {
        Publish();
        queueCollectionVtable = IDDQueueCollection_vftable;
        queues.Initialize();
    }
};

namespace {
class DDQueueCollection;
}
extern DDQueueCollection* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;

template <class T>
struct BSTSingletonSDM {  // src: RTTI
    void Publish() { BSTSingletonSDMBase_pinstanceS_DDQueueCollection = static_cast<T*>(this); }

    bool ownsStorage;  // src: reasoned name for singleton storage state
};

namespace DeferredDeleter {
class QueueStatusEvent;  // src: RTTI
}

namespace {
class DDQueueCollection : public BSTEventSink<PositionPlayerEvent>,
                          public IDDQueueCollection,
                          public BSTSingletonSDM<DDQueueCollection> {
public:
    DDQueueCollection();

private:
    BSTEventSource<DeferredDeleter::QueueStatusEvent> statusEvents;
    bool enabled;  // src: reasoned name for the initial enabled state
};

// src: PC_PDB_2019 0x140d28ae0
DDQueueCollection::DDQueueCollection()
{
    BSTSingletonSDM<DDQueueCollection>::Publish();
    eventSinkVtable = BSTEventSink_PositionPlayerEvent_vftable;

    statusEvents.InitializeLock();
    statusEvents.sinks.Initialize();
    statusEvents.pendingRegisters.Initialize();
    statusEvents.pendingUnregisters.Initialize();
    statusEvents.notifying = false;

    IDDQueueCollection::Initialize();

    eventSinkVtable = DDQueueCollection_vftable_BSTEventSink;
    queueCollectionVtable = DDQueueCollection_vftable_IDDQueueCollection;
    enabled = true;
}
}  // namespace
}   // namespace ns_DDQueueCollection_ctor

// @f4 0x140d28bd0  bssystem/IDeferredDeleter.h:463
namespace ns_IDDQueueCollection_ctor {
extern "C" void* IDDQueueCollection_vftable;
extern "C" void* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);

struct IDDQueueCollection {
    void* vtable;
    uint8_t unk08[0x10];
};

extern "C" IDDQueueCollection* IDDQueueCollection_ctor(IDDQueueCollection* self)
{
    uint8_t* rbx = reinterpret_cast<uint8_t*>(self) + 8;
    if (rbx != nullptr) {
        BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS = rbx - 8;
    } else {
        BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS = nullptr;
    }
    self->vtable = &IDDQueueCollection_vftable;
    BSTArrayHeapAllocator_ctor(rbx);
    BSTArrayBase_ctor(rbx + 0x10);
    return self;
}
}   // namespace ns_IDDQueueCollection_ctor

// @f4 0x140d28d90  game/misc/DeferredDeleter.h:67
void BSFixedString_ctor_2(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* DeferredDeleter_QueueStatusEvent_ctor(char* self, void* aName, uint32_t aMaxSize, uint32_t aCurSize)
{
    BSFixedString_ctor_2(self);
    *reinterpret_cast<uint32_t*>((self + 0x8)) = aMaxSize;
    *reinterpret_cast<uint32_t*>((self + 0xC)) = aCurSize;
    return self;
}

// @f4 0x140d28dd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_DeferredDeleter {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_DeferredDeleter();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray::BSTArray_dtor_DeferredDeleter()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_dtor_DeferredDeleter

// @f4 0x140d28e10  bscore/BSTArray.inl:155
namespace ns_BSTArray_IGCQueue_BSTArrayHeapAllocator_dtor {
struct IGCQueue;  // IGCQueue
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<IGCQueue*, BSTArrayHeapAllocator>
struct IGCQueuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_IGCQueue_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void IGCQueuePtrArray::BSTArray_IGCQueue_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_IGCQueue_BSTArrayHeapAllocator_dtor

// @f4 0x140d28e90
namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_dtor {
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
void BSTEventSource_DeferredDeleter_QueueStatusEvent_dtor(Object* object) {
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
}   // namespace ns_BSTEventSource_DeferredDeleter_QueueStatusEvent_dtor

// @f4 0x140d28f30  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_dtor {
struct Slot {
    uint64_t f0;
};

struct Block {
    Slot slots[256];
    Block* next;
};

struct LocalBlockQueue {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot* writeCur;
    Slot* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_dtor();
};

// src: reasoned name (BlockQueue destructor)
void LocalBlockQueue::BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_dtor() {
    while (count != 0) {
        ++readCur;
        Slot* end = reinterpret_cast<Slot*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_dtor

// @f4 0x140d29030  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_dtor {
struct Slot {
    uint64_t f0;
};

struct Block {
    Slot slots[256];
    Block* next;
};

struct LocalBlockQueue {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot* writeCur;
    Slot* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_dtor();
};

// src: reasoned name (BlockQueue destructor)
void LocalBlockQueue::BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_dtor() {
    while (count != 0) {
        ++readCur;
        Slot* end = reinterpret_cast<Slot*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_dtor

// @f4 0x140d29130  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_dtor {
struct Slot {
    uint64_t f0, f1;
};

struct Block {
    Slot slots[256];
    Block* next;
};

struct LocalBlockQueue {
    Block* head;
    Block** tailPtr;
    Block* tail;
    Block* freeList;
    Slot* writeCur;
    Slot* readCur;
    uint32_t count;

    void BSTObjectArenaHeapAlloc_Deallocate(Block* blk);
    void BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_dtor();
};

// src: reasoned name (BlockQueue destructor)
void LocalBlockQueue::BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_dtor() {
    while (count != 0) {
        ++readCur;
        Slot* end = reinterpret_cast<Slot*>(&head->next);
        if (readCur >= end) {
            Block* next = *reinterpret_cast<Block**>(end);
            if (head == tail) {
                writeCur = 0;
                readCur = 0;
                tailPtr = &head;
                tail = 0;
            } else {
                readCur = next->slots;
            }
            BSTObjectArenaHeapAlloc_Deallocate(head);
            head = next;
        }
        --count;
    }
    while (head) {
        Block* next = head->next;
        if (head == tail) {
            writeCur = 0;
            readCur = 0;
            tailPtr = &head;
            tail = 0;
        } else {
            readCur = next->slots;
        }
        BSTObjectArenaHeapAlloc_Deallocate(head);
        head = next;
    }
    tail = 0;
    writeCur = 0;
    readCur = 0;
    tailPtr = &head;
    while (freeList) {
        Block* next = freeList->next;
        BSTObjectArenaHeapAlloc_Deallocate(freeList);
        freeList = next;
    }
}
}   // namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_dtor

// @f4 0x140d29230  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc {
struct QueuePage {
    uint32_t items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    uint32_t* writePtr;
    uint32_t* readPtr;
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

// src: reasoned name (destroy POD paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
}   // namespace ns_BSTObjectArena_dtor_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc

// @f4 0x140d29330  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSAnimationGraphManager {
struct BSAnimationGraphManager {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem {
    BSAnimationGraphManager* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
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

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
}   // namespace ns_BSTObjectArena_dtor_BSAnimationGraphManager

// @f4 0x140d29450  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BipedAnim {

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// A reference count kept inside the object.  src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// The release policy of BSTSmartPointer for objects with their own reference count.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->~T();
            T::operator delete(object);
        }
    }
};

// A pointer that holds a reference to its object.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefManager::Release(object);
        }
    }
    T* object;
};

// The biped animation data of an actor.  src: PC_PDB_2019 (class name)
class BipedAnim : public BSIntrusiveRefCounted {
public:
    // BipedAnim::~BipedAnim  // src: PC_PDB_2019 0x1401bdc10
    ~BipedAnim();
    void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    ~BSTObjectArena();

    // Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
    void ClearFront(bool freePages)
    {
        front->~T();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<T*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }

    // Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
    void Clear(bool freePages)
    {
        while (size) {
            ClearFront(freePages);
        }
        while (head) {
            Page* next = head->next;
            if (head == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (freePages) {
                this->Deallocate(head);
            } else {
                head->next = this->freePages;
                this->freePages = head;
            }
            head = next;
        }
        last = 0;
        back = 0;
        front = 0;
        tail = &head;
        if (freePages) {
            while (this->freePages) {
                Page* next = this->freePages->next;
                this->Deallocate(this->freePages);
                this->freePages = next;
            }
        }
    }

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Frees every item and page.  src: PC_PDB_2019 0x140d29450
template <>
BSTObjectArena<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaHeapAlloc, 256>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace ns_BSTObjectArena_dtor_BipedAnim

// @f4 0x140d295a0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_dtor_BSCloneReserver {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    NiRefObject* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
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

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
}   // namespace ns_BSTObjectArena_dtor_BSCloneReserver

// @f4 0x140d296b0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    NiRefObject* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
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

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
}   // namespace ns_BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor

// @f4 0x140d297c0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_dtor {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    NiRefObject* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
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

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_dtor

// @f4 0x140d298d0  bscore/BSTObjectArena.h:149
namespace ns_BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_dtor {
struct IOTask {
    virtual void DeleteObj(int freeMem);
    uint64_t headerFields[5];
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteObj(1);
        }
        return remaining;
    }
};
struct QueueElem {
    IOTask* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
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

// src: reasoned name (destroy refcounted smart-pointer paged queue entries and release all pages)
void DestroyPagedQueue(PagedQueue* q) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
}   // namespace ns_BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_dtor

// @f4 0x140d29c10  bssystem/IDeferredDeleter.h:524
namespace ns_CleanupQueue_dtor_Actor3DQueuePolicy {
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};

extern unsigned char IGCQueue_vftable[];
extern unsigned char CleanupQueue_vftable_Actor3DQueuePolicy[];
extern unsigned char BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy[];

__int64 BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_dtor(__int64);
unsigned char QueueWithOverflow_NiPointer_NiAVObject_64_Pop(__int64, __int64);
int IDDQueueCollection_UnregisterQueue(__int64, __int64);

__int64 CleanupQueue_dtor_Actor3DQueuePolicy(__int64 self)
{
    __int64 zero;
    union {
        NiRefObject* item;
        unsigned char pad_1[4];
    };
    long refs;
    NiRefObject** p;
    int i;
    unsigned char popped;
    __int64 coll;
    __int64 vt;

    zero = 0;
    *(__int64*)self = (__int64)CleanupQueue_vftable_Actor3DQueuePolicy;

    do {
        item = (NiRefObject*)zero;
        popped = QueueWithOverflow_NiPointer_NiAVObject_64_Pop(self + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 8));
            if (refs == 0)
                item->s1();
        }
    } while (popped != 0);

    coll = *(__int64*)BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
    if (coll != 0)
        IDDQueueCollection_UnregisterQueue(coll, self);

    BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_dtor(self + 0xe88);

    p = (NiRefObject**)(self + 0x280);
    i = 63;
    do {
        NiRefObject* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 8));
            if (refs == 0)
                obj->s1();
        }
    } while (--i >= 0);

    vt = (__int64)IGCQueue_vftable;
    *(__int64*)BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy = zero;
    *(__int64*)self = vt;
    return vt;
}
}   // namespace ns_CleanupQueue_dtor_Actor3DQueuePolicy

// @f4 0x140d29e70  bssystem/IDeferredDeleter.h:524
namespace ns_CleanupQueue_dtor_BipedAnimQueuePolicy {
extern const unsigned char IGCQueue_vftable[];
extern const unsigned char CleanupQueue_vftable_BipedAnimQueuePolicy[];
extern unsigned char MemoryManager_Instance_cbuffer[];
extern unsigned MemoryManager_Instance_uiinitFence;
extern unsigned __int64 BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
extern unsigned __int64 BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy;

void MemoryManager_UpdateInitState(void* cbuffer, unsigned* initFence);
void MemoryManager_Deallocate(void* cbuffer, void* block, int flags);
void BSTObjectArena_dtor_BipedAnim(void* arena);
void BSTLocklessQueue_ObjQueueBase_dtor_BipedAnim(void* queue);
bool QueueWithOverflow_Pop_BipedAnim(void* queue, void* out);
void IDDQueueCollection_UnregisterQueue(void* collection, void* queue);
void BipedAnim_dtor(void* biped);

// BipedAnim instance drained from the queue; first field is the intrusive ref count.
struct RefCountedBiped
{
    volatile long m_refCount;
};

// BSTSmartPointer<BipedAnim,BSTSmartPointerIntrusiveRefCount>: the item the queue hands out.
struct BipedAnimPtr
{
    RefCountedBiped* m_pPointer;
};

// Item queue of the cleanup queue: lockless item queue plus its overflow arena.
struct QueueWithOverflow
{
    char m_ItemQueue[0xE08];   // 0x080 BSTLocklessQueue::ObjQueueBase
    char m_OverflowA[0xF8];    // 0xE88 BSTObjectArena

    ~QueueWithOverflow()
    {
        BSTObjectArena_dtor_BipedAnim(m_OverflowA);
        BSTLocklessQueue_ObjQueueBase_dtor_BipedAnim(m_ItemQueue);
    }
};

struct BipedAnimQueueBlock
{
    const void* m_vfptr;       // 0x000 IGCQueue vtable slot
    char m_pad08[0x78];        // 0x008
    QueueWithOverflow m_ItemQueue; // 0x080 (3968 bytes total)
};

// src: PC_PDB_2019 0x140d29e70 CleanupQueue<BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>::~CleanupQueue
void CleanupQueue_dtor_BipedAnimQueuePolicy(BipedAnimQueueBlock* a_queue)
{
    a_queue->m_vfptr = CleanupQueue_vftable_BipedAnimQueuePolicy;

    BipedAnimPtr item;
    bool popped;
    do
    {
        item.m_pPointer = nullptr;
        popped = QueueWithOverflow_Pop_BipedAnim(&a_queue->m_ItemQueue, &item);
        if (item.m_pPointer != nullptr && _InterlockedDecrement(&item.m_pPointer->m_refCount) == 0)
        {
            RefCountedBiped* biped = item.m_pPointer;
            BipedAnim_dtor(biped);
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, biped, 0);
        }
    } while (popped);

    void* collection = (void*)BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
    if (collection != nullptr)
        IDDQueueCollection_UnregisterQueue(collection, a_queue);

    a_queue->m_ItemQueue.~QueueWithOverflow();

    BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy = 0;
    a_queue->m_vfptr = IGCQueue_vftable;
}
}   // namespace ns_CleanupQueue_dtor_BipedAnimQueuePolicy

// @f4 0x140d29f50  bssystem/IDeferredDeleter.h:524
namespace ns_CleanupQueue_dtor_CloneReserverQueuePolicy {
struct NiRefObject {
    virtual void s0();
    virtual void s1();
};

extern unsigned char IGCQueue_vftable[];
extern unsigned char CleanupQueue_vftable_CloneReserverQueuePolicy[];
extern unsigned char BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy[];

__int64 BSTObjectArena_dtor_BSCloneReserver(__int64);
unsigned char QueueWithOverflow_NiPointer_BSCloneReserver_64_Pop(__int64, __int64);
int IDDQueueCollection_UnregisterQueue(__int64, __int64);

__int64 CleanupQueue_dtor_CloneReserverQueuePolicy(__int64 self)
{
    __int64 zero;
    union {
        NiRefObject* item;
        unsigned char pad_1[4];
    };
    long refs;
    NiRefObject** p;
    int i;
    unsigned char popped;
    __int64 coll;
    __int64 vt;

    zero = 0;
    *(__int64*)self = (__int64)CleanupQueue_vftable_CloneReserverQueuePolicy;

    do {
        item = (NiRefObject*)zero;
        popped = QueueWithOverflow_NiPointer_BSCloneReserver_64_Pop(self + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 8));
            if (refs == 0)
                item->s1();
        }
    } while (popped != 0);

    coll = *(__int64*)BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
    if (coll != 0)
        IDDQueueCollection_UnregisterQueue(coll, self);

    BSTObjectArena_dtor_BSCloneReserver(self + 0xe88);

    p = (NiRefObject**)(self + 0x280);
    i = 63;
    do {
        NiRefObject* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 8));
            if (refs == 0)
                obj->s1();
        }
    } while (--i >= 0);

    vt = (__int64)IGCQueue_vftable;
    *(__int64*)BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy = zero;
    *(__int64*)self = vt;
    return vt;
}
}   // namespace ns_CleanupQueue_dtor_CloneReserverQueuePolicy

// @f4 0x140d2a230  bssystem/IDeferredDeleter.h:524
namespace ns_CleanupQueue_dtor_QueuedFileQueuePolicy {
struct IOTask {
    virtual void DeleteThis(int);
};

extern unsigned char IGCQueue_vftable[];
extern unsigned char CleanupQueue_vftable_QueuedFileQueuePolicy[];
extern unsigned char BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS[];
extern unsigned char BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy[];

__int64 BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_dtor(__int64) throw();
unsigned char QueueWithOverflow_NiPointer_QueuedFile_64_Pop(__int64, __int64);
int IDDQueueCollection_UnregisterQueue(__int64, __int64);

__int64 CleanupQueue_dtor_QueuedFileQueuePolicy(__int64 self)
{
    __int64 zero;
    union {
    IOTask* item;
    unsigned char pad_1[4]; };
    long refs;

    IOTask** p;
    int i;


    zero = 0;
    *(__int64*)((self)) = (__int64)CleanupQueue_vftable_QueuedFileQueuePolicy;

    unsigned char popped;

    do {
        item = (IOTask*)zero;
        popped = QueueWithOverflow_NiPointer_QueuedFile_64_Pop(self + 0x80, (__int64)&item);
        if (item != 0) {
            refs = _InterlockedDecrement((long*)((char*)item + 0x30));
            if (refs == 0)
                item->DeleteThis(1);
        }
    } while (popped != 0);
    __int64 coll;

    coll = *(__int64*)BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;
    if (coll != 0)
        IDDQueueCollection_UnregisterQueue(coll, self);

    BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_dtor(self + 0xe88);

    p = (IOTask**)(self + 0x280);
    i = 63;
    do {
        IOTask* obj = *--p;
        if (obj != 0) {
            refs = _InterlockedDecrement((long*)((char*)obj + 0x30));
            if (refs == 0)
                obj->DeleteThis(1);
        }
    } while (--i >= 0);
    __int64 vt;

    vt = (__int64)IGCQueue_vftable;
    *(__int64*)BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy = zero;
    *(__int64*)(self) = vt;
    return vt;
}
}   // namespace ns_CleanupQueue_dtor_QueuedFileQueuePolicy

// @f4 0x140d2a620
namespace ns_BSTLocklessQueue_ObjMultiProdCons_dtor_BSTSmartPointer {
class BSAnimationGraphManager
{
public:
    virtual void unknown000(int value) = 0;
    long uiRefCount;
};

struct HandleEntry
{
    BSAnimationGraphManager* object;
};

void BSTLocklessQueue_ObjMultiProdCons_dtor_BSTSmartPointer(HandleEntry* entries)
{
    HandleEntry* entry = entries + 0x40;
    for (int count = 0x3f; count >= 0; --count)
    {
        BSAnimationGraphManager* object = (--entry)->object;
        if (object != NULL && _InterlockedDecrement(&object->uiRefCount) == 0)
            object->unknown000(1);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_dtor_BSTSmartPointer

// @f4 0x140d2a680
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_dtor {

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


// Sixty-four reference-counted pointers; BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_dtor releases them last to first.
struct PointerArray64
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_dtor();
};

void PointerArray64::BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_dtor()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSCloneReserver_64_0_dtor

// @f4 0x140d2a6d0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_dtor {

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

// Sixteen reference-counted pointers; BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_dtor releases them last to first.
struct PointerArray16
{
	NiPointer<NiRefObject> m_items[16];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_dtor();
};

void PointerArray16::BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_dtor()
{
	NiPointer<NiRefObject>* item = m_items + 16;
	for (int i = 15; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_16_0_dtor

// @f4 0x140d2a720
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_dtor {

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

// Two thousand and forty-eight reference-counted pointers; BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_dtor releases them last to first.
struct PointerArray2048
{
	NiPointer<NiRefObject> m_items[2048];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_dtor();
};

void PointerArray2048::BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_dtor()
{
	NiPointer<NiRefObject>* item = m_items + 2048;
	for (int i = 2047; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_BSTempEffect_2048_0_dtor

// @f4 0x140d2a770
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_dtor {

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

// Sixty-four reference-counted pointers; BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_dtor releases them last to first.
struct PointerArray64B
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_dtor();
};

void PointerArray64B::BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_dtor()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_NiAVObject_64_0_dtor

// @f4 0x140d2a7c0
namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_dtor {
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

// Sixty-four pointers to such objects; BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_dtor releases them last to first.
struct CountAt30PointerArray64
{
	NiPointer<IOTask> m_items[64];  // 000

	void BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_dtor();
};

void CountAt30PointerArray64::BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_dtor()
{
	NiPointer<IOTask>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjMultiProdCons_NiPointer_QueuedFile_64_0_dtor

// @f4 0x140d2a810
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSAnimationGraphManager {
class BSAnimationGraphManager
{
public:
    virtual void unknown000(int value) = 0;
    long uiRefCount;
};

struct HandleEntry
{
    BSAnimationGraphManager* object;
};

void BSTLocklessQueue_ObjQueueBase_dtor_BSAnimationGraphManager(HandleEntry* entries)
{
    HandleEntry* entry = entries + 0x40;
    for (int count = 0x3f; count >= 0; --count)
    {
        BSAnimationGraphManager* object = (--entry)->object;
        if (object != NULL && _InterlockedDecrement(&object->uiRefCount) == 0)
            object->unknown000(1);
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSAnimationGraphManager

// @f4 0x140d2a860
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BipedAnim {
extern "C" {
void BipedAnim_dtor(void* p);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint32_t MemoryManager_Instance_cbuffer;
}

void BSTLocklessQueue_ObjQueueBase_dtor_BipedAnim(void** arr)
{
    void** cur = arr + 0x40;
    for (int32_t i = 0x3f; i >= 0; --i) {
        --cur;
        long* p = static_cast<long*>(*cur);
        if (p && _InterlockedDecrement(p) == 0) {
            BipedAnim_dtor(p);
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, 0);
        }
    }
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BipedAnim

// @f4 0x140d2a8e0
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSCloneReserver {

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

// Sixty-four reference-counted pointers; BSTLocklessQueue_ObjQueueBase_dtor_BSCloneReserver releases them last to first.
struct PointerArray64C
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_BSCloneReserver();
};

void PointerArray64C::BSTLocklessQueue_ObjQueueBase_dtor_BSCloneReserver()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSCloneReserver

// @f4 0x140d2a930
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSTempEffect_4096 {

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

// Two thousand and forty-eight reference-counted pointers; BSTLocklessQueue_ObjQueueBase_dtor_BSTempEffect_4096 releases them last to first.
struct PointerArray2048B
{
	NiPointer<NiRefObject> m_items[2048];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_BSTempEffect_4096();
};

void PointerArray2048B::BSTLocklessQueue_ObjQueueBase_dtor_BSTempEffect_4096()
{
	NiPointer<NiRefObject>* item = m_items + 2048;
	for (int i = 2047; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSTempEffect_4096

// @f4 0x140d2a980
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSTempEffect_32 {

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

// Sixteen reference-counted pointers; BSTLocklessQueue_ObjQueueBase_dtor_BSTempEffect_32 releases them last to first.
struct PointerArray16B
{
	NiPointer<NiRefObject> m_items[16];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_BSTempEffect_32();
};

void PointerArray16B::BSTLocklessQueue_ObjQueueBase_dtor_BSTempEffect_32()
{
	NiPointer<NiRefObject>* item = m_items + 16;
	for (int i = 15; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_BSTempEffect_32

// @f4 0x140d2a9d0
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_NiPointer_NiAVObject {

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

// Sixty-four reference-counted pointers; BSTLocklessQueue_ObjQueueBase_dtor_NiPointer_NiAVObject releases them last to first.
struct PointerArray64D
{
	NiPointer<NiRefObject> m_items[64];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_NiPointer_NiAVObject();
};

void PointerArray64D::BSTLocklessQueue_ObjQueueBase_dtor_NiPointer_NiAVObject()
{
	NiPointer<NiRefObject>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_NiPointer_NiAVObject

// @f4 0x140d2aa20
namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_QueuedFile {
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

// Sixty-four pointers to such objects; BSTLocklessQueue_ObjQueueBase_dtor_QueuedFile releases them last to first.
struct CountAt30PointerArray64B
{
	NiPointer<IOTask> m_items[64];  // 000

	void BSTLocklessQueue_ObjQueueBase_dtor_QueuedFile();
};

void CountAt30PointerArray64B::BSTLocklessQueue_ObjQueueBase_dtor_QueuedFile()
{
	NiPointer<IOTask>* item = m_items + 64;
	for (int i = 63; i >= 0; --i) {
		--item;
		item->Release();
	}
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_dtor_QueuedFile

// @f4 0x140d2aa90  game/misc/DeferredDeleter.cpp:111
namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_dtor {
struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct SubObject
{
    uint64_t unk00;
};

struct EffectQueue
{
    void* vtable;
    uint8_t unk08Data[0x78];
    NiRefObject* entries[2048];
    uint8_t unk4080[0x10408];
    SubObject subObject;
};

extern uint8_t ProcessQueuePolicyBase_TempEffectQueuePolicy_vftable;

extern "C" void BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor(void* object);

void ProcessQueuePolicyBase_TempEffectQueuePolicy_dtor(EffectQueue* queue)
{
    queue->vtable = &ProcessQueuePolicyBase_TempEffectQueuePolicy_vftable;
    BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor(&queue->subObject);

    NiRefObject** slot = queue->entries + 2048;
    for (int i = 2047; i >= 0; --i)
    {
        NiRefObject* ref = *--slot;
        if (ref != 0)
        {
            long count0 = _InterlockedDecrement(&ref->m_uiRefCount);
            if (count0 == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_dtor

// @f4 0x140d2ab60
// src: PDB 1.10.155
void BSTObjectArena_dtor_BSAnimationGraphManager(void* object);

// src: PDB 1.10.155
// QueueWithOverflow<BSTSmartPointer<BSAnimationGraphManager,BSTSmartPointerIntrusiveRefCount>,64>::~QueueWithOverflow
void QueueWithOverflow_dtor_BSAnimationGraphManager(void* self) {
    char* base = (char*)self;
    BSTObjectArena_dtor_BSAnimationGraphManager(base + 0xe08);

    void** item = (void**)(base + 0x200);
    for (int i = 63; i >= 0; --i) {
        --item;
        void* ptr = *item;
        if (ptr != 0) {
            long* refCount = (long*)ptr + 2;
            if (_InterlockedDecrement(refCount) == 0) {
                (*(void (__fastcall***)(void*, __int64))ptr)[0](ptr, 1);
            }
        }
    }
}

// @f4 0x140d2abc0
namespace ns_QueueWithOverflow_dtor_BipedAnim {
// QueueWithOverflow_dtor_BipedAnim: runs BSTObjectArena_dtor_BipedAnim on its part at +0xE08, then BSTLocklessQueue_ObjQueueBase_dtor_BipedAnim on itself.
// src: reasoned (name unknown)
struct Inner {
    uint64_t unk00;  // 00

    void BSTObjectArena_dtor_BipedAnim();
};

struct Object {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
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
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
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
    uint64_t unk228;  // 228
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
    uint64_t unk288;  // 288
    uint64_t unk290;  // 290
    uint64_t unk298;  // 298
    uint64_t unk2A0;  // 2A0
    uint64_t unk2A8;  // 2A8
    uint64_t unk2B0;  // 2B0
    uint64_t unk2B8;  // 2B8
    uint64_t unk2C0;  // 2C0
    uint64_t unk2C8;  // 2C8
    uint64_t unk2D0;  // 2D0
    uint64_t unk2D8;  // 2D8
    uint64_t unk2E0;  // 2E0
    uint64_t unk2E8;  // 2E8
    uint64_t unk2F0;  // 2F0
    uint64_t unk2F8;  // 2F8
    uint64_t unk300;  // 300
    uint64_t unk308;  // 308
    uint64_t unk310;  // 310
    uint64_t unk318;  // 318
    uint64_t unk320;  // 320
    uint64_t unk328;  // 328
    uint64_t unk330;  // 330
    uint64_t unk338;  // 338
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
    uint64_t unk390;  // 390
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
    uint64_t unk400;  // 400
    uint64_t unk408;  // 408
    uint64_t unk410;  // 410
    uint64_t unk418;  // 418
    uint64_t unk420;  // 420
    uint64_t unk428;  // 428
    uint64_t unk430;  // 430
    uint64_t unk438;  // 438
    uint64_t unk440;  // 440
    uint64_t unk448;  // 448
    uint64_t unk450;  // 450
    uint64_t unk458;  // 458
    uint64_t unk460;  // 460
    uint64_t unk468;  // 468
    uint64_t unk470;  // 470
    uint64_t unk478;  // 478
    uint64_t unk480;  // 480
    uint64_t unk488;  // 488
    uint64_t unk490;  // 490
    uint64_t unk498;  // 498
    uint64_t unk4A0;  // 4A0
    uint64_t unk4A8;  // 4A8
    uint64_t unk4B0;  // 4B0
    uint64_t unk4B8;  // 4B8
    uint64_t unk4C0;  // 4C0
    uint64_t unk4C8;  // 4C8
    uint64_t unk4D0;  // 4D0
    uint64_t unk4D8;  // 4D8
    uint64_t unk4E0;  // 4E0
    uint64_t unk4E8;  // 4E8
    uint64_t unk4F0;  // 4F0
    uint64_t unk4F8;  // 4F8
    uint64_t unk500;  // 500
    uint64_t unk508;  // 508
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    uint64_t unk758;  // 758
    uint64_t unk760;  // 760
    uint64_t unk768;  // 768
    uint64_t unk770;  // 770
    uint64_t unk778;  // 778
    uint64_t unk780;  // 780
    uint64_t unk788;  // 788
    uint64_t unk790;  // 790
    uint64_t unk798;  // 798
    uint64_t unk7A0;  // 7A0
    uint64_t unk7A8;  // 7A8
    uint64_t unk7B0;  // 7B0
    uint64_t unk7B8;  // 7B8
    uint64_t unk7C0;  // 7C0
    uint64_t unk7C8;  // 7C8
    uint64_t unk7D0;  // 7D0
    uint64_t unk7D8;  // 7D8
    uint64_t unk7E0;  // 7E0
    uint64_t unk7E8;  // 7E8
    uint64_t unk7F0;  // 7F0
    uint64_t unk7F8;  // 7F8
    uint64_t unk800;  // 800
    uint64_t unk808;  // 808
    uint64_t unk810;  // 810
    uint64_t unk818;  // 818
    uint64_t unk820;  // 820
    uint64_t unk828;  // 828
    uint64_t unk830;  // 830
    uint64_t unk838;  // 838
    uint64_t unk840;  // 840
    uint64_t unk848;  // 848
    uint64_t unk850;  // 850
    uint64_t unk858;  // 858
    uint64_t unk860;  // 860
    uint64_t unk868;  // 868
    uint64_t unk870;  // 870
    uint64_t unk878;  // 878
    uint64_t unk880;  // 880
    uint64_t unk888;  // 888
    uint64_t unk890;  // 890
    uint64_t unk898;  // 898
    uint64_t unk8A0;  // 8A0
    uint64_t unk8A8;  // 8A8
    uint64_t unk8B0;  // 8B0
    uint64_t unk8B8;  // 8B8
    uint64_t unk8C0;  // 8C0
    uint64_t unk8C8;  // 8C8
    uint64_t unk8D0;  // 8D0
    uint64_t unk8D8;  // 8D8
    uint64_t unk8E0;  // 8E0
    uint64_t unk8E8;  // 8E8
    uint64_t unk8F0;  // 8F0
    uint64_t unk8F8;  // 8F8
    uint64_t unk900;  // 900
    uint64_t unk908;  // 908
    uint64_t unk910;  // 910
    uint64_t unk918;  // 918
    uint64_t unk920;  // 920
    uint64_t unk928;  // 928
    uint64_t unk930;  // 930
    uint64_t unk938;  // 938
    uint64_t unk940;  // 940
    uint64_t unk948;  // 948
    uint64_t unk950;  // 950
    uint64_t unk958;  // 958
    uint64_t unk960;  // 960
    uint64_t unk968;  // 968
    uint64_t unk970;  // 970
    uint64_t unk978;  // 978
    uint64_t unk980;  // 980
    uint64_t unk988;  // 988
    uint64_t unk990;  // 990
    uint64_t unk998;  // 998
    uint64_t unk9A0;  // 9A0
    uint64_t unk9A8;  // 9A8
    uint64_t unk9B0;  // 9B0
    uint64_t unk9B8;  // 9B8
    uint64_t unk9C0;  // 9C0
    uint64_t unk9C8;  // 9C8
    uint64_t unk9D0;  // 9D0
    uint64_t unk9D8;  // 9D8
    uint64_t unk9E0;  // 9E0
    uint64_t unk9E8;  // 9E8
    uint64_t unk9F0;  // 9F0
    uint64_t unk9F8;  // 9F8
    uint64_t unkA00;  // A00
    uint64_t unkA08;  // A08
    uint64_t unkA10;  // A10
    uint64_t unkA18;  // A18
    uint64_t unkA20;  // A20
    uint64_t unkA28;  // A28
    uint64_t unkA30;  // A30
    uint64_t unkA38;  // A38
    uint64_t unkA40;  // A40
    uint64_t unkA48;  // A48
    uint64_t unkA50;  // A50
    uint64_t unkA58;  // A58
    uint64_t unkA60;  // A60
    uint64_t unkA68;  // A68
    uint64_t unkA70;  // A70
    uint64_t unkA78;  // A78
    uint64_t unkA80;  // A80
    uint64_t unkA88;  // A88
    uint64_t unkA90;  // A90
    uint64_t unkA98;  // A98
    uint64_t unkAA0;  // AA0
    uint64_t unkAA8;  // AA8
    uint64_t unkAB0;  // AB0
    uint64_t unkAB8;  // AB8
    uint64_t unkAC0;  // AC0
    uint64_t unkAC8;  // AC8
    uint64_t unkAD0;  // AD0
    uint64_t unkAD8;  // AD8
    uint64_t unkAE0;  // AE0
    uint64_t unkAE8;  // AE8
    uint64_t unkAF0;  // AF0
    uint64_t unkAF8;  // AF8
    uint64_t unkB00;  // B00
    uint64_t unkB08;  // B08
    uint64_t unkB10;  // B10
    uint64_t unkB18;  // B18
    uint64_t unkB20;  // B20
    uint64_t unkB28;  // B28
    uint64_t unkB30;  // B30
    uint64_t unkB38;  // B38
    uint64_t unkB40;  // B40
    uint64_t unkB48;  // B48
    uint64_t unkB50;  // B50
    uint64_t unkB58;  // B58
    uint64_t unkB60;  // B60
    uint64_t unkB68;  // B68
    uint64_t unkB70;  // B70
    uint64_t unkB78;  // B78
    uint64_t unkB80;  // B80
    uint64_t unkB88;  // B88
    uint64_t unkB90;  // B90
    uint64_t unkB98;  // B98
    uint64_t unkBA0;  // BA0
    uint64_t unkBA8;  // BA8
    uint64_t unkBB0;  // BB0
    uint64_t unkBB8;  // BB8
    uint64_t unkBC0;  // BC0
    uint64_t unkBC8;  // BC8
    uint64_t unkBD0;  // BD0
    uint64_t unkBD8;  // BD8
    uint64_t unkBE0;  // BE0
    uint64_t unkBE8;  // BE8
    uint64_t unkBF0;  // BF0
    uint64_t unkBF8;  // BF8
    uint64_t unkC00;  // C00
    uint64_t unkC08;  // C08
    uint64_t unkC10;  // C10
    uint64_t unkC18;  // C18
    uint64_t unkC20;  // C20
    uint64_t unkC28;  // C28
    uint64_t unkC30;  // C30
    uint64_t unkC38;  // C38
    uint64_t unkC40;  // C40
    uint64_t unkC48;  // C48
    uint64_t unkC50;  // C50
    uint64_t unkC58;  // C58
    uint64_t unkC60;  // C60
    uint64_t unkC68;  // C68
    uint64_t unkC70;  // C70
    uint64_t unkC78;  // C78
    uint64_t unkC80;  // C80
    uint64_t unkC88;  // C88
    uint64_t unkC90;  // C90
    uint64_t unkC98;  // C98
    uint64_t unkCA0;  // CA0
    uint64_t unkCA8;  // CA8
    uint64_t unkCB0;  // CB0
    uint64_t unkCB8;  // CB8
    uint64_t unkCC0;  // CC0
    uint64_t unkCC8;  // CC8
    uint64_t unkCD0;  // CD0
    uint64_t unkCD8;  // CD8
    uint64_t unkCE0;  // CE0
    uint64_t unkCE8;  // CE8
    uint64_t unkCF0;  // CF0
    uint64_t unkCF8;  // CF8
    uint64_t unkD00;  // D00
    uint64_t unkD08;  // D08
    uint64_t unkD10;  // D10
    uint64_t unkD18;  // D18
    uint64_t unkD20;  // D20
    uint64_t unkD28;  // D28
    uint64_t unkD30;  // D30
    uint64_t unkD38;  // D38
    uint64_t unkD40;  // D40
    uint64_t unkD48;  // D48
    uint64_t unkD50;  // D50
    uint64_t unkD58;  // D58
    uint64_t unkD60;  // D60
    uint64_t unkD68;  // D68
    uint64_t unkD70;  // D70
    uint64_t unkD78;  // D78
    uint64_t unkD80;  // D80
    uint64_t unkD88;  // D88
    uint64_t unkD90;  // D90
    uint64_t unkD98;  // D98
    uint64_t unkDA0;  // DA0
    uint64_t unkDA8;  // DA8
    uint64_t unkDB0;  // DB0
    uint64_t unkDB8;  // DB8
    uint64_t unkDC0;  // DC0
    uint64_t unkDC8;  // DC8
    uint64_t unkDD0;  // DD0
    uint64_t unkDD8;  // DD8
    uint64_t unkDE0;  // DE0
    uint64_t unkDE8;  // DE8
    uint64_t unkDF0;  // DF0
    uint64_t unkDF8;  // DF8
    uint64_t unkE00;  // E00
    Inner part;  // E08

    void BSTLocklessQueue_ObjQueueBase_dtor_BipedAnim();
    void QueueWithOverflow_dtor_BipedAnim();
};

void Object::QueueWithOverflow_dtor_BipedAnim()
{
    part.BSTObjectArena_dtor_BipedAnim();
    BSTLocklessQueue_ObjQueueBase_dtor_BipedAnim();
}
}   // namespace ns_QueueWithOverflow_dtor_BipedAnim

// @f4 0x140d2ac50
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_dtor {
// A reference-counted object: virtual table at +0x00, atomic count at +0x08,
// second virtual slot releases the object.  src: reasoned name (layout shared
// with the engine's other counted objects and the virtual-call ABI).
struct NiRefObject {
    virtual void Retain();
    virtual void Release();
    volatile long refCount;
};

void BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor(void* subObject);

// Owner of sixteen reference-counted slots at +0x00; its nested container at
// +0x688 is cleared before the slots are released.  src: reasoned name.
struct Owner {
    NiRefObject* slots[16];

    void releaseAll();
};

void Owner::releaseAll()
{
    BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor(reinterpret_cast<uint8_t*>(this) + 0x688);
    NiRefObject** end = slots + 16;
    for (int i = 15; i >= 0; --i)
    {
        NiRefObject* obj = *--end;
        if (obj)
        {
            long remaining = _InterlockedDecrement(&obj->refCount);
            if (remaining == 0)
                obj->Release();
        }
    }
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_dtor

// @f4 0x140d2ad60
namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_dtor {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


class IOTask {
public:
    virtual ~IOTask();
    char pad[0x30 - 8];
    long iRefCount;      // 0x30
};

struct Holder {
    IOTask* items[64];     // 0x000
    char pad[0xe08 - 0x200];
    char tail[8];                       // 0xe08
};

void BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_dtor(void* tail) throw();

void QueueWithOverflow_NiPointer_QueuedFile_64_dtor(Holder* self)
{
    BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_dtor(self->tail);
    IOTask** p = self->items + 64;
    for (int i = 63; i >= 0; --i) {
        --p;
        IOTask* obj = *p;
        if (obj && AtomicDecrement(&obj->iRefCount) == 0)
            delete obj;
    }
}
}   // namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_dtor

// @f4 0x140d2ade0
namespace ns_TempEffectProcessPolicy_TempEffectQueuePolicy_dtor {
struct NiRefObject
{
    virtual void unk00();
    virtual void DeleteThis();
    long m_uiRefCount;
};

struct SubObject
{
    uint64_t unk00;
};

struct EffectQueue
{
    void* vtable;
    uint8_t unk08Data[0x78];
    NiRefObject* entries[2048];
    uint8_t unk4080[0x10408];
    SubObject subObject;
};

extern uint8_t ProcessQueuePolicyBase_TempEffectQueuePolicy_vftable;

extern "C" void BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor(void* object);

void TempEffectProcessPolicy_TempEffectQueuePolicy_dtor(EffectQueue* queue)
{
    queue->vtable = &ProcessQueuePolicyBase_TempEffectQueuePolicy_vftable;
    BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_dtor(&queue->subObject);

    NiRefObject** slot = queue->entries + 2048;
    for (int i = 2047; i >= 0; --i)
    {
        NiRefObject* ref = *--slot;
        if (ref != 0)
        {
            long count0 = _InterlockedDecrement(&ref->m_uiRefCount);
            if (count0 == 0)
                ref->DeleteThis();
        }
    }
}
}   // namespace ns_TempEffectProcessPolicy_TempEffectQueuePolicy_dtor

// @f4 0x140d2aed0  bssystem/IDeferredDeleter.h:466
namespace ns_IDDQueueCollection_dtor {
class BSTArrayHeapAllocator_dtor_ : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_dtor_() throw();
};

struct BSTArrayBase_dtor_ : public BSTArrayBase
{
    ~BSTArrayBase_dtor_() throw();
};

class IGCQueue;

class QueueArray : public BSTArrayHeapAllocator_dtor_, public BSTArrayBase_dtor_
{
public:
    void Clear() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    ~QueueArray() throw() { Clear(); }
};

class IDDQueueCollection;
extern IDDQueueCollection* BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS;   // IDDQueueCollection::pInstance

template <class T>
class BSTSingletonExplicit
{
public:
    ~BSTSingletonExplicit() throw() { BSTSingletonExplicit_IDDQueueCollection_QinstancePtr_pInstanceS = 0; }
};

// src: RTTI
class IDDQueueCollection : public BSTSingletonExplicit<IDDQueueCollection>
{
public:
    virtual ~IDDQueueCollection() throw();

    QueueArray QueuesToPumpA;
};

// src: PC_PDB_2019 0x140d2aed0
IDDQueueCollection::~IDDQueueCollection() throw()
{
    QueuesToPumpA.Clear();
}
}   // namespace ns_IDDQueueCollection_dtor

// @f4 0x140d2af90  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_BSCloneReserver_operator_assign_DeferredDeleter {
// src: REASONED; Retains the new reference before releasing the old one.
OwnedRef** NiPointer_BSCloneReserver_operator_assign_DeferredDeleter(OwnedRef** destination, OwnedRef* const* arPtr) {
    auto next = *arPtr;
    auto previous = *destination;
    if (previous != next) {
        if (next) {
            _InterlockedIncrement(&next->referenceCount);
        }
        *destination = next;
        if (previous && _InterlockedDecrement(&previous->referenceCount) == 0) {
            previous->OnLastReference();
        }
    }
    return destination;
}
}   // namespace ns_NiPointer_BSCloneReserver_operator_assign_DeferredDeleter

// @f4 0x140d2afd0  gamebryo/corelibs/nimain/nismartpointer.h:143
namespace ns_NiPointer_QueuedFile_operator_assign_DeferredDeleter {
struct IOTask
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

IOTask** NiPointer_QueuedFile_operator_assign_DeferredDeleter(IOTask** apThis, IOTask* const* arPtr)
{
	IOTask* pNew = *arPtr;
	IOTask* pOld = *apThis;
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
}   // namespace ns_NiPointer_QueuedFile_operator_assign_DeferredDeleter

// @f4 0x140d2b0d0
namespace ns_CleanupQueue_scalar_deleting_dtor_Actor3DQueuePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_Actor3DQueuePolicy(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_Actor3DQueuePolicy(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_Actor3DQueuePolicy(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_Actor3DQueuePolicy

// @f4 0x140d2b130
namespace ns_CleanupQueue_scalar_deleting_dtor_AnimationQueuePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_AnimationQueuePolicy(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_AnimationQueuePolicy(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_AnimationQueuePolicy(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_AnimationQueuePolicy

// @f4 0x140d2b190
namespace ns_CleanupQueue_scalar_deleting_dtor_BaseObjectQueuePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_BaseObjectQueuePolicy(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_BaseObjectQueuePolicy(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_BaseObjectQueuePolicy(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_BaseObjectQueuePolicy

// @f4 0x140d2b1f0
namespace ns_CleanupQueue_scalar_deleting_dtor_BipedAnimQueuePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_BipedAnimQueuePolicy(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_BipedAnimQueuePolicy(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_BipedAnimQueuePolicy(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_BipedAnimQueuePolicy

// @f4 0x140d2b250
namespace ns_CleanupQueue_scalar_deleting_dtor_CloneReserverQueuePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_CloneReserverQueuePolicy(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_CloneReserverQueuePolicy(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_CloneReserverQueuePolicy(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_CloneReserverQueuePolicy

// @f4 0x140d2b2b0
namespace ns_CleanupQueue_scalar_deleting_dtor_MovieResourceQueuePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_MovieResourceQueuePolicy(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_MovieResourceQueuePolicy(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_MovieResourceQueuePolicy(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_MovieResourceQueuePolicy

// @f4 0x140d2b310
namespace ns_CleanupQueue_scalar_deleting_dtor_MuzzleFlashQueuePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_MuzzleFlashQueuePolicy(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_MuzzleFlashQueuePolicy(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_MuzzleFlashQueuePolicy(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_MuzzleFlashQueuePolicy

// @f4 0x140d2b370
namespace ns_CleanupQueue_scalar_deleting_dtor_QueuedFileQueuePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_QueuedFileQueuePolicy(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_QueuedFileQueuePolicy(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_QueuedFileQueuePolicy(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_QueuedFileQueuePolicy

// @f4 0x140d2b3d0
namespace ns_CleanupQueue_scalar_deleting_dtor_ReferenceQueuePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_ReferenceQueuePolicy(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_ReferenceQueuePolicy(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_ReferenceQueuePolicy(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_ReferenceQueuePolicy

// @f4 0x140d2b430
namespace ns_CleanupQueue_scalar_deleting_dtor_TempEffectQueuePolicy {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void CleanupQueue_dtor_TempEffectQueuePolicy(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* CleanupQueue_scalar_deleting_dtor_TempEffectQueuePolicy(void* apArg1, int apArg2)
{
    CleanupQueue_dtor_TempEffectQueuePolicy(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_CleanupQueue_scalar_deleting_dtor_TempEffectQueuePolicy

// @f4 0x140d2b490
namespace ns_NiPointer_BSCloneReserver_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_BSCloneReserver_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 8)) == 0) {
        typedef void (*ReleaseFn)(void*);
        reinterpret_cast<ReleaseFn*>(ref[0])[1](ref);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_BSCloneReserver_scalar_deleting_dtor

// @f4 0x140d2b500
namespace ns_NiPointer_QueuedFile_scalar_deleting_dtor {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* NiPointer_QueuedFile_scalar_deleting_dtor(void** self, uint32_t flags) {
    void** ref = static_cast<void**>(self[0]);
    if (ref != nullptr && _InterlockedDecrement(reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(ref) + 48)) == 0) {
        typedef void (*ReleaseFn)(void*, uint32_t);
        reinterpret_cast<ReleaseFn*>(ref[0])[0](ref, 1);
    }
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_NiPointer_QueuedFile_scalar_deleting_dtor

// @f4 0x140d2b570
namespace ns_DDQueueCollection_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void DDQueueCollection_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* DDQueueCollection_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DDQueueCollection_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_DDQueueCollection_scalar_deleting_dtor

// @f4 0x140d2b5d0
namespace ns_IGCQueue_scalar_deleting_dtor {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// src: RTTI (IGCQueue, vtable slot 0 is its scalar deleting destructor)
class IGCQueue
{
public:
	virtual ~IGCQueue() {}

	void* IGCQueue_scalar_deleting_dtor(unsigned int flags);
};

void* IGCQueue::IGCQueue_scalar_deleting_dtor(unsigned int flags)
{
	this->IGCQueue::~IGCQueue();
	if (flags & 1) {
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, this, false);
	}
	return this;
}
}   // namespace ns_IGCQueue_scalar_deleting_dtor

// @f4 0x140d2b620
namespace ns_MuzzleFlash_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MuzzleFlash_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* MuzzleFlash_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    MuzzleFlash_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_MuzzleFlash_scalar_deleting_dtor

// @f4 0x140d2b690  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_DeferredDeleter {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_DeferredDeleter(PointerArray* array, void* const& aValue) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = aValue;
        }
    }
    return index;
}
}   // namespace ns_BSTArray_Add_DeferredDeleter

// @f4 0x140d2b6f0  bscore/BSTObjectArena.h:176
char* BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Reserve();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Add(char* self, char* arElem)
{
    char* result1 = BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Reserve();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arElem);
        *reinterpret_cast<char**>(result1) = value2;
    }
    uint32_t value3 = *reinterpret_cast<uint32_t*>((self + 0x30));
    uint32_t value4 = value3 - 1;
    return value4;
}

// @f4 0x140d2b720  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Add {
char* BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Reserve();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Add(char* self, char* arElem)
{
    char* result1 = BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Reserve();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arElem);
        *reinterpret_cast<char**>(result1) = value2;
    }
    uint32_t value3 = *reinterpret_cast<uint32_t*>((self + 0x30));
    uint32_t value4 = value3 - 1;
    return value4;
}
}   // namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Add

// @f4 0x140d2b750  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Add {
extern "C" void* BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Reserve(void* self);

struct BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Add_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t unk30;
};

extern "C" uint32_t BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Add(BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Add_Struct* self, uint64_t* arElem)
{
    void* result = BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Reserve(self);
    if (result != nullptr) {
        *reinterpret_cast<uint64_t*>(result) = arElem[0];
        *reinterpret_cast<uint64_t*>(reinterpret_cast<uint8_t*>(result) + 8) = arElem[1];
    }
    return self->unk30 - 1;
}
}   // namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Add

// @f4 0x140d2b790  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc {
char* BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc(char* self, char* arElem)
{
    char* result1 = BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc();
    if (result1 != 0) {
        uint32_t value2 = *reinterpret_cast<uint32_t*>(arElem);
        *reinterpret_cast<uint32_t*>(result1) = value2;
    }
    uint32_t value3 = *reinterpret_cast<uint32_t*>((self + 0x30));
    uint32_t value4 = value3 - 1;
    return value4;
}
}   // namespace ns_BSTObjectArena_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc

// @f4 0x140d2b7c0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BSAnimationGraphManager {
char* BSTObjectArena_Reserve_BSAnimationGraphManager();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_BSAnimationGraphManager(char* self, char* arElem)
{
    char* result1 = BSTObjectArena_Reserve_BSAnimationGraphManager();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arElem);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arElem);
        if (value3 != 0) {
            long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
    }
    uint32_t value6 = *reinterpret_cast<uint32_t*>((self + 0x30));
    uint32_t value7 = value6 - 1;
    return value7;
}
}   // namespace ns_BSTObjectArena_Add_BSAnimationGraphManager

// @f4 0x140d2b800  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_Add_BipedAnim {
char* BSTObjectArena_Reserve_BipedAnim();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_Add_BipedAnim(char* self, char* arElem)
{
    char* result1 = BSTObjectArena_Reserve_BipedAnim();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arElem);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arElem);
        if (value3 != 0) {
            long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>(value3));
        }
    }
    uint32_t value6 = *reinterpret_cast<uint32_t*>((self + 0x30));
    uint32_t value7 = value6 - 1;
    return value7;
}
}   // namespace ns_BSTObjectArena_Add_BipedAnim

// @f4 0x140d2b840  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_NiPointer_BSCloneReserver_BSTObjectArenaHeapAlloc_256_Add {
char* BSTObjectArena_Reserve_BSCloneReserver();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_NiPointer_BSCloneReserver_BSTObjectArenaHeapAlloc_256_Add(char* self, char* arElem)
{
    char* result1 = BSTObjectArena_Reserve_BSCloneReserver();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arElem);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arElem);
        if (value3 != 0) {
            long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
        *reinterpret_cast<char**>(result1) = value3;
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((self + 0x30));
    uint32_t value6 = value5 - 1;
    return value6;
}
}   // namespace ns_BSTObjectArena_NiPointer_BSCloneReserver_BSTObjectArenaHeapAlloc_256_Add

// @f4 0x140d2b880  bscore/BSTObjectArena.h:176
char* BSTObjectArena_Reserve_BSTempEffect();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_Add(char* self, char* arElem)
{
    char* result1 = BSTObjectArena_Reserve_BSTempEffect();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arElem);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arElem);
        if (value3 != 0) {
            long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
        *reinterpret_cast<char**>(result1) = value3;
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((self + 0x30));
    uint32_t value6 = value5 - 1;
    return value6;
}

// @f4 0x140d2b8c0  bscore/BSTObjectArena.h:176
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Add {
char* BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Reserve();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Add(char* self, char* arElem)
{
    char* result1 = BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Reserve();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arElem);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arElem);
        if (value3 != 0) {
            long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x8)));
        }
        *reinterpret_cast<char**>(result1) = value3;
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((self + 0x30));
    uint32_t value6 = value5 - 1;
    return value6;
}
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Add

// @f4 0x140d2b900  bscore/BSTObjectArena.h:176
char* BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Reserve();

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Add(char* self, char* arElem)
{
    char* result1 = BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Reserve();
    if (result1 != 0) {
        char* value2 = *reinterpret_cast<char**>(arElem);
        *reinterpret_cast<char**>(result1) = value2;
        char* value3 = *reinterpret_cast<char**>(arElem);
        if (value3 != 0) {
            long interlockedIncrement = _InterlockedIncrement(reinterpret_cast<long*>((value3 + 0x30)));
        }
        *reinterpret_cast<char**>(result1) = value3;
    }
    uint32_t value5 = *reinterpret_cast<uint32_t*>((self + 0x30));
    uint32_t value6 = value5 - 1;
    return value6;
}

// @f4 0x140d2b940  bssystem/IDeferredDeleter.h:541
namespace ns_CleanupQueue_Add_Actor3DQueuePolicy {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_Actor3DQueuePolicy(void* arg);
};

void QueueWithOverflow_NiPointer_NiAVObject_64_Push(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add_Actor3DQueuePolicy(void* aItem)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x56;
    QueueWithOverflow_NiPointer_NiAVObject_64_Push(&member, aItem);
    etMemContextS = saved;
}
}   // namespace ns_CleanupQueue_Add_Actor3DQueuePolicy

// @f4 0x140d2b990  bssystem/IDeferredDeleter.h:541
namespace ns_CleanupQueue_Add_AnimationQueuePolicy {
// CleanupQueue_Add_AnimationQueuePolicy: 69 bytes. Saves the thread-local memory context tag, sets it
// to 0x73 for the duration of one call, then restores it.

void QueueWithOverflow_Push_BSAnimationGraphManager(void* object, void* argument);
extern __declspec(thread) int etMemContextS;

void CleanupQueue_Add_AnimationQueuePolicy(char* object, void* aItem)
{
    int previous = etMemContextS;
    etMemContextS = 0x73;
    QueueWithOverflow_Push_BSAnimationGraphManager(object + 0x80, aItem);
    etMemContextS = previous;
}
}   // namespace ns_CleanupQueue_Add_AnimationQueuePolicy

// @f4 0x140d2b9e0  bssystem/IDeferredDeleter.h:541
namespace ns_CleanupQueue_Add_BaseObjectQueuePolicy {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_BaseObjectQueuePolicy(void* arg);
};

void QueueWithOverflow_TESBoundObject_64_Push(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add_BaseObjectQueuePolicy(void* aItem)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x56;
    QueueWithOverflow_TESBoundObject_64_Push(&member, aItem);
    etMemContextS = saved;
}
}   // namespace ns_CleanupQueue_Add_BaseObjectQueuePolicy

// @f4 0x140d2ba30  bssystem/IDeferredDeleter.h:541
namespace ns_CleanupQueue_Add_BipedAnimQueuePolicy {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_BipedAnimQueuePolicy(void* arg);
};

void QueueWithOverflow_Push_BipedAnim(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add_BipedAnimQueuePolicy(void* aItem)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x56;
    QueueWithOverflow_Push_BipedAnim(&member, aItem);
    etMemContextS = saved;
}
}   // namespace ns_CleanupQueue_Add_BipedAnimQueuePolicy

// @f4 0x140d2ba80  bssystem/IDeferredDeleter.h:541
namespace ns_CleanupQueue_Add_CloneReserverQueuePolicy {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_CloneReserverQueuePolicy(void* arg);
};

void QueueWithOverflow_NiPointer_BSCloneReserver_64_Push(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add_CloneReserverQueuePolicy(void* aItem)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x56;
    QueueWithOverflow_NiPointer_BSCloneReserver_64_Push(&member, aItem);
    etMemContextS = saved;
}
}   // namespace ns_CleanupQueue_Add_CloneReserverQueuePolicy

// @f4 0x140d2bad0  bssystem/IDeferredDeleter.h:541
namespace ns_CleanupQueue_Add_MovieResourceQueuePolicy {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct Obj
{
    char pad[0x80];
    char sub[1];            // 0x80

    void CleanupQueue_Add_MovieResourceQueuePolicy(void* a);
};

void QueueWithOverflow_MovieResource_4_Push(void* sub, void* a);

void Obj::CleanupQueue_Add_MovieResourceQueuePolicy(void* aItem)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x46;
    QueueWithOverflow_MovieResource_4_Push(sub, aItem);
    etMemContextS = saved;
}
}   // namespace ns_CleanupQueue_Add_MovieResourceQueuePolicy

// @f4 0x140d2bb20  bssystem/IDeferredDeleter.h:541
namespace ns_CleanupQueue_Add_MuzzleFlashQueuePolicy {
// The per-thread allocation context id.  src: reasoned name
extern __declspec(thread) uint32_t etMemContextS;

// src: reasoned name
struct Member {
    char unknown000[1];
};

// src: reasoned name
struct Owner {
    char unknown000[0x80];
    Member member;

    void CleanupQueue_Add_MuzzleFlashQueuePolicy(void* arg);
};

void QueueWithOverflow_MuzzleFlash_32_Push(Member* member, void* arg);

// Forwards to the member with the thread context set to 0x56, restoring it afterwards.
void Owner::CleanupQueue_Add_MuzzleFlashQueuePolicy(void* aItem)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x56;
    QueueWithOverflow_MuzzleFlash_32_Push(&member, aItem);
    etMemContextS = saved;
}
}   // namespace ns_CleanupQueue_Add_MuzzleFlashQueuePolicy

// @f4 0x140d2bb70  bssystem/IDeferredDeleter.h:541
namespace ns_CleanupQueue_Add_QueuedFileQueuePolicy {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

struct Member
{
    void QueueWithOverflow_NiPointer_QueuedFile_64_Push(void* arg) throw();
};

struct Owner
{
    void CleanupQueue_Add_QueuedFileQueuePolicy(void* arg) throw();

    char pad00[0x80];
    Member member;        // 0x80
};

void Owner::CleanupQueue_Add_QueuedFileQueuePolicy(void* aItem) throw()
{
    ScopedMemoryContext scope(0x56);
    member.QueueWithOverflow_NiPointer_QueuedFile_64_Push(aItem);
}
}   // namespace ns_CleanupQueue_Add_QueuedFileQueuePolicy

// @f4 0x140d2bbc0  bssystem/IDeferredDeleter.h:541
namespace ns_CleanupQueue_Add_ReferenceQueuePolicy {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext
{
    explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext() throw() { etMemContextS = saved; }

    uint32_t saved;
};

void QueueWithOverflow_Push_BSPointerHandle_2048(Part* part, void* a) throw();

struct Owner {
    char pad[0xf00];
    Part part;
};

void CleanupQueue_Add_ReferenceQueuePolicy(Owner* self, void* aItem)
{
    ScopedMemoryContext scope(0x56);
    QueueWithOverflow_Push_BSPointerHandle_2048(&self->part, aItem);
}
}   // namespace ns_CleanupQueue_Add_ReferenceQueuePolicy

// @f4 0x140d2bc10  bssystem/IDeferredDeleter.h:541
namespace ns_CleanupQueue_Add_TempEffectQueuePolicy {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

void QueueWithOverflow_NiPointer_BSTempEffect_2048_Push(void* self, void* arg) throw();

struct Owner
{
    void CleanupQueue_Add_TempEffectQueuePolicy(void* arg);
};

void Owner::CleanupQueue_Add_TempEffectQueuePolicy(void* aItem)
{
    uint32_t saved = etMemContextS;
    etMemContextS = 0x56;
    QueueWithOverflow_NiPointer_BSTempEffect_2048_Push(this + 0x880, aItem);
    etMemContextS = saved;
}
}   // namespace ns_CleanupQueue_Add_TempEffectQueuePolicy

// @f4 0x140d2bc60  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = apElement;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add

// @f4 0x140d2bd20  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Add {
struct LockFreeQueue {
    void* items[0x40];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Add(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x3f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x3f] = apElement;
    long tail = writeTail;
    if (items[tail & 0x3f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x3f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Add

// @f4 0x140d2bde0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add {
struct LockFreeQueue {
    void* items[0x8];
    uint64_t gap0_00;
    uint64_t gap0_01;
    uint64_t gap0_02;
    uint64_t gap0_03;
    uint64_t gap0_04;
    uint64_t gap0_05;
    uint64_t gap0_06;
    uint64_t gap0_07;
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7] = apElement;
    long tail = writeTail;
    if (items[tail & 0x7]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add

// @f4 0x140d2bea0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096 {
struct LockFreeQueue {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xfff] = apElement;
    long tail = writeTail;
    if (items[tail & 0xfff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xfff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096

// @f4 0x140d2bf70  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128 {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = apElement;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128

// @f4 0x140d2c030  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSAnimationGraphManager {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BSAnimationGraphManager(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BSAnimationGraphManager(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = apElement;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BSAnimationGraphManager

// @f4 0x140d2c0f0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BipedAnim {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_Add_BipedAnim(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_Add_BipedAnim(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = apElement;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Add_BipedAnim

// @f4 0x140d2c1b0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = apElement;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add

// @f4 0x140d2c270  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Add {
struct LockFreeQueue {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Add(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xfff] = apElement;
    long tail = writeTail;
    if (items[tail & 0xfff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xfff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Add

// @f4 0x140d2c340  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add {
struct LockFreeQueue {
    void* items[0x20];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x1f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x1f] = apElement;
    long tail = writeTail;
    if (items[tail & 0x1f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x1f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add

// @f4 0x140d2c400  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = apElement;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add

// @f4 0x140d2c4c0  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add {
struct LockFreeQueue {
    void* items[0x80];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0x7f) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0x7f] = apElement;
    long tail = writeTail;
    if (items[tail & 0x7f]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0x7f]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add

// @f4 0x140d2c580  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_DeferredDeleter {
// Element type of the array; only its pointer is ever stored.
struct BhkNPCollisionObject;

// A BSTArray of bhkNPCollisionObject pointers: the heap block followed by the element count.
struct BhkNPCollisionObjectPtrArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_DeferredDeleter(BhkNPCollisionObjectPtrArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BhkNPCollisionObject*));
}
}   // namespace ns_BSTArray_AddUninitialized_DeferredDeleter

// @f4 0x140d2c5c0  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_TESBoundObject {
struct SlotPool;
struct SlotList;

void** BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Next(SlotPool* pool);
void BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add(SlotList* list, void** slot);

class PooledQueue
{
public:
    bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_TESBoundObject(void* const* value);
};

// Takes a slot from the pool at +0x800, stores the value in it and links it into the list at +0x200; false when the
// pool is exhausted.
bool PooledQueue::BSTLocklessQueue_ObjQueueBase_AllocAndProduce_TESBoundObject(void* const* apObj)
{
    void** slot = BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Next((SlotPool*)(this + 0x800));
    if (!slot)
        return false;
    *slot = *apObj;
    BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Add((SlotList*)(this + 0x200), slot);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_TESBoundObject

// @f4 0x140d2c610  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_MuzzleFlash {
struct Object;

struct Object
{
    uint8_t unknown000[0x100];
    uint8_t unknown100[0x400];
    uint8_t unknown500[0x8];
};

void BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Add(uint8_t*, void**);
void** BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Next(uint8_t*);  // RingQueuePop (src: f4decomp symbol map)

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_MuzzleFlash(Object* object, void** apObj)
{
    void** node;

    node = BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Next(object->unknown500);
    if (node == NULL)
    {
        return false;
    }
    *node = *apObj;
    BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Add(object->unknown100, node);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_MuzzleFlash

// @f4 0x140d2c660  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_MovieResource {
// src: PC_PDB_2019 0x140d2c660

MovieResource* BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Next(void* apQueue);
void BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add(void* apQueue, MovieResource* apNode);

struct MovieObjQueue {
    unsigned char pad_0000[0x80];
    unsigned char queued[0x280];
    unsigned char freeList[0x280];

    bool AllocAndProduce(MovieResource const& apObj);
};

bool MovieObjQueue::AllocAndProduce(MovieResource const& apObj) {
    MovieResource* node = BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Next(freeList);
    if (node == 0) {
        return false;
    }
    *node = apObj;
    BSTLocklessQueue_PtrMultiProdCons_MovieResource_8_0_Add(queued, node);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_MovieResource

// @f4 0x140d2c6c0  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_TESObjectREFR_4096 {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_Next_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096(void* self, void* param);

extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_TESObjectREFR(void* self, uint32_t* apObj)
{
    void* result = BSTLocklessQueue_PtrMultiProdCons_Next_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096((uint8_t*)self + 0xa200);
    if (result == nullptr) {
        return false;
    }
    *(uint32_t*)result = *apObj;
    BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096((uint8_t*)self + 0x2000, result);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_TESObjectREFR_4096

// @f4 0x140d2c710  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSPointerHandle_TESObjectREFR {
struct ValueQueueOwner {
    uint8_t unknown000[0x100];
    uint8_t queue[0x600];  // 0x100
    uint8_t pool[0x100];   // 0x700
};

uint32_t* BSTLocklessQueue_PtrMultiProdCons_Next_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(void* pool);
void BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(void* queue, uint32_t* node);

// src: reasoned name (takes a node from the pool, stores the value in it and queues it; false when the pool is empty)
bool QueueValue(ValueQueueOwner* owner, const uint32_t* apObj)
{
    uint32_t* node = BSTLocklessQueue_PtrMultiProdCons_Next_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(owner->pool);
    if (!node)
        return false;
    *node = *apObj;
    BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(owner->queue, node);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSPointerHandle_TESObjectREFR

// @f4 0x140d2c760  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSAnimationGraphManager {
struct DshRing;

void* RingQueuePop(DshRing* ring);

struct BSAnimationGraphManager {
    virtual void unk00(int flags) = 0;

    long uiRefCount;
};

struct Slot {
    BSAnimationGraphManager* obj;
};

struct Container {
    char unk000[0x200];
    char unk200[0x600];
    char ring[8];
};

void BSTLocklessQueue_PtrMultiProdCons_Add_BSAnimationGraphManager(void* queue, Slot* slot);

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSAnimationGraphManager(Container* self, BSAnimationGraphManager** apObj)
{
    Slot* slot = (Slot*)RingQueuePop((DshRing*)self->ring);
    if (slot == 0)
        return false;

    BSAnimationGraphManager* incoming = *apObj;
    BSAnimationGraphManager* previous = slot->obj;
    if (incoming != previous) {
        if (incoming != 0)
            _InterlockedIncrement(&incoming->uiRefCount);
        slot->obj = incoming;
        if (previous != 0 && _InterlockedDecrement(&previous->uiRefCount) == 0)
            previous->unk00(1);
    }

    BSTLocklessQueue_PtrMultiProdCons_Add_BSAnimationGraphManager(&self->unk200, slot);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSAnimationGraphManager

// @f4 0x140d2c7f0  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BipedAnim {
uint64_t BSTLocklessQueue_PtrMultiProdCons_Next_BipedAnim(uint64_t);
void BSTSmartPointer_operator_assign_BipedAnim_ExtraDataList(uint64_t, uint64_t);
void BSTLocklessQueue_PtrMultiProdCons_Add_BipedAnim(uint64_t, uint64_t);

uint8_t BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BipedAnim(int64_t self,uint64_t apObj)

{
  int64_t bipedAnim;

  bipedAnim = BSTLocklessQueue_PtrMultiProdCons_Next_BipedAnim((uint64_t)(self + 0x800));
  if (bipedAnim == 0) {
    return 0;
  }
  BSTSmartPointer_operator_assign_BipedAnim_ExtraDataList((uint64_t)(bipedAnim),(uint64_t)(apObj));
  BSTLocklessQueue_PtrMultiProdCons_Add_BipedAnim((uint64_t)(self + 0x200),(uint64_t)(bipedAnim));
  return 1;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BipedAnim

// @f4 0x140d2c860  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSCloneReserver {
// Atomic decrement that keeps the new count in a named local (as the engine's DecRefCount does).
inline long AtomicDecrement(volatile long* value)
{
    long count = _InterlockedDecrement(value);
    return count;
}


struct RingQueue;

class NiRefObject
{
public:
    virtual void v0();
    virtual void Destroy();
    volatile long refCount;         // 0x08
};

struct Slot
{
    NiRefObject* object;
};

struct Owner
{
    bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSCloneReserver(NiRefObject** source);

    char pad000[0x200];
    char queue200[0x600];           // 0x200
    char queue800[8];               // 0x800
};

Slot* BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Next(void* queue) throw();
void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add(void* queue, Slot* slot) throw();

bool Owner::BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSCloneReserver(NiRefObject** apObj)
{
    Slot* slot = BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Next(queue800);
    if (!slot)
        return false;
    NiRefObject* old = slot->object;
    NiRefObject* incoming = *apObj;
    if (old != incoming) {
        if (incoming)
            _InterlockedIncrement(&incoming->refCount);
        slot->object = incoming;
        if (old) {
            if (AtomicDecrement(&old->refCount) == 0)
                old->Destroy();
        }
    }
    BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Add(queue200, slot);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSCloneReserver

// @f4 0x140d2c8f0  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTempEffect_4096 {
// addr: 0x140d2c8f0
// src: public symbol PC_PDB_2019 0x140d2c8f0
// BSTLocklessQueue::ObjQueueBase<PtrMultiProdCons<NiPointer<BSTempEffect>,4096,0>,NiPointer<BSTempEffect>,2048,0>::AllocAndProduce

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&m_uiRefCount); }
    void DecRefCount()
    {
        long uiRefCount = _InterlockedDecrement(&m_uiRefCount);
        if (uiRefCount == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

template <class T>
class LocalNiPointer
{
public:
    LocalNiPointer& operator=(const LocalNiPointer& rhs)
    {
        T* old = m_pObject;
        T* p = rhs.m_pObject;
        if (old != p)
        {
            if (p)
                p->IncRefCount();
            m_pObject = p;
            if (old)
                old->DecRefCount();
        }
        return *this;
    }

    T* m_pObject;
};

typedef LocalNiPointer<NiRefObject> TempEffectPtr;

class LocalPtrMultiProdCons
{
public:
    TempEffectPtr* BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Next(); // Next
    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Add(TempEffectPtr* apObj); // Add

    char pad[0x8200];
};

class LocalObjQueueBase
{
public:
    TempEffectPtr Objects[2048];
    LocalPtrMultiProdCons Queued;
    LocalPtrMultiProdCons Free;

    bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTempEffect_4096(const TempEffectPtr& apObj);
};

bool LocalObjQueueBase::BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTempEffect_4096(const TempEffectPtr& apObj)
{
    TempEffectPtr* pSlot = Free.BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Next();
    if (!pSlot)
        return false;
    *pSlot = apObj;
    Queued.BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Add(pSlot);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTempEffect_4096

// @f4 0x140d2c980  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTempEffect_16 {
struct NiRefObject {
    virtual void Dtor();
    virtual void DeleteThis();
    volatile long refCount;
};

inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

struct RingQueue { char data[0x100]; };
struct List { char data[0x300]; };
void* RingQueuePop(RingQueue* q);
void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add(List* list, void* item);

struct Slot {
    NiRefObject* ref;
};

struct Owner {
    char pad0[0x80];
    List list;
    RingQueue queue;
};

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTempEffect_16(Owner* self, NiRefObject** apObj)
{
    Slot* slot = (Slot*)RingQueuePop(&self->queue);
    if (!slot)
        return false;
    NiRefObject* old = slot->ref;
    NiRefObject* nw = *apObj;
    if (old != nw) {
        if (nw)
            _InterlockedIncrement(&nw->refCount);
        slot->ref = nw;
        if (old && AtomicDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
    BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Add(&self->list, slot);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_BSTempEffect_16

// @f4 0x140d2ca10  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiAVObject {
extern "C" void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Next(void* self);
extern "C" void BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add(void* self, void* item);

struct Cls {
    uint8_t unk00[0x200];
    uint8_t unk200[0x600];
};

extern "C" bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiAVObject(Cls* self, void** apObj)
{
    void* item = BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Next(reinterpret_cast<uint8_t*>(self) + 0x800);
    if (item == nullptr) {
        return false;
    }
    void* old = *reinterpret_cast<void**>(item);
    void* nw = *apObj;
    if (old != nw) {
        if (nw != nullptr) {
            _InterlockedIncrement(&reinterpret_cast<RefCounted*>(nw)->refCount);
        }
        *reinterpret_cast<void**>(item) = nw;
        if (old != nullptr) {
            long v = _InterlockedExchangeAdd(&reinterpret_cast<RefCounted*>(old)->refCount, -1) - 1;
            if (v == 0) {
                void** vtbl = *reinterpret_cast<void***>(old);
                reinterpret_cast<void(*)(void*)>(vtbl[1])(old);
            }
        }
    }
    BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Add(reinterpret_cast<uint8_t*>(self) + 0x200, item);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_NiAVObject

// @f4 0x140d2caa0  bscore/bstlocklessqueue.h:358
namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_QueuedFile {
struct Object;
struct Object2;
struct Object3;
struct QueuedFile;
struct IOTask;

struct Object
{
    uint8_t pad0[0x200];
    unsigned char m200; // +0x200
    uint8_t pad201[0x5ff];
    unsigned char m800; // +0x800
};

struct Object2
{
    IOTask* m0; // +0x0
};

struct Object3
{
    QueuedFile* m0; // +0x0
};

struct QueuedFile
{
    uint8_t pad0[0x30];
    int iRefCount; // +0x30
};

struct IOTask
{
    virtual void* vf0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};


void* BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add(void*, Object2*);
Object2* BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Next(void*);

bool BSTLocklessQueue_ObjQueueBase_AllocAndProduce_QueuedFile(Object* apArg1, Object3* apObj)
{
    Object2* result = (Object2*)(BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Next(&apArg1->m800));
    if (result == 0)
    {
        return 0;
    }
    if ((void*)result->m0 != apObj->m0)
    {
        void* value4 = apObj->m0;
        IOTask* value5 = result->m0;
        if (apObj->m0 != 0)
        {
            void* value2 = apObj->m0;
            void* value3 = result->m0;
            _InterlockedIncrement((long*)&apObj->m0->iRefCount);
            value4 = value2;
            value5 = (IOTask*)value3;
        }
        result->m0 = (IOTask*)value4;
        if (value5 != 0)
        {
            long result2 = _InterlockedDecrement((long*)&value5->iRefCount);
            if ((result2) == 0)
            {
                value5->vf0(1);
            }
        }
    }
    BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Add(&apArg1->m200, result);
    return true;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_AllocAndProduce_QueuedFile

// @f4 0x140d2cc40  bssystem/IDeferredDeleter.h:634
namespace ns_CleanupQueue_CleanNextItem_AnimationQueuePolicy {
extern "C" long _InterlockedDecrement(volatile long*);

struct BSAnimationGraphManager
{
    volatile long refCount;        // 0x08 (compiler vptr at 0x00)
    virtual void Destroy(int) = 0; // slot 0
};
struct Ptr { BSAnimationGraphManager* p; };
struct Queue { bool QueueWithOverflow_Pop_BSAnimationGraphManager(Ptr& out); };
struct CleanupQueue
{
    uint8_t pad[0x80];
    Queue queue;                   // 0x80
    bool CleanNextItem();
};

// src: PC_PDB_2019 0x140d2cc40
bool CleanupQueue::CleanNextItem()
{
    Ptr topItem = {0};
    bool result = this->queue.QueueWithOverflow_Pop_BSAnimationGraphManager(topItem);
    if (topItem.p)
    {
        if (_InterlockedDecrement(&topItem.p->refCount) == 0)
            topItem.p->Destroy(1);
    }
    return result;
}
}   // namespace ns_CleanupQueue_CleanNextItem_AnimationQueuePolicy

// @f4 0x140d2cc90  bssystem/IDeferredDeleter.h:634
namespace ns_CleanupQueue_CleanNextItem_BaseObjectQueuePolicy {
extern "C" bool QueueWithOverflow_TESBoundObject_64_Pop(void* self, void** out);
extern "C" void TESDataHandler_ReleaseForm(void* self, void* ptr);
extern "C" void* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

extern "C" bool CleanupQueue_CleanNextItem_BaseObjectQueuePolicy(void* self)
{
    void* local;
    bool result = QueueWithOverflow_TESBoundObject_64_Pop(reinterpret_cast<uint8_t*>(self) + 0x80, &local);
    if (result) {
        void* p = local;
        TESDataHandler_ReleaseForm(BSTSingletonSDMBase_pinstanceS_TESDataHandler, p);
        if (p != nullptr) {
            void** vtbl = *reinterpret_cast<void***>(p);
            typedef void (*Fn)(void*, int);
            Fn fn = reinterpret_cast<Fn>(vtbl[0]);
            fn(p, 1);
        }
    }
    return result;
}
}   // namespace ns_CleanupQueue_CleanNextItem_BaseObjectQueuePolicy

// @f4 0x140d2cdc0  bssystem/IDeferredDeleter.h:634
namespace ns_CleanupQueue_CleanNextItem_MovieResourceQueuePolicy {
extern "C" bool QueueWithOverflow_MovieResource_4_Pop(void* self, void* out);
extern "C" void Movie_HandleDelete(void* ptr);
extern "C" void QueueWithOverflow_MovieResource_4_Push(void* self, void* out);
extern "C" uint32_t Main_iFrameCounter;

struct Cls {
    uint8_t unk00[0x80];
    uint8_t unk80[0x680];
    uint8_t unk700[0x10];
};

struct Buf {
    void* data;
    uint32_t count;
};

extern "C" bool CleanupQueue_CleanNextItem_MovieResourceQueuePolicy(Cls* self)
{
    Buf topItem;
    topItem.data = nullptr;
    topItem.count = 0;
    bool ok = QueueWithOverflow_MovieResource_4_Pop(self->unk80, &topItem);
    if (ok) {
        uint32_t diff = Main_iFrameCounter - topItem.count;
        if (diff >= 2) {
            Movie_HandleDelete(topItem.data);
            return ok;
        }
        QueueWithOverflow_MovieResource_4_Push(self->unk700, &topItem);
    }
    return ok;
}
}   // namespace ns_CleanupQueue_CleanNextItem_MovieResourceQueuePolicy

// @f4 0x140d2ceb0  bssystem/IDeferredDeleter.h:634
namespace ns_CleanupQueue_CleanNextItem_QueuedFileQueuePolicy {
struct Object;
struct IOTask;

struct Object
{
    uint8_t pad0[0x80];
    unsigned char m80; // +0x80
};

struct IOTask
{
    virtual void* unk0(int);
    uint8_t pad8[0x28];
    int iRefCount; // +0x30
};

struct Holder
{
    IOTask* ptr;

    void Release()
    {
        if (ptr != 0)
        {
            long count0 = _InterlockedDecrement((long*)&ptr->iRefCount);
            if (count0 == 0)
                ptr->unk0(1);
        }
    }
};


unsigned char QueueWithOverflow_NiPointer_QueuedFile_64_Pop(void*, void*);

int CleanupQueue_CleanNextItem_QueuedFileQueuePolicy(Object* apArg1)
{
    Holder topItem;
    topItem.ptr = 0;
    unsigned char result = QueueWithOverflow_NiPointer_QueuedFile_64_Pop(&apArg1->m80, &topItem);
    topItem.Release();
    return result;
}
}   // namespace ns_CleanupQueue_CleanNextItem_QueuedFileQueuePolicy

// @f4 0x140d2cf00  bssystem/IDeferredDeleter.h:634
namespace ns_CleanupQueue_CleanNextItem_ReferenceQueuePolicy {
struct DshRing;
void* RingQueuePop(DshRing* ring) throw();

struct Table;
struct Pool;
struct Source;

bool QueueWithOverflow_Pop_BSPointerHandle_TESObjectREFR(Source* source, uint32_t* value) throw();
bool ReferenceHandleCleanupPolicy_ReferenceQueuePolicy_CleanupItem(Table* table, uint32_t* value) throw();
void BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(Sink* sink, void* entry) throw();
uint32_t* BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc(Pool* pool) throw();

// Holds the spin lock for its scope.
struct BSAutoLock
{
    explicit BSAutoLock(BSSpinLock* lock) throw() : lock(lock) { lock->Lock(0); }
    ~BSAutoLock() throw()
    {
        if (lock)
            lock->Unlock();
    }

    BSSpinLock* lock;
};

class Manager
{
public:
    bool CleanupQueue_CleanNextItem_ReferenceQueuePolicy();

    char pad00[0x80];
    char source[0xe00 - 0x80];              // 0x80
    char table[0x13480 - 0xe00];            // 0xe00
    char sink[0x13a80 - 0x13480];           // 0x13480
    char ring[0x14080 - 0x13a80];           // 0x13a80
    BSSpinLock lock;                        // 0x14080
    char pool[8];                           // 0x14088
};

bool Manager::CleanupQueue_CleanNextItem_ReferenceQueuePolicy()
{
    uint32_t topItem = 0;
    bool result = QueueWithOverflow_Pop_BSPointerHandle_TESObjectREFR((Source*)source, &topItem);
    if (result && !ReferenceHandleCleanupPolicy_ReferenceQueuePolicy_CleanupItem((Table*)table, &topItem))
    {
        uint32_t* entry = (uint32_t*)RingQueuePop((DshRing*)ring);
        if (entry)
        {
            *entry = topItem;
            BSTLocklessQueue_PtrMultiProdCons_Add_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128((Sink*)sink, entry);
        }
        else
        {
            BSAutoLock guard(&lock);
            uint32_t* node = BSTObjectArena_Reserve_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc((Pool*)pool);
            if (node)
                *node = topItem;
        }
    }
    return result;
}
}   // namespace ns_CleanupQueue_CleanNextItem_ReferenceQueuePolicy

// @f4 0x140d2d0a0  game/misc/DeferredDeleter.cpp:280
namespace ns_FormPointerCleanupPolicy_BaseObjectQueuePolicy_CleanupItem {
void TESDataHandler_ReleaseForm(char*, char*);
extern char* BSTSingletonSDMBase_pinstanceS_TESDataHandler;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool FormPointerCleanupPolicy_BaseObjectQueuePolicy_CleanupItem(char* self, char* arObj)
{
    char* value1 = BSTSingletonSDMBase_pinstanceS_TESDataHandler;
    char* value2 = *reinterpret_cast<char**>(arObj);
    TESDataHandler_ReleaseForm(value1, value2);
    char* value4 = *reinterpret_cast<char**>(arObj);
    if (value4 != 0) {
        char* value5 = *reinterpret_cast<char**>(value4);
        (*reinterpret_cast<void (***)(char*, uint32_t)>(value4))[0](value4, 1);
    }
    return true;
}
}   // namespace ns_FormPointerCleanupPolicy_BaseObjectQueuePolicy_CleanupItem

// @f4 0x140d2d0e0  game/misc/DeferredDeleter.cpp:336
namespace ns_MovieResourceCleanupPolicy_MovieResourceQueuePolicy_CleanupItem {
// src: reasoned name (a rate-limited update check)

extern "C" unsigned int Main_iFrameCounter;

extern "C" void Movie_HandleDelete(void* object);

// What the check looks at: the object to update and the tick it was last touched.

// Runs the update when at least two ticks have passed since the object was last touched.
bool MovieResourceCleanupPolicy_MovieResourceQueuePolicy_CleanupItem(void* self, MovieResource* arObj)
{
    if (Main_iFrameCounter - arObj->uiQueueFrame >= 2) {
        Movie_HandleDelete(arObj->pTextureSet);
        return true;
    }
    return false;
}
}   // namespace ns_MovieResourceCleanupPolicy_MovieResourceQueuePolicy_CleanupItem

// @f4 0x140d2d110  game/misc/DeferredDeleter.cpp:266
namespace ns_PointerCleanupPolicy_MuzzleFlashQueuePolicy_CleanupItem {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager MemoryManager_Instance_cbuffer;  // the heap manager singleton
extern int MemoryManager_Instance_uiinitFence;            // its construction state, 2 once constructed

void MuzzleFlash_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool PointerCleanupPolicy_MuzzleFlashQueuePolicy_CleanupItem(char* self, char* arObj)
{
    char* value1 = *reinterpret_cast<char**>(arObj);
    if (value1 != 0) {
        MuzzleFlash_dtor(value1);
        int value3 = MemoryManager_Instance_uiinitFence;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Instance_cbuffer.Deallocate(value1, false);
    }
    return true;
}
}   // namespace ns_PointerCleanupPolicy_MuzzleFlashQueuePolicy_CleanupItem

// @f4 0x140d2d340  bssystem/IDeferredDeleter.h:553
namespace ns_CleanupQueue_CleanupNow_BipedAnimQueuePolicy {
extern __declspec(thread) uint32_t etMemContextS;

extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void MemoryManager_UpdateInitState(void* manager, int* state);

class BipedAnim
{
public:
	~BipedAnim() throw();

	static void operator delete(void* memory)
	{
		if (MemoryManager_Instance_uiinitFence != 2)
			MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
		((MemoryManager*)&MemoryManager_Instance_cbuffer)->Deallocate(memory, false);
	}

	volatile long refCount;
	char data[28];
};

struct Scope {
	uint32_t saved;
	Scope() throw() : saved(etMemContextS) { etMemContextS = 0x56; }
	~Scope() throw() { etMemContextS = saved; }
};

struct Handle
{
	Handle(const Handle& o) throw() : p(o.p)
	{
		if (p)
			_InterlockedIncrement(&p->refCount);
	}
	~Handle() throw()
	{
		BipedAnim* s = p;
		if (s && _InterlockedDecrement(&s->refCount) == 0)
			delete s;
	}
	BipedAnim* p;
};

void CleanupQueue_CleanupNow_BipedAnimQueuePolicy(void* unused, Handle* aItem)
{
	Scope scope;
	BipedAnim* p = aItem->p;
	if (p)
	{
		_InterlockedIncrement(&p->refCount);
		if (_InterlockedDecrement(&p->refCount) == 0)
			delete p;
	}
}
}   // namespace ns_CleanupQueue_CleanupNow_BipedAnimQueuePolicy

// @f4 0x140d2d430  bssystem/IDeferredDeleter.h:553
namespace ns_CleanupQueue_CleanupNow_MovieResourceQueuePolicy {
extern __declspec(thread) int32_t etMemContextS;
extern uint32_t Main_iFrameCounter;



class Movie
{
public:
    static void HandleDelete(BINKTEXTURESET* apTextureSet);
};

template <typename T, int N>
class QueueWithOverflow
{
public:
    void Push(const T& arItem);
};

struct AllocContext
{
    int32_t previous;

    void Enter(int32_t aContext)
    {
        previous = etMemContextS;
        etMemContextS = aContext;
    }

    void Leave()
    {
        etMemContextS = previous;
    }
};

struct CleanupQueue
{
    uint64_t unk00[16];
    QueueWithOverflow<MovieResource, 4> ItemQueue;

    void CleanupQueue_CleanupNow_MovieResourceQueuePolicy(const MovieResource& aItem);
};

void CleanupQueue::CleanupQueue_CleanupNow_MovieResourceQueuePolicy(const MovieResource& aItem)
{
    AllocContext allocContext;
    allocContext.Enter(0x46);

    MovieResource aprocessedItem = aItem;
    if (Main_iFrameCounter - aprocessedItem.uiQueueFrame >= 2)
    {
        Movie::HandleDelete(aprocessedItem.pTextureSet);
    }
    else
    {
        ItemQueue.Push(aprocessedItem);
    }

    allocContext.Leave();
}
}   // namespace ns_CleanupQueue_CleanupNow_MovieResourceQueuePolicy

// @f4 0x140d2d4b0  bssystem/IDeferredDeleter.h:553
namespace ns_CleanupQueue_CleanupNow_MuzzleFlashQueuePolicy {
extern __declspec(thread) uint32_t etMemContextS;
extern char MemoryManager_Instance_cbuffer[];
extern unsigned int MemoryManager_Instance_uiinitFence;

class MemoryManager
{
public:
    void Deallocate(void* apMemory, bool abAligned);

    // The heap manager lives in a static buffer and is set up on first use.
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        return *reinterpret_cast<MemoryManager*>(MemoryManager_Instance_cbuffer);
    }

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class NiAVObject;
class NiLight;
class BGSProjectile;
class TESObjectWEAP;
class MuzzleFlash
{
public:
    ~MuzzleFlash();

    static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

    bool bEnabled;            // 0x00
    bool bMPSEnabled;         // 0x01
    bool bUpdateLight;        // 0x02
    float fEnableTimer;       // 0x04
    float fDurationTimer;     // 0x08
    NiAVObject* spAVObject;         // 0x10
    NiAVObject* spFireNode;         // 0x18
    NiLight* spLight;            // 0x20
    BGSProjectile* pProjectile;        // 0x28
    TESObjectWEAP* pWeaponSource;      // 0x30
    uint32_t hParentReference;   // 0x38
};

class MuzzleFlashCleanupQueue
{
public:
    void CleanupQueue_CleanupNow_MuzzleFlashQueuePolicy(const MuzzleFlash* const& aItem);
};

// Deletes a queued muzzle flash right away, under the muzzle-flash memory context.
// src: PC_PDB_2019 0x140d2d4b0 (CleanupQueue<MuzzleFlashQueuePolicy, PointerCleanupPolicy, ...>::CleanupNow)
void MuzzleFlashCleanupQueue::CleanupQueue_CleanupNow_MuzzleFlashQueuePolicy(const MuzzleFlash* const& aItem)
{
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x56;
    delete aItem;
    etMemContextS = saved.value;
}
}   // namespace ns_CleanupQueue_CleanupNow_MuzzleFlashQueuePolicy

// @f4 0x140d2d6a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_DeferredDeleter {
struct BSTEventSinkDeferredDeleter_QueueStatusEvent;  // BSTEventSink<DeferredDeleter::QueueStatusEvent>

// BSTArray<BSTEventSink<DeferredDeleter::QueueStatusEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkDeferredDeleter_QueueStatusEventPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_DeferredDeleter

// @f4 0x140d2d6d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_IGCQueue_BSTArrayHeapAllocator_Clear {
struct IGCQueue;  // IGCQueue

// BSTArray<IGCQueue*, BSTArrayHeapAllocator>
struct IGCQueuePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void IGCQueuePtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_IGCQueue_BSTArrayHeapAllocator_Clear

// @f4 0x140d2d700  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Clear {
struct QueuePage {
    uint64_t items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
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

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
}   // namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x140d2d830  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Clear {
struct QueuePage {
    uint64_t items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    uint64_t* writePtr;
    uint64_t* readPtr;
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

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
}   // namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x140d2d960  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Clear {
// src: reasoned - releases a raw block of memory to the shared memory pool.
void BSTObjectArenaHeapAlloc_Deallocate(void* apOwner, void* apBlock);

// A block holds 0x1000 bytes of fixed-size entries; the entry just past the
// payload links to the first entry of the next block.  // src: reasoned
struct EntryBlock16
{
    unsigned char data[0x1000];
    EntryBlock16* pNextEntry;   // +0x1000
};

// A chain of entry blocks handed out front to back.  // src: reasoned
struct EntryStore16
{
    EntryBlock16* pBlock;       // 0x00 block that holds the front entry
    void* pSelf;                // 0x08
    EntryBlock16* pLastBlock;   // 0x10 last block of the chain
    EntryBlock16* pFreeBlock;   // 0x18 blocks kept for reuse
    void* pReserved;            // 0x20
    unsigned char* pCursor;     // 0x28 next entry to release
    int numEntries;             // 0x30 entries still held in the front block

    void Release(bool a_releaseBlocks);
};

// Drops the front entries of the chain and then releases every block of the
// chain, recycling the blocks when a_releaseBlocks is false.
void EntryStore16::Release(bool abFreeMemory)
{
    while (this->numEntries != 0)
    {
        EntryBlock16* block = this->pBlock;
        this->pCursor += 0x10;
        unsigned char* end = block->data + 0x1000;
        if (this->pCursor >= end)
        {
            EntryBlock16* next = block->pNextEntry;
            if (block == this->pLastBlock)
            {
                this->pReserved = 0;
                this->pCursor = 0;
                this->pSelf = this;
                this->pLastBlock = 0;
            }
            else
            {
                this->pCursor = (unsigned char*)next;
            }
            if (abFreeMemory)
                BSTObjectArenaHeapAlloc_Deallocate(this, block);
            else
            {
                *(EntryBlock16**)end = this->pFreeBlock;
                this->pFreeBlock = this->pBlock;
            }
            this->pBlock = next;
        }
        --this->numEntries;
    }

    while (this->pBlock != 0)
    {
        EntryBlock16* next = this->pBlock->pNextEntry;
        if (this->pBlock == this->pLastBlock)
        {
            this->pReserved = 0;
            this->pCursor = 0;
            this->pSelf = this;
            this->pLastBlock = 0;
        }
        else
        {
            this->pCursor = (unsigned char*)next;
        }
        if (abFreeMemory)
            BSTObjectArenaHeapAlloc_Deallocate(this, this->pBlock);
        else
        {
            this->pBlock->pNextEntry = this->pFreeBlock;
            this->pFreeBlock = this->pBlock;
        }
        this->pBlock = next;
    }

    this->pLastBlock = 0;
    this->pReserved = 0;
    this->pCursor = 0;
    this->pSelf = this;

    if (abFreeMemory && this->pFreeBlock != 0)
    {
        do
        {
            EntryBlock16* next = this->pFreeBlock->pNextEntry;
            BSTObjectArenaHeapAlloc_Deallocate(this, this->pFreeBlock);
            this->pFreeBlock = next;
        } while (this->pFreeBlock != 0);
    }
}
}   // namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x140d2da90  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc {
struct QueuePage {
    uint32_t items[256];
    QueuePage* next;
};

struct PagedQueue {
    QueuePage* headPage;
    QueuePage** tailNextPtr;
    QueuePage* tailPage;
    QueuePage* freePages;
    uint32_t* writePtr;
    uint32_t* readPtr;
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

// src: reasoned name (clear POD paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
}   // namespace ns_BSTObjectArena_Clear_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc

// @f4 0x140d2dbc0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSAnimationGraphManager {
struct BSAnimationGraphManager {
    virtual void DeleteObj(int freeMem);
    volatile long refCount;
    void DecRef() {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteObj(1);
        }
    }
};
struct QueueElem {
    BSAnimationGraphManager* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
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

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
}   // namespace ns_BSTObjectArena_Clear_BSAnimationGraphManager

// @f4 0x140d2dd10  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BipedAnim {

// The game's heap.  src: PC_PDB_2019 (class name)
class MemoryManager {
public:
    static MemoryManager& GetSingleton()
    {
        if (MemoryManager_Instance_uiinitFence != 2) {
            UpdateInitState(reinterpret_cast<char*>(&MemoryManager_Instance_cbuffer), &MemoryManager_Instance_uiinitFence);
        }
        return MemoryManager_Instance_cbuffer;
    }

    // MemoryManager::Deallocate  // src: PC_PDB_2019 0x141b0f2e0
    void Deallocate(void* block, bool aligned);

protected:
    // MemoryManager::UpdateInitState  // src: PC_PDB_2019 0x141b0f450
    static void UpdateInitState(char* instance, unsigned int* state);

    // The singleton and its init state (2 when ready).  src: reasoned
    static MemoryManager MemoryManager_Instance_cbuffer;
    static unsigned int MemoryManager_Instance_uiinitFence;
};

// A reference count kept inside the object.  src: PC_PDB_2019 (class name)
class BSIntrusiveRefCounted {
public:
    long refCount;
};

// The release policy of BSTSmartPointer for objects with their own reference count.  src: PC_PDB_2019 (class name)
struct BSTSmartPointerIntrusiveRefCount {
    template <class T>
    static void Release(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            object->~T();
            T::operator delete(object);
        }
    }
};

// A pointer that holds a reference to its object.  src: PC_PDB_2019 (class name)
template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    ~BSTSmartPointer()
    {
        if (object) {
            RefManager::Release(object);
        }
    }
    T* object;
};

// The biped animation data of an actor.  src: PC_PDB_2019 (class name)
class BipedAnim : public BSIntrusiveRefCounted {
public:
    // BipedAnim::~BipedAnim  // src: PC_PDB_2019 0x1401bdc10
    ~BipedAnim();
    void operator delete(void* block) { MemoryManager::GetSingleton().Deallocate(block, false); }
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 0x140d2dd10
template <>
void BSTObjectArena<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>, BSTObjectArenaHeapAlloc, 256>::Clear(bool abFreeMemory)
{
    while (size) {
        front->~BSTSmartPointer();
        ++front;
        Page* page = head;
        Page** link = &page->next;
        if (front >= reinterpret_cast<BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount>*>(link)) {
            Page* next = *link;
            if (page == last) {
                back = 0;
                front = 0;
                tail = &head;
                last = 0;
            } else {
                front = next->items;
            }
            if (abFreeMemory) {
                this->Deallocate(page);
                head = next;
            } else {
                *link = this->freePages;
                this->freePages = head;
                head = next;
            }
        }
        --size;
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (abFreeMemory) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (abFreeMemory) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}
}   // namespace ns_BSTObjectArena_Clear_BipedAnim

// @f4 0x140d2dea0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_Clear_BSCloneReserver {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    NiRefObject* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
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

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
}   // namespace ns_BSTObjectArena_Clear_BSCloneReserver

// @f4 0x140d2dff0  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_Clear {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    NiRefObject* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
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

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
}   // namespace ns_BSTObjectArena_NiPointer_BSTempEffect_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x140d2e140  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Clear {
struct NiRefObject {
    virtual void Destroy0();
    virtual void DeleteThis();
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteThis();
        }
        return remaining;
    }
};
struct QueueElem {
    NiRefObject* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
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

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
}   // namespace ns_BSTObjectArena_NiPointer_NiAVObject_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x140d2e290  bscore/BSTObjectArena.h:367
namespace ns_BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Clear {
struct IOTask {
    virtual void DeleteObj(int freeMem);
    uint64_t headerFields[5];
    volatile long refCount;
    long DecRef() {
        long remaining = _InterlockedDecrement(&refCount);
        if (remaining == 0) {
            DeleteObj(1);
        }
        return remaining;
    }
};
struct QueueElem {
    IOTask* ptr;
    ~QueueElem() {
        if (ptr != 0) {
            ptr->DecRef();
        }
    }
};

struct QueuePage {
    QueueElem items[256];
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

// src: reasoned name (clear refcounted smart-pointer paged queue entries and optionally release page pool)
void ClearPagedQueue(PagedQueue* q, bool abFreeMemory) {
    while (q->count != 0) {
        q->readPtr->~QueueElem();
        ++q->readPtr;
        if (q->readPtr >= q->headPage->items + 256) {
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
}   // namespace ns_BSTObjectArena_NiPointer_QueuedFile_BSTObjectArenaHeapAlloc_256_Clear

// @f4 0x140d2e3e0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Clear {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Clear(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_Clear

// @f4 0x140d2e420  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Clear {
// Storage of a lock-free producer/consumer queue: 64 slots followed by the
// cursors, each cursor on its own 128-byte line. // src: PDB 1.10.155
struct PtrMultiProdConsMuzzleFlash
{
    const void* slots[64];          // 0x000
    unsigned int uiQueueStart;      // 0x200
    unsigned int padStart[31];
    unsigned int uiQueueFetched;    // 0x280
    unsigned int padFetched[31];
    unsigned int uiQueueEnd;        // 0x300
    unsigned int padEnd[31];
    unsigned int uiQueueAlloced;    // 0x380
};

void memset_2(__int64, int, int);

// BSTLocklessQueue::PtrMultiProdCons<MuzzleFlash const *, 64, 0>::Clear
// src: PDB 1.10.155
void BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Clear(PtrMultiProdConsMuzzleFlash* apQueue)
{
    memset_2(reinterpret_cast<__int64>(apQueue), 0, sizeof(apQueue->slots));
    apQueue->uiQueueStart = 0;
    apQueue->uiQueueEnd = 0;
    apQueue->uiQueueFetched = 0;
    apQueue->uiQueueAlloced = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_MuzzleFlash_64_0_Clear

// @f4 0x140d2e4a0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096 {
// BSTLocklessQueue_PtrMultiProdCons_Clear_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_Clear_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096();

    uint64_t       table[0x1000];  // 0
    Bucket buckets[4];    // 8000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_Clear_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096

// @f4 0x140d2e4e0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128 {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128

// @f4 0x140d2e520  bscore/bstlocklessqueue.h:202
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_BSAnimationGraphManager(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}

// @f4 0x140d2e560  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BipedAnim {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_Clear_BipedAnim(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_Clear_BipedAnim

// @f4 0x140d2e5a0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Clear {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Clear(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSCloneReserver_128_0_Clear

// @f4 0x140d2e5e0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Clear {
// BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Clear: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Clear();

    uint64_t       table[0x1000];  // 0
    Bucket buckets[4];    // 8000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_4096_0_Clear

// @f4 0x140d2e620  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Clear {
// BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Clear: clears the object's 0x100-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Clear();

    uint64_t       table[0x20];  // 0
    Bucket buckets[4];    // 100
};

void Object::BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_BSTempEffect_32_0_Clear

// @f4 0x140d2e660  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Clear {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Clear(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_NiAVObject_128_0_Clear

// @f4 0x140d2e6a0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Clear {
extern "C" __declspec(dllimport) void* __stdcall memset(void*, int, size_t);

void BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Clear(void* apArg1)
{
    memset(apArg1, 0, 0x400);
    *(int*)((uint8_t*)apArg1 + 0x400) = 0;
    *(int*)((uint8_t*)apArg1 + 0x500) = 0;
    *(int*)((uint8_t*)apArg1 + 0x480) = 0;
    *(int*)((uint8_t*)apArg1 + 0x580) = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_NiPointer_QueuedFile_128_0_Clear

// @f4 0x140d2e6e0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_ClearFront {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page {
    uint64_t items[256];
    Page* next;
};

struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* q, bool abFreeMemory)
{
    unsigned char take = abFreeMemory;
    q->curItem += 1;
    Page* cur = q->head;
    uint64_t* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace ns_BSTObjectArena_TESBoundObject_BSTObjectArenaHeapAlloc_256_ClearFront

// @f4 0x140d2e770  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_ClearFront {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page {
    uint64_t items[256];
    Page* next;
};

struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* q, bool abFreeMemory)
{
    unsigned char take = abFreeMemory;
    q->curItem += 1;
    Page* cur = q->head;
    uint64_t* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace ns_BSTObjectArena_MuzzleFlash_BSTObjectArenaHeapAlloc_256_ClearFront

// @f4 0x140d2e800  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_ClearFront {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Item {
    char data[16];
};

struct Page {
    Item items[256];
    Page* next;
};

struct ChunkQueue {
    Page* head;
    Page** tailNext;
    Page* tail;
    Page* freeList;
    Item* headPtr;
    Item* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage(ChunkQueue* q, bool abFreeMemory)
{
    unsigned char take = abFreeMemory;
    q->curItem += 1;
    Page* cur = q->head;
    Item* pageEnd = cur->items + 256;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace ns_BSTObjectArena_MovieResource_BSTObjectArenaHeapAlloc_256_ClearFront

// @f4 0x140d2e890  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc {
// BSTObjectArena<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >,BSTObjectArenaHeapAlloc,256>::ClearFront  // src: PDB 1.10.155

extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* apArena, void* apPage);  // BSTObjectArenaHeapAlloc::Deallocate

// Arena of 256 BSPointerHandle objects (4 bytes each) per page; the page links its next page after the buffer.
struct BSTObjectArena
{
    struct Page
    {
        char cBuffer[0x400];
        Page* pNext;
    };

    Page* pHead;          // 00
    Page** ppTail;        // 08
    Page* pCurr;          // 10
    Page* pAvail;         // 18
    char* pCurrAddPos;    // 20
    char* pCurrHeadPos;   // 28
    unsigned int Size;    // 30
    void ClearFront(bool abFreeMemory);
};

void BSTObjectArena::ClearFront(bool abFreeMemory)
{
    pCurrHeadPos += 4;
    BSTObjectArena::Page* pHead = this->pHead;
    if (pCurrHeadPos < (char*)&pHead->pNext)
    {
        --Size;
        return;
    }
    BSTObjectArena::Page* pNext = pHead->pNext;
    if (pHead == pCurr)
    {
        ppTail = (BSTObjectArena::Page**)this;
        pCurrAddPos = nullptr;
        pCurrHeadPos = nullptr;
        pCurr = nullptr;
    }
    else
    {
        pCurrHeadPos = (char*)pNext;
    }
    if (abFreeMemory)
    {
        BSTObjectArenaHeapAlloc_Deallocate(this, pHead);
        --Size;
        this->pHead = pNext;
        return;
    }
    pHead->pNext = pAvail;
    BSTObjectArena::Page* oldHead = this->pHead;
    this->pHead = pNext;
    pAvail = oldHead;
    --Size;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_BSTObjectArenaHeapAlloc

// @f4 0x140d2e920  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSAnimationGraphManager {
extern "C" void BSTObjectArena_RemoveHeadPage_BSAnimationGraphManager(void* self, uint8_t flag);


struct Cls {
    void* vtable;
    uint8_t unk08[0x20];
    RefCounted** cur;
    uint32_t count;
};

extern "C" void BSTObjectArena_ClearFront_BSAnimationGraphManager(Cls* self, uint8_t abFreeMemory)
{
    RefCounted* p = *self->cur;
    if (p != nullptr) {
        if (_InterlockedDecrement(&p->refCount) == 0) {
            delete reinterpret_cast<BSAnimationGraphManager*>(p);
        }
    }
    self->cur = self->cur + 1;
    if (self->cur >= reinterpret_cast<RefCounted**>(self->vtable) + 0x100) {
        BSTObjectArena_RemoveHeadPage_BSAnimationGraphManager(self, abFreeMemory);
    }
    --self->count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSAnimationGraphManager

// @f4 0x140d2e980  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BipedAnim {
extern "C" void BipedAnim_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool a);
extern "C" void BSTObjectArena_RemoveHeadPage_BipedAnim(void* self, bool a);
extern "C" uint32_t MemoryManager_Instance_uiinitFence;
extern "C" void* MemoryManager_Instance_cbuffer;

struct RefCounted {
    volatile long refCount;
};

struct Cls {
    uint8_t unk00[0x28];
    void** unk28;
    uint32_t unk30;
};

extern "C" void BSTObjectArena_ClearFront_BipedAnim(Cls* self, bool abFreeMemory)
{
    RefCounted* rdi = static_cast<RefCounted*>(*self->unk28);
    if (rdi != nullptr) {
        if (_InterlockedDecrement(&rdi->refCount) == 0) {
            BipedAnim_dtor(rdi);
            if (MemoryManager_Instance_uiinitFence != 2U) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, rdi, false);
        }
    }
    void* base = *reinterpret_cast<void**>(self);
    self->unk28 = reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self->unk28) + 8);
    if (reinterpret_cast<uint8_t*>(self->unk28) >= reinterpret_cast<uint8_t*>(base) + 0x800) {
        BSTObjectArena_RemoveHeadPage_BipedAnim(self, abFreeMemory);
    }
    --self->unk30;
}
}   // namespace ns_BSTObjectArena_ClearFront_BipedAnim

// @f4 0x140d2ea10  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSCloneReserver {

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

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEA10
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEA10*  m_next;        // 800
};

struct PointerQueueEA10;

void BSTObjectArena_RemoveHeadPage_BSCloneReserver(PointerQueueEA10* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_BSCloneReserver drops the front entry.
struct PointerQueueEA10
{
	PointerQueuePageEA10*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_BSCloneReserver(bool a_arg);
};

void PointerQueueEA10::BSTObjectArena_ClearFront_BSCloneReserver(bool abFreeMemory)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_BSCloneReserver(this, abFreeMemory);
	}
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSCloneReserver

// @f4 0x140d2ea70  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_BSTempEffect {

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

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEA70
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEA70*  m_next;        // 800
};

struct PointerQueueEA70;

void BSTObjectArena_RemoveHeadPage_BSTempEffect(PointerQueueEA70* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_BSTempEffect drops the front entry.
struct PointerQueueEA70
{
	PointerQueuePageEA70*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_BSTempEffect(bool a_arg);
};

void PointerQueueEA70::BSTObjectArena_ClearFront_BSTempEffect(bool abFreeMemory)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_BSTempEffect(this, abFreeMemory);
	}
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_BSTempEffect

// @f4 0x140d2ead0  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_NiAVObject_256 {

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

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEAD0
{
	NiPointer<NiRefObject> m_items[256];  // 000
	PointerQueuePageEAD0*  m_next;        // 800
};

struct PointerQueueEAD0;

void BSTObjectArena_RemoveHeadPage_NiAVObject_256(PointerQueueEAD0* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_NiAVObject_256 drops the front entry.
struct PointerQueueEAD0
{
	PointerQueuePageEAD0*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<NiRefObject>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_NiAVObject_256(bool a_arg);
};

void PointerQueueEAD0::BSTObjectArena_ClearFront_NiAVObject_256(bool abFreeMemory)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_NiAVObject_256(this, abFreeMemory);
	}
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_NiAVObject_256

// @f4 0x140d2eb30  bscore/BSTObjectArena.h:346
namespace ns_BSTObjectArena_ClearFront_QueuedFile {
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

// One page of the queue: 256 pointers, then the link to the next page.
struct PointerQueuePageEB30
{
	NiPointer<IOTask> m_items[256];  // 000
	PointerQueuePageEB30*  m_next;        // 800
};

struct PointerQueueEB30;

void BSTObjectArena_RemoveHeadPage_QueuedFile(PointerQueueEB30* a_queue, bool a_arg);

// A queue of reference-counted pointers kept in pages; BSTObjectArena_ClearFront_QueuedFile drops the front entry.
struct PointerQueueEB30
{
	PointerQueuePageEB30*   m_frontPage;  // 00
	void*                   unk08;        // 08
	void*                   unk10;        // 10
	void*                   unk18;        // 18
	void*                   unk20;        // 20
	NiPointer<IOTask>* m_front;      // 28
	int                     m_count;      // 30

	void BSTObjectArena_ClearFront_QueuedFile(bool a_arg);
};

void PointerQueueEB30::BSTObjectArena_ClearFront_QueuedFile(bool abFreeMemory)
{
	m_front->Release();
	++m_front;
	if (m_front >= m_frontPage->m_items + 256) {
		BSTObjectArena_RemoveHeadPage_QueuedFile(this, abFreeMemory);
	}
	--m_count;
}
}   // namespace ns_BSTObjectArena_ClearFront_QueuedFile

// @f4 0x140d2eea0  bssystem/IDeferredDeleter.h:579
namespace ns_CleanupQueue_GetName_Actor3DQueuePolicy {
// src: reasoned name

extern unsigned char str_DeferredDeleter_Actor3D[];

void* CleanupQueue_GetName_Actor3DQueuePolicy()
{
    return str_DeferredDeleter_Actor3D;
}
}   // namespace ns_CleanupQueue_GetName_Actor3DQueuePolicy

// @f4 0x140d2eeb0  bssystem/IDeferredDeleter.h:579
namespace ns_CleanupQueue_GetName_AnimationQueuePolicy {
// src: reasoned name

extern unsigned char str_DeferredDeleter_Anim[];

void* CleanupQueue_GetName_AnimationQueuePolicy()
{
    return str_DeferredDeleter_Anim;
}
}   // namespace ns_CleanupQueue_GetName_AnimationQueuePolicy

// @f4 0x140d2eec0  bssystem/IDeferredDeleter.h:579
// src: reasoned name

extern unsigned char str_DeferredDeleter_BaseObject[];

void* CleanupQueue_GetName_BaseObjectQueuePolicy()
{
    return str_DeferredDeleter_BaseObject;
}

// @f4 0x140d2eed0  bssystem/IDeferredDeleter.h:579
namespace ns_CleanupQueue_GetName_BipedAnimQueuePolicy {
// src: reasoned name

extern unsigned char str_DeferredDeleter_Biped[];

void* CleanupQueue_GetName_BipedAnimQueuePolicy()
{
    return str_DeferredDeleter_Biped;
}
}   // namespace ns_CleanupQueue_GetName_BipedAnimQueuePolicy

// @f4 0x140d2eee0  bssystem/IDeferredDeleter.h:579
namespace ns_CleanupQueue_GetName_CloneReserverQueuePolicy {
// src: reasoned name

extern unsigned char str_DeferredDeleter_CloneReserver[];

void* CleanupQueue_GetName_CloneReserverQueuePolicy()
{
    return str_DeferredDeleter_CloneReserver;
}
}   // namespace ns_CleanupQueue_GetName_CloneReserverQueuePolicy

// @f4 0x140d2eef0  bssystem/IDeferredDeleter.h:579
// src: reasoned name

extern unsigned char str_DeferredDeleter_MovieResource[];

void* CleanupQueue_GetName_MovieResourceQueuePolicy()
{
    return str_DeferredDeleter_MovieResource;
}

// @f4 0x140d2ef00  bssystem/IDeferredDeleter.h:579
namespace ns_CleanupQueue_GetName_MuzzleFlashQueuePolicy {
// src: reasoned name

extern unsigned char str_DeferredDeleter_MuzzleFlash[];

void* CleanupQueue_GetName_MuzzleFlashQueuePolicy()
{
    return str_DeferredDeleter_MuzzleFlash;
}
}   // namespace ns_CleanupQueue_GetName_MuzzleFlashQueuePolicy

// @f4 0x140d2ef10  bssystem/IDeferredDeleter.h:579
namespace ns_CleanupQueue_GetName_QueuedFileQueuePolicy {
// src: reasoned name

extern unsigned char str_DeferredDeleter_QueuedFile[];

void* CleanupQueue_GetName_QueuedFileQueuePolicy()
{
    return str_DeferredDeleter_QueuedFile;
}
}   // namespace ns_CleanupQueue_GetName_QueuedFileQueuePolicy

// @f4 0x140d2ef20  bssystem/IDeferredDeleter.h:579
namespace ns_CleanupQueue_GetName_ReferenceQueuePolicy {
// src: reasoned name

extern unsigned char str_DeferredDeleter_Object[];

void* CleanupQueue_GetName_ReferenceQueuePolicy()
{
    return str_DeferredDeleter_Object;
}
}   // namespace ns_CleanupQueue_GetName_ReferenceQueuePolicy

// @f4 0x140d2ef30  bssystem/IDeferredDeleter.h:579
namespace ns_CleanupQueue_GetName_TempEffectQueuePolicy {
// src: reasoned name

extern unsigned char str_DeferredDeleter_TempEffect[];

void* CleanupQueue_GetName_TempEffectQueuePolicy()
{
    return str_DeferredDeleter_TempEffect;
}
}   // namespace ns_CleanupQueue_GetName_TempEffectQueuePolicy

// @f4 0x140d2ef40  bscore/bstlocklessqueue.h:211
namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_GetNumElements {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_TESBoundObject_128_0_GetNumElements

// @f4 0x140d2ef60  bscore/bstlocklessqueue.h:211
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance64At200And300(const int* fields) {
    const int to = fields[192];
    const int from = fields[128];
    if ((to & 63) >= (from & 63)) {
        return (to & 63) - (from & 63);
    }
    return (to & 63) - (from & 63) + 64;
}

// @f4 0x140d2ef80  bscore/bstlocklessqueue.h:211
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance8At80And180(const int* fields) {
    const int to = fields[96];
    const int from = fields[32];
    if ((to & 7) >= (from & 7)) {
        return (to & 7) - (from & 7);
    }
    return (to & 7) - (from & 7) + 8;
}

// @f4 0x140d2efa0  bscore/bstlocklessqueue.h:211
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096At8000And8100(const int* fields) {
    const int to = fields[8256];
    const int from = fields[8192];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096

// @f4 0x140d2efd0  bscore/bstlocklessqueue.h:211
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128

// @f4 0x140d2eff0  bscore/bstlocklessqueue.h:211
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSAnimationGraphManager {
// BSTLocklessQueue::PtrMultiProdCons<BSTSmartPointer<BSAnimationGraphManager,
// BSTSmartPointerIntrusiveRefCount>,128,0>::GetNumElements  // src: PDB 1.10.155
struct LocklessQueueState
{
    unsigned char pad0[0x400];
    unsigned int uiQueueStart; // 0x400 // src: PDB 1.10.155
    unsigned char pad1[0xFC];
    unsigned int uiQueueEnd;   // 0x500 // src: PDB 1.10.155
};

__int64 __fastcall BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSTSmartPointer(LocklessQueueState* queue)
{
    struct RawIndices { unsigned int end; unsigned int start; };
    RawIndices raw = { queue->uiQueueEnd, queue->uiQueueStart };
    signed int start = (signed int)(raw.start & 0x7F);
    signed int end = (signed int)(raw.end & 0x7F);
    if (end >= start)
        return (unsigned int)(end - start);
    return (unsigned int)(end - start + 128);
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSAnimationGraphManager

// @f4 0x140d2f010  bscore/bstlocklessqueue.h:211
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BipedAnim {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BipedAnim

// @f4 0x140d2f030  bscore/bstlocklessqueue.h:211
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSCloneReserver {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSCloneReserver

// @f4 0x140d2f050  bscore/bstlocklessqueue.h:211
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSTempEffect_4096 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096At8000And8100(const int* fields) {
    const int to = fields[8256];
    const int from = fields[8192];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSTempEffect_4096

// @f4 0x140d2f080  bscore/bstlocklessqueue.h:211
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSTempEffect_32 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance32At100And200(const int* fields) {
    const int to = fields[128];
    const int from = fields[64];
    if ((to & 31) >= (from & 31)) {
        return (to & 31) - (from & 31);
    }
    return (to & 31) - (from & 31) + 32;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_BSTempEffect_32

// @f4 0x140d2f0a0  bscore/bstlocklessqueue.h:211
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_NiAVObject {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_NiAVObject

// @f4 0x140d2f0c0  bscore/bstlocklessqueue.h:211
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_QueuedFile {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At400And500(const int* fields) {
    const int to = fields[320];
    const int from = fields[256];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_QueuedFile

// @f4 0x140d2f0e0  bscore/bstlocklessqueue.h:373
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_TESBoundObject {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_TESBoundObject

// @f4 0x140d2f100  bscore/bstlocklessqueue.h:373
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_MuzzleFlash {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance64At300And400(const int* fields) {
    const int to = fields[256];
    const int from = fields[192];
    if ((to & 63) >= (from & 63)) {
        return (to & 63) - (from & 63);
    }
    return (to & 63) - (from & 63) + 64;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_MuzzleFlash

// @f4 0x140d2f120  bscore/bstlocklessqueue.h:373
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance8At100And200(const int* fields) {
    const int to = fields[128];
    const int from = fields[64];
    if ((to & 7) >= (from & 7)) {
        return (to & 7) - (from & 7);
    }
    return (to & 7) - (from & 7) + 8;
}

// @f4 0x140d2f140  bscore/bstlocklessqueue.h:373
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096AtA000AndA100(const int* fields) {
    const int to = fields[10304];
    const int from = fields[10240];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_4096

// @f4 0x140d2f170  bscore/bstlocklessqueue.h:373
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At500And600(const int* fields) {
    const int to = fields[384];
    const int from = fields[320];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSPointerHandle_TESObjectREFR_BSUntypedPointerHandle_21_5_128

// @f4 0x140d2f190  bscore/bstlocklessqueue.h:373
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSAnimationGraphManager {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSAnimationGraphManager

// @f4 0x140d2f1b0  bscore/bstlocklessqueue.h:373
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}

// @f4 0x140d2f1d0  bscore/bstlocklessqueue.h:373
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSCloneReserver {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSCloneReserver

// @f4 0x140d2f1f0  bscore/bstlocklessqueue.h:373
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSTempEffect_4096 {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096AtC000AndC100(const int* fields) {
    const int to = fields[12352];
    const int from = fields[12288];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_BSTempEffect_4096

// @f4 0x140d2f220  bscore/bstlocklessqueue.h:373
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance32At180And280(const int* fields) {
    const int to = fields[160];
    const int from = fields[96];
    if ((to & 31) >= (from & 31)) {
        return (to & 31) - (from & 31);
    }
    return (to & 31) - (from & 31) + 32;
}

// @f4 0x140d2f240  bscore/bstlocklessqueue.h:373
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_NiAVObject {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_NiAVObject

// @f4 0x140d2f260  bscore/bstlocklessqueue.h:373
namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_QueuedFile {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance128At600And700(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    if ((to & 127) >= (from & 127)) {
        return (to & 127) - (from & 127);
    }
    return (to & 127) - (from & 127) + 128;
}
}   // namespace ns_BSTLocklessQueue_ObjQueueBase_GetNumQueuedElements_QueuedFile

// @f4 0x140d2f280  bssystem/IDeferredDeleter.h:586
namespace ns_CleanupQueue_HasItems_Actor3DQueuePolicy {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_Actor3DQueuePolicy() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_Actor3DQueuePolicy() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_Actor3DQueuePolicy

// @f4 0x140d2f2c0  bssystem/IDeferredDeleter.h:586
namespace ns_CleanupQueue_HasItems_AnimationQueuePolicy {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_AnimationQueuePolicy() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_AnimationQueuePolicy() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_AnimationQueuePolicy

// @f4 0x140d2f300  bssystem/IDeferredDeleter.h:586
namespace ns_CleanupQueue_HasItems_BaseObjectQueuePolicy {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_BaseObjectQueuePolicy() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_BaseObjectQueuePolicy() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_BaseObjectQueuePolicy

// @f4 0x140d2f340  bssystem/IDeferredDeleter.h:586
namespace ns_CleanupQueue_HasItems_BipedAnimQueuePolicy {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_BipedAnimQueuePolicy() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_BipedAnimQueuePolicy() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_BipedAnimQueuePolicy

// @f4 0x140d2f380  bssystem/IDeferredDeleter.h:586
namespace ns_CleanupQueue_HasItems_CloneReserverQueuePolicy {
// Object compared here.  src: reasoned name
struct Obj {
    char pad000[0x680];
    int field680;       // +0x680
    char pad684[0xfc];
    int field780;       // +0x780
    char pad784[0x734];
    int fieldeb8;       // +0xeb8
};

// Reports whether the object's heading advanced or its flag is set.  src: reasoned name
bool CleanupQueue_HasItems_CloneReserverQueuePolicy(Obj* self)
{
    int first = self->field780;
    int second = self->field680;

    int delta;
    if ((first & 0x7f) >= (second & 0x7f))
        delta = (first & 0x7f) - (second & 0x7f);
    else
        delta = (first & 0x7f) - (second & 0x7f) + 0x80;

    bool result = delta > 0;
    if (!result)
        result = self->fieldeb8 != 0;
    if (result)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_CloneReserverQueuePolicy

// @f4 0x140d2f3c0  bssystem/IDeferredDeleter.h:586
namespace ns_CleanupQueue_HasItems_MovieResourceQueuePolicy {
// A 16-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x180];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x3b4];
    int base;

    bool CleanupQueue_HasItems_MovieResourceQueuePolicy() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_MovieResourceQueuePolicy() const
{
    int h = head;
    int t = tail;
    int n = ((h & 7) >= (t & 7) ? (h & 7) - (t & 7)
                                : (h & 7) - (t & 7) + 8);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_MovieResourceQueuePolicy

// @f4 0x140d2f400  bssystem/IDeferredDeleter.h:586
namespace ns_CleanupQueue_HasItems_MuzzleFlashQueuePolicy {
// src: RTTI -- ?$CleanupQueue@UMuzzleFlashQueuePolicy@?A0x488c7b61@@VPointerCleanupPolicy@2@
// VDoNothingProcessPolicy@@VDoNothingPostCleanupPolicy, virtual function slot 3.
struct MuzzleFlashCleanupQueue {
    char prefix[0x380];
    uint32_t readIndex;      // 0x380
    char gapBetweenIndices[0x480 - 0x384];
    uint32_t writeIndex;     // 0x480
    char gapBeforePending[0x9b8 - 0x484];
    uint32_t pendingCount;   // 0x9b8

    bool HasPendingWork() const;
};

bool MuzzleFlashCleanupQueue::HasPendingWork() const
{
    int tail = static_cast<int>(writeIndex);
    int head = static_cast<int>(readIndex);
    int used = ((tail & 0x3f) >= (head & 0x3f))
        ? ((tail & 0x3f) - (head & 0x3f))
        : ((tail & 0x3f) - (head & 0x3f) + 0x40);
    bool any = used > 0;
    if (!any)
        any = pendingCount != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_MuzzleFlashQueuePolicy

// @f4 0x140d2f440  bssystem/IDeferredDeleter.h:586
namespace ns_CleanupQueue_HasItems_QueuedFileQueuePolicy {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    bool CleanupQueue_HasItems_QueuedFileQueuePolicy() const;
};

// Whether anything is queued between head and tail, or the buffer is live.
bool Owner::CleanupQueue_HasItems_QueuedFileQueuePolicy() const
{
    int h = head;
    int t = tail;
    int n = ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                       : (h & 0x7f) - (t & 0x7f) + 0x80);
    bool any = n > 0;
    if (!any)
        any = base != 0;
    if (any)
        return true;
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_QueuedFileQueuePolicy

// @f4 0x140d2f480  bssystem/IDeferredDeleter.h:586
namespace ns_CleanupQueue_HasItems_ReferenceQueuePolicy {
namespace {

struct ReferenceQueuePolicy {};

template <class T, uint32_t Capacity>
class LocklessRingQueue {
public:
    int32_t GetCount() const {
        int32_t tail = static_cast<int32_t>(uiTail) & (Capacity - 1);
        int32_t head = static_cast<int32_t>(uiHead) & (Capacity - 1);
        if (tail >= head) {
            return tail - head;
        }
        return tail - head + static_cast<int32_t>(Capacity);
    }

    bool HasItems() const {
        return GetCount() > 0;
    }

    uint8_t storage[0x500];
    volatile uint32_t uiHead;
    uint8_t headCacheLinePadding[0xFC];
    volatile uint32_t uiTail;
};

template <class T, uint32_t Capacity>
class QueueWithOverflow {
public:
    bool HasItems() const {
        bool result = Queue.HasItems();
        if (!result) {
            result = (uiOverflowCount != 0);
        }
        return result;
    }

    LocklessRingQueue<T, Capacity * 2> Queue;
    uint8_t overflowStorage[0x734];
    uint32_t uiOverflowCount;
};

template <class Policy>
class ReferenceHandleCleanupPolicy {
public:
    uint8_t policyStorage[0x80];
};

template <class Policy>
class ReferenceHandleProcessPolicy {
public:
    bool HasItems() const {
        int32_t tail = static_cast<int32_t>(uiTail) & 0xFFF;
        int32_t head = static_cast<int32_t>(uiHead) & 0xFFF;
        int32_t count = (tail >= head) ? (tail - head) : (tail - head + 0x1000);
        bool result = (count > 0);
        if (!result) {
            result = (uiOverflowCount != 0);
        }
        return result;
    }

    uint8_t ringStorage[0xA080];
    volatile uint32_t uiHead;
    uint8_t headCacheLinePadding[0xFC];
    volatile uint32_t uiTail;
    uint8_t overflowStorage[0x8334];
    uint32_t uiOverflowCount;
};

template <class Policy>
class QueuePostCleanupPolicy {};

} // namespace


template <class QueuePolicy, template <class> class CleanupPolicy, template <class> class ProcessPolicy, template <class> class PostCleanupPolicy>
class CleanupQueue : public IGCQueue {
public:
    // src: PC_PDB_2019 0x140d2f480
    virtual bool HasItems() const;

    uint8_t singletonBuffer[0x78];
    QueueWithOverflow<uint32_t, 64> ItemQueue;
    uint8_t queueAlignmentGap[0x44];
    CleanupPolicy<QueuePolicy> ItemCleanupPolicy;
    ProcessPolicy<QueuePolicy> ItemProcessPolicy;
    PostCleanupPolicy<QueuePolicy> ItemPostCleanupPolicy;
};

// src: PC_PDB_2019 0x140d2f480
template <>
bool CleanupQueue<ReferenceQueuePolicy, ReferenceHandleCleanupPolicy, ReferenceHandleProcessPolicy, QueuePostCleanupPolicy>::HasItems() const
{
    return ItemQueue.HasItems() || ItemProcessPolicy.HasItems();
}
}   // namespace ns_CleanupQueue_HasItems_ReferenceQueuePolicy

// @f4 0x140d2f500  bssystem/IDeferredDeleter.h:586
namespace ns_CleanupQueue_HasItems_TempEffectQueuePolicy {
struct Queue1 {
    uint8_t pad00[0x200];
    volatile int32_t read;
    uint8_t pad204[0xfc];
    volatile int32_t write;
    uint8_t pad304[0x434];
    int32_t count;

    bool HasRing() const {
        int32_t w = write;
        int32_t r = read;
        int32_t ri = r & 0x1f;
        int32_t wi = w & 0x1f;
        int32_t d = (wi >= ri) ? (wi - ri) : (wi - ri + 0x20);
        return d > 0;
    }

    bool HasItems() const {
        bool res = HasRing();
        if (!res) {
            res = (count != 0);
        }
        return res;
    }
};

struct Queue2 {
    volatile int32_t read;
    uint8_t pad04[0xfc];
    volatile int32_t write;
    uint8_t pad104[0x8334];
    int32_t count;

    bool HasRing() const {
        int32_t w = write;
        int32_t r = read;
        int32_t ri = r & 0xfff;
        int32_t wi = w & 0xfff;
        int32_t d = (wi >= ri) ? (wi - ri) : (wi - ri + 0x1000);
        return d > 0;
    }

    bool HasItems() const {
        bool res = HasRing();
        if (!res) {
            res = (count != 0);
        }
        return res;
    }
};

struct RingQueues2 {
    Queue1 q1;
    uint8_t pad73C[0xc144];
    Queue2 q2;
};

extern "C" bool CleanupQueue_HasItems_TempEffectQueuePolicy(const RingQueues2* self) {
    if (self->q1.HasItems() || self->q2.HasItems()) {
        return true;
    }
    return false;
}
}   // namespace ns_CleanupQueue_HasItems_TempEffectQueuePolicy

// @f4 0x140d2f580  bssystem/IDeferredDeleter.h:410
namespace ns_DoNothingProcessPolicy_Actor3DQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_Actor3DQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_Actor3DQueuePolicy_HasItems

// @f4 0x140d2f590  bssystem/IDeferredDeleter.h:410
namespace ns_DoNothingProcessPolicy_AnimationQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_AnimationQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_AnimationQueuePolicy_HasItems

// @f4 0x140d2f5a0  bssystem/IDeferredDeleter.h:410
namespace ns_DoNothingProcessPolicy_BaseObjectQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_BaseObjectQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_BaseObjectQueuePolicy_HasItems

// @f4 0x140d2f5b0  bssystem/IDeferredDeleter.h:410
// Always false (a trivial override).
bool DoNothingProcessPolicy_BipedAnimQueuePolicy_HasItems()
{
    return false;
}

// @f4 0x140d2f5c0  bssystem/IDeferredDeleter.h:410
namespace ns_DoNothingProcessPolicy_CloneReserverQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_CloneReserverQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_CloneReserverQueuePolicy_HasItems

// @f4 0x140d2f5d0  bssystem/IDeferredDeleter.h:410
namespace ns_DoNothingProcessPolicy_MovieResourceQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_MovieResourceQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_MovieResourceQueuePolicy_HasItems

// @f4 0x140d2f5e0  bssystem/IDeferredDeleter.h:410
// Always false (a trivial override).
bool DoNothingProcessPolicy_MuzzleFlashQueuePolicy_HasItems()
{
    return false;
}

// @f4 0x140d2f5f0  bssystem/IDeferredDeleter.h:410
namespace ns_DoNothingProcessPolicy_QueuedFileQueuePolicy_HasItems {
// Always false (a trivial override).
bool DoNothingProcessPolicy_QueuedFileQueuePolicy_HasItems()
{
    return false;
}
}   // namespace ns_DoNothingProcessPolicy_QueuedFileQueuePolicy_HasItems

// @f4 0x140d2f600  game/misc/DeferredDeleter.cpp:80
namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt124B8(const int* fields) {
    const int to = fields[10336];
    const int from = fields[10272];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[18734] != 0;
    }
    return present;
}
}   // namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_HasItems

// @f4 0x140d2f640  game/misc/DeferredDeleter.cpp:80
namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt144B8(const int* fields) {
    const int to = fields[12384];
    const int from = fields[12320];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[20782] != 0;
    }
    return present;
}
}   // namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_HasItems

// @f4 0x140d2f680  bssystem/IDeferredDeleter.h:326
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}

// @f4 0x140d2f6c0  bssystem/IDeferredDeleter.h:326
namespace ns_QueueWithOverflow_MuzzleFlash_32_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries64WithPendingAt938(const int* fields) {
    const int to = fields[256];
    const int from = fields[192];
    const int count = (to & 63) >= (from & 63) ? ((to & 63) - (from & 63)) : ((to & 63) - (from & 63) + 64);
    bool present = count > 0;
    if (!present) {
        present = fields[590] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_MuzzleFlash_32_HasItems

// @f4 0x140d2f700  bssystem/IDeferredDeleter.h:326
namespace ns_QueueWithOverflow_MovieResource_4_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries8WithPendingAt5B8(const int* fields) {
    const int to = fields[128];
    const int from = fields[64];
    const int count = (to & 7) >= (from & 7) ? ((to & 7) - (from & 7)) : ((to & 7) - (from & 7) + 8);
    bool present = count > 0;
    if (!present) {
        present = fields[366] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_MovieResource_4_HasItems

// @f4 0x140d2f740  bssystem/IDeferredDeleter.h:326
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtD38(const int* fields) {
    const int to = fields[384];
    const int from = fields[320];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[846] != 0;
    }
    return present;
}

// @f4 0x140d2f780  bssystem/IDeferredDeleter.h:326
namespace ns_QueueWithOverflow_HasItems_BSPointerHandle_2048 {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt12438(const int* fields) {
    const int to = fields[10304];
    const int from = fields[10240];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[18702] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_HasItems_BSPointerHandle_2048

// @f4 0x140d2f7c0  bssystem/IDeferredDeleter.h:326
namespace ns_QueueWithOverflow_HasItems_BSAnimationGraphManager {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_HasItems_BSAnimationGraphManager

// @f4 0x140d2f800  bssystem/IDeferredDeleter.h:326
namespace ns_QueueWithOverflow_HasItems_BipedAnim {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_HasItems_BipedAnim

// @f4 0x140d2f840  bssystem/IDeferredDeleter.h:326
namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_HasItems

// @f4 0x140d2f880  bssystem/IDeferredDeleter.h:326
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries32WithPendingAt6B8(const int* fields) {
    const int to = fields[160];
    const int from = fields[96];
    const int count = (to & 31) >= (from & 31) ? ((to & 31) - (from & 31)) : ((to & 31) - (from & 31) + 32);
    bool present = count > 0;
    if (!present) {
        present = fields[430] != 0;
    }
    return present;
}

// @f4 0x140d2f8c0  bssystem/IDeferredDeleter.h:326
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_2048_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries4096WithPendingAt14438(const int* fields) {
    const int to = fields[12352];
    const int from = fields[12288];
    const int count = (to & 4095) >= (from & 4095) ? ((to & 4095) - (from & 4095)) : ((to & 4095) - (from & 4095) + 4096);
    bool present = count > 0;
    if (!present) {
        present = fields[20750] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_2048_HasItems

// @f4 0x140d2f900  bssystem/IDeferredDeleter.h:326
namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_HasItems

// @f4 0x140d2f940  bssystem/IDeferredDeleter.h:326
namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_HasItems {
// src: REASONED reports whether either the ring or deferred storage has pending entries.
bool HasRingEntries128WithPendingAtE38(const int* fields) {
    const int to = fields[448];
    const int from = fields[384];
    const int count = (to & 127) >= (from & 127) ? ((to & 127) - (from & 127)) : ((to & 127) - (from & 127) + 128);
    bool present = count > 0;
    if (!present) {
        present = fields[910] != 0;
    }
    return present;
}
}   // namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_HasItems

// @f4 0x140d2f980  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_Actor3DQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_Actor3DQueuePolicy;
Singleton* CleanupQueue_ctor_Actor3DQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_Actor3DQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy = CleanupQueue_ctor_Actor3DQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_Actor3DQueuePolicy);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_Actor3DQueuePolicy

// @f4 0x140d2f9b0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_AnimationQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationQueuePolicy;
Singleton* CleanupQueue_ctor_AnimationQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_AnimationQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy = CleanupQueue_ctor_AnimationQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationQueuePolicy);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_AnimationQueuePolicy

// @f4 0x140d2f9e0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BaseObjectQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BaseObjectQueuePolicy;
Singleton* CleanupQueue_ctor_BaseObjectQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BaseObjectQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy = CleanupQueue_ctor_BaseObjectQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_BaseObjectQueuePolicy);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BaseObjectQueuePolicy

// @f4 0x140d2fa10  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_BipedAnimQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BipedAnimQueuePolicy;
Singleton* CleanupQueue_ctor_BipedAnimQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_BipedAnimQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy = CleanupQueue_ctor_BipedAnimQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_BipedAnimQueuePolicy);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_BipedAnimQueuePolicy

// @f4 0x140d2fa40  bscore/bstsingleton.h:184
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_CloneReserverQueuePolicy;
Singleton* CleanupQueue_ctor_CloneReserverQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_CloneReserverQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy = CleanupQueue_ctor_CloneReserverQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_CloneReserverQueuePolicy);
}

// @f4 0x140d2fa70  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_MovieResourceQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_MovieResourceQueuePolicy;
Singleton* CleanupQueue_ctor_MovieResourceQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_MovieResourceQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy = CleanupQueue_ctor_MovieResourceQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_MovieResourceQueuePolicy);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_MovieResourceQueuePolicy

// @f4 0x140d2faa0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_MuzzleFlashQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_MuzzleFlashQueuePolicy;
Singleton* CleanupQueue_ctor_MuzzleFlashQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_MuzzleFlashQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy = CleanupQueue_ctor_MuzzleFlashQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_MuzzleFlashQueuePolicy);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_MuzzleFlashQueuePolicy

// @f4 0x140d2fad0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_QueuedFileQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_QueuedFileQueuePolicy;
Singleton* CleanupQueue_ctor_QueuedFileQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_QueuedFileQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy = CleanupQueue_ctor_QueuedFileQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_QueuedFileQueuePolicy);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_QueuedFileQueuePolicy

// @f4 0x140d2fb00  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_ReferenceQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_ReferenceQueuePolicy;
Singleton* CleanupQueue_ctor_ReferenceQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_ReferenceQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy = CleanupQueue_ctor_ReferenceQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_ReferenceQueuePolicy);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_ReferenceQueuePolicy

// @f4 0x140d2fb30  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_TempEffectQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_TempEffectQueuePolicy;
Singleton* CleanupQueue_ctor_TempEffectQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_TempEffectQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy = CleanupQueue_ctor_TempEffectQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_TempEffectQueuePolicy);
}
}   // namespace ns_BSTSingletonSDM_InitSDM_TempEffectQueuePolicy

// @f4 0x140d2fb60  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_DDQueueCollection_BSTSingletonSDMOpStaticBuffer_InitSDM {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DDQueueCollection_QBuffer_cBuffer;
Singleton* DDQueueCollection_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_DDQueueCollection_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (!BSTSingletonSDMBase_pinstanceS_DDQueueCollection)
        BSTSingletonSDMBase_pinstanceS_DDQueueCollection = DDQueueCollection_ctor(&BSTSingletonSDMOpStaticBuffer_DDQueueCollection_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDM_DDQueueCollection_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x140d2fb90  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_Actor3DQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_Actor3DQueuePolicy;
Singleton* CleanupQueue_ctor_Actor3DQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_Actor3DQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy = CleanupQueue_ctor_Actor3DQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_Actor3DQueuePolicy);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_Actor3DQueuePolicy

// @f4 0x140d2fbc0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_AnimationQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationQueuePolicy;
Singleton* CleanupQueue_ctor_AnimationQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_AnimationQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy = CleanupQueue_ctor_AnimationQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_AnimationQueuePolicy);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_AnimationQueuePolicy

// @f4 0x140d2fbf0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BaseObjectQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BaseObjectQueuePolicy;
Singleton* CleanupQueue_ctor_BaseObjectQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BaseObjectQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy = CleanupQueue_ctor_BaseObjectQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_BaseObjectQueuePolicy);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BaseObjectQueuePolicy

// @f4 0x140d2fc20  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_BipedAnimQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_BipedAnimQueuePolicy;
Singleton* CleanupQueue_ctor_BipedAnimQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_BipedAnimQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy = CleanupQueue_ctor_BipedAnimQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_BipedAnimQueuePolicy);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_BipedAnimQueuePolicy

// @f4 0x140d2fc50  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_CloneReserverQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_CloneReserverQueuePolicy;
Singleton* CleanupQueue_ctor_CloneReserverQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_CloneReserverQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy = CleanupQueue_ctor_CloneReserverQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_CloneReserverQueuePolicy);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_CloneReserverQueuePolicy

// @f4 0x140d2fc80  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_MovieResourceQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_MovieResourceQueuePolicy;
Singleton* CleanupQueue_ctor_MovieResourceQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_MovieResourceQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy = CleanupQueue_ctor_MovieResourceQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_MovieResourceQueuePolicy);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_MovieResourceQueuePolicy

// @f4 0x140d2fcb0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_MuzzleFlashQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_MuzzleFlashQueuePolicy;
Singleton* CleanupQueue_ctor_MuzzleFlashQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_MuzzleFlashQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy = CleanupQueue_ctor_MuzzleFlashQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_MuzzleFlashQueuePolicy);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_MuzzleFlashQueuePolicy

// @f4 0x140d2fce0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_QueuedFileQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_QueuedFileQueuePolicy;
Singleton* CleanupQueue_ctor_QueuedFileQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_QueuedFileQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy = CleanupQueue_ctor_QueuedFileQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_QueuedFileQueuePolicy);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_QueuedFileQueuePolicy

// @f4 0x140d2fd10  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_ReferenceQueuePolicy {
struct ReferenceCleanupQueue
{
    ReferenceCleanupQueue* CleanupQueue_ctor_ReferenceQueuePolicy();
};

extern ReferenceCleanupQueue* BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy;
extern ReferenceCleanupQueue BSTSingletonSDMOpStaticBuffer_cBuffer_ReferenceQueuePolicy;

void BSTSingletonSDMBase_InitSDM_ReferenceQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy = BSTSingletonSDMOpStaticBuffer_cBuffer_ReferenceQueuePolicy.CleanupQueue_ctor_ReferenceQueuePolicy();
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_ReferenceQueuePolicy

// @f4 0x140d2fd40  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_TempEffectQueuePolicy {
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_cBuffer_TempEffectQueuePolicy;
Singleton* CleanupQueue_ctor_TempEffectQueuePolicy(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_TempEffectQueuePolicy()
{
    if (!BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy)
        BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy = CleanupQueue_ctor_TempEffectQueuePolicy(&BSTSingletonSDMOpStaticBuffer_cBuffer_TempEffectQueuePolicy);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_TempEffectQueuePolicy

// @f4 0x140d2fd70  bscore/bstsingleton.h:101
struct Singleton;
struct SingletonSource;
extern Singleton* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;
extern SingletonSource BSTSingletonSDMOpStaticBuffer_DDQueueCollection_QBuffer_cBuffer;
Singleton* DDQueueCollection_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_DDQueueCollection()
{
    if (!BSTSingletonSDMBase_pinstanceS_DDQueueCollection)
        BSTSingletonSDMBase_pinstanceS_DDQueueCollection = DDQueueCollection_ctor(&BSTSingletonSDMOpStaticBuffer_DDQueueCollection_QBuffer_cBuffer);
}

// @f4 0x140d2fda0  game/misc/DeferredDeleter.cpp:539
namespace ns_DDQueueCollection_IsDeletingDefferred {
struct DDQueueCollection;
struct Type;

struct DDQueueCollection
{
	char pad00[0x80];
	unsigned char cNotifying;
    unsigned char IsDeletingDefferred();
};

struct Type
{
	char pad00[0x360];
	unsigned int u360;
};

extern Type* pSaveLoadGame;

unsigned char DDQueueCollection::IsDeletingDefferred()
{
	if (cNotifying)
	{
	Type* v0 = pSaveLoadGame;
	unsigned int v1 = v0->u360 >> 1;
	if (!v0 || !((unsigned char)(v1) & 1))
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace ns_DDQueueCollection_IsDeletingDefferred

// @f4 0x140d2fdd0  bssystem/IDeferredDeleter.h:595
namespace ns_CleanupQueue_ItemCount_Actor3DQueuePolicy {
// A ring buffer of 128 entries.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown684[0xfc];
    uint32_t head;
    char unknown784[0x734];
    int base;

    int CleanupQueue_ItemCount_Actor3DQueuePolicy() const;
};

// The base plus the number of entries queued between tail and head.
int Owner::CleanupQueue_ItemCount_Actor3DQueuePolicy() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_Actor3DQueuePolicy

// @f4 0x140d2fe00  bssystem/IDeferredDeleter.h:595
namespace ns_CleanupQueue_ItemCount_AnimationQueuePolicy {
// A ring buffer of 128 entries.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown684[0xfc];
    uint32_t head;
    char unknown784[0x734];
    int base;

    int CleanupQueue_ItemCount_AnimationQueuePolicy() const;
};

// The base plus the number of entries queued between tail and head.
int Owner::CleanupQueue_ItemCount_AnimationQueuePolicy() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_AnimationQueuePolicy

// @f4 0x140d2fe30  bssystem/IDeferredDeleter.h:595
namespace ns_CleanupQueue_ItemCount_BaseObjectQueuePolicy {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount_BaseObjectQueuePolicy() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount_BaseObjectQueuePolicy() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_BaseObjectQueuePolicy

// @f4 0x140d2fe60  bssystem/IDeferredDeleter.h:595
namespace ns_CleanupQueue_ItemCount_BipedAnimQueuePolicy {
struct Queue
{
    char pad000[0x680];
    volatile uint32_t readIndex;         // 0x680
    char pad684[0xfc];
    volatile uint32_t writeIndex;        // 0x780
    char pad784[0xeb8 - 0x784];
    int32_t extraCount;         // 0xeb8

    int Count() const
    {
        int write = writeIndex & 0x7f;
        int read = readIndex & 0x7f;
        if (write >= read)
            return write - read;
        return write - read + 0x80;
    }

    int CleanupQueue_ItemCount_BipedAnimQueuePolicy();
};

int Queue::CleanupQueue_ItemCount_BipedAnimQueuePolicy()
{
    return extraCount + Count();
}
}   // namespace ns_CleanupQueue_ItemCount_BipedAnimQueuePolicy

// @f4 0x140d2fe90  bssystem/IDeferredDeleter.h:595
namespace ns_CleanupQueue_ItemCount_CloneReserverQueuePolicy {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount_CloneReserverQueuePolicy() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount_CloneReserverQueuePolicy() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_CloneReserverQueuePolicy

// @f4 0x140d2fec0  bssystem/IDeferredDeleter.h:595
namespace ns_CleanupQueue_ItemCount_MovieResourceQueuePolicy {
// A position in an 8-slot ring.  src: reasoned name
struct RingIndex {
    int value;
    int Slot() const { return value & 7; }
};

// A queue with an 8-slot ring: read slot at +0x180, write slot at +0x280, overflow count at +0x638.  src: reasoned name
struct RingQueue {
    char unknown000[0x180];
    RingIndex readIndex;
    char unknown184[0xfc];
    RingIndex writeIndex;
    char unknown284[0x3b4];
    int overflowCount;

    int CleanupQueue_ItemCount_MovieResourceQueuePolicy() const;
};

// The number of queued items: the ring's fill plus the overflow.
int RingQueue::CleanupQueue_ItemCount_MovieResourceQueuePolicy() const
{
    int wv = writeIndex.value;
    int rv = readIndex.value & 7;
    int fill = (wv & 7) >= rv ? (wv & 7) - rv : (wv & 7) - rv + 8;
    return fill + overflowCount;
}
}   // namespace ns_CleanupQueue_ItemCount_MovieResourceQueuePolicy

// @f4 0x140d2fef0  bssystem/IDeferredDeleter.h:595
namespace ns_CleanupQueue_ItemCount_MuzzleFlashQueuePolicy {
// src: RTTI QueueWithOverflow; reasoned masked-difference item count.
struct Q {
    char pad100[0x380];
    volatile int32_t tail;       // 0x100
    char pad200[0xfc];
    volatile int32_t head;       // 0x200
    char pad204[0x534];
    volatile int32_t base; // 0x5b8
};

int32_t CleanupQueue_ItemCount_MuzzleFlashQueuePolicy(const Q* q)
{
    int32_t hv = q->head;
    int32_t t = q->tail & 0x3f;
    int32_t h = hv & 0x3f;
    if (h >= t) {
        h -= t;
        return q->base + h;
    }
    int32_t d = h - t  + 0x40;
    return q->base + d;
}
}   // namespace ns_CleanupQueue_ItemCount_MuzzleFlashQueuePolicy

// @f4 0x140d2ff20  bssystem/IDeferredDeleter.h:595
namespace ns_CleanupQueue_ItemCount_QueuedFileQueuePolicy {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x680];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int CleanupQueue_ItemCount_QueuedFileQueuePolicy() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::CleanupQueue_ItemCount_QueuedFileQueuePolicy() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_CleanupQueue_ItemCount_QueuedFileQueuePolicy

// @f4 0x140d2ff50  bssystem/IDeferredDeleter.h:595
namespace ns_CleanupQueue_ItemCount_ReferenceQueuePolicy {
// src: PC_PDB_2019 0x140d2ff50
// CleanupQueue<ReferenceQueuePolicy, ReferenceHandleCleanupPolicy,
//   ReferenceHandleProcessPolicy, QueuePostCleanupPolicy>::ItemCount() const
// (Game/Misc/DeferredDeleter.cpp, vtable slot 4). The class template is
// instantiated on anonymous-namespace policies, so the function goes by its
// address. Only the fields ItemCount reads have names; the rest of each member
// is padding of the size the PDB gives.

struct UnknownBlock80
{
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
};

// One ring cursor on its own 0x100-byte line. The cursor runs freely and is
// wrapped with the ring's power-of-two mask when read.
struct RingCursorLine
{
    volatile unsigned int uiIndex;           // +0x00
    unsigned int uiUnknown04;                // +0x04
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    void* pUnknown80;
    void* pUnknown88;
    void* pUnknown90;
    void* pUnknown98;
    void* pUnknownA0;
    void* pUnknownA8;
    void* pUnknownB0;
    void* pUnknownB8;
    void* pUnknownC0;
    void* pUnknownC8;
    void* pUnknownD0;
    void* pUnknownD8;
    void* pUnknownE0;
    void* pUnknownE8;
    void* pUnknownF0;
    void* pUnknownF8;
};

// Read and write cursors of a ring of N entries; the read cursor line sits
// directly in front of the write cursor line.
template <int N>
struct RingCursors
{
    RingCursorLine ReadCursor;               // +0x000
    RingCursorLine WriteCursor;              // +0x100

    int Count() const
    {
        int iWrite = (int)(WriteCursor.uiIndex & (N - 1));
        int iRead = (int)(ReadCursor.uiIndex & (N - 1));
        if (iWrite >= iRead)
            return iWrite - iRead;
        return iWrite - iRead + N;
    }
};

// QueueWithOverflow<ObjectRefHandle,64>, size 0xD80: a 128-entry ring plus
// what is presumably the count of items held in the overflow storage.
struct ReferenceItemQueue
{
    UnknownBlock80 Unknown000[10];           // +0x000
    RingCursors<128> Ring;                   // +0x500
    UnknownBlock80 Unknown700[12];           // +0x700
    void* pUnknownD00;
    void* pUnknownD08;
    void* pUnknownD10;
    void* pUnknownD18;
    void* pUnknownD20;
    void* pUnknownD28;
    void* pUnknownD30;
    unsigned int uiOverflowCount;            // +0xD38
    unsigned int uiUnknownD3C;               // +0xD3C
    void* pUnknownD40;
    void* pUnknownD48;
    void* pUnknownD50;
    void* pUnknownD58;
    void* pUnknownD60;
    void* pUnknownD68;
    void* pUnknownD70;
    void* pUnknownD78;
};

// ReferenceHandleProcessPolicy<ReferenceQueuePolicy>, size 0x12500: a
// 4096-entry ring plus a count of items being processed.
struct ReferenceProcessPolicy
{
    UnknownBlock80 Unknown00000[0x141];      // +0x00000
    RingCursors<4096> Ring;                  // +0x0A080
    UnknownBlock80 Unknown0A280[0x104];      // +0x0A280
    void* pUnknown12480;
    void* pUnknown12488;
    void* pUnknown12490;
    void* pUnknown12498;
    void* pUnknown124A0;
    void* pUnknown124A8;
    void* pUnknown124B0;
    unsigned int uiPendingCount;             // +0x124B8
    unsigned int uiUnknown124BC;             // +0x124BC
    void* pUnknown124C0;
    void* pUnknown124C8;
    void* pUnknown124D0;
    void* pUnknown124D8;
    void* pUnknown124E0;
    void* pUnknown124E8;
    void* pUnknown124F0;
    void* pUnknown124F8;
};

struct ReferenceCleanupQueue
{
    void* vtable;                            // +0x00 IGCQueue
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
    void* pUnknown58;
    void* pUnknown60;
    void* pUnknown68;
    void* pUnknown70;
    void* pUnknown78;
    ReferenceItemQueue ItemQueue;            // +0x80
    UnknownBlock80 ItemCleanupPolicy;        // +0xE00
    ReferenceProcessPolicy ItemProcessPolicy;// +0xE80
};

unsigned int CleanupQueue_ItemCount_ReferenceQueuePolicy(const ReferenceCleanupQueue* self)
{
    unsigned int uiQueued = self->ItemQueue.Ring.Count();
    unsigned int uiOverflow = self->ItemQueue.uiOverflowCount;
    return uiQueued + self->ItemProcessPolicy.Ring.Count()
         + self->ItemProcessPolicy.uiPendingCount + uiOverflow;
}
}   // namespace ns_CleanupQueue_ItemCount_ReferenceQueuePolicy

// @f4 0x140d2ffc0  bssystem/IDeferredDeleter.h:595
namespace ns_CleanupQueue_ItemCount_TempEffectQueuePolicy {
// A fixed-size ring of pointers shared between threads; the two cursors run freely and are masked on use.
template <class T, int Size>
struct BSTRingQueue {
    int Count() const
    {
        const int iWrite = iWriteIndex & (Size - 1);
        const int iRead = iReadIndex & (Size - 1);
        if (iWrite >= iRead) {
            return iWrite - iRead;
        }
        return iWrite - iRead + Size;
    }

    T* apItems[Size];
    volatile int iReadIndex;
    char unk004[0xFC];
    volatile int iWriteIndex;
    char unk104[0xFC];
};

// A ring of pointers with a second store for what does not fit in it.
template <class T, int Size>
struct BSTOverflowQueue {
    unsigned int Count() const
    {
        const unsigned int uiRing = Ring.Count();
        const unsigned int uiOverflow = uiOverflowCount;
        return uiRing + uiOverflow;
    }

    BSTRingQueue<T, Size> Ring;
    T* apOverflow[Size];
    char unkOverflow[0x238];
    volatile unsigned int uiOverflowCount;
};

class TempEffect;

// The interface of the deferred cleanup queues.
class ICleanupQueue {
public:
    virtual ~ICleanupQueue();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual unsigned int ItemCount() const = 0;
};

// The temporary effects waiting to be cleaned up, in a small queue and a large one.
class TempEffectCleanupQueue : public ICleanupQueue {
public:
    virtual unsigned int ItemCount() const;

    char unk008[0xF8];
    BSTOverflowQueue<TempEffect, 32> SmallQueue;
    char unk740[0x4140];
    BSTOverflowQueue<TempEffect, 4096> LargeQueue;
};

// src: PC_PDB_2019 0x140d2ffc0
unsigned int TempEffectCleanupQueue::ItemCount() const
{
    return SmallQueue.Count() + LargeQueue.Count();
}
}   // namespace ns_CleanupQueue_ItemCount_TempEffectQueuePolicy

// @f4 0x140d30030  bssystem/IDeferredDeleter.h:414
namespace ns_DoNothingProcessPolicy_Actor3DQueuePolicy_ItemCount {
// Returns zero.
int DoNothingProcessPolicy_Actor3DQueuePolicy_ItemCount() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_Actor3DQueuePolicy_ItemCount

// @f4 0x140d30040  bssystem/IDeferredDeleter.h:414
namespace ns_DoNothingProcessPolicy_AnimationQueuePolicy_ItemCount {
// Returns zero.
int DoNothingProcessPolicy_AnimationQueuePolicy_ItemCount() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_AnimationQueuePolicy_ItemCount

// @f4 0x140d30050  bssystem/IDeferredDeleter.h:414
namespace ns_DoNothingProcessPolicy_BaseObjectQueuePolicy_ItemCount {
// Returns zero.
int DoNothingProcessPolicy_BaseObjectQueuePolicy_ItemCount() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_BaseObjectQueuePolicy_ItemCount

// @f4 0x140d30060  bssystem/IDeferredDeleter.h:414
// Returns zero.
int DoNothingProcessPolicy_BipedAnimQueuePolicy_ItemCount() { return 0; }

// @f4 0x140d30070  bssystem/IDeferredDeleter.h:414
// Returns zero.
int DoNothingProcessPolicy_CloneReserverQueuePolicy_ItemCount() { return 0; }

// @f4 0x140d30080  bssystem/IDeferredDeleter.h:414
namespace ns_DoNothingProcessPolicy_MovieResourceQueuePolicy_ItemCount {
// Returns zero.
int DoNothingProcessPolicy_MovieResourceQueuePolicy_ItemCount() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_MovieResourceQueuePolicy_ItemCount

// @f4 0x140d30090  bssystem/IDeferredDeleter.h:414
namespace ns_DoNothingProcessPolicy_MuzzleFlashQueuePolicy_ItemCount {
// Returns zero.
int DoNothingProcessPolicy_MuzzleFlashQueuePolicy_ItemCount() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_MuzzleFlashQueuePolicy_ItemCount

// @f4 0x140d300a0  bssystem/IDeferredDeleter.h:414
namespace ns_DoNothingProcessPolicy_QueuedFileQueuePolicy_ItemCount {
// Returns zero.
int DoNothingProcessPolicy_QueuedFileQueuePolicy_ItemCount() { return 0; }
}   // namespace ns_DoNothingProcessPolicy_QueuedFileQueuePolicy_ItemCount

// @f4 0x140d300b0  game/misc/DeferredDeleter.cpp:87
namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_ItemCount {
struct BufferState
{
    uint8_t unk00000[0xa080];
    uint32_t readPos;
    uint8_t unk0a084[0xa180 - 0xa084];
    uint32_t writePos;
    uint8_t unk0a184[0x124b8 - 0xa184];
    uint32_t totalWritten;
};

struct Positions
{
    int write;
    int read;
};

uint32_t ProcessQueuePolicyBase_ReferenceQueuePolicy_ItemCount(BufferState* state)
{
    Positions positions = { state->writePos, state->readPos };
    int read = positions.read & 0xfff;
    int write = positions.write & 0xfff;
    int delta;
    if (write >= read)
        delta = write - read;
    else
        delta = write - read + 0x1000;
    return state->totalWritten + delta;
}
}   // namespace ns_ProcessQueuePolicyBase_ReferenceQueuePolicy_ItemCount

// @f4 0x140d300f0  game/misc/DeferredDeleter.cpp:87
namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_ItemCount {
struct Queue {
    uint8_t pad00[0xc080];
    volatile int32_t read;
    uint8_t padC084[0xfc];
    volatile int32_t write;
    uint8_t padC184[0x8334];
    int32_t count;
};

extern "C" int32_t ProcessQueuePolicyBase_TempEffectQueuePolicy_ItemCount(const Queue* self) {
    int32_t w = self->write;
    int32_t r = self->read;
    int32_t ri = r & 0xfff;
    int32_t wi = w & 0xfff;
    int32_t d = (wi >= ri) ? (wi - ri) : (wi - ri + 0x1000);
    return self->count + d;
}
}   // namespace ns_ProcessQueuePolicyBase_TempEffectQueuePolicy_ItemCount

// @f4 0x140d30130  bssystem/IDeferredDeleter.h:338
namespace ns_QueueWithOverflow_TESBoundObject_64_ItemCount {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_TESBoundObject_64_ItemCount() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::QueueWithOverflow_TESBoundObject_64_ItemCount() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_QueueWithOverflow_TESBoundObject_64_ItemCount

// @f4 0x140d30160  bssystem/IDeferredDeleter.h:338
namespace ns_QueueWithOverflow_MuzzleFlash_32_ItemCount {
// src: RTTI QueueWithOverflow; reasoned masked-difference item count.
struct Q {
    char pad100[0x300];
    volatile int32_t tail;       // 0x100
    char pad200[0xfc];
    volatile int32_t head;       // 0x200
    char pad204[0x534];
    volatile int32_t base; // 0x5b8
};

int32_t QueueWithOverflow_MuzzleFlash_32_ItemCount(const Q* q)
{
    int32_t hv = q->head;
    int32_t t = q->tail & 0x3f;
    int32_t h = hv & 0x3f;
    if (h >= t) {
        h -= t;
        return q->base + h;
    }
    int32_t d = h - t  + 0x40;
    return q->base + d;
}
}   // namespace ns_QueueWithOverflow_MuzzleFlash_32_ItemCount

// @f4 0x140d30190  bssystem/IDeferredDeleter.h:338
namespace ns_QueueWithOverflow_MovieResource_4_ItemCount {
// src: RTTI QueueWithOverflow; reasoned masked-difference item count.
struct Q {
    char pad100[0x100];
    volatile int32_t tail;       // 0x100
    char pad200[0xfc];
    volatile int32_t head;       // 0x200
    char pad204[0x3b4];
    volatile int32_t base; // 0x5b8
};

int32_t QueueWithOverflow_MovieResource_4_ItemCount(const Q* q)
{
    int32_t hv = q->head;
    int32_t t = q->tail & 7;
    int32_t h = hv & 7;
    if (h >= t) {
        h -= t;
        return q->base + h;
    }
    int32_t d = h - t + 8;
    return q->base + d;
}
}   // namespace ns_QueueWithOverflow_MovieResource_4_ItemCount

// @f4 0x140d301c0  bssystem/IDeferredDeleter.h:338
namespace ns_QueueWithOverflow_ItemCount_BSPointerHandle_TESObjectREFR {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x500];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_ItemCount_BSPointerHandle_TESObjectREFR() const;
};

int Owner::QueueWithOverflow_ItemCount_BSPointerHandle_TESObjectREFR() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_QueueWithOverflow_ItemCount_BSPointerHandle_TESObjectREFR

// @f4 0x140d301f0  bssystem/IDeferredDeleter.h:338
namespace ns_QueueWithOverflow_ItemCount_BSPointerHandle_2048 {
// Fixed ring of 4096 pending entries; the three cursors sit on their own cache lines.
struct PendingRing
{
    void* slots[0x1000];
    volatile uint32_t readIndex;
    uint8_t pad8004[0x7c];
    volatile uint32_t reserveIndex;
    uint8_t pad8084[0x7c];
    volatile uint32_t writeIndex;
    uint8_t pad8104[0x7c];
};

// Block-linked overflow queue used once the ring is full.
struct OverflowQueue
{
    void* allocator;
    void* head;
    void* tailLink;
    void* tail;
    void* freeBlocks;
    void* writePos;
    uint32_t count;
};

struct PendingQueue
{
    uint8_t unk0000[0x2000];
    PendingRing ring;
    uint8_t unka180[0x8280];
    BSSpinLock overflowLock;
    OverflowQueue overflow;

    int GetRingCount() const
    {
        int write = static_cast<int>(ring.writeIndex & 0xfff);
        int read = static_cast<int>(ring.readIndex & 0xfff);
        if (write >= read)
            return write - read;
        return write - read + 0x1000;
    }

    int QueueWithOverflow_ItemCount_BSPointerHandle_2048() const;
};

// Number of queued entries: those in the ring plus those in the overflow queue.
int PendingQueue::QueueWithOverflow_ItemCount_BSPointerHandle_2048() const
{
    return overflow.count + GetRingCount();
}
}   // namespace ns_QueueWithOverflow_ItemCount_BSPointerHandle_2048

// @f4 0x140d30230  bssystem/IDeferredDeleter.h:338
namespace ns_QueueWithOverflow_ItemCount_BSAnimationGraphManager {
// A 128-entry ring buffer.  src: reasoned name
struct Owner {
    char unknown000[0x600];
    uint32_t tail;
    char unknown_mid[0xfc];
    uint32_t head;
    char unknown_end[0x734];
    int base;

    int QueueWithOverflow_ItemCount_BSAnimationGraphManager() const;
};

// The base plus the number of entries queued between head and tail.
int Owner::QueueWithOverflow_ItemCount_BSAnimationGraphManager() const
{
    int h = head;
    int t = tail;
    return base + ((h & 0x7f) >= (t & 0x7f) ? (h & 0x7f) - (t & 0x7f)
                                            : (h & 0x7f) - (t & 0x7f) + 0x80);
}
}   // namespace ns_QueueWithOverflow_ItemCount_BSAnimationGraphManager

// @f4 0x140d30260  bssystem/IDeferredDeleter.h:338
namespace ns_QueueWithOverflow_ItemCount_BipedAnim {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name
//
// The masks are written inline in the comparison so cl keeps the game's
// order: load edx (+0x700), load eax (+0x600), mask eax, mask edx.  Declaring
// `int a = ...; int b = ...;` instead masks in load order (edx before eax).
int QueueWithOverflow_ItemCount_BipedAnim(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace ns_QueueWithOverflow_ItemCount_BipedAnim

// @f4 0x140d30290  bssystem/IDeferredDeleter.h:338
namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_ItemCount {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name
//
// The masks are written inline in the comparison so cl keeps the game's
// order: load edx (+0x700), load eax (+0x600), mask eax, mask edx.  Declaring
// `int a = ...; int b = ...;` instead masks in load order (edx before eax).
int QueueWithOverflow_NiPointer_BSCloneReserver_64_ItemCount(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSCloneReserver_64_ItemCount

// @f4 0x140d302c0  bssystem/IDeferredDeleter.h:338
namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_ItemCount {
// QueueWithOverflow<NiPointer<BSTempEffect>,16> layout from the 1.10.155 PDB.
// src: PDB 1.10.155
struct TempEffectQueue
{
	char pad0[0x180];
	volatile int uiQueueStart;
	char pad1[0xfc];
	volatile int uiQueueEnd;
	char pad2[0x434];
	int overflowSize;
};

// src: PDB 1.10.155  QueueWithOverflow<NiPointer<BSTempEffect>,16>::ItemCount
int QueueWithOverflow_NiPointer_BSTempEffect_16_ItemCount(TempEffectQueue* pQueue)
{
	int endRaw = pQueue->uiQueueEnd;
	int start = pQueue->uiQueueStart & 0x1f;
	int end = endRaw & 0x1f;
	int count;
	if (end >= start)
	{
		count = end - start;
	}
	else
	{
		count = end - start + 32;
	}
	int overflowSize = pQueue->overflowSize;
	return count + overflowSize;
}
}   // namespace ns_QueueWithOverflow_NiPointer_BSTempEffect_16_ItemCount

// @f4 0x140d302f0  bssystem/IDeferredDeleter.h:338
// src: reasoned name — 12-bit ring window start
int QueueWithOverflow_NiPointer_BSTempEffect_2048_ItemCount(void* self)
{
    struct Counters
    {
        int tail;
        int head;
    };
    Counters c = { *(int*)((char*)self + 0xc100), *(int*)((char*)self + 0xc000) };
    c.head &= 0xfff;
    c.tail &= 0xfff;
    int count = (c.tail >= c.head) ? c.tail - c.head : c.tail - c.head + 0x1000;
    return *(int*)((char*)self + 0x14438) + count;
}

// @f4 0x140d30330  bssystem/IDeferredDeleter.h:338
namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_ItemCount {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name
//
// The masks are written inline in the comparison so cl keeps the game's
// order: load edx (+0x700), load eax (+0x600), mask eax, mask edx.  Declaring
// `int a = ...; int b = ...;` instead masks in load order (edx before eax).
int QueueWithOverflow_NiPointer_NiAVObject_64_ItemCount(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace ns_QueueWithOverflow_NiPointer_NiAVObject_64_ItemCount

// @f4 0x140d30360  bssystem/IDeferredDeleter.h:338
namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_ItemCount {
// The object holding the two angles and the base value.  src: reasoned name
struct Self {
    uint8_t m_pad000[0x600];
    int32_t m_iField600;    // +0x600
    uint8_t m_pad604[0xfc];
    int32_t m_iField700;    // +0x700
    uint8_t m_pad704[0x734];
    int32_t m_iFieldE38;    // +0xe38
};

// Returns the base value advanced by the wrapped difference of the two
// masked angles.  src: reasoned name (sibling of 0x140d30330, same code)
int QueueWithOverflow_NiPointer_QueuedFile_64_ItemCount(Self* self)
{
    int32_t iB = self->m_iField700;
    int32_t iA = self->m_iField600;

    int32_t iDelta;
    if ((iB & 0x7f) >= (iA & 0x7f))
        iDelta = (iB & 0x7f) - (iA & 0x7f);
    else
        iDelta = (iB & 0x7f) - (iA & 0x7f) + 0x80;

    return self->m_iFieldE38 + iDelta;
}
}   // namespace ns_QueueWithOverflow_NiPointer_QueuedFile_64_ItemCount

// @f4 0x140d30390  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_Actor3DQueuePolicy {
class SharedObjectForShutdown {
public:
    virtual void Destroy(bool releaseStorage);
};
extern SharedObjectForShutdown* BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy;

// src: REASONED; Runs the virtual destructor and clears the static pointer.
void BSTSingletonSDM_KillSDM_Actor3DQueuePolicy() {
    if (BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy->Destroy(false);
        BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_Actor3DQueuePolicy

// @f4 0x140d303c0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_AnimationQueuePolicy {
// CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy->~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_AnimationQueuePolicy

// @f4 0x140d303f0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BaseObjectQueuePolicy {
// CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy->~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BaseObjectQueuePolicy

// @f4 0x140d30420  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_BipedAnimQueuePolicy {
// CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy->~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_BipedAnimQueuePolicy

// @f4 0x140d30450  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_CloneReserverQueuePolicy {
// CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy->~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_CloneReserverQueuePolicy

// @f4 0x140d30480  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_MovieResourceQueuePolicy {
// CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy->~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_MovieResourceQueuePolicy

// @f4 0x140d304b0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_MuzzleFlashQueuePolicy {
// CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy->~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_MuzzleFlashQueuePolicy

// @f4 0x140d304e0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_QueuedFileQueuePolicy {
// CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy->~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_QueuedFileQueuePolicy

// @f4 0x140d30510  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_ReferenceQueuePolicy {
// CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy->~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_ReferenceQueuePolicy

// @f4 0x140d30540  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_TempEffectQueuePolicy {
// CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer>
struct CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy->~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_TempEffectQueuePolicy

// @f4 0x140d30570  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_DDQueueCollection_BSTSingletonSDMOpStaticBuffer_KillSDM {
// `anonymous_namespace'::DDQueueCollection: the singleton object (destroyed through its virtual destructor).
class DDQueueCollection {
public:
    virtual ~DDQueueCollection();
};

extern DDQueueCollection* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::DDQueueCollection,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_DDQueueCollectionSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_DDQueueCollectionSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_DDQueueCollection) {
        BSTSingletonSDMBase_pinstanceS_DDQueueCollection->~DDQueueCollection();
        BSTSingletonSDMBase_pinstanceS_DDQueueCollection = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_DDQueueCollection_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x140d305a0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_Actor3DQueuePolicy {
// CleanupQueue<`anonymous_namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::Actor3DQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy_global) {
        BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy_global->~CleanupQueueAnonymous_namespace_Actor3DQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_Actor3DQueuePolicy_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_Actor3DQueuePolicy

// @f4 0x140d305d0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_AnimationQueuePolicy {
// CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::AnimationQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy->~CleanupQueueAnonymous_namespace_AnimationQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_AnimationQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_AnimationQueuePolicy

// @f4 0x140d30600  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BaseObjectQueuePolicy {
// CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::BaseObjectQueuePolicy,A0x7edbdb15::FormPointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy->~CleanupQueueAnonymous_namespace_BaseObjectQueuePolicyA0x7edbdb15_FormPointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_BaseObjectQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BaseObjectQueuePolicy

// @f4 0x140d30630  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_BipedAnimQueuePolicy {
// CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::BipedAnimQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy->~CleanupQueueAnonymous_namespace_BipedAnimQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_BipedAnimQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_BipedAnimQueuePolicy

// @f4 0x140d30660  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_CloneReserverQueuePolicy {
// CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::CloneReserverQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy->~CleanupQueueAnonymous_namespace_CloneReserverQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_CloneReserverQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_CloneReserverQueuePolicy

// @f4 0x140d30690  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_MovieResourceQueuePolicy {
// CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::MovieResourceQueuePolicy,A0x7edbdb15::MovieResourceCleanupPolicy,DoNothingProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy->~CleanupQueueAnonymous_namespace_MovieResourceQueuePolicyA0x7edbdb15_MovieResourceCleanupPolicyDoNothingProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_MovieResourceQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_MovieResourceQueuePolicy

// @f4 0x140d306c0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_MuzzleFlashQueuePolicy {
// CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::MuzzleFlashQueuePolicy,A0x7edbdb15::PointerCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy->~CleanupQueueAnonymous_namespace_MuzzleFlashQueuePolicyA0x7edbdb15_PointerCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_MuzzleFlashQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_MuzzleFlashQueuePolicy

// @f4 0x140d306f0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_QueuedFileQueuePolicy {
// CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::QueuedFileQueuePolicy,DoNothingCleanupPolicy,DoNothingProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy->~CleanupQueueAnonymous_namespace_QueuedFileQueuePolicyDoNothingCleanupPolicyDoNothingProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_QueuedFileQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_QueuedFileQueuePolicy

// @f4 0x140d30720  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_ReferenceQueuePolicy {
// CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::ReferenceQueuePolicy,A0x7edbdb15::ReferenceHandleCleanupPolicy,A0x7edbdb15::ReferenceHandleProcessPolicy,A0x7edbdb15::QueuePostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy->~CleanupQueueAnonymous_namespace_ReferenceQueuePolicyA0x7edbdb15_ReferenceHandleCleanupPolicyA0x7edbdb15_ReferenceHandleProcessPolicyA0x7edbdb15_QueuePostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_ReferenceQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_ReferenceQueuePolicy

// @f4 0x140d30750  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_TempEffectQueuePolicy {
// CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>: the singleton object (destroyed through its virtual destructor).
class CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy {
public:
    virtual ~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
};

extern CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy* BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>,BSTSingletonSDMOpStaticBuffer<CleanupQueue<`anonymous_namespace'::TempEffectQueuePolicy,DoNothingCleanupPolicy,A0x7edbdb15::TempEffectProcessPolicy,DoNothingPostCleanupPolicy>>>>
struct CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicySDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy) {
        BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy->~CleanupQueueAnonymous_namespace_TempEffectQueuePolicyDoNothingCleanupPolicyA0x7edbdb15_TempEffectProcessPolicyDoNothingPostCleanupPolicy();
        BSTSingletonSDMBase_pinstanceS_TempEffectQueuePolicy = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_TempEffectQueuePolicy

// @f4 0x140d30780  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_DDQueueCollection {
// `anonymous_namespace'::DDQueueCollection: the singleton object (destroyed through its virtual destructor).
class DDQueueCollection {
public:
    virtual ~DDQueueCollection();
};

extern DDQueueCollection* BSTSingletonSDMBase_pinstanceS_DDQueueCollection;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::DDQueueCollection,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::DDQueueCollection>>>
struct Anonymous_namespace_DDQueueCollectionSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_DDQueueCollectionSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_DDQueueCollection) {
        BSTSingletonSDMBase_pinstanceS_DDQueueCollection->~DDQueueCollection();
        BSTSingletonSDMBase_pinstanceS_DDQueueCollection = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_DDQueueCollection
