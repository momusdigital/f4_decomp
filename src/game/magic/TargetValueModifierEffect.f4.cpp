// Functions of game/magic/TargetValueModifierEffect in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "Actor.h"
#include "BSPointerHandle.h"
#include "BSTArray_inst.h"
#include "BSTEventSink.h"
#include "shared/HandleManager.h"
#include "BSTSingletonSDM.h"
#include "shared/BSSemaphore.h"
#include "types/PositionPlayerEvent.h"

// @f4 0x140c889f0  game/ai/ProcessLists.h:413
void Actor_RemoveFleeTarget(Actor* apActor, TESObjectREFR* apTarget);

template <class T>
class NiPointer
{
public:
    T* m_pObject;

    NiPointer(T* apObject = 0) : m_pObject(apObject) { if (m_pObject) m_pObject->IncRefCount(); }
    ~NiPointer()
    {
        if (m_pObject)
        {
            m_pObject->DecRefCount();
        }
    }

    NiPointer& operator=(T* apObject)
    {
        if (m_pObject != apObject)
        {
            if (apObject)
            {
                apObject->IncRefCount();
            }
            T* pOld = m_pObject;
            m_pObject = apObject;
            if (pOld)
            {
                pOld->DecRefCount();
            }
        }
        return *this;
    }

    operator T*() const { return m_pObject; }
    T* get() const { return m_pObject; }
};

struct HandleEntry
{
    uint32_t uiFlags;
    uint32_t uiPad;
    BSHandleRefObject* pObject;
};

extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
    {
        uint32_t uiHandle = arHandle.iBits;
        if (uiHandle != 0)
        {
            uint32_t uiIndex = uiHandle & 0x1FFFFF;
            uint32_t uiAge = uiHandle & 0x3E00000;
            HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            BSHandleRefObject* pObj = rEntry.pObject;
            arSmartPointer = pObj ? static_cast<T*>(pObj) : 0;
            uint32_t uiEntryFlags = rEntry.uiFlags;
            if ((uiEntryFlags & 0x04000000) && (uiEntryFlags & 0x3E00000) == uiAge)
            {
                if ((static_cast<uint32_t>(arSmartPointer.m_pObject->m_uiRefCount) >> 11) == uiIndex)
                {
                    return arSmartPointer != 0;
                }
            }
            arSmartPointer = 0;
            return arSmartPointer != 0;
        }
        arSmartPointer = 0;
        return arSmartPointer != 0;
    }
};





typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;

namespace
{
    struct FinishFrenzyFunctor
    {
        NiPointer<Actor> spTargetActor;

        void operator()(Actor* apActor) const
        {
            if (apActor != spTargetActor.m_pObject)
            {
                Actor_RemoveFleeTarget(apActor, spTargetActor.m_pObject);
            }
        }
    };
}

// src: PC_PDB_2019 0x140c889f0
class ProcessLists : public BSTEventSink<PositionPlayerEvent>, public BSTSingletonSDM<ProcessLists, BSTSingletonSDMOpStaticBuffer>
{
public:
    template <class Visitor>
    void ForHighProcessArray(Visitor& aVisitor) const;

private:
    BSSemaphore MovementSyncSema;
    float fCrimeUpdateTimer;
    float fRemoveExcessDeadTimer;
    int iNumberHighActors;
    int iNumberFullyEnabledHighActors;
    int iCrimeNumber;
    ActorHandle hStatdetect;
    bool bRunDetection;
    bool bShowDetectionStats;
    bool bProcessHigh;
    bool bProcessLow;
    bool bProcessMHigh;
    bool bProcessMLow;
    bool bProcessSche;
    bool bShowSubtitle;
    bool bUpdatingLowList;
    float fSecondsPassedNoProcess;
    BSTArray<ActorHandle, BSTArrayHeapAllocator> HighActorHandleArray;
};

// src: PC_PDB_2019 0x140c889f0
template <>
void ProcessLists::ForHighProcessArray<FinishFrenzyFunctor>(FinishFrenzyFunctor& aVisitor) const
{
    for (uint32_t uiIndex = 0; uiIndex < HighActorHandleArray.size; ++uiIndex)
    {
        const ActorHandle& rHandle = static_cast<const ActorHandle*>(HighActorHandleArray.data)[uiIndex];
        NiPointer<Actor> spActor;
        BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(rHandle, spActor);
        if (spActor.m_pObject)
        {
            aVisitor(spActor.m_pObject);
        }
    }
}
