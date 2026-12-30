#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "BSIntrusiveRefCounted.h"
#include "NiPointer.h"
#include "Actor.h"
#include <float.h>
#include <string.h>
#include "hknpCollisionTypes.h"
#include "shared/HandleManager.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/TESWaterForm.h"
#include "types/TESWaterSystem.h"
#include "NiAVObject.h"
#include "types/LOADED_REF_DATA.h"

// A Havok body handle uses 0x7FFFFFFF as its invalid ID.

class hknpBSWorld;

// The cached data of a loaded reference.

typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

ActorHandle* Actor_GetActorHandle_(Actor*, ActorHandle*);

// The queue of tasks for the main thread.
class TaskQueueInterface
{
public:
    // TaskQueueInterface::QueueUpdateActorInWater
    void TaskQueueInterface_QueueUpdateActorInWater_(const ActorHandle& ahActor, bool abInWater);
};

// BSCRC32::GenerateCRC
namespace BSCRC32 { void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed); }

namespace BGSWaterCollisionManager {

// The reference's body ids: a small array with one local slot.
struct BodyIdArray
{
    unsigned int uiAllocSize;        // 0x0
    void* pData;                     // 0x8
    unsigned int uiSize;             // 0x10
};

// A reference in the water update list.
class RefInWater
{
public:
    unsigned int Remove(hknpBodyId body);
    BodyIdArray BodyIdA;                                                   // 0x0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hRef;   // 0x18
    hknpBodyId CameraBodyId;                                               // 0x1c
};

// One entry of the chained scatter table behind a BSTSet.
struct BodySetEntry
{
    hknpBodyId Item;                 // 0x0
    BodySetEntry* pNext;             // 0x8
};

class BGSWaterUpdateI : public BSIntrusiveRefCounted
{
public:
    virtual ~BGSWaterUpdateI();
    virtual float GetWaterHeight();
    virtual void RefreshCameraInWater();
    virtual bool IsEnabled();
    virtual void Update(float afDelta);
    virtual void ResetAllWaterRefData();
    virtual bool GetIsSwimmable();

    unsigned int uiFlags;
    BSTArray<RefInWater*, BSTArrayHeapAllocator> ObjectA;
    BGSWaterUpdateI* pNext;
    TESWaterForm* pWaterType;
    void* pCurrents;
    void* spColObj;
    unsigned char RemovePostUpdate[48];

protected:
    bool Remove(hknpBodyId aBodyId, hknpBSWorld* apPhysicsWorld);
};

// A set of body ids: a chained scatter table.
struct BodyIdSet
{
    unsigned int uiPad0;             // 0x0
    unsigned int uiPad4;             // 0x4
    unsigned int uiPad8;             // 0x8
    unsigned int uiSize;             // 0xc
    unsigned int uiFree;             // 0x10
    unsigned int uiLastFree;         // 0x14
    BodySetEntry* pTerminator;       // 0x18
    void* pAllocatorPad;             // 0x20
    BodySetEntry* pTable;            // 0x28
};

static_assert(sizeof(BGSWaterUpdateI) == 0x78, "water update");
static_assert(offsetof(BGSWaterUpdateI, ObjectA) == 0x10, "object array");
static_assert(offsetof(RefInWater, CameraBodyId) == 0x1c, "camera body");
static_assert(sizeof(BodySetEntry) == 16, "set entry");
static_assert(offsetof(BodyIdSet, pTerminator) == 0x18, "set terminator");
static_assert(offsetof(BodyIdSet, pTable) == 0x28, "set table");

// The set of bodies that are underwater.
extern BodyIdSet BGSWaterCollisionManager_UnderwaterBodySet;

} // namespace BGSWaterCollisionManager

using namespace BGSWaterCollisionManager;

extern TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;      // TESWaterSystem::pinstanceS
extern TESObjectREFR* pPlayer_2;        // the player
extern TaskQueueInterface* TaskQueueInterface_pInstance;   // the task queue

namespace BGSWaterCollisionManager {
    namespace {
        void SetWaterGravityFactor(hknpBSWorld* world, hknpBodyId body, float factor);
    }
    bool FindByBodyId(const RefInWater* reference, hknpBodyId body);
}
// BGSWaterCollisionManager::RefInWater::`scalar deleting destructor'
void* RefInWater_ScalarDeletingDestructor_BGSWaterCollisionManager_RefInWater_scalar_deleting_dtor(RefInWater* apRef, unsigned int auiFlags);
// BSTArray<RefInWater*,BSTArrayHeapAllocator>::RemoveFast
void BSTArray_RemoveFast_BGSWaterCollisionManager_(BSTArray<RefInWater*, BSTArrayHeapAllocator>* apArray, unsigned int auiIndex, unsigned int auiCount);
// TESObjectREFR::SetUnderwater
void TESObjectREFR_SetUnderwater_(TESObjectREFR* apRef, bool abUnderwater);

// The table of objects that handles point at.
template <class Handle>
class BSPointerHandleManager
{
public:
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// Turns handles into objects.
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Points the smart pointer at the handle's object, or at nothing when the handle is null or stale.
// src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut)
{
    const unsigned int iBits = aHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (static_cast<BSHandleRefObject*>(static_cast<T*>(spSmartPointerOut))->GetRefCount() >> 11) != iIndex)
        {
            spSmartPointerOut = nullptr;
        }
    }
    else
    {
        spSmartPointerOut = nullptr;
    }
    return static_cast<T*>(spSmartPointerOut) != nullptr;
}

