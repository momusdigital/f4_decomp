#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x140e7ad20
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "AITimer.h"
#include "BSPointerHandle.h"
#include "BSHandleRefObject.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSTSmartPointer_ExtraDataList_BSTSmartPointerIntrusiveRefCoun_02fcbc.h"
#include "NiPoint3.h"
#include "NiPointer.h"
#include "NiRefObject.h"
#include "OBJ_REFR.h"
#include "TESForm.h"
#include "shared/HandleManager.h"
#include "ActorPackage.h"
#include "types/BGSKeyword.h"
#include "types/ActorPackageData.h"

// Private stand-ins for types without complete shared headers (layouts from the PDB facts; unproven where noted).

class Actor;
class BGSListForm;
class ExtraDataList;
struct ObjectstoAcquire;
class PackageLocation;
class PatrolActorPackageData;
class TESDataHandler;
class TESNPC;
class TESObjectCELL;
class TESPackage;
class ScrapHeap;

// The handle's own copy form: a user copy constructor, as the game's handle locals have.
// shared BSPointerHandle.h

// src: PDB 1.10.155 (the handle manager interface and its two GetSmartPointer forms)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    typedef T ObjectType;
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& aspObject);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& aspObject);
};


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


extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& aspObject)
{
    const unsigned int iBits = arHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        aspObject = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (aspObject->m_uiRefCount >> 11) != iIndex)
        {
            arHandle.iBits = 0;
            aspObject = 0;
        }
    }
    else
    {
        aspObject = 0;
    }
    return aspObject != 0;
}

template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& aspObject)
{
    const unsigned int iBits = arHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        aspObject = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (aspObject->m_uiRefCount >> 11) != iIndex)
        {
            aspObject = 0;
        }
    }
    else
    {
        aspObject = 0;
    }
    return aspObject != 0;
}

// src: PDB 1.10.155 (the smart pointer over a handle manager interface)
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType>
{
public:
    BSPointerHandleSmartPointer() {}
    BSPointerHandleSmartPointer(const BSPointerHandle<typename Interface::ObjectType, BSUntypedPointerHandle<21, 5> >& arH) { Interface::GetSmartPointer(arH, *this); }
    BSPointerHandleSmartPointer& operator=(typename Interface::ObjectType* apObject)
    {
        NiPointer<typename Interface::ObjectType>::operator=(apObject);
        return *this;
    }
    BSPointerHandleSmartPointer& operator=(const NiPointer<typename Interface::ObjectType>& arOther)
    {
        NiPointer<typename Interface::ObjectType>::operator=(arOther);
        return *this;
    }
};

// src: PDB 1.10.155 (the package target and its accessors)
enum PACK_TARG_TYPE {};
enum PACKAGE_OBJECT_TYPE {};

class PackageTarget
{
    friend class AIProcess;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetTargReference() const;
public:
    PACK_TARG_TYPE GetTargType() const;
    PACKAGE_OBJECT_TYPE GetTargObjectType() const;
};

// PackageTarget::GetTargObject (src: PDB 1.10.155)
TESForm* PackageTarget_GetTargObject(PackageTarget* apTarget);

// src: PDB 1.10.155 (layout to the fields this function touches, and its accessors)
class TESPackage : public TESForm
{
public:
    bool IsTargetAnActor(Actor* apActor);
    TESObjectREFR* GetEscortTargetForPackage(Actor* apActor, bool abFlag);
    void SetNeverRun(TESObjectREFR* apRef, bool abNeverRun);
    PackageLocation* GetPackageSearchLocation();
    unsigned int GetSearchLocationRadius(Actor* apActor);
    TESObjectCELL* GetSearchLocationCell(Actor* apActor);
    const NiPoint3 GetSearchLocationCoord(Actor* apActor);
    bool GetAcquireRadius(Actor* apActor, float& afRadius);
    int GetInitialTargetCount();

    bool TestFlag(unsigned int auiBit) const { return ((PackData_iPackFlags >> auiBit) & 1) != 0; }
    unsigned int PackData_iPackFlags;
    signed char PackData_cPackType;
    uint8_t unknown025[0x1B];
    PackageTarget* pPackTarg;
};

// A dialogue package (its conversation target accessor is the placeholder below).
class DialoguePackage : public TESPackage
{
public:
    // DialoguePackage::GetTargetOfConversation (src: PDB 1.10.155)
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetTargetOfConversation();
};


// src: PDB 1.10.155 (the patrol package data and its reference accessors)
class PatrolActorPackageData : public ActorPackageData
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetCurrentReference();
    static BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetInitialReferenceForSetup(Actor* apActor, TESPackage* apPackage);
};

