#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
#include "f4_common.h"
#include "NiPointer.h"
#include "NiPoint3.h"
#include "TESForm.h"
#include "Actor.h"
#include "Setting.h"
#include "shared/HandleManager.h"
#include "shared/TESPackageData.h"
#include "types/BGSKeyword.h"
#include "types/TESObjectCELL.h"
#include "types/PACKAGE_DATA.h"
#include "types/PackageLocation.h"


// src: PC_PDB_2019 (BSPointerHandleManagerInterface<TESObjectREFR,HandleManager>)
// The handle manager's table entry, 0x10 bytes: the entry's handle bits, then the object.
struct BSHandleEntry
{
    unsigned int uiBits;
    BSHandleRefObject* pPointer;
};
extern BSHandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    // src: PC_PDB_2019 0x14000ac90 (inline in the engine header; the game keeps one out-of-line copy)
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arPtr)
    {
        const unsigned int uiBits = arHandle.iBits;
        if (uiBits)
        {
            const unsigned int uiIndex = uiBits & 0x1FFFFF;
            const unsigned int uiAge = uiBits & 0x3E00000;
            BSHandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiIndex];
            arPtr = static_cast<T*>(rEntry.pPointer);
            if (!(rEntry.uiBits & 0x4000000) || (rEntry.uiBits & 0x3E00000) != uiAge || arPtr->m_uiRefCount >> 11 != uiIndex)
                arPtr = 0;
        }
        else
        {
            arPtr = 0;
        }
        return arPtr != 0;
    }
};

// src: PC_PDB_2019 (BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >)
template <class HandleManagerInterface, class T>
class BSPointerHandleSmartPointer : public NiPointer<T>
{
public:
    BSPointerHandleSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& ahHandle) { HandleManagerInterface::GetSmartPointer(ahHandle, *this); }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>, TESObjectREFR> ObjectRefSmartPointer;

// src: PC_PDB_2019 (ExtraDataList)
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetContainerReferenceHandle() const;   // 0x14008b660
};

TESObjectREFR* TESObjectREFR_GetLinkedRef(TESObjectREFR* apRef, BGSKeyword* apKeyword);   // TESObjectREFR::GetLinkedRef
bool Actor_IsFollowing(Actor* apActor);                                         // Actor::IsFollowing
void Actor_AddFollower(Actor* apLeader, Actor* apFollower, float afRadius);      // Actor::AddFollower

// src: PC_PDB_2019 (PlayerCharacter)
class PlayerCharacter : public Actor
{
public:
    int GetNumberOfFollowers();              // 0x140eb1840
    bool IsPlayerFollower(Actor* apActor);   // 0x140eb18d0
};

// src: PC_PDB_2019 (AIProcess: the two methods used here)
class AIProcess
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetCommandingActor() const;   // 0x140e77d60
    void AddToProcedureIndexRunning(Actor* apActor, int aiIndex);                        // 0x140e2a800
};

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
    PACK_TARG_REF = 0,
    PACK_TARG_OBJECT = 1,
    PACK_TARG_TYPE_ID = 2,
    PACK_TARG_LINKED_REF = 3
};

class TESPackage;

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    PACK_TARG_TYPE GetTargType() const;                                              // 0x140729520
    TESForm* GetTargObject() const;                                                  // the target object

private:
    friend class TESPackage;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargReference() const;   // 0x14072a210
};

// src: PC_PDB_2019 (TESDataHandler)
class TESDataHandler
{
public:
    void EnumReferencesCloseToPoint(TESObjectCELL* apCell, const NiPoint3& arPoint, float afRadius, const NiPoint3& arCenter,
                                    float afCenterRadius, bool (*apCallback)(TESObjectREFR*, __int64), __int64 aiData);   // 0x1401125e0
};


// The escort search's callback data: the object to look for, the escort, and its flag.
struct EscortContext
{
    EscortContext(Actor* apActor, bool abSkipExistingFollowers) : pActor(apActor), bSkipExistingFollowers(abSkipExistingFollowers) {}

    TESBoundObject* pTargetObject;   // 00
    Actor* pActor;                   // 08
    bool bSkipExistingFollowers;     // 10
};


// src: PC_PDB_2019 (TESPackage: PackData at 20, pPackTarg at 40)
class TESPackage : public TESForm
{
public:
    TESObjectREFR* GetEscortTargetForPackage(Actor* apActor, bool abSkipExistingFollowers);
    float GetPackageRadiusActorToRefTarget(Actor* apActor, bool abUseLocation);   // 0x14071e7e0
    static bool EvaluateEscortReference(TESObjectREFR* apRef, __int64 aiData);     // 0x14071d450

