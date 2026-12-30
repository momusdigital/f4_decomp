#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "Setting.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <DirectXMath.h>
#include "NiPointer.h"
#include "NiPoint3A.h"
#include "OBJ_REFR.h"
#include "shared/BSPathingRequest.h"
#include "types/SandboxFurnitureInfo.h"
// src: PC_PDB_2019 0x1406f72b0 (function name, parameter names and locals)
// src: PDB 1.10.155 (class, struct, member and layout names of the stand-in types; untouched ranges are gaps named by their offset)
namespace BGSSandbox
{
    // src: PDB 1.10.155 (enumerators and values)
    enum PROCEDURE : int
    {
        PROCEDURE_NONE = -1,
        PROCEDURE_SIT = 0,
        PROCEDURE_SLEEP = 1,
        PROCEDURE_EAT = 2,
        PROCEDURE_EAT_SITTING = 3,
        PROCEDURE_WANDER = 4,
        PROCEDURE_USE_IDLE_MARKER = 5,
        PROCEDURE_OTHER_FURNITURE = 6,
        NUM_PROCEDURES = 7
    };
    // src: PDB 1.10.155 (enumerators and values)
    enum STATE : int
    {
        STATE_MOVING_TO_SANDBOX_AREA = 0,
        STATE_GETTING_UP = 1,
        STATE_MOVING = 2,
        STATE_DOINGSTUFF = 3,
        STATE_TESTING_FURNITURE_PATHS = 4,
        NUM_STATES = 5
    };
    // src: PDB 1.10.155 (enumerators and values)
    enum ACTIVITY : int
    {
        ACTIVITY_NONE = -1,
        ACTIVITY_SLEEP = 0,
        ACTIVITY_BREAKFAST = 1,
        ACTIVITY_LUNCH = 2,
        ACTIVITY_DINNER = 3,
        NUM_ACTIVITIES = 4
    };
}
// Q14: the squared length of a NiPoint3A through DirectXMath (the kit header has no such member). The point is read
// with an explicit aligned load: through the __m128 conversion the bytes are the same, but the extra copy changes
// the register allocator's priorities, and eActivity at the top of the function takes r8 instead of the original's rcx.
inline float SqrLength(const NiPoint3A& kPoint)
{
    return DirectX::XMVectorGetX(DirectX::XMVector3LengthSq(_mm_load_ps(&kPoint.x)));
}
// src: PDB 1.10.155 (base, the size, 0x68)
class TESBoundObject : public TESForm
{
public:
    uint8_t unknown020[0x48];
};
class TESObjectCELL;
class TESObjectREFR;
class TESWorldSpace;
class Actor;
// src: PDB 1.10.155 (base, GetWorldSpace, the flags and world space at their offsets, the size, 0xf0)
class TESObjectCELL : public TESForm
{
public:
    bool IsInterior() const { return (cCellFlags & 1) != 0; }
    TESWorldSpace* GetWorldSpace() const { return IsInterior() ? 0 : pWorldSpace; }
    uint8_t unknown020[0x20];
    unsigned char cCellFlags;
    uint8_t unknown041[0x87];
    TESWorldSpace* pWorldSpace;
    uint8_t unknown0d0[0x20];
};
// src: PDB 1.10.155 (BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry with IsValid, QAge and IsInUse, and the handle table)
template <class Handle>
class BSPointerHandleManager
{
public:
    class Entry
    {
    public:
        bool IsValid(unsigned int aiAge) const { return IsInUse() && QAge() == aiAge; }
        unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
        unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
// src: PDB 1.10.155 (base)
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >
{
};
// src: PDB 1.10.155 (the two GetSmartPointer overloads with their parameter names; the typedef spellings are ours)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    typedef Manager ManagerType;
    // @f4-second-body 0x140023870
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const typename Manager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
                spSmartPointerOut = 0;
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
    // @f4-second-body 0x140023740
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle,
                                NiPointer<T>& spSmartPointerOut)
    {
        if (aHandle.iBits)
        {
            const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
            const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
            const typename Manager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
            spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
            if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
            {
                aHandle.iBits = 0;
                spSmartPointerOut = 0;
            }
        }
        else
        {
            spSmartPointerOut = 0;
        }
        return spSmartPointerOut != 0;
    }
};
// src: PDB 1.10.155 (base, the constructor from a handle)
template <class TManagerInterface>
class BSPointerHandleSmartPointer : public NiPointer<typename TManagerInterface::ObjectType>
{
public:
    typedef typename TManagerInterface::ObjectType ObjectType;
    typedef typename TManagerInterface::ManagerType ManagerType;
    BSPointerHandleSmartPointer() {}
    // src: PC_PDB_2019 0x14001ea60 (the constructor from a handle and its parameter name)
    // proven body, kept copy 0x14001ea60
    BSPointerHandleSmartPointer(const BSPointerHandle<ObjectType, BSUntypedPointerHandle<21, 5> >& ahHandle)
    {
        TManagerInterface::GetSmartPointer(ahHandle, *this);
    }
    BSPointerHandleSmartPointer& operator=(ObjectType* apObject)
    {
        NiPointer<ObjectType>::operator=(apObject);
        return *this;
    }
};
// Q14: stand-in for the inline handle look-up this function expands in place for each sandbox target
// (the same steps as GetSmartPointer; its real name is not known)
template <class T>
inline BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > LookupByHandle(
    const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle)
{
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<T, HandleManager> > spResult;
    if (arHandle.iBits != 0)
    {
        unsigned int uiIndex = arHandle.iBits & 0x1fffff;
        unsigned int uiAge = arHandle.iBits & 0x3e00000;
        HandleManager::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
        spResult = rEntry.spPointer ? static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer)) : 0;
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != uiAge ||
            (spResult->m_uiRefCount >> 11) != uiIndex)
            spResult = (T*)0;
    }
    return spResult;
}
class TESFurniture;
// src: PDB 1.10.155 (bases, members and the methods this function calls, with their parameter names)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    // src: PC_PDB_2019 0x14040f290
    TESWorldSpace* GetWorldspace();
    bool IsFurniture() const;
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetMarkerUser(unsigned int aiMarkerIndex, bool abIgnoreReservations) const;
    float GetDistanceFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace) const;
    float GetDistanceSqFromReference(const TESObjectREFR* apRef, bool abDisabled, bool abSameSpace, bool abDiffZHeight) const;
    unsigned int GetFirstFreeMarkerIndex(const Actor* apActorC, bool abIgnoreReservations);
    uint8_t unknown030[0x88];
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
    uint8_t unknown0f0[0x20];
};
// src: PDB 1.10.155 (base, the size, 0x490)
class Actor : public TESObjectREFR
{
public:
    uint8_t unknown110[0x380];
};
// src: PDB 1.10.155 (base, ShouldPrioritizeForMultiActorUse with its parameter names, the size, 0x1a0)
class TESFurniture : public TESBoundObject
{
public:
    bool ShouldPrioritizeForMultiActorUse(Actor& arActor, TESObjectREFR& arRef);
    uint8_t unknown068[0x138];
};
// src: PDB 1.10.155 (base, operator[] and QSize with their parameters)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    unsigned int QSize() const { return size; }
    T& operator[](unsigned int auiIndex) { return this->QBuffer()[auiIndex]; }
    const T& operator[](unsigned int auiIndex) const { return static_cast<const T*>(this->QBuffer())[auiIndex]; }
};
// src: PDB 1.10.155 (virtual slots 1 to 10 in the PDB's order)
class IAIWorldLocation
{
public:
    virtual ~IAIWorldLocation();
    virtual IAIWorldLocation* Clone() const = 0;
    virtual void RecycleChildren() const = 0;
    virtual bool IsInSameSpaceAs(TESObjectREFR* apRef) const = 0;
    virtual float GetRefDistanceSqFrom(TESObjectREFR* apRef) const = 0;
    virtual bool IsRefAt(TESObjectREFR* apRef) const = 0;
    virtual float GetOrientation() const = 0;
    virtual const NiPoint3& GetLocationCoord() const = 0;
    virtual TESObjectCELL* GetParentCell() const = 0;
    virtual TESWorldSpace* GetWorldSpace() const = 0;
    virtual float GetOuterBoundRadius() const = 0;
};
// src: PDB 1.10.155 (members at their offsets, SetCachedScore with its parameter name, the size, 0x14)
class SandBoxTarget
{
public:
    void SetCachedScore(int aiCachedScore) const { iCachedScore = aiCachedScore; }
    // src: PC_PDB_2019 0x1406fd1f0
    // proven body, kept copy 0x1406fd1f0
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTarget() const { return hTarget; }
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BGSSandbox::PROCEDURE eProcedure;
    int iBaseScore;
    unsigned int iFurnitureIndex;
    mutable int iCachedScore;
};
// src: PDB 1.10.155 (members at their offsets, the static procedures table, IsActivityActive and SelectNextProcedure, the size, 0xf0)
extern int BGSProcedureSandboxExecState_ProceduresForActivities[];
class BGSProcedureSandboxExecState
{
protected:
    bool IsActivityActive() const;
    unsigned int SelectNextProcedure(Actor& arActor) const;
public:
    uint8_t unknown000[0x8];
    BGSSandbox::STATE eState;
    BSTArray<SandBoxTarget, BSTArrayHeapAllocator> PotentialTargets;
    BSTArray<SandboxFurnitureInfo, BSTArrayHeapAllocator> PotentialFurnitures;
    const IAIWorldLocation* pLocation;
    uint8_t unknown048[0x20];
    BGSSandbox::PROCEDURE eProcedure;
    uint8_t unknown06c[0x4c];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hCurrentTargetObject;
    unsigned char cCurrentTargetMarker;
    uint8_t unknown0bd[0x1b];
    BGSSandbox::ACTIVITY eActivity;
    unsigned char ucProcedureWeight[7];
    bool bStarted;
    bool bShouldPickNewProcedure;
    bool bChair;
    bool bBed;
    bool bWanderPreferred;
    bool bMightHaveNextLocation;
    bool bReservationWasStolen;
    bool bUseOwnedOnly;
    bool bSceneFiller;
    uint8_t unknown0ec[0x4];
};
namespace BSRandom
{
    // src: PC_PDB_2019 0x141b12de0
    int Int(int aMin, int aMax);
}
// src: PC_PDB_2019 (the setting objects and the player handle)
extern SettingT<GameSettingCollection> fSandBoxSearchRadius;
extern SettingT<GameSettingCollection> fSandBoxInterMarkerMinDist;
extern SettingT<GameSettingCollection> fSceneFillerMinDistFromPlayer;
extern SettingT<GameSettingCollection> fSceneFillerMaxDistFromPlayer;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer_2;   // the player's handle (hPlayer)
// src: PC_PDB_2019 0x1406f72b0
unsigned int BGSProcedureSandboxExecState::SelectNextProcedure(Actor& arActor) const
{
    unsigned int uiResult = 0xffffffff;
    int isandboxProceduresProbabilities[7];
    bool bFurnitureForActivity = false;
    if (IsActivityActive())
    {
        switch (eActivity)
        {
        case BGSSandbox::ACTIVITY_SLEEP:
            bFurnitureForActivity = bBed;
            break;
        case BGSSandbox::ACTIVITY_BREAKFAST:
        case BGSSandbox::ACTIVITY_LUNCH:
        case BGSSandbox::ACTIVITY_DINNER:
            bFurnitureForActivity = bChair;
            break;
        }
    }
    if (bFurnitureForActivity)
    {
        for (unsigned int uiIndex = 0; uiIndex < 7; ++uiIndex)
            isandboxProceduresProbabilities[uiIndex] = 1;
        int eProcedureForActivity = BGSProcedureSandboxExecState_ProceduresForActivities[eActivity];
        isandboxProceduresProbabilities[eProcedureForActivity] = 100000;
        if (eProcedureForActivity == BGSSandbox::PROCEDURE_EAT_SITTING)
            isandboxProceduresProbabilities[BGSSandbox::PROCEDURE_EAT] = 100;
    }
    else
    {
        isandboxProceduresProbabilities[0] = ucProcedureWeight[0];
        isandboxProceduresProbabilities[1] = 0;
        isandboxProceduresProbabilities[2] = ucProcedureWeight[2];
        isandboxProceduresProbabilities[3] = ucProcedureWeight[3];
        isandboxProceduresProbabilities[4] = ucProcedureWeight[4];
        isandboxProceduresProbabilities[5] = ucProcedureWeight[5];
        isandboxProceduresProbabilities[6] = ucProcedureWeight[6];
    }
    int iTotal = 0;
    int iCurrentTotal = 0;
    unsigned int uiSize = PotentialTargets.QSize();
    for (unsigned int uiIndex = 0; uiIndex < uiSize; ++uiIndex)
        PotentialTargets[uiIndex].SetCachedScore(PotentialTargets[uiIndex].iBaseScore);
    NiPoint3 kLocation = pLocation->GetLocationCoord();
    TESObjectCELL* pCell = pLocation->GetParentCell();
    float fRadius = pLocation->GetOuterBoundRadius();
    if (!(fRadius > 0.0f))
        fRadius = fSandBoxSearchRadius.Float();
    TESWorldSpace* pWorldSpace = pCell != 0 ? pCell->GetWorldSpace() : arActor.GetWorldspace();
    bool bUseIdleMarker = eProcedure == BGSSandbox::PROCEDURE_USE_IDLE_MARKER;
    float fMinMarkerDistSq = fSandBoxInterMarkerMinDist.Float() * fSandBoxInterMarkerMinDist.Float();
    float fRadiusSq = fRadius * fRadius;
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcurrentTarget(hCurrentTargetObject);
    for (unsigned int uiIndex = 0; uiIndex < uiSize; ++uiIndex)
    {
        const SandBoxTarget& rTarget = PotentialTargets[uiIndex];
        int iScore = 0;
        int iProduct = isandboxProceduresProbabilities[rTarget.eProcedure] * rTarget.iBaseScore;
        if (iProduct > 0)
            iScore = iProduct;
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget = LookupByHandle(rTarget.GetTarget());
        if (rTarget.eProcedure == BGSSandbox::PROCEDURE_EAT)
        {
            bool bExcludeTarget = true;
            if (spcurrentTarget && !spcurrentTarget->IsFurniture())
            {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcurrentUser(spcurrentTarget->GetMarkerUser(cCurrentTargetMarker, false));
                bExcludeTarget = spcurrentUser && spcurrentUser != &arActor;
            }
            if (bExcludeTarget)
            {
                rTarget.SetCachedScore(0);
                continue;
            }
        }
        if (sptarget)
        {
            TESObjectCELL* pTargetCell = sptarget->pParentCell;
            if (pCell != 0 && pTargetCell != 0 && (pCell->IsInterior() || pTargetCell->IsInterior()))
            {
                if (pCell != pTargetCell)
                    continue;
            }
            else
            {
                TESWorldSpace* pTargetWorldSpace = pTargetCell != 0 ? pTargetCell->GetWorldSpace() : sptarget->GetWorldspace();
                if (pWorldSpace != pTargetWorldSpace)
                    continue;
            }
            // Q14: 16-byte aligned stack copies of the search origin and the offset, as the packed subtract reads them with aligned loads
            __declspec(align(16)) NiPoint3A kOrigin(kLocation);
            __declspec(align(16)) NiPoint3A kDelta;
            _mm_store_ps(&kDelta.x, _mm_sub_ps(_mm_load_ps(&sptarget->data.Location.x), _mm_load_ps(&kOrigin.x)));
            if (SqrLength(kDelta) > fRadiusSq)
            {
                rTarget.SetCachedScore(0);
                continue;
            }
            if (bUseIdleMarker && rTarget.eProcedure == BGSSandbox::PROCEDURE_USE_IDLE_MARKER && !(arActor.GetDistanceSqFromReference(sptarget, false, false, true) >= fMinMarkerDistSq))
            {
                rTarget.SetCachedScore(0);
                continue;
            }
            if (sptarget != spcurrentTarget && sptarget->GetFirstFreeMarkerIndex(&arActor, false) == 0xffffffff)
            {
                rTarget.SetCachedScore(0);
                continue;
            }
            if (sptarget->IsFurniture() && static_cast<TESFurniture*>(sptarget->data.pObjectReference)->ShouldPrioritizeForMultiActorUse(arActor, *sptarget))
                iScore += 100000;
            if (bSceneFiller)
            {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spplayer;
                BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(hPlayer_2, spplayer);
                float fDistance = sptarget->GetDistanceFromReference(spplayer, false, false);
                if (fDistance >= fSceneFillerMinDistFromPlayer.Float() && !(fDistance > fSceneFillerMaxDistFromPlayer.Float()))
                    iScore += (int)(fSceneFillerMaxDistFromPlayer.Float() + fSceneFillerMinDistFromPlayer.Float() - fDistance);
                else
                    rTarget.SetCachedScore(0);
            }
        }
        rTarget.SetCachedScore(iScore);
        if (sptarget && sptarget == spcurrentTarget)
            iCurrentTotal += iScore;
        else
            iTotal += iScore;
    }
    if (iTotal > 0 && eState != BGSSandbox::STATE_MOVING)
    {
        for (unsigned int uiIndex = 0; uiIndex < uiSize; ++uiIndex)
        {
            const SandBoxTarget& rTarget = PotentialTargets[uiIndex];
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget = LookupByHandle(rTarget.GetTarget());
            if (sptarget && sptarget == spcurrentTarget)
            {
                int iScore = rTarget.iCachedScore;
                if (iScore > 0)
                {
                    // the non-furniture case and the furniture case each drop the cached score themselves
                    if (!sptarget->IsFurniture())
                    {
                        iTotal -= iScore;
                        rTarget.SetCachedScore(0);
                    }
                    else if ((PotentialFurnitures[rTarget.iFurnitureIndex].uiCurrentPathToMarkerID == cCurrentTargetMarker ||
                              PotentialFurnitures[rTarget.iFurnitureIndex].uiCurrentPathToMarkerID == 0xffffffff) &&
                             rTarget.eProcedure != BGSSandbox::PROCEDURE_EAT_SITTING)
                    {
                        iTotal -= iScore;
                        rTarget.SetCachedScore(0);
                    }
                }
            }
        }
    }
    if (iCurrentTotal + iTotal != 0)
    {
        int iRandom = BSRandom::Int(0, iCurrentTotal + iTotal);
        for (unsigned int uiIndex = 0; uiIndex < uiSize; ++uiIndex)
        {
            iRandom -= PotentialTargets[uiIndex].iCachedScore;
            if (iRandom < 0)
            {
                uiResult = uiIndex;
                uiIndex = uiSize;
            }
        }
    }
    return uiResult;
}