// src: PDB 1.10.155 (the extra data list and its container reference)
class ExtraDataList
{
public:
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > GetContainerReferenceHandle() const;
};

// src: PDB 1.10.155 (the form list and its indexed item)
class BGSListForm : public TESForm
{
public:
    TESForm* GetItemAtFormListIndex(unsigned int auiIndex);
};

// The object cell (layout to the flag byte this function tests).
class TESObjectCELL : public TESForm
{
public:
    uint8_t unknown020[0x20];
    unsigned char unknown040;
};

// src: PDB 1.10.155 (the single-link list and its remove operation)
template <class T>
class BSSimpleList
{
public:
    void Remove(const T& arItem, void (*apFreeFn)(BSSimpleList*, void*), void* apData);

    T m_item;
    BSSimpleList<T>* m_pkNext;
};

// src: PDB 1.10.155 (members to the fields this function touches)
struct ObjectstoAcquire
{
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > unknown000;
    uint8_t unknown004[0x1C];
    int eType;
};

template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }
    void Clear(bool abFreeMemory);
};

struct EvaluateForAcquire_Results
{
    Actor* pActor;
    AIProcess* pProcess;
    int iType;
    TESForm* pForm;
    TESForm* pSecondForm;
    BSTArray<ObjectstoAcquire, BSScrapArrayAllocator> acquireList;
    EvaluateForAcquire_Results() : pActor(0), pProcess(0), iType(0), pForm(0), pSecondForm(0) {}
};

// src: PDB 1.10.155 (the reference form and its accessors; unproven slots named by their offset)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
public:
    TESForm* GetOwner() const;
    TESObjectREFR* GetLinkedRef(BGSKeyword* apKeyword);

    virtual void unknown250(); virtual void unknown258(); virtual void unknown260(); virtual void unknown268(); virtual void unknown270(); virtual void unknown278();
    virtual void unknown280(); virtual void unknown288(); virtual void unknown290(); virtual void unknown298(); virtual void unknown2a0(); virtual void unknown2a8();
    virtual void unknown2b0(); virtual void unknown2b8(); virtual void unknown2c0(); virtual void unknown2c8(); virtual void unknown2d0(); virtual void unknown2d8();
    virtual void unknown2e0(); virtual void unknown2e8(); virtual void unknown2f0(); virtual void unknown2f8(); virtual void unknown300(); virtual void unknown308();
    virtual void unknown310(); virtual void unknown318(); virtual void unknown320(); virtual void unknown328(); virtual void unknown330(); virtual void unknown338();
    virtual void unknown340(); virtual void unknown348(); virtual void unknown350(); virtual void unknown358(); virtual void unknown360(); virtual void unknown368();
    virtual void unknown370(); virtual void unknown378(); virtual void unknown380(); virtual void unknown388(); virtual void unknown390(); virtual void unknown398();
    virtual void unknown3a0(); virtual void unknown3a8(); virtual void unknown3b0(); virtual void unknown3b8(); virtual void unknown3c0(); virtual void unknown3c8();
    virtual void unknown3d0(); virtual void unknown3d8(); virtual void unknown3e0(); virtual void unknown3e8(); virtual void unknown3f0(); virtual void unknown3f8();
    virtual void unknown400(); virtual void unknown408(); virtual void unknown410(); virtual void unknown418(); virtual void unknown420(); virtual void unknown428();
    virtual void unknown430(); virtual void unknown438(); virtual void unknown440(); virtual void unknown448(); virtual void unknown450(); virtual void unknown458();
    virtual void unknown460(); virtual void unknown468(); virtual void unknown470(); virtual void unknown478(); virtual void unknown480(); virtual void unknown488();
    virtual void unknown490(); virtual void unknown498(); virtual void unknown4a0(); virtual void unknown4a8(); virtual void unknown4b0(); virtual void unknown4b8();
    virtual void unknown4c0(); virtual void unknown4c8(); virtual void unknown4d0(); virtual void unknown4d8(); virtual void unknown4e0(); virtual void unknown4e8();
    virtual void unknown4f0(); virtual void unknown4f8(); virtual void unknown500(); virtual void unknown508(); virtual void unknown510(); virtual void unknown518();
    virtual void unknown520(); virtual void unknown528(); virtual void unknown530(); virtual void unknown538(); virtual void unknown540(); virtual void unknown548();
    virtual void unknown550(); virtual void unknown558(); virtual void unknown560(); virtual void unknown568(); virtual void unknown570(); virtual void unknown578();
    virtual void unknown580(); virtual void unknown588(); virtual void unknown590(); virtual void unknown598(); virtual void unknown5a0(); virtual void unknown5a8();
    virtual void unknown5b0(); virtual void unknown5b8(); virtual void unknown5c0(); virtual void unknown5c8(); virtual void unknown5d0(); virtual void unknown5d8();
    virtual void unknown5e0(); virtual void unknown5e8(); virtual void unknown5f0(); virtual void unknown5f8();
    virtual bool unknown600(bool abFlag);