    PACKAGE_DATA PackData;            // 20
    TESPackageData* pPackData;        // 30
    PackageLocation* pPackLoc;        // 38
    PackageTarget* pPackTarg;         // 40
};

extern NiPointer<PlayerCharacter> pPlayer;
extern BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > hPlayer_2;   // the player's handle
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;                                         // the data handler
extern TESObjectREFR* pTempTarget;                                          // the escort search's result
extern SettingT<GameSettingCollection> fTargetSearchRadius;
extern SettingT<GameSettingCollection> iNumberActorsAllowedToFollowPlayer;

static inline bool IsDeleted(const TESObjectREFR* apRef) { return ((apRef->iFormFlags >> 5) & 1) != 0; }

// src: PC_PDB_2019 0x14071d020
TESObjectREFR* TESPackage::GetEscortTargetForPackage(Actor* apActor, bool abSkipExistingFollowers)
{
    if (!pPackTarg)
        return 0;

    const unsigned int eTargType = pPackTarg->GetTargType();
    NiPointer<TESObjectREFR> spTarget;
    spTarget = 0;
    switch (eTargType)
    {
    case PACK_TARG_REF:
        spTarget = ObjectRefSmartPointer(pPackTarg->GetTargReference());
        if (spTarget && IsDeleted(spTarget))
            spTarget = ObjectRefSmartPointer(spTarget->spExtraList.pPtr->GetContainerReferenceHandle());
        break;
    case PACK_TARG_OBJECT:
        {
            EscortContext escortContext(apActor, abSkipExistingFollowers);
            TESBoundObject* pTargetObject = 0;
            if (pPackTarg->GetTargObject() && pPackTarg->GetTargObject()->IsBoundObject())
            {
                pTargetObject = reinterpret_cast<TESBoundObject*>(pPackTarg->GetTargObject());
                escortContext.pTargetObject = pTargetObject;
            }
            if (pPlayer && pTargetObject == pPlayer->data.pObjectReference)
            {
                spTarget = pPlayer;
            }
            else
            {
                BSTSingletonSDMBase_pinstanceS_TESDataHandler->EnumReferencesCloseToPoint(apActor->pParentCell, apActor->data.Location, fTargetSearchRadius.uValue.f,
                                                          apActor->data.Location, fTargetSearchRadius.uValue.f, EvaluateEscortReference,
                                                          reinterpret_cast<__int64>(&escortContext));
                spTarget = pTempTarget;
                pTempTarget = 0;
            }
        }
        break;
    case PACK_TARG_TYPE_ID:
        {
            EscortContext escortContext(apActor, abSkipExistingFollowers);
            BSTSingletonSDMBase_pinstanceS_TESDataHandler->EnumReferencesCloseToPoint(apActor->pParentCell, apActor->data.Location, fTargetSearchRadius.uValue.f,
                                                      apActor->data.Location, fTargetSearchRadius.uValue.f, EvaluateEscortReference,
                                                      reinterpret_cast<__int64>(&escortContext));
            spTarget = pTempTarget;
            pTempTarget = 0;
        }
        break;
    case PACK_TARG_LINKED_REF:
        {
            TESObjectREFR* pLinkedRef = TESObjectREFR_GetLinkedRef(apActor, 0);
            if (pLinkedRef)
            {
                spTarget = pLinkedRef;
                if (IsDeleted(pLinkedRef))
                    spTarget = ObjectRefSmartPointer(pLinkedRef->spExtraList.pPtr->GetContainerReferenceHandle());
            }
        }
        break;
    }

    if (spTarget)
    {
        Actor* pTargetActor = spTarget->cFormType == 0x41 ? static_cast<Actor*>(static_cast<TESObjectREFR*>(spTarget)) : 0;
        if (pTargetActor && !(PackData.iPackFlags & 0x800))
        {
            if (Actor_IsFollowing(apActor))
            {
                bool bAddFollower = true;
                if (spTarget == pPlayer && !(apActor->pCurrentProcess->GetCommandingActor() == hPlayer_2) && !pPlayer->IsPlayerFollower(apActor))
                {
                    const int iMaxFollowers = iNumberActorsAllowedToFollowPlayer.uValue.i;
                    if (pPlayer->GetNumberOfFollowers() > iMaxFollowers)
                    {
                        apActor->pCurrentProcess->AddToProcedureIndexRunning(apActor, -1);
                        bAddFollower = false;
                    }
                }
                if (bAddFollower)
                    Actor_AddFollower(pTargetActor, apActor, GetPackageRadiusActorToRefTarget(apActor, false));
            }
            else if (PackData.cPackType == 2 && pTargetActor != pPlayer)
            {
                Actor_AddFollower(apActor, pTargetActor, GetPackageRadiusActorToRefTarget(apActor, false));
            }
        }
    }
    return spTarget;
}