// src: PC_PDB_2019 0x1407d8230
bool BGSWaterCollisionManager::BGSWaterUpdateI::Remove(hknpBodyId aBodyId, hknpBSWorld* apPhysicsWorld)
{
    bool bRemoved = false;

    // Q14: Keep a reference to the original key across hashing and a copy for the array search.
    const hknpBodyId& key = aBodyId;
    if (aBodyId.m_value != hknpBodyId::InvalidValue)
    {
        auto* pObjects = &ObjectA;
        SetWaterGravityFactor(apPhysicsWorld, aBodyId, 1.0f);

        hknpBodyId bodyId = aBodyId;
        const BSTArray<RefInWater*, BSTArrayHeapAllocator>& array = ObjectA;
        const unsigned int uiSize = array.size;
        unsigned int iFound = -1;
        unsigned int i = 0;

        // Q14: Keep the empty-array assignment and the indexed search in separate branches.
        if (uiSize)
        {
            do
            {
                if (iFound != -1)
                    break;
                if (FindByBodyId(static_cast<RefInWater**>(array.data)[i], bodyId))
                    iFound = i;
                ++i;
            } while (i < uiSize);
        }
        else
        {
            bodyId = aBodyId;
        }

        if (iFound != -1)
        {
            RefInWater* pRef = static_cast<RefInWater**>(array.data)[iFound];
            const bool bCamera = pRef->CameraBodyId.m_value == bodyId.m_value;
            const unsigned int uiLeft = pRef->Remove(bodyId);
            bool bPlayer;
            if (GetIsSwimmable() && bCamera)
            {
                bPlayer = true;
                BSTSingletonSDMBase_pinstanceS_TESWaterSystem->SetUnderwaterVariables(false, FLT_MAX);
                TESObjectREFR* pPlayer = pPlayer_2;
                if (pPlayer->pLoadedData)
                {
                    pPlayer->pLoadedData->fRelevantWaterHeight = -FLT_MAX;
                    pPlayer->pLoadedData->pCurrentWaterType = nullptr;
                }
            }
            else
            {
                bPlayer = false;
            }

            if (uiLeft == 0)
            {
                NiPointer<TESObjectREFR> spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pRef->hRef, spref);
                if (!bPlayer && spref)
                {
                    if (spref->pLoadedData)
                    {
                        spref->pLoadedData->fRelevantWaterHeight = -FLT_MAX;
                        spref->pLoadedData->pCurrentWaterType = nullptr;
                    }
                    TESObjectREFR* pRefr = spref;
                    Actor* pActor = pRefr->cFormType == 65 ? static_cast<Actor*>(pRefr) : nullptr;
                    if (pActor)
                    {
                        TaskQueueInterface* pTaskQueue = TaskQueueInterface_pInstance;
                        ActorHandle handle;
                        pTaskQueue->TaskQueueInterface_QueueUpdateActorInWater_(
                            *Actor_GetActorHandle_(static_cast<Actor*>(static_cast<TESObjectREFR*>(spref)), &handle), false);
                    }
                    TESObjectREFR_SetUnderwater_(spref, false);
                }
                BSTArray_RemoveFast_BGSWaterCollisionManager_(pObjects, iFound, 1);
                RefInWater_ScalarDeletingDestructor_BGSWaterCollisionManager_RefInWater_scalar_deleting_dtor(pRef, 1);
            }

            // Refresh the hash input after the callbacks and smart pointer release.
            bodyId = aBodyId;
            bRemoved = true;
        }

        BodyIdSet& ids = BGSWaterCollisionManager_UnderwaterBodySet;
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, bodyId.m_value, 0);

        // Removing the ID is independent of finding a reference in the water update array.
        // Q14: An empty table or bucket exits this block. All paths share the final result.
        do
        {
            BodySetEntry* table = ids.pTable;
            if (!table)
                break;
            BodySetEntry* entry = &table[hash & (ids.uiSize - 1)];
            if (!entry->pNext)
                break;

            BodySetEntry* previous = nullptr;
            do
            {
                if (entry->Item.m_value == key.m_value)
                {
                    BodySetEntry* next = entry->pNext;
                    if (next == ids.pTerminator)
                    {
                        if (previous)
                            previous->pNext = ids.pTerminator;
                        entry->pNext = nullptr;
                    }
                    else
                    {
                        entry->pNext = nullptr;
                        memcpy_s(entry, sizeof(BodySetEntry), next, sizeof(BodySetEntry));
                        // Q14: Clear the vacated link bytewise. A null link marks an unused slot.
                        static_assert(sizeof(next->pNext) == 8, "x64 link");
                        auto* bytes = reinterpret_cast<unsigned char*>(&next->pNext);
                        bytes[0] = bytes[1] = bytes[2] = bytes[3] = 0;
                        bytes[4] = bytes[5] = bytes[6] = bytes[7] = 0;
                    }
                    ++ids.uiFree;
                    break;
                }
                previous = entry;
                entry = entry->pNext;
            } while (entry != ids.pTerminator);
        } while (false);
    }
    return bRemoved;
}