private:
    uint8_t unknown030[0x88];
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
private:
    uint8_t unknown0f0[0x10];
public:
    BSTSmartPointer<ExtraDataList, ::BSTSmartPointerIntrusiveRefCount> spExtraList;
private:
    uint8_t unknown108[0x8];
};

class Actor : public TESObjectREFR
{
};
inline Actor* AsActor(TESObjectREFR* apRef) { return apRef->cFormType == 0x41 ? static_cast<Actor*>(apRef) : 0; }

class TESNPC : public TESForm
{
};

class ProcessLists
{
public:
    BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > GetActorRefInHigh(TESNPC* apNpc, bool abFlag);
};

class TESDataHandler
{
public:
    void EnumReferencesCloseToPoint(TESObjectCELL* apCell, const NiPoint3& arPoint, float afRadius, const NiPoint3& arSecondPoint, float afSecondRadius, bool (*apCallback)(TESObjectREFR*, __int64), __int64 aiData);
};

namespace AIProcessPriv
{
    // EvaluateReferenceforAcquire (src: PDB 1.10.155)
    bool EvaluateReferenceforAcquire(TESObjectREFR* apRef, __int64 aiData);
}

class CachedValues;


// src: PDB 1.10.155 (the process, its fields at their offsets and its package target helpers)
class MiddleLowProcessData;
class MiddleHighProcessData;
struct HighProcessData;
class TESBoundObject;

class AIProcess
{
private:
    TESObjectREFR* SetTargetData(Actor* apActor, TESPackage* apPackage, PackageTarget* apTarget);
    void EvaluateOrderAcquireList_MiddleHigh(EvaluateForAcquire_Results& arResults);
public:
    void GetTargetForPackage(Actor* apActor, TESPackage* apPackage, NiPointer<TESObjectREFR>& aspTarget);

    MiddleLowProcessData* pMiddleLow;
    MiddleHighProcessData* pMiddleHigh;
    HighProcessData* pHigh;
    ActorPackage CurrentPackage;
    float fHourLastProcessed;
    float fTimeAdjustmentsMade;
    unsigned int iDateLastProcessed;
    CachedValues* pCachedValues;
    int iNumberItemsActivate;
    BSSimpleList<ObjectstoAcquire*> ObjectList;
    BSSimpleList<TESObjectREFR*> GenericLocationsList;
    ObjectstoAcquire* pAcquireObject;
    ObjectstoAcquire* pSavedAcquireObject;
    float fEssentialDownTimer;
    float fDeathTime;
    float fTrackedDamage;
    TESBoundObject* pItemBeingUsed;
    AITimer fCombatDelayTimer;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hFollowTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hGenericSecondLocation;
    BGSListForm* pTargetFormList;
    unsigned int CurrentSpeakingTopicID;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hPatrolLocation;
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hIdleTarget;
    short sFormListNumb;
    unsigned char ucLowProcessFlags;
    unsigned char ucProcessLevel;
    bool bSkippedTimeStampForPathing;
    bool bIgnoringCombat;
    bool bEndAlarmOnActor;
    bool bEscortingPlayer;
    bool bUpdateEditorDeadModel;
    bool bEditorDeadActive;
    bool InitializingPosition;
};

inline bool TestFormFlag(const TESForm* apForm, unsigned int auiBit) { return ((apForm->iFormFlags >> auiBit) & 1) != 0; }
extern TESDataHandler* BSTSingletonSDMBase_pinstanceS_TESDataHandler;   // TESDataHandler instance (src: PDB 1.10.155)
extern ProcessLists* BSTSingletonSDMBase_pinstanceS_ProcessLists;   // ProcessLists instance (src: PDB 1.10.155)
extern float real_7f7fffff;   // a search radius (src: PDB 1.10.155)
extern float fAIAcquireObjectDistance_uValue_str;   // the default acquire radius (src: PDB 1.10.155)

