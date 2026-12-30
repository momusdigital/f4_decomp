// src: PC_PDB_2019 0x140f135f0
// <lambda_461d7bad8322c7c51e9bcb07ab552659>::operator() - Game/ai/ProcessLists.cpp
// For one actor whose package locations wait on a path: pop the pathing message,
// place the actor at the closest point found, then clear its initializing flag.

#include "f4_common.h"
#include "Actor.h"
#include "AIProcess.h"
#include "BSHandleRefObject.h"
#include "BSPathingLocation.h"
#include "BSPointerHandle.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include <stdlib.h>
#include "shared/HandleManager.h"
#include "types/BSPathingCell.h"
#include "types/BSActorPathingMessage.h"
#include "types/BSActorPathingMessageQueue.h"
#include "types/PathingCell.h"
#include "types/BSPathManager.h"

class TESWorldSpace;

struct BSHandleEntry
{
    BSHandleRefObject* pObject;
    uint32_t uiFlags;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class U>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut);
};

template <class T, class U>
bool BSPointerHandleManagerInterface<T, U>::GetSmartPointer(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
    NiPointer<T>& spSmartPointerOut)
{
    uint32_t uiHandle = aHandle.iBits;
    if (uiHandle != 0)
    {
        uint32_t uiIndex = uiHandle & 0x1FFFFF;
        uint32_t uiAge = uiHandle & 0x3E00000;
        BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        BSHandleRefObject* pObj = rEntry.pObject;
        spSmartPointerOut = pObj ? static_cast<T*>(pObj) : 0;
        uint32_t uiEntryFlags = rEntry.uiFlags;
        if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
        {
            T* p = spSmartPointerOut;
            if (p && (static_cast<uint32_t>(p->m_uiRefCount) >> 11) == uiIndex)
            {
                return spSmartPointerOut != 0;
            }
        }
        spSmartPointerOut = 0;
        return spSmartPointerOut != 0;
    }
    spSmartPointerOut = 0;
    return spSmartPointerOut != 0;
}


// src: PC_PDB_2019 BSPathingGoal
class BSPathingGoal
{
public:
    float GetZAngle(const NiPoint3& arLocation, float afMaxAngle) const;
    float GetZAngle(float afMaxAngle) const { return GetZAngle(Location.Location, afMaxAngle); }

    NiPoint3 TargetPoint;   // 0x0
    float fTargetAngleTolerance;   // 0xc
    BSPathingLocation Location;   // 0x10
    float fZDelta;   // 0x40
    float fGoalRadius;   // 0x44
    float fNormalizedSpeedAtGoal;   // 0x48
};

// src: PC_PDB_2019 BSPathingRequest (only the goal is used here)
class BSPathingRequest
{
public:
    unsigned char StartData[0x48];   // 0x0: vtable, reference count and the BSPathingStart
    BSPathingGoal Goal;   // 0x48
};


const BSTSmartPointer<BSPathingCell, ::BSTSmartPointerIntrusiveRefCount>& BSPathingLocation_GetCell(const BSPathingLocation* apLocation);
void Actor_FinalizeInitPackageLocationsFromPathing(Actor* apActor, const NiPoint3& arLocation, float afAngle, TESObjectCELL* apCell, TESWorldSpace* apWorldSpace);

extern BSPathManager BSPathManager_QInstance_instance;
extern unsigned int BSPathManager_QInstance_local_static_guard;
extern const float real_7f7fffff;
void BSPathManager_ctor(BSPathManager* apManager);
void atexit_BSPathManager_QInstance_instance();


template <class T>
struct ProcessListsSmartPointer
{
    T* pPtr;
};

struct PackageLocationsAwaitingPaths
{
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hActor;
    ProcessListsSmartPointer<BSPathingRequest> spRequest;
    ProcessListsSmartPointer<BSActorPathingMessageQueue> spMessageQueue;
};

struct ActorVTable
{
    void* precedingSlots[199];
    float (*GetHeading)(Actor* apActor);
};

static inline AIProcess* GetProcess(Actor* apActor)
{
    return apActor->pCurrentProcess;
}

struct lambda_461d7bad8322c7c51e9bcb07ab552659
{
    BSActorPathingMessage* pMessage;

    int operator()(const PackageLocationsAwaitingPaths& i, bool& abRemove) const;
};

// src: PC_PDB_2019 0x140f135f0
int lambda_461d7bad8322c7c51e9bcb07ab552659::operator()(const PackageLocationsAwaitingPaths& i, bool& abRemove) const
{
    AIProcess* pProcess = 0;
    NiPointer<Actor> spActor;
    BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(i.hActor, spActor);
    Actor* pActor = spActor;
    if (pActor)
    {
        if (i.spMessageQueue.pPtr->TryPop(*pMessage))
        {
            BSPathingRequest* pRequest = i.spRequest.pPtr;
            const BSPathingLocation& rLoc = pRequest->Goal.Location;
            if (static_cast<unsigned char>(rLoc.uiFlags & 2) <= 0)
            {
                float fAngle;
                if ((pRequest->Goal.Location.uiClientData & 0xc) == 4)
                    fAngle = pRequest->Goal.GetZAngle(real_7f7fffff);
                else
                    fAngle = (*reinterpret_cast<ActorVTable**>(pActor))->GetHeading(pActor);

                BSPathingCell* pPathingCell = BSPathingLocation_GetCell(&rLoc).pPtr;
                TESObjectCELL* pCell = 0;
                TESWorldSpace* pWorldSpace = 0;
                if (pPathingCell)
                {
                    pCell = reinterpret_cast<PathingCell*>(pPathingCell)->GetCell();
                    pWorldSpace = reinterpret_cast<PathingCell*>(pPathingCell)->GetWorldSpace();
                }
                Actor_FinalizeInitPackageLocationsFromPathing(pActor, rLoc.Location, fAngle, pCell, pWorldSpace);
            }
            abRemove = true;
        }
        else
        {
            if (!(BSPathManager_QInstance_local_static_guard & 1))
            {
                BSPathManager_QInstance_local_static_guard |= 1;
                BSPathManager_ctor(&BSPathManager_QInstance_instance);
                atexit(atexit_BSPathManager_QInstance_instance);
            }
            abRemove = BSPathManager_QInstance_instance.QPaused();
        }
    }
    else
    {
        abRemove = true;
    }

    if (abRemove)
    {
        NiPointer<Actor> spRemoveActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(i.hActor, spRemoveActor);
        pProcess = spRemoveActor ? GetProcess(spRemoveActor) : 0;
        if (pProcess)
            pProcess->InitializingPosition = false;
    }
    return 1;
}