// Resolves the package target for the actor under the given package.
void AIProcess::GetTargetForPackage(Actor* apActor, TESPackage* apPackage, NiPointer<TESObjectREFR>& aspTarget)
{
    if (!apPackage)
        return;

    bool bIsCurrentPackage = false;
    if (pMiddleHigh)
    {
        if (apPackage == CurrentPackage.pPackage)
            bIsCurrentPackage = true;   // Q14: whether this is the current package, kept for the bytes (the PDB lists no such local)
        switch (apPackage->PackData_cPackType)
        {
        case 15:
        {
            bool bSame = false;
            {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(apPackage->pPackTarg->GetTargReference());
                bSame = (spref == apActor);
            }
            if (!bSame)
                aspTarget = SetTargetData(apActor, apPackage, apPackage->pPackTarg);
            else
                aspTarget = apActor;
            break;
        }
        case 28:
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > sptargetactor(static_cast<DialoguePackage*>(apPackage)->GetTargetOfConversation());
            aspTarget = sptargetactor;
            break;
        }
        case 1:
        case 2:
        case 7:
        {
            if (apPackage->IsTargetAnActor(apActor))
                aspTarget = apPackage->GetEscortTargetForPackage(apActor, false);
            break;
        }
        case 13:
        {
            if (bIsCurrentPackage && CurrentPackage.pData)
            {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(static_cast<PatrolActorPackageData*>(CurrentPackage.pData)->GetCurrentReference());
                aspTarget = spref;
            }
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hTarget, sptarget);
            if (!sptarget)
            {
                BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > htarget = PatrolActorPackageData::GetInitialReferenceForSetup(apActor, apPackage);
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htarget, spref);
                aspTarget = spref;
            }
            break;
        }
        default:
        {
            aspTarget = SetTargetData(apActor, apPackage, apPackage->pPackTarg);
            break;
        }
        }
        return;
    }

    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sprt;
    if (apPackage == CurrentPackage.pPackage)
        bIsCurrentPackage = true;

    PackageTarget* pTarg = apPackage->pPackTarg;
    if (pTarg)
    {
        if (pTarg->GetTargType() == 0)
        {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarg(pTarg->GetTargReference());
            if (!sptarg)
            {
                aspTarget = 0;
                return;
            }
            if (sptarg->unknown600(true))
            {
                apPackage->SetNeverRun(sptarg, true);
                aspTarget = 0;
                return;
            }

            int iType1 = apPackage->PackData_cPackType;
            switch (iType1)
            {
            case 1:
            case 2:
            case 7:
                if (apPackage->IsTargetAnActor(apActor))
                {
                    sprt = apPackage->GetEscortTargetForPackage(apActor, false);
                    break;
                }
            case 13:
                if (CurrentPackage.pData)
                {
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(static_cast<PatrolActorPackageData*>(CurrentPackage.pData)->GetCurrentReference());
                    if (spref)
                        sprt = spref;
                }
                if (hTarget.iBits == 0)
                {
                    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(PatrolActorPackageData::GetInitialReferenceForSetup(apActor, apPackage));
                    sprt = spref;
                }
                break;
            default:
                sprt = sptarg;
                break;
            }

            if (sprt && TestFormFlag(sprt, 5) && !AsActor(sprt))
            {
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(sprt->spExtraList.pPtr->GetContainerReferenceHandle());
                sprt = spref;
            }
        }
        else if (pTarg->GetTargType() == 3)
        {
            sprt = apActor->GetLinkedRef(0);
        }
        else if (apPackage->TestFlag(2))
        {
            float facquireDist;   // Q14: declared here for the stack-slot assignment and frame bytes
            if (!ObjectList.m_pkNext && !ObjectList.m_item)
            {
                int iType2 = apPackage->PackData_cPackType;
                switch (iType2)
                {
                case 1:
                case 2:
                case 7:
                    if (apPackage->IsTargetAnActor(apActor))
                    {
                        sprt = apPackage->GetEscortTargetForPackage(apActor, false);
                        break;
                    }
                case 13:
                    if (bIsCurrentPackage && CurrentPackage.pData)
                    {
                        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(static_cast<PatrolActorPackageData*>(CurrentPackage.pData)->GetCurrentReference());
                        if (spref)
                            sprt = spref;
                    }
                    if (!sprt)
                    {
                        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(PatrolActorPackageData::GetInitialReferenceForSetup(apActor, apPackage));
                        if (spref)
                            sprt = spref;
                    }
                    break;
                default:
                {
                    TESObjectCELL* pParentCell = apActor->pParentCell;
                    NiPoint3 pointB;
                    pointB.x = apActor->data.Location.x;
                    pointB.y = apActor->data.Location.y;
                    pointB.z = apActor->data.Location.z;
                    PackageTarget* pTarget = apPackage->pPackTarg;
                    PACK_TARG_TYPE eTargType = pTarget->GetTargType();
                    EvaluateForAcquire_Results results;
                    results.pActor = apActor;
                    facquireDist = 0.0f;

                    if (eTargType == 1)
                    {
                        TESForm* pTargetForm = PackageTarget_GetTargObject(pTarget);   // Q14: the target form, kept for the bytes (the PDB lists no such local)
                        if (pTargetForm->cFormType == 0x5e)
                        {
                            if (!pTargetFormList)
                            {
                                pTargetFormList = static_cast<BGSListForm*>(pTargetForm);
                                sFormListNumb = 0;
                            }
                            else
                            {
                                ++sFormListNumb;
                            }
                            TESForm* pItem = pTargetFormList->GetItemAtFormListIndex(sFormListNumb);
                            results.iType = 0;
                            results.pForm = pItem ? pItem : results.pForm;
                        }
                        else if (pTargetForm->cFormType == 0xe)
                        {
                            results.pSecondForm = pTargetForm;
                            results.iType = 0x19;
                        }
                        else
                        {
                            results.pForm = PackageTarget_GetTargObject(pTarget);
                            results.iType = 0;
                        }
                    }
                    else if (eTargType == 2)
                    {
                        results.pForm = 0;
                        results.iType = static_cast<int>(pTarget->GetTargObjectType());
                    }

                    if (apPackage->GetPackageSearchLocation())
                    {
                        unsigned int uiRadius = apPackage->GetSearchLocationRadius(apActor);   // Q14: the search radius, kept for the bytes (the PDB lists no such local)
                        TESObjectCELL* pCell = apPackage->GetSearchLocationCell(apActor);   // Q14: the search cell, kept for the bytes (the PDB lists no such local)
                        pointB = apPackage->GetSearchLocationCoord(apActor);
                        if (uiRadius)
                            facquireDist = static_cast<float>(uiRadius);
                        else
                            facquireDist = (pCell->unknown040 & 1) ? real_7f7fffff : fAIAcquireObjectDistance_uValue_str;
                        BSTSingletonSDMBase_pinstanceS_TESDataHandler->EnumReferencesCloseToPoint(pCell, pointB, facquireDist, pointB, facquireDist, &AIProcessPriv::EvaluateReferenceforAcquire, reinterpret_cast<__int64>(&results));
                    }
                    else
                    {
                        if (!apPackage->GetAcquireRadius(apActor, facquireDist))
                            facquireDist = fAIAcquireObjectDistance_uValue_str;
                        BSTSingletonSDMBase_pinstanceS_TESDataHandler->EnumReferencesCloseToPoint(pParentCell, pointB, facquireDist, apActor->data.Location, facquireDist, &AIProcessPriv::EvaluateReferenceforAcquire, reinterpret_cast<__int64>(&results));
                    }

                    EvaluateOrderAcquireList_MiddleHigh(results);

                    if (apPackage->pPackTarg && apPackage->pPackTarg->GetTargType() != 0)
                        iNumberItemsActivate = apPackage->GetInitialTargetCount();
                    break;
                }
                }
            }

            BSSimpleList<ObjectstoAcquire*>& rObjList = ObjectList;   // Q14: local reference lowers this$1 NColor appearances so 0/this/apActor take r15/r13/r12
            if (rObjList.m_pkNext || rObjList.m_item)
            {
                pAcquireObject = rObjList.m_item;
                BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pAcquireObject->unknown000, spref);

                if (pAcquireObject->eType == 3)
                {
                    if (spref && AsActor(spref))
                    {
                        sprt = spref;
                    }
                    else if (spref)
                    {
                        TESNPC* pNpc = dynamic_cast<TESNPC*>(spref->GetOwner());   // Q14: the owner as an NPC, kept for the bytes (the PDB lists no such local)
                        if (pNpc)
                        {
                            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > sprtActor(BSTSingletonSDMBase_pinstanceS_ProcessLists->GetActorRefInHigh(pNpc, false));   // Q14: the owner's actor reference, kept for the bytes (the PDB lists no such local)
                            sprt = sprtActor;
                        }
                    }
                }
                else
                {
                    sprt = spref;
                }

                rObjList.Remove(pAcquireObject, 0, 0);
            }
        }
    }

    if (sprt && TestFormFlag(sprt, 5))
    {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(sprt->spExtraList.pPtr->GetContainerReferenceHandle());
        if (spref)
            sprt = spref;
    }

    aspTarget = sprt;
}
